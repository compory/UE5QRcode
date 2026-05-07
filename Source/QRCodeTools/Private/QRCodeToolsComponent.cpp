// Copyright Epic Games, Inc. All Rights Reserved.

// ============================================================
// QRCodeToolsComponent.cpp
// QR Code Generation + Detection Implementation
// ============================================================

#include "QRCodeToolsComponent.h"
#include "QRCodeTools.h"
#include "QRCodeDetector.h"
#include "qrencode.h"
#include "Engine/Texture2D.h"
#include "Engine/Texture.h"
#include "Engine/TextureRenderTarget2D.h"
#include "MediaTexture.h"
#include "HAL/UnrealMemory.h"
#include "RenderingThread.h"
#include "RenderUtils.h"
#include "IImageWrapperModule.h"
#include "RHI.h"
#include "RHICommandList.h"
#include "PixelFormat.h"
#include "TextureResource.h"
#include "RenderResource.h"
#include "ClearQuad.h"
#include "RHIResources.h"

// ============================================================
// QR Code Generation Function Implementation
// ============================================================

// Constructor
UQRCodeToolsComponent::UQRCodeToolsComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

// Called when game starts
void UQRCodeToolsComponent::BeginPlay()
{
	Super::BeginPlay();
}

// Tick function
void UQRCodeToolsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

// Convert FString to UTF-8
static std::string FStringToUTF8(const FString& str)
{
	if (str.IsEmpty())
	{
		return "";
	}
	TArray<uint8> UTF8Bytes;
	UTF8Bytes.SetNum(str.Len() * 4 + 1);
	int32 OutSize = FTCHARToUTF8_Convert::Convert((UTF8CHAR*)UTF8Bytes.GetData(), UTF8Bytes.Num(), *str, str.Len());
	UTF8Bytes.SetNum(OutSize);
	return std::string((char*)UTF8Bytes.GetData(), OutSize);
}

