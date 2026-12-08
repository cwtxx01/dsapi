# dsapi

DeepSeek API 的 C++20 协议类型与解析库，字段参考[官方 API 文档](https://api-docs.deepseek.com/zh-cn/api/create-chat-completion/)。库不发送 HTTP 请求，也不处理 SSE 分帧、URL 编码、multipart 编码或音频解码。

| 接口 | 头文件（`dsapi/` 下） |
| --- | --- |
| Chat Completions、Responses、Messages、FIM | `chat.hpp`、`responses.hpp`、`messages.hpp`、`fim.hpp` |
| 文件上传、列表、查询、删除 | `files.hpp` |
| 网页搜索、网页抓取、OCR、TTS、ASR | `tools.hpp` |
| 模型列表、余额查询 | `model_list.hpp`、`balance.hpp` |

JSON 请求与响应每次表示一个完整的协议对象，支持 `from_json()`、`to_json()` 和 `nlohmann::json` 的 ADL 转换。新接口的顶层类型使用 Pimpl，响应通过只读访问函数取字段。`dsapi::Opt<T>` 表示字段可缺省，`dsapi::Nullable<T>` 表示字段可为 JSON `null`；两者可以组合。新接口会保留未建模的字段（`extra`），多态内容和自定义工具参数可直接用 JSON 表示。

```cpp
#include <dsapi/chat.hpp>

namespace chat = dsapi::chat;

chat::Request request;
request.model() = "deepseek-flash";
auto& message = request.messages().emplace_back();
message.role = "user";
message.content = "你好";
dsapi::Json request_body = request.to_json();

// response_body 是调用方已经解析出的一个 JSON 对象。
// auto reply = chat::Response::from_json(response_body);
// const auto& content = reply.choices().at(0).message.content.value;
```

流式接口也只接收单条 JSON 数据：Chat Completions 用 `chat::StreamResponse`，FIM 用 `fim::Response`，Messages 和 Responses 各用自己的 `StreamEvent`。调用方负责提取 SSE 的 `data`，并处理非 JSON 的 `[DONE]` 标记。

文件上传、OCR 和 ASR 请求直接保存 `UploadFile`（文件名、媒体类型、二进制字节）；上传过期参数对应表单字段 `expires_after[anchor]` 和 `expires_after[seconds]`。文件列表的 `ListRequest` 表示查询参数，不是 HTTP 请求体。查询或删除单个文件时，由调用方在 `dsapi::FILES_PATH` 后拼接 `/` 和经过 URL 路径段编码的文件 ID。TTS 响应用 `tts::Response` 保存 WAV 或 PCM 的原始字节，由调用方指定格式。

[`examples/`](examples/) 展示如何使用 dsapi 构造 Chat Completions、Responses、Messages 和 FIM 请求，并读取响应。运行 `dsapi_json_example --fim`（或 `--chat`、`--responses`、`--messages`）时，示例会依次打印 `Request` 对象序列化后的 JSON、解析所得 `Response` 对象序列化后的 JSON，以及从响应中提取的正文。

模型列表和余额查询无需请求体。设置 `DEEPSEEK_API_KEY` 并安装下列 Python 依赖后，可运行 `dsapi_json_example --model-list` 查看模型 ID，或运行 `dsapi_json_example --balance` 查看账户可用状态和各币种总余额。`--all` 会依次运行全部六个示例。

## 官方 Python 示例

[`scripts/`](scripts/) 下有 15 个接口的独立示例，与官方 API 参考页对应。先安装依赖并在环境中设置 `DEEPSEEK_API_KEY`，再运行所需的脚本：

```sh
python -m pip install openai anthropic requests
python scripts/chat.py
```

上传文件需设置 `DEEPSEEK_FILE_PATH`；查询和删除文件需设置 `DEEPSEEK_FILE_ID`。OCR 和 ASR 分别读取当前目录的 `document.pdf` 和 `speech.wav`，TTS 会写入 `speech.wav`。`delete_file.py` 会真实删除指定文件。

## 构建与测试

需要 CMake 3.28 或更高版本，以及支持 C++20（包括 Concepts）的编译器。

CMake 配置时只运行一次 `git describe`。生成的 `<dsapi/dsapi_predef.hpp>` 中，`dsapi::DSAPI_GIT_DESCRIPTION` 保留完整结果（如 `v1.2.3-2-g37d3fa-dirty`）；如果描述以 `v1.2.3` 或 `1.2.3` 这样的版本号开头，`PROJECT_VERSION` 和 `dsapi::DSAPI_VERSION_STR` 就是 `1.2.3`，否则为 `0.0.0`。没有可达标签时仅显示短哈希及可选的 `-dirty`，没有 Git 信息时为空。提交、标签或工作区状态变化后，重新配置即可更新版本。

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## 安装

构建完成后，运行 `cmake --install build --prefix /path/to/prefix` 安装静态库、头文件（包括生成的版本头）和 CMake 包配置。若构建时通过 FetchContent 获取了 `nlohmann_json`，它也会一同安装；否则消费端需要能找到现有的 `nlohmann_json 3.12.0`。

示例有两个独立的 CMake 开关，默认均为 `ON`：

- `DSAPI_EXAMPLE`：控制 `dsapi_json_example` 是否随主项目编译。设为 `OFF` 不影响示例安装。
- `DSAPI_INSTALL_EXAMPLE`：启用 `DSAPI_INSTALL` 时，控制是否安装 C++ 示例源码和 Python 脚本，默认路径分别为 `<prefix>/share/dsapi/examples/` 和 `<prefix>/share/dsapi/scripts/`。设为 `OFF` 不影响示例编译。

安装后的示例源码可独立构建。安装不会复制示例可执行文件、运行脚本或安装 Python 依赖。

消费项目可通过 `CMAKE_PREFIX_PATH` 指定安装前缀。链接导出的 `dsapi::dsapi_static` 目标时，CMake 会将 C++20 的最低标准要求传递给消费目标：

```cmake
find_package(dsapi CONFIG REQUIRED)
target_link_libraries(my_app PRIVATE dsapi::dsapi_static)
```

不需要安装时，可在配置时设置 `-DDSAPI_INSTALL=OFF`。

## 打包

将 dsapi 作为顶层项目构建且启用 `DSAPI_INSTALL` 时，构建后可用 CPack 生成 `.tar.gz` 和 `.zip` 安装归档：

```sh
cpack --config build/CPackConfig.cmake -B build/packages
```

只生成一种格式时，追加 `-G TGZ` 或 `-G ZIP`。归档内容与 `cmake --install` 一致。
