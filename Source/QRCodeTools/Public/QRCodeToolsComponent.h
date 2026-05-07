// QR码工具组件头文件
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "QRCodeTools.h"

#include "QRCodeToolsComponent.generated.h"


// 纠错等级枚举
UENUM(BlueprintType)
enum class EQRCorrectionLevel : uint8
{
	Level_L = 0	 UMETA(DisplayName = "最低等级"),
	Level_M		 UMETA(DisplayName = "中等等级"),
	Level_Q		 UMETA(DisplayName = "四分等级"),
	Level_H		 UMETA(DisplayName = "最高等级")
};

// 编码模式枚举
UENUM(BlueprintType)
enum class EQREncodeMode : uint8
{
	Mode_Auto = 0		 UMETA(DisplayName = "自动模式"),
	Mode_Numeric = 1	 UMETA(DisplayName = "数字模式"),
	Mode_AlphaNum = 2	 UMETA(DisplayName = "字母数字模式"),
	Mode_Byte = 3		 UMETA(DisplayName = "字节模式"),
	Mode_Kanji = 4		 UMETA(DisplayName = "汉字模式"),
	Mode_Struct = 5		 UMETA(DisplayName = "结构模式"),
	Mode_ECI = 6		 UMETA(DisplayName = "扩展解释模式"),
	Mode_FNC1First = 7	 UMETA(DisplayName = "FNC1首位模式"),
	Mode_FNC1Second = 8	 UMETA(DisplayName = "FNC1次位模式")
};

// QR码生成结果结构体
USTRUCT(BlueprintType)
struct FQRCodeResult
{
	GENERATED_BODY()

	// 构造函数
	FQRCodeResult()
		: QRCodeTexture(nullptr)
		, Size(0)
	{}

	// 生成的二维码纹理
	UPROPERTY(BlueprintReadWrite, Category = "QR码")
	UTexture2D* QRCodeTexture;
	
	// 二维码尺寸（宽度和高度，像素）
	UPROPERTY(BlueprintReadWrite, Category = "QR码")
	int32 Size;
};

// QR码解码结果结构体
USTRUCT(BlueprintType)
struct FQRDecodeResult
{
	GENERATED_BODY()
	
	/** 是否成功检测到二维码 */
	UPROPERTY(BlueprintReadOnly, Category = "QR码读取")
	bool bSuccess = false;
	
	/** 二维码解码后的文本内容 */
	UPROPERTY(BlueprintReadOnly, Category = "QR码读取")
	FString Content;
	
	/** 二维码格式类型（QRCode, DataMatrix等） */
	UPROPERTY(BlueprintReadOnly, Category = "QR码读取")
	FString Format;
	
	/** 检测失败时的错误信息 */
	UPROPERTY(BlueprintReadOnly, Category = "QR码读取")
	FString ErrorMessage;
};

// QR码组件
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UQRCodeToolsComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// 构造函数
	UQRCodeToolsComponent();

protected:
	// 游戏开始时调用
	virtual void BeginPlay() override;

public:	
	// 每帧调用
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	//========================================
	// QR码生成功能
	//========================================

	/**
	 * 生成二维码
	 * @param QRCodeName 二维码名称
	 * @param str 要编码的字符串（支持中文）
	 * @param version 版本号（0表示自动选择）
	 * @param Outer 纹理所属对象
	 * @param EncodeMode 编码模式
	 * @param CorrectionLevel 纠错等级
	 * @param caseSensitive 是否区分大小写
	 * @param ForeColor 二维码前景色
	 * @param BackColor 二维码背景色
	 * @param bSRGB 是否使用SRGB颜色空间
	 * @param bUseAlpha 是否使用Alpha通道
	 * @param OutSize 输出的二维码图像的实际尺寸
	 * @return 生成的二维码纹理
	 */
	UFUNCTION(BlueprintCallable, Category = "QR码|生成")
	static UTexture2D* GenerateQRCode(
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
	);

	/**
	 * 生成二维码（简化版本，返回结果结构）
	 * @param QRCodeName 二维码名称
	 * @param str 要编码的字符串（支持中文）
	 * @param version 版本号（0表示自动选择）
	 * @param Outer 纹理所属对象
	 * @return 包含二维码纹理和尺寸的结果
	 */
	UFUNCTION(BlueprintCallable, Category = "QR码|生成")
	static FQRCodeResult GenerateQRCodeSimple(
		const FString& QRCodeName, 
		const FString &str, 
		int32 version, 
		UObject* Outer
	);

	//========================================
	// QR码读取功能
	//========================================

	/**
	 * 从图像文件读取二维码
	 * 
	 * @param ImagePath 图像文件的绝对路径（支持PNG、JPG、BMP等格式）
	 * @return 包含解码内容和状态的FQRDecodeResult
	 */
	UFUNCTION(BlueprintCallable, Category = "QR码|读取", meta = (DisplayName = "从文件读取二维码"))
	static FQRDecodeResult ReadQRCodeFromFile(FString ImagePath);

	/**
	 * 从Texture2D读取二维码
	 * 
	 * @param Texture 要扫描二维码的纹理
	 * @return 包含解码内容和状态的FQRDecodeResult
	 */
	UFUNCTION(BlueprintCallable, Category = "QR码|读取", meta = (DisplayName = "从纹理读取二维码"))
	static FQRDecodeResult ReadQRCodeFromTexture(UTexture2D* Texture);

	/**
	 * 从MediaTexture读取二维码（如视频捕捉、摄像头馈送、媒体播放器）
	 * MediaTexture会被渲染到临时渲染目标然后扫描
	 * 
	 * @param MediaTexture 要扫描二维码的MediaTexture
	 * @return 包含解码内容和状态的FQRDecodeResult
	 */
	UFUNCTION(BlueprintCallable, Category = "QR码|读取", meta = (DisplayName = "从媒体纹理读取二维码"))
	static FQRDecodeResult ReadQRCodeFromMediaTexture(class UMediaTexture* MediaTexture);

	/**
	 * 从原始像素数据读取二维码
	 * 
	 * @param PixelData 原始像素数据（BGRA8格式）
	 * @param Width 图像宽度
	 * @param Height 图像高度
	 * @return 包含解码内容和状态的FQRDecodeResult
	 */
	UFUNCTION(BlueprintCallable, Category = "QR码|读取", meta = (DisplayName = "从像素读取二维码"))
	static FQRDecodeResult ReadQRCodeFromPixels(const TArray<uint8>& PixelData, int32 Width, int32 Height);

	/**
	 * 检查图像中是否存在二维码（不解码）
	 * 
	 * @param ImagePath 图像文件路径
	 * @return 如果检测到二维码返回true
	 */
	UFUNCTION(BlueprintCallable, Category = "QR码|读取", meta = (DisplayName = "检测二维码是否存在"))
	static bool HasQRCode(FString ImagePath);
};
