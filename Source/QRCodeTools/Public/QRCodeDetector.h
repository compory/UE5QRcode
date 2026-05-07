// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"

/**
 * Result structure for QR code detection
 */
// Internal detection result (not exposed to Blueprint — use FQRDecodeResult from QRCodeToolsComponent.h)
struct FQRDetectorResult
{
	bool bSuccess = false;
	FString Content;
	FString Format;
	FString ErrorMessage;
};

/**
 * QR Code Detector
 * Uses ZXing-C++ library for QR code detection and decoding
 */
class FQRCodeDetector
{
public:
	/**
	 * Detect and decode a QR code from raw image data
	 * @param ImageData Pointer to BGRA image data
	 * @param Width Image width in pixels
	 * @param Height Image height in pixels
	 * @param bInverted If true, treat dark pixels as white and vice versa
	 * @return FQRDecodeResult with decoded content or error
	 */
	static FQRDetectorResult DetectAndDecode(const uint8* ImageData, int32 Width, int32 Height, bool bInverted = false);
};
