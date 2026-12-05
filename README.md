# dsapi

DeepSeek API 的 C++17 协议类型与解析库，字段参考[官方 API 文档](https://api-docs.deepseek.com/zh-cn/api/create-chat-completion/)。库不发送 HTTP 请求，也不处理 SSE 分帧、URL 编码、multipart 编码或音频解码。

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

## 官方 Python 示例

[`scripts/`](scripts/) 下有 15 个接口的独立示例，与官方 API 参考页对应。先安装依赖并在环境中设置 `DEEPSEEK_API_KEY`，再运行所需的脚本：

```sh
python -m pip install openai anthropic requests
python scripts/chat.py
```

上传文件需设置 `DEEPSEEK_FILE_PATH`；查询和删除文件需设置 `DEEPSEEK_FILE_ID`。OCR 和 ASR 分别读取当前目录的 `document.pdf` 和 `speech.wav`，TTS 会写入 `speech.wav`。`delete_file.py` 会真实删除指定文件。

## 构建与测试

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```
