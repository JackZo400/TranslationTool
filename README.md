# TranslationTool · 文档翻译原型

一个用 C++17 和 Qt 6 编写的桌面程序，可用于体验打开文件、选择语言与专业领域、查看模拟译文和另存文本的流程。

**当前版本使用本地模拟翻译。** 无需填写真实 API 密钥。界面上的语言和服务选项不能保证得到真实译文。

[构建](#从源码构建) · [试用](#用一段短文本试用) · [源码](src/) · [发布页](https://github.com/JackZo400/TranslationTool/releases) · [反馈](https://github.com/JackZo400/TranslationTool/issues)

## 功能边界

| 功能 | 当前实现 |
| --- | --- |
| 文本读写 | TXT、HTML、XML、JSON 按 UTF-8 文本读取。建议另存为新的 TXT 文件，不保证保留标记和结构。 |
| 翻译 | 单段和批量路径都使用模拟逻辑。术语示例位于 [TranslationEngine.cpp](src/TranslationEngine.cpp)。 |
| PDF、DOCX | [FileHandler.cpp](src/FileHandler.cpp) 的解析函数返回提示文本。选择扩展名不会生成有效的 PDF 或 Word 文档。 |
| 长文本 | 超过 100,000 个字符的输入会触发提示。分块后引擎发出 `batchTranslationFinished`，主窗口尚未接入这个完成信号，实测 4,800 字符的输入没有显示译文，按钮仍为禁用状态。 |

## 从源码构建

准备 C++17 编译器、CMake 3.16 或更高版本，以及 Qt 6 开发包（Core、Gui 和 Widgets，建议 Qt 6.5.3 或更新版本）。项目提供 [CMake 配置](CMakeLists.txt) 和 [Visual Studio 解决方案](TranslationTool.sln)。

```bash
git clone https://github.com/JackZo400/TranslationTool.git
cd TranslationTool
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

如果 CMake 找不到 Qt，请在配置时用 `-DCMAKE_PREFIX_PATH=` 指定本机 Qt 套件路径。单配置生成器通常将程序放在 `build/TranslationTool`，Visual Studio 的 Release 构建一般位于 `build/Release/TranslationTool.exe`。

## 用一段短文本试用

1. 启动程序，在左侧输入一行示例文本，或打开一份 UTF-8 文本副本。
2. 选择源语言、目标语言和领域，保留空白的 API 密钥栏。
3. 点击“开始翻译”，查看右侧模拟结果。
4. 将结果另存为新的 TXT 文件，重新打开并检查编码。

## 本地检查

在 Linux、Qt 6.8.2 和 GCC 下手动编译，并通过离屏窗口测试短文本与长文本。短文本能返回模拟结果。中英文间距处理触发了 `QRegularExpression` 无效模式警告，相关替换需要单独修复。未验证 Windows、macOS 或发布页中的二进制文件。

## 继续开发

- [主窗口](src/MainWindow.cpp) 负责按钮、进度及结果展示。建议先接入批量完成信号并测试多段文本。
- [翻译引擎](src/TranslationEngine.cpp) 负责分块与模拟结果。接入真实服务时需另测超时与失败路径。
- [文件读写](src/FileHandler.cpp) 负责识别和读写文件。补齐二进制文档解析前，先用纯文本验证流程。

提交问题时请附操作系统、Qt 和编译器版本，以及能复现问题的脱敏示例。请勿附带密钥或私人文档。

## 许可

[MIT 许可证](LICENSE.txt)