UTexture2D* UQRCodeToolsComponent::GenerateQRCode(
	const FString& QRCodeName, 
	const FString &str, 
	int32 version, 
	UObject* Outer, 
	EQREncodeMode EncodeMode, 
	EQRCorrectionLevel CorrectionLevel, 
	int32 caseSensitive, 
	FLinearColor ForeColor, 
	FLinearColor BackColor, 
	const bool bSRGB, 
	const bool bUseAlpha,
	int32& OutSize
)
{
	// Set error correction level
	QRecLevel ql = QR_ECLEVEL_L;
	switch (CorrectionLevel)
	{
	case EQRCorrectionLevel::Level_L: ql = QR_ECLEVEL_L; break;
	case EQRCorrectionLevel::Level_M: ql = QR_ECLEVEL_M; break;
	case EQRCorrectionLevel::Level_Q: ql = QR_ECLEVEL_Q; break;
	case EQRCorrectionLevel::Level_H: ql = QR_ECLEVEL_H; break;
	default: ql = QR_ECLEVEL_L; break;
	}
	
	// Set encoding mode
	QRencodeMode qm = QR_MODE_8;
	switch (EncodeMode)
	{
	case EQREncodeMode::Mode_Auto: qm = QR_MODE_8; break;
	case EQREncodeMode::Mode_Numeric: qm = QR_MODE_NUM; break;
	case EQREncodeMode::Mode_AlphaNum: qm = QR_MODE_AN; break;
	case EQREncodeMode::Mode_Byte: qm = QR_MODE_8; break;
	case EQREncodeMode::Mode_Kanji: qm = QR_MODE_KANJI; break;
	case EQREncodeMode::Mode_Struct: qm = QR_MODE_STRUCTURE; break;
	case EQREncodeMode::Mode_ECI: qm = QR_MODE_ECI; break;
	case EQREncodeMode::Mode_FNC1First: qm = QR_MODE_FNC1FIRST; break;
	case EQREncodeMode::Mode_FNC1Second: qm = QR_MODE_FNC1SECOND; break;
	default: qm = QR_MODE_8; break;
	}
	
	// Convert FString to UTF-8 encoded string
	std::string utf8String = FStringToUTF8(str);
	
	// Generate 2D QR code
	QRcode* pQRC = QRcode_encodeString(utf8String.c_str(), version, ql, qm, caseSensitive);
	
	if (!pQRC)
	{
		OutSize = 0;
		return nullptr;
	}
	int32 width = pQRC->width;
	OutSize = width;
	
	// Create color array
	TArray<FColor> ColorArray;
	ColorArray.SetNum(width * width);
	for (int32 y = 0; y < width; y++)
	{
		for (int32 x = 0; x < width; x++)
		{
			int32 a = y * width + x;
			unsigned char b = pQRC->data[a];
			ColorArray[a] = (b & 0x01) ? ForeColor.ToFColor(bSRGB) : BackColor.ToFColor(bSRGB);
		}
	}
	QRcode_free(pQRC);
	
	// Determine package and name
	UPackage* TexturePackage = nullptr;
	FString FinalName = QRCodeName.IsEmpty() ? TEXT("QRCode") : QRCodeName;
	
	if (Outer)
	{
		TexturePackage = Outer->GetOutermost();
	}
	else
	{
		TexturePackage = GetTransientPackage();
		FinalName = TEXT("QRCode");
	}
	if (!TexturePackage)
	{
		OutSize = 0;
		return nullptr;
	}
	
	// Create transient texture
	UTexture2D* Texture = UTexture2D::CreateTransient(width, width, PF_B8G8R8A8);
	
	if (!Texture)
	{
		OutSize = 0;
		return nullptr;
	}
	
	// Set texture properties
	Texture->Filter = TF_Nearest;
	Texture->SRGB = bSRGB;
	
	// Get and fill texture pixel data
	FTexture2DMipMap& MipMap = Texture->GetPlatformData()->Mips[0];
	int32 DataSize = width * width * 4;
	
	// Lock BulkData and get data pointer
	uint8* TextureData = static_cast<uint8*>(MipMap.BulkData.Lock(LOCK_READ_WRITE));
	
	// Convert FColor to BGRA8 format and fill
	for (int32 y = 0; y < width; y++)
	{
		for (int32 x = 0; x < width; x++)
		{
			int32 SrcIndex = (y * width + x);
			int32 DstIndex = (y * width + x) * 4;
			TextureData[DstIndex + 0] = ColorArray[SrcIndex].B;  // B
			TextureData[DstIndex + 1] = ColorArray[SrcIndex].G;  // G
			TextureData[DstIndex + 2] = ColorArray[SrcIndex].R;  // R
			TextureData[DstIndex + 3] = ColorArray[SrcIndex].A;  // A
		}
	}
	
	// Unlock BulkData
	MipMap.BulkData.Unlock();
	
	// Update texture resource
	Texture->UpdateResource();
	return Texture;
}

// Simplified generation function
FQRCodeResult UQRCodeToolsComponent::GenerateQRCodeSimple(
	const FString& QRCodeName, 
	const FString &str, 
	int32 version, 
	UObject* Outer
)
{
	FQRCodeResult Result;
	int32 OutSize = 0;
	Result.QRCodeTexture = GenerateQRCode(
		QRCodeName.IsEmpty() ? TEXT("QRCode") : QRCodeName,
		str,
		version,
		Outer,
		EQREncodeMode::Mode_Auto,
		EQRCorrectionLevel::Level_M,
		1,
		FLinearColor::White,
		FLinearColor::Black,
		true,
		false,
		OutSize
	);
	Result.Size = OutSize;
	return Result;
}

// ============================================================
// QR Code Detection Function Implementation
// ============================================================

