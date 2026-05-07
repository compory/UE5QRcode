// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "QRCodeReaderModule.h"
#include "QRCodeReaderBPLibrary.generated.h"

/**
 * QRCodeTools Blueprint Function Library
 * Provides Blueprint-accessible functions for QR code generation and recognition
 */
UCLASS()
class UQRCodeReaderBPLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/**
	 * Read QR code from an image file
	 * 
	 * @param ImagePath - Absolute path to the image file (PNG, JPG, BMP, etc.)
	 * @return FQRDecodeResult containing decoded content and status
	 */
	UFUNCTION(BlueprintCallable, Category = "QRCodeReader", meta = (DisplayName = "Read QR Code From File"))
	static FQRDecodeResult ReadQRCodeFromFile(FString ImagePath);

	/**
	 * Read QR code from a Texture2D
	 * 
	 * @param Texture - The texture to scan for QR codes
	 * @return FQRDecodeResult containing decoded content and status
	 */
	UFUNCTION(BlueprintCallable, Category = "QRCodeReader", meta = (DisplayName = "Read QR Code From Texture"))
	static FQRDecodeResult ReadQRCodeFromTexture(UTexture2D* Texture);

	/**
	 * Read QR code from a MediaTexture (e.g. video capture, camera feed, media player)
	 * The MediaTexture is rendered to a temporary RenderTarget then scanned.
	 * 
	 * @param MediaTexture - The MediaTexture to scan for QR codes
	 * @return FQRDecodeResult containing decoded content and status
	 */
	UFUNCTION(BlueprintCallable, Category = "QRCodeReader", meta = (DisplayName = "Read QR Code From MediaTexture"))
	static FQRDecodeResult ReadQRCodeFromMediaTexture(class UMediaTexture* MediaTexture);

	/**
	 * Read QR code from raw pixel data
	 * 
	 * @param PixelData - Raw pixel data in BGRA8 format
	 * @param Width - Image width
	 * @param Height - Image height
	 * @return FQRDecodeResult containing decoded content and status
	 */
	UFUNCTION(BlueprintCallable, Category = "QRCodeReader", meta = (DisplayName = "Read QR Code From Pixels"))
	static FQRDecodeResult ReadQRCodeFromPixels(const TArray<uint8>& PixelData, int32 Width, int32 Height);

	/**
	 * Check if a QR code exists in an image without decoding it
	 * 
	 * @param ImagePath - Path to the image file
	 * @return true if a QR code is detected in the image
	 */
	UFUNCTION(BlueprintCallable, Category = "QRCodeReader", meta = (DisplayName = "Has QR Code"))
	static bool HasQRCode(FString ImagePath);
};
