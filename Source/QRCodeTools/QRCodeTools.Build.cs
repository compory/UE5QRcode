// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.IO;

public class QRCodeTools : ModuleRules
{
	public QRCodeTools(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

		// Public dependencies
		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject",
				"Engine",
				"ImageWrapper",
				"ImageCore",
				"RenderCore",
				"MediaAssets"
			}
		);

		// Private dependencies
		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"RHI"
			}
		);

		// ========================================
		// QRCodeLibrary (生成二维码)
		// ========================================
		string QRCodeLibraryPath = Path.Combine(ModuleDirectory, "..", "ThirdParty", "QRCodeLibrary");
		PublicIncludePaths.Add(Path.Combine(QRCodeLibraryPath, "include"));

		// ========================================
		// ZXing Library (读取二维码)
		// ========================================
		string ThirdPartyPath = Path.Combine(ModuleDirectory, "..", "ThirdParty", "ZXing");

		// Platform-specific library linking
		if (Target.Platform == UnrealTargetPlatform.Win64)
		{
			// Windows x64 - QRCode generation library
			PublicAdditionalLibraries.Add(Path.Combine(QRCodeLibraryPath, "lib", "x64", "qrencode.lib"));

			// Windows x64 - ZXing reading library
			string Win64Path = Path.Combine(ThirdPartyPath, "Win64");
			PublicIncludePaths.Add(Path.Combine(Win64Path, "include"));
			PublicAdditionalLibraries.Add(Path.Combine(Win64Path, "ZXing.lib"));
		}
		else if (Target.Platform == UnrealTargetPlatform.Android)
		{
			// Android arm64-v8a - QRCode generation library
			PublicAdditionalLibraries.Add(Path.Combine(QRCodeLibraryPath, "lib", "Android", "libqrencode.a"));

			// Android arm64-v8a - ZXing reading library
			string AndroidPath = Path.Combine(ThirdPartyPath, "Android", "arm64-v8a");
			PublicIncludePaths.Add(Path.Combine(AndroidPath, "include"));
			PublicAdditionalLibraries.Add(Path.Combine(AndroidPath, "lib", "libZXing.a"));
		}

		// Enable exceptions for ZXing (but NOT RTTI - causes linker issues with Engine on Android)
		bEnableExceptions = true;
	}
}