namespace QRCodeToolsLibrary
{
	// GPU readback helper function - get actual texture data from GPU
	static bool ReadTextureFromGPU(UTexture2D* Texture, TArray<uint8>& OutPixelData, int32& OutWidth, int32& OutHeight)
	{
		OutPixelData.Empty();
		OutWidth = 0;
		OutHeight = 0;

		if (!Texture)
			return false;

		// Try RenderTarget resource
		if (UTextureRenderTarget2D* RenderTarget = Cast<UTextureRenderTarget2D>(Texture))
		{
			FTextureRenderTarget2DResource* RTResource = static_cast<FTextureRenderTarget2DResource*>(RenderTarget->GetResource());
			if (RTResource)
			{
				TArray<FColor> ImageData;
				RTResource->ReadPixels(ImageData);

				OutWidth = RenderTarget->SizeX;
				OutHeight = RenderTarget->SizeY;

				if (ImageData.Num() == OutWidth * OutHeight)
				{
					// FColor is BGRA format, copy directly
					OutPixelData.SetNumUninitialized(OutWidth * OutHeight * 4);
					FMemory::Memcpy(OutPixelData.GetData(), ImageData.GetData(), OutWidth * OutHeight * 4);
					UE_LOG(LogQRCodeTools, Log, TEXT("GPU Readback: RenderTarget, %dx%d"), OutWidth, OutHeight);
					return true;
				}
			}
		}

		UE_LOG(LogQRCodeTools, Verbose, TEXT("GPU Readback: Not a RenderTarget, falling back to CPU mip"));
		return false;
	}

	FQRDecodeResult ReadQRCodeFromFile(const FString& ImagePath)
	{
		FQRDecodeResult Result;
		Result.bSuccess = false;

		if (!FPaths::FileExists(ImagePath))
		{
			Result.ErrorMessage = TEXT("Image file not found");
			UE_LOG(LogQRCodeTools, Error, TEXT("Image file not found: %s"), *ImagePath);
			return Result;
		}

		IImageWrapperModule& ImageWrapperModule = FModuleManager::LoadModuleChecked<IImageWrapperModule>(FName("ImageWrapper"));

		FString Extension = FPaths::GetExtension(ImagePath).ToLower();
		EImageFormat ImageFormat = ImageWrapperModule.GetImageFormatFromExtension(*Extension);

		if (ImageFormat == EImageFormat::Invalid)
		{
			Result.ErrorMessage = TEXT("Unsupported image format");
			UE_LOG(LogQRCodeTools, Error, TEXT("Unsupported image format: %s"), *Extension);
			return Result;
		}

		TSharedPtr<IImageWrapper> ImageWrapper = ImageWrapperModule.CreateImageWrapper(ImageFormat);

		if (!ImageWrapper.IsValid())
		{
			Result.ErrorMessage = TEXT("Failed to create image wrapper");
			UE_LOG(LogQRCodeTools, Error, TEXT("Failed to create image wrapper"));
			return Result;
		}

		TArray<uint8> FileData;
		if (!FFileHelper::LoadFileToArray(FileData, *ImagePath))
		{
			Result.ErrorMessage = TEXT("Failed to load image file");
			UE_LOG(LogQRCodeTools, Error, TEXT("Failed to load image file: %s"), *ImagePath);
			return Result;
		}

		if (!ImageWrapper->SetCompressed(FileData.GetData(), FileData.Num()))
		{
			Result.ErrorMessage = TEXT("Failed to parse image");
			UE_LOG(LogQRCodeTools, Error, TEXT("Failed to parse image: %s"), *ImagePath);
			return Result;
		}

		int32 Width = ImageWrapper->GetWidth();
		int32 Height = ImageWrapper->GetHeight();
		TArray<uint8> UncompressedBGRA;

		if (!ImageWrapper->GetRaw(ERGBFormat::BGRA, 8, UncompressedBGRA))
		{
			Result.ErrorMessage = TEXT("Failed to decompress image");
			UE_LOG(LogQRCodeTools, Error, TEXT("Failed to decompress image: %s"), *ImagePath);
			return Result;
		}

		// Use ZXing for detection and decoding
		FQRDetectorResult _r1 = FQRCodeDetector::DetectAndDecode(UncompressedBGRA.GetData(), Width, Height); return FQRDecodeResult{_r1.bSuccess, _r1.Content, _r1.Format, _r1.ErrorMessage};
	}

