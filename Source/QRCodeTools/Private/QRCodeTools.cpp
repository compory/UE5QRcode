// QRCodeTools.cpp - 模块入口实现
#include "QRCodeTools.h"
#include "HAL/FileManager.h"

DEFINE_LOG_CATEGORY(LogQRCodeTools);

#define LOCTEXT_NAMESPACE "FQRCodeToolsModule"

// ============================================================
// FQRCodeToolsModule - 模块生命周期
// ============================================================

void FQRCodeToolsModule::StartupModule()
{
	UE_LOG(LogQRCodeTools, Warning, TEXT("QR码工具模块正在启动..."));
	bIsModuleLoaded = true;
	UE_LOG(LogQRCodeTools, Warning, TEXT("QR码工具模块启动完成"));
}

void FQRCodeToolsModule::ShutdownModule()
{
	UE_LOG(LogQRCodeTools, Warning, TEXT("QR码工具模块正在关闭..."));
	bIsModuleLoaded = false;
	UE_LOG(LogQRCodeTools, Warning, TEXT("QR码工具模块已关闭"));
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FQRCodeToolsModule, QRCodeTools);
