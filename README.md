本插件适用于虚幻5.5.4引擎，其他虚幻版本支持暂时未知，支持安卓与windows系统

之前我做自己同人项目时，让AI结合了其他开发者的代码和开源项目写了二维码生成和读取的插件，想着fab商城上都是付费的二维码插件，网络上也很少有人分享这类功能，于是我就将此搬到了github上，大家想使用这个项目直接用就可以了，无须告知，若有侵权，请尝试联系电子邮箱：xuan1366847@163.com
以下是这个插件的自述文件：

This plugin is suitable for the Unreal Engine 5.5.4, and its support for other Unreal versions is currently unknown. It supports both Android and Windows systems

When I was working on my own doujin project before, I had AI combine the code of other developers and open-source projects to write a plugin for generating and reading QR codes. I thought that paid QR code plugins were available on fab stores, and there were few people sharing such features on the internet. So I moved this to GitHub, and everyone who wanted to use this project could use it directly.No need to inform, if there is any infringement, please try contacting email:xuan1366847@163.com
The following is the self description file of this plugin:

# QR码工具集插件（QRCodeTools）
 - 插件简介
 - QR码工具集（QRCodeTools）是一款专为 Unreal Engine 5 开发的二维码处理插件.该插件提供了完整的二维码生成和识别功能，支持中文 UTF-8 编码，适用于 Windows 64 位和 Android 平台。插件基于成熟的 ZXing 库进行二维码识别，使用 qrencode 库进行二维码生成，确保了功能的稳定性和兼容性。无论是需要动态生成游戏内的二维码内容，还是需要通过摄像头扫描读取二维码，这款插件都能提供便捷的解决方案。
## 核心功能

### 二维码生成
- 支持中文 UTF-8 编码
- 多种编码模式：自动/数字/字母数字/字节/汉字
- 四种纠错等级：L(7%)/M(15%)/Q(25%)/H(30%)
- 可自定义前景色、背景色、透明通道

### 二维码读取
- 支持多种数据源：图像文件/纹理/MediaTexture/像素数据
- 支持格式：PNG、JPG、BMP 等
- 支持视频捕捉和摄像头实时扫描

---

## 蓝图节点调用

### 生成二维码

**GenerateQRCode（完整参数版）**
```
类别：QR码 > 生成
输入：
  - QRCodeName (String) - 纹理名称
  - str (String) - 要编码的字符串
  - version (Integer) - 版本号，0为自动
  - Outer (Object) - 所属对象
  - EncodeMode (EQREncodeMode) - 编码模式
  - CorrectionLevel (EQRCorrectionLevel) - 纠错等级
  - ForeColor (LinearColor) - 前景色
  - BackColor (LinearColor) - 背景色
输出：
  - Return Value (Texture2D) - 二维码纹理
  - OutSize (Integer) - 输出尺寸
```

**GenerateQRCodeSimple（简化版）**
```
类别：QR码 > 生成
输入：
  - QRCodeName (String)
  - str (String)
  - version (Integer)
  - Outer (Object)
输出：
  - Return Value (FQRCodeResult) - 包含 Texture 和 Size
```

### 读取二维码

**ReadQRCodeFromFile**
```
类别：QR码 > 读取
输入：ImagePath (String) - 图像文件绝对路径
输出：Return Value (FQRDecodeResult)
```

**ReadQRCodeFromTexture**
```
类别：QR码 > 读取
输入：Texture (Texture2D)
输出：Return Value (FQRDecodeResult)
```

**ReadQRCodeFromMediaTexture**
```
类别：QR码 > 读取
输入：MediaTexture (MediaTexture)
输出：Return Value (FQRDecodeResult)
```

**ReadQRCodeFromPixels**
```
类别：QR码 > 读取
输入：
  - PixelData (Byte[]) - BGRA8格式像素数据
  - Width (Integer)
  - Height (Integer)
输出：Return Value (FQRDecodeResult)
```

**HasQRCode**
```
类别：QR码 > 读取
输入：ImagePath (String)
输出：Return Value (Boolean)
```

---

## C++ 调用方法

```cpp
#include "QRCodeToolsComponent.h"

// 生成二维码
FQRCodeResult Result = UQRCodeToolsComponent::GenerateQRCodeSimple(
    "MyQRCode",
    TEXT("你好，二维码！"),
    0,      // 自动版本
    this    // Outer对象
);
UTexture2D* QRTexture = Result.QRCodeTexture;

// 从文件读取
FQRDecodeResult DecodeResult = UQRCodeToolsComponent::ReadQRCodeFromFile(
    TEXT("C:/Path/To/QRCode.png")
);
if (DecodeResult.bSuccess)
{
    UE_LOG(LogTemp, Log, TEXT("内容: %s"), *DecodeResult.Content);
}

// 从纹理读取
FQRDecodeResult Result2 = UQRCodeToolsComponent::ReadQRCodeFromTexture(MyTexture);
```