	FQRDecodeResult ReadQRCodeFromTexture(UTexture2D* Texture)
	{
		FQRDecodeResult Result;
		Result.bSuccess = false;

		if (!Texture)
		{
			Result.ErrorMessage = TEXT("Texture is null");
			UE_LOG(LogQRCodeTools, Error, TEXT("Texture is null"));
			return Result;
		}

		// Get texture info
		int32 Width = Texture->GetSizeX();
		int32 Height = Texture->GetSizeY();
		EPixelFormat PixelFormat = Texture->GetPixelFormat();

		UE_LOG(LogQRCodeTools, Log, TEXT("Texture: %dx%d, format: %d"), Width, Height, (int)PixelFormat);

		TArray<uint8> PixelData;
		bool bUsedGPUReadback = false;

		// Try GPU readback (applicable to RenderTarget)
		if (ReadTextureFromGPU(Texture, PixelData, Width, Height))
		{
			bUsedGPUReadback = true;
		}
		else
		{
			// ======== Try Texture->Source (Editor + Platform) ========
#if WITH_EDITORONLY_DATA && (PLATFORM_WINDOWS || PLATFORM_MAC || PLATFORM_LINUX)
			UTexture* BaseTexture = Texture;
			if (BaseTexture->Source.IsValid())
			{
				UE_LOG(LogQRCodeTools, Log, TEXT("Using Texture->Source for uncompressed data"));

				Width = BaseTexture->Source.GetSizeX();
				Height = BaseTexture->Source.GetSizeY();

				TArray64<uint8> SourceMipData;
				if (BaseTexture->Source.GetMipData(SourceMipData, 0))
				{
					ETextureSourceFormat SourceFormat = BaseTexture->Source.GetFormat();
					UE_LOG(LogQRCodeTools, Log, TEXT("Source format: %d, data size: %d"), (int)SourceFormat, SourceMipData.Num());

					PixelData.Empty();
					PixelData.AddUninitialized(Width * Height * 4);
					if (PixelData.GetData() == nullptr)
					{
						Result.ErrorMessage = TEXT("Failed to allocate pixel data");
						UE_LOG(LogQRCodeTools, Error, TEXT("PixelData allocation failed for %dx%d"), Width, Height);
						return Result;
					}

					if (SourceFormat == TSF_BGRA8 || SourceFormat == TSF_BGRE8)
					{
						FMemory::Memcpy(PixelData.GetData(), SourceMipData.GetData(), FMath::Min((int64)SourceMipData.Num(), (int64)(Width * Height * 4)));
					}
					else if (SourceFormat == TSF_RGBA16)
					{
						const uint16* SrcData = (const uint16*)SourceMipData.GetData();
						for (int i = 0; i < Width * Height; i++)
						{
							PixelData[i * 4 + 0] = (uint8)(SrcData[i * 4 + 2] >> 8);
							PixelData[i * 4 + 1] = (uint8)(SrcData[i * 4 + 1] >> 8);
							PixelData[i * 4 + 2] = (uint8)(SrcData[i * 4 + 0] >> 8);
							PixelData[i * 4 + 3] = (uint8)(SrcData[i * 4 + 3] >> 8);
						}
					}
					else if (SourceFormat == TSF_G8)
					{
						const uint8* SrcData = SourceMipData.GetData();
						for (int i = 0; i < Width * Height; i++)
						{
							PixelData[i * 4 + 0] = SrcData[i];
							PixelData[i * 4 + 1] = SrcData[i];
							PixelData[i * 4 + 2] = SrcData[i];
							PixelData[i * 4 + 3] = 255;
						}
					}
					else if (SourceFormat == TSF_G16)
					{
						const uint16* SrcData = (const uint16*)SourceMipData.GetData();
						for (int i = 0; i < Width * Height; i++)
						{
							uint8 gray = (uint8)(SrcData[i] >> 8);
							PixelData[i * 4 + 0] = gray;
							PixelData[i * 4 + 1] = gray;
							PixelData[i * 4 + 2] = gray;
							PixelData[i * 4 + 3] = 255;
						}
					}
					else
					{
						UE_LOG(LogQRCodeTools, Warning, TEXT("Unknown source format %d, trying direct copy"), (int)SourceFormat);
						FMemory::Memcpy(PixelData.GetData(), SourceMipData.GetData(), FMath::Min((int64)SourceMipData.Num(), (int64)(Width * Height * 4)));
					}

					UE_LOG(LogQRCodeTools, Log, TEXT("Source data converted: %dx%d, format %d"), Width, Height, (int)SourceFormat);
				}
			}
#endif

			// ======== Fallback to PlatformData (compressed format) ========
			if (PixelData.Num() == 0)
			{
				UE_LOG(LogQRCodeTools, Log, TEXT("Using PlatformData->Mips"));

				FTexture2DMipMap* MipMap = nullptr;
				FTexturePlatformData* PlatformData = Texture->GetPlatformData();

				if (!PlatformData || PlatformData->Mips.Num() == 0)
				{
					Result.ErrorMessage = TEXT("No available platform data or Mips");
					UE_LOG(LogQRCodeTools, Error, TEXT("No available platform data or Mips"));
					return Result;
				}

				MipMap = &PlatformData->Mips[0];

				uint8* RawData = (uint8*)MipMap->BulkData.Lock(LOCK_READ_ONLY);
				int32 DataSize = MipMap->BulkData.GetBulkDataSize();

				if (!RawData || DataSize == 0)
				{
					MipMap->BulkData.Unlock();
					Result.ErrorMessage = TEXT("Failed to lock texture data");
					UE_LOG(LogQRCodeTools, Error, TEXT("Failed to lock texture data"));
					return Result;
				}

				PixelData.Empty();
				PixelData.AddUninitialized(Width * Height * 4);
				if (PixelData.GetData() == nullptr)
				{
					MipMap->BulkData.Unlock();
					Result.ErrorMessage = TEXT("Failed to allocate pixel data");
					UE_LOG(LogQRCodeTools, Error, TEXT("PixelData allocation failed for %dx%d"), Width, Height);
					return Result;
				}

				if (PixelFormat == EPixelFormat::PF_B8G8R8A8)
				{
					FMemory::Memcpy(PixelData.GetData(), RawData, DataSize);
				}
				else if (PixelFormat == EPixelFormat::PF_R8G8B8A8)
				{
					for (int i = 0; i < Width * Height; i++)
					{
						PixelData[i * 4 + 0] = RawData[i * 4 + 2];
						PixelData[i * 4 + 1] = RawData[i * 4 + 1];
						PixelData[i * 4 + 2] = RawData[i * 4 + 0];
						PixelData[i * 4 + 3] = RawData[i * 4 + 3];
					}
				}
				else if (PixelFormat == EPixelFormat::PF_A2B10G10R10)
				{
					for (int i = 0; i < Width * Height; i++)
					{
						uint32 packed = ((uint32*)RawData)[i];
						uint8 r = (packed & 0x3FF) >> 2;
						uint8 g = ((packed >> 10) & 0x3FF) >> 2;
						uint8 b = ((packed >> 20) & 0x3FF) >> 2;
						PixelData[i * 4 + 0] = b;
						PixelData[i * 4 + 1] = g;
						PixelData[i * 4 + 2] = r;
						PixelData[i * 4 + 3] = 255;
					}
				}
				else if (PixelFormat == EPixelFormat::PF_G8)
				{
					for (int i = 0; i < Width * Height; i++)
					{
						PixelData[i * 4 + 0] = RawData[i];
						PixelData[i * 4 + 1] = RawData[i];
						PixelData[i * 4 + 2] = RawData[i];
						PixelData[i * 4 + 3] = 255;
					}
				}
				else if (PixelFormat == EPixelFormat::PF_G16)
				{
					for (int i = 0; i < Width * Height; i++)
					{
						uint16 val = ((uint16*)RawData)[i];
						uint8 gray = (uint8)(val >> 8);
						PixelData[i * 4 + 0] = gray;
						PixelData[i * 4 + 1] = gray;
						PixelData[i * 4 + 2] = gray;
						PixelData[i * 4 + 3] = 255;
					}
				}
				else
				{
					UE_LOG(LogQRCodeTools, Warning, TEXT("Unknown pixel format %d, using memcpy as BGRA"), (int)PixelFormat);
					FMemory::Memcpy(PixelData.GetData(), RawData, FMath::Min(DataSize, Width * Height * 4));
				}

				MipMap->BulkData.Unlock();
			}
		}

		if (PixelData.GetData() == nullptr || PixelData.Num() < Width * Height * 4)
		{
			Result.ErrorMessage = TEXT("Pixel data corrupted or allocation failed");
			UE_LOG(LogQRCodeTools, Error, TEXT("PixelData invalid: ptr=%p, num=%d, expected=%d"),
				PixelData.GetData(), PixelData.Num(), Width * Height * 4);
			return Result;
		}

		// Check if color is inverted
		int sampleBlack = 0;
		int sampleCount = FMath::Min(1000, Width * Height);
		for (int i = 0; i < sampleCount; i++)
		{
			uint8 gray = (uint8)((306 * PixelData[i * 4 + 2] + 601 * PixelData[i * 4 + 1] + 117 * PixelData[i * 4]) >> 10);
			if (gray < 128) sampleBlack++;
		}

		bool bInverted = sampleBlack > sampleCount / 2;
		UE_LOG(LogQRCodeTools, Log, TEXT("Color check: %d/%d dark pixels, inverted=%d"), sampleBlack, sampleCount, bInverted ? 1 : 0);

		FQRDetectorResult _r2 = FQRCodeDetector::DetectAndDecode(PixelData.GetData(), Width, Height, bInverted); return FQRDecodeResult{_r2.bSuccess, _r2.Content, _r2.Format, _r2.ErrorMessage};
	}

