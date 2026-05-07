// Copyright Epic Games, Inc. All Rights Reserved.

#include "QRCodeReaderBPLibrary.h"

FQRDecodeResult UQRCodeReaderBPLibrary::ReadQRCodeFromFile(FString ImagePath)
{
	return QRCodeToolsLibrary::ReadQRCodeFromFile(ImagePath);
}

FQRDecodeResult UQRCodeReaderBPLibrary::ReadQRCodeFromTexture(UTexture2D* Texture)
{
	return QRCodeToolsLibrary::ReadQRCodeFromTexture(Texture);
}

FQRDecodeResult UQRCodeReaderBPLibrary::ReadQRCodeFromMediaTexture(UMediaTexture* MediaTexture)
{
	return QRCodeToolsLibrary::ReadQRCodeFromMediaTexture(MediaTexture);
}

FQRDecodeResult UQRCodeReaderBPLibrary::ReadQRCodeFromPixels(const TArray<uint8>& PixelData, int32 Width, int32 Height)
{
	return QRCodeToolsLibrary::ReadQRCodeFromPixels(PixelData, Width, Height);
}

bool UQRCodeReaderBPLibrary::HasQRCode(FString ImagePath)
{
	FQRDecodeResult Result = QRCodeToolsLibrary::ReadQRCodeFromFile(ImagePath);
	return Result.bSuccess;
}