---

## 返回值结构

### FQRCodeResult
| 字段 | 类型 | 说明 |
|------|------|------|
| QRCodeTexture | Texture2D* | 生成的二维码纹理 |
| Size | Integer | 图像尺寸（像素） |

### FQRDecodeResult
| 字段 | 类型 | 说明 |
|------|------|------|
| bSuccess | Boolean | 是否成功解码 |
| Content | String | 解码后的文本内容 |
| Format | String | 二维码格式类型 |
| ErrorMessage | String | 错误信息 |

# QR Code Tool Set Plugin (QRCodeTools)
- Plugin Introduction
- QRCodeTools is a QR code processing plugin developed specifically for Unreal Engine 5 This plugin provides complete QR code generation and recognition functions, supports Chinese UTF-8 encoding, and is suitable for Windows 64 bit and Android platforms. The plugin is based on the mature ZXing library for QR code recognition and uses the qrencode library for QR code generation, ensuring the stability and compatibility of the functionality. This plugin provides a convenient solution for both dynamically generating QR code content within the game and scanning QR codes through a camera.
## Core functions

### QR code generation
-Supports Chinese UTF-8 encoding
-Multiple encoding modes: automatic/numeric/alphanumeric/byte/Chinese character
-Four error correction levels: L (7%)/M (15%)/Q (25%)/H (30%)
-Customizable foreground color, background color, and transparent channel

### QR code reading
-Supports multiple data sources: image files/textures/MediaTexture/pixel data
-Supported formats: PNG, JPG, BMP, etc
-Support video capture and real-time camera scanning

---

## Blueprint node call

### Generate QR code

** GeneratedQRCode (full parameter version)**
```
Category: QR Code>Generate
Input
-QRCodeName (String) - Texture Name
-Str (String) - The string to be encoded
-Version (Integer) - Version number, 0 is automatic
-Outer (Object) - Object to which it belongs
-EncodeMode (EQREncodeMode) - Encoding Mode
-Correction Level (EQRCorrectLevel) - Error Correction Level
-ForeColor (LinearColor) - Front view
-BackColor (LinearColor) - Background Color
output:
-Return Value (Texture2D) - QR Code Texture
-OutSize (Integer) - Output size
```

**GeneratedQRCodeSimple (Simplified Version)**
```
Category: QR Code>Generate
Input
- QRCodeName (String)
- str (String)
- version (Integer)
- Outer (Object)
output:
-Return Value (FQRCodeResult) - Contains Texture and Size
```

### Read QR code

**ReadQRCodeFromFile**
```
Category: QR Code>Read
Input: ImagePath (String) - Absolute path of image file
Output: Return Value (FQRDodeResult)
```

**ReadQRCodeFromTexture**
```
Category: QR Code>Read
Input: Texture (Texture2D)
Output: Return Value (FQRDodeResult)
```

**ReadQRCodeFromMediaTexture**
```
Category: QR Code>Read
Input: MediaTexture
Output: Return Value (FQRDodeResult)
```

**ReadQRCodeFromPixels**
```
Category: QR Code>Read
Input
-PixelData (Byte []) - BGRA8 format pixel data
- Width (Integer)
- Height (Integer)
Output: Return Value (FQRDodeResult)
```

**HasQRCode**
```
Category: QR Code>Read
Input: ImagePath (String)
Output: Return Value (Boolean)
```

---

## C++calling methods

```cpp
#include "QRCodeToolsComponent.h"

//Generate QR code
FQRCodeResult Result = UQRCodeToolsComponent::GenerateQRCodeSimple(
"MyQRCode",
Hello, QR code! "),
0,//Automatic version
This//Outer object
);
UTexture2D* QRTexture = Result.QRCodeTexture;

//Read from file
FQRDecodeResult DecodeResult = UQRCodeToolsComponent::ReadQRCodeFromFile(
TEXT("C:/Path/To/QRCode.png")
);
if (DecodeResult.bSuccess)
{
UE_LOG (LogTemp, Log, TEXT ("Content:% s"), * DecodeResult. Content);
}

//Read from texture
FQRDecodeResult Result2 = UQRCodeToolsComponent::ReadQRCodeFromTexture(MyTexture);
```

---

## Return value structure

### FQRCodeResult
|Field | Type | Description|
|------|------|------|
|QRCodeTexture | Texture2D * | Generated QR code texture|
|Size | Integer | Image size (in pixels)|

### FQRDecodeResult
|Field | Type | Description|
|------|------|------|
|BSuccess | Boolean | Is decoding successful|
|Content | String | Decoded Text Content|
|Format | String | QR code format type|
|Error Message | String | Error Message|