	FQRDecodeResult ReadQRCodeFromPixels(const TArray<uint8>& PixelData, int32 Width, int32 Height)
	{
		FQRDecodeResult Result;
		Result.bSuccess = false;

		if (PixelData.GetData() == nullptr || PixelData.Num() < Width * Height * 4)
		{
			Result.ErrorMessage = TEXT("Pixel data insufficient");
			UE_LOG(LogQRCodeTools, Error, TEXT("Pixel data insufficient"));
			return Result;
		}

		FQRDetectorResult _r3 = FQRCodeDetector::DetectAndDecode(PixelData.GetData(), Width, Height); return FQRDecodeResult{_r3.bSuccess, _r3.Content, _r3.Format, _r3.ErrorMessage};
	}

	// Helper function to read pixels from MediaTexture
	static bool ConvertMediaTextureToPixels(class UMediaTexture* SrcMediaTexture, TArray<uint8>& OutPixelData, int32& OutWidth, int32& OutHeight)
	{
		OutPixelData.Empty();
		OutWidth = 0;
		OutHeight = 0;

		if (!SrcMediaTexture)
			return false;

		int32 RTWidth  = SrcMediaTexture->GetWidth();
		int32 RTHeight = SrcMediaTexture->GetHeight();

		if (RTWidth <= 0 || RTHeight <= 0)
		{
			UE_LOG(LogQRCodeTools, Error, TEXT("MediaTexture size invalid: %dx%d"), RTWidth, RTHeight);
			return false;
		}

		UE_LOG(LogQRCodeTools, Log, TEXT("Converting MediaTexture to pixels: %dx%d"), RTWidth, RTHeight);

		FTextureRHIRef CapturedSrc;
		if (FTextureResource* SrcRes = SrcMediaTexture->GetResource())
		{
			CapturedSrc = SrcRes->GetTexture2DRHI();
		}

		if (!CapturedSrc)
		{
			UE_LOG(LogQRCodeTools, Error, TEXT("MediaTexture RHI reference is null"));
			return false;
		}

		TArray<FColor> ImageData;
		FIntRect Rect(0, 0, RTWidth, RTHeight);
		FReadSurfaceDataFlags ReadFlags;

		ENQUEUE_RENDER_COMMAND(FQRCodeReadSurface)(
			[CapturedSrc, Rect, ReadFlags, &ImageData](FRHICommandListImmediate& RHICmdList)
			{
				if (!CapturedSrc)
					return;
				RHICmdList.ReadSurfaceData(CapturedSrc, Rect, ImageData, ReadFlags);
			}
		);

		FlushRenderingCommands();

		bool bSuccess = false;
		if (ImageData.Num() == RTWidth * RTHeight)
		{
			OutPixelData.SetNumUninitialized(RTWidth * RTHeight * 4);
			FMemory::Memcpy(OutPixelData.GetData(), ImageData.GetData(), RTWidth * RTHeight * 4);
			OutWidth  = RTWidth;
			OutHeight = RTHeight;
			bSuccess = true;
		}
		else
		{
			UE_LOG(LogQRCodeTools, Error, TEXT("ReadPixels returned %d pixels, expected %d"),
				ImageData.Num(), RTWidth * RTHeight);
		}

		return bSuccess;
	}

