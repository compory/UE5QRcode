// Copyright Epic Games, Inc. All Rights Reserved.

#include "QRCodeDetector.h"
#include "QRCodeTools.h"
#include "ZXing/ReadBarcode.h"

FQRDetectorResult FQRCodeDetector::DetectAndDecode(const uint8* ImageData, int32 Width, int32 Height, bool bInverted)
{
	FQRDetectorResult Result;
	Result.bSuccess = false;

	if (!ImageData || Width <= 0 || Height <= 0)
	{
		Result.ErrorMessage = TEXT("Invalid image data");
		UE_LOG(LogQRCodeTools, Error, TEXT("Invalid image data: ptr=%p, w=%d, h=%d"), ImageData, Width, Height);
		return Result;
	}

	UE_LOG(LogQRCodeTools, Log, TEXT("=== ZXing QR Detection ==="));
	UE_LOG(LogQRCodeTools, Log, TEXT("Size: %dx%d, Inverted: %d"), Width, Height, bInverted ? 1 : 0);

	try
	{
		// Create ImageView from BGRA data
		// ZXing expects RGB format, so we need to swap R and B channels
		TArray<uint8> RGBData;
		RGBData.SetNumUninitialized(Width * Height * 3);

		for (int i = 0; i < Width * Height; i++)
		{
			// BGRA -> RGB
			RGBData[i * 3 + 0] = ImageData[i * 4 + 2]; // R = B
			RGBData[i * 3 + 1] = ImageData[i * 4 + 1]; // G = G
			RGBData[i * 3 + 2] = ImageData[i * 4 + 0]; // B = R
		}

		// Create ImageView (RGB, 3 channels, 8 bits per channel)
		ZXing::ImageView image(RGBData.GetData(), Width, Height, ZXing::ImageFormat::RGB);

		// Create decode hints - focus on QR codes only
		ZXing::ReaderOptions options;
		options.setFormats(ZXing::BarcodeFormat::QRCode);
		options.setTryInvert(true);
		options.setTryRotate(true);
		options.setTryHarder(true);

		// Read barcode
		ZXing::Result barcode = ZXing::ReadBarcode(image, options);

		if (barcode.isValid())
		{
			Result.bSuccess = true;
			std::string text = barcode.text();
			Result.Content = FString(UTF8_TO_TCHAR(text.c_str()));
			Result.Format = FString(ZXing::ToString(barcode.format()).c_str());
			
			UE_LOG(LogQRCodeTools, Log, TEXT("ZXing decode SUCCESS: '%s', format: %s"), 
				*Result.Content, *Result.Format);
		}
		else
		{
			Result.ErrorMessage = TEXT("No QR code found");
			UE_LOG(LogQRCodeTools, Warning, TEXT("ZXing: No QR code found"));
		}
	}
	catch (const std::exception& e)
	{
		Result.ErrorMessage = FString::Printf(TEXT("ZXing exception: %s"), UTF8_TO_TCHAR(e.what()));
		UE_LOG(LogQRCodeTools, Error, TEXT("ZXing exception: %s"), UTF8_TO_TCHAR(e.what()));
	}
	catch (...)
	{
		Result.ErrorMessage = TEXT("Unknown ZXing error");
		UE_LOG(LogQRCodeTools, Error, TEXT("Unknown ZXing error"));
	}

	return Result;
}
