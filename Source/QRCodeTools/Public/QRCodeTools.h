// QRCodeTools Module Header File
#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

DECLARE_LOG_CATEGORY_EXTERN(LogQRCodeTools, Log, All);

/**
 * QRCodeTools Module
 * Provides QR code generation and detection functionality for Unreal Engine
 */
class FQRCodeToolsModule : public IModuleInterface
{
public:

	/**
	 * Called when module is initialized
	 * Load third-party libraries and perform necessary initialization here
	 */
	virtual void StartupModule() override;

	/**
	 * Called when module is shut down
	 * Clean up allocated resources here
	 */
	virtual void ShutdownModule() override;

	/**
	 * Check if module has been started
	 */
	bool IsLoaded() const { return bIsModuleLoaded; }

private:
	// Whether module has been successfully loaded
	bool bIsModuleLoaded = false;
};