	FQRDecodeResult ReadQRCodeFromMediaTexture(class UMediaTexture* InMediaTexture)
	{
		FQRDecodeResult Result;
		Result.bSuccess = false;

		if (!InMediaTexture)
		{
			Result.ErrorMessage = TEXT("MediaTexture is null");
			UE_LOG(LogQRCodeTools, Error, TEXT("MediaTexture is null"));
			return Result;
		}

		TArray<uint8> PixelData;
		int32 Width  = 0;
		int32 Height = 0;

		if (!ConvertMediaTextureToPixels(InMediaTexture, PixelData, Width, Height))
		{
			Result.ErrorMessage = TEXT("Failed to read pixels from MediaTexture");
			UE_LOG(LogQRCodeTools, Error, TEXT("Failed to read pixels from MediaTexture"));
			return Result;
		}

		// Check color inversion
		int32 sampleBlack = 0;
		int32 sampleCount = FMath::Min(1000, Width * Height);
		for (int32 i = 0; i < sampleCount; ++i)
		{
			uint8 gray = (uint8)((306 * PixelData[i * 4 + 2]
			                   + 601 * PixelData[i * 4 + 1]
			                   + 117 * PixelData[i * 4]) >> 10);
			if (gray < 128)
				++sampleBlack;
		}

		bool bInverted = sampleBlack > sampleCount / 2;
		UE_LOG(LogQRCodeTools, Log, TEXT("MediaTexture 2D QR check: inverted=%d"), bInverted ? 1 : 0);

		FQRDetectorResult _r2 = FQRCodeDetector::DetectAndDecode(PixelData.GetData(), Width, Height, bInverted); return FQRDecodeResult{_r2.bSuccess, _r2.Content, _r2.Format, _r2.ErrorMessage};
	}
}

// ============================================================
// Component Blueprint Function Wrappers
// ============================================================

FQRDecodeResult UQRCodeToolsComponent::ReadQRCodeFromFile(FString ImagePath)
{
	return QRCodeToolsLibrary::ReadQRCodeFromFile(ImagePath);
}

FQRDecodeResult UQRCodeToolsComponent::ReadQRCodeFromTexture(UTexture2D* Texture)
{
	return QRCodeToolsLibrary::ReadQRCodeFromTexture(Texture);
}

FQRDecodeResult UQRCodeToolsComponent::ReadQRCodeFromMediaTexture(UMediaTexture* MediaTexture)
{
	return QRCodeToolsLibrary::ReadQRCodeFromMediaTexture(MediaTexture);
}

FQRDecodeResult UQRCodeToolsComponent::ReadQRCodeFromPixels(const TArray<uint8>& PixelData, int32 Width, int32 Height)
{
	return QRCodeToolsLibrary::ReadQRCodeFromPixels(PixelData, Width, Height);
}

bool UQRCodeToolsComponent::HasQRCode(FString ImagePath)
{
	FQRDecodeResult Result = QRCodeToolsLibrary::ReadQRCodeFromFile(ImagePath);
	return Result.bSuccess;
}
