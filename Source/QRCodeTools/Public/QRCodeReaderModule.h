// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"
#include "QRCodeTools.h"
#include "QRCodeToolsComponent.h"

// Forward declarations (non-UObject types only)
class UTexture2D;
class UMediaTexture;

// C++ API for QR Code reading
namespace QRCodeToolsLibrary
{
	FQRDecodeResult ReadQRCodeFromFile(const FString& ImagePath);
	FQRDecodeResult ReadQRCodeFromTexture(class UTexture2D* Texture);
	FQRDecodeResult ReadQRCodeFromMediaTexture(class UMediaTexture* InMediaTexture);
	FQRDecodeResult ReadQRCodeFromPixels(const TArray<uint8>& PixelData, int32 Width, int32 Height);
}