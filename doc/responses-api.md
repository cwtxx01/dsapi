# OpenAI Responses API 接口与协议说明

本文介绍 OpenAI Responses API 本身：有哪些接口、如何选择调用方式、请求与响应字段的含义，以及各使用方式的完整示例。

## 阅读导航

- **第 1.1～1.5 节：从零理解结构**——Request / Response 的区别、完整 HTTP 往返、字段层级与构造步骤。
- **第 2～3 节：接口与使用方式**——接口列表、适用场景、特点、参数及 17 组调用示例。
- **第 4～5 节：请求与响应**——消息、多模态内容、输出条目、状态、错误及用量。
- **第 6～7 节：工具与上下文**——函数调用往返、多轮响应链与会话关联。
- **第 8～9 节：流式协议与数据关系**——SSE 事件、增量、标识与索引。
- **第 10～12 节：响应示例、协议要点与官方参考**。

## 1. 概述

Responses API 是 OpenAI 用于生成模型响应的 HTTP API。它统一表达文本生成、多模态输入、工具调用、推理相关输出及流式生成过程。

一次调用的基本模型是：

```text
Request（输入、模型、工具与生成配置）
    ↓
Response（状态、输出条目、错误与用量）
    └── output[]
        ├── message：助手消息
        ├── reasoning：推理相关条目
        ├── function_call：函数调用
        └── 其他工具调用条目
```

Responses API 不等于“输入一个字符串、返回一个字符串”。它的输出是**有序的、包含多种类型的条目数组**。一次响应完成后，也可能仍需调用方执行工具，再发起下一次请求。

下文通过数据结构图和交互流程说明协议。字段与类型清单聚焦核心协议，不穷举所有扩展。OpenAI 会持续扩展协议；本文并非实时核验的完整规范，最新字段、模型兼容性和限制以官方参考为准。

### 1.1 Request 和 Response 到底是什么关系？

它们是一次 HTTP 调用的两个方向，**不是一个 JSON 中的两个顶层字段**：

```text
你的应用                                      OpenAI
   │ POST /v1/responses                         │
   │ 请求头：鉴权、内容类型                       │
   │ 请求体：{ model, input, ... } ──────────────>│
   │                                            │ 生成
   │<──────── HTTP 状态码、响应头、响应体 ────────│
   │ 响应体：{ id, status, output, usage, ... }   │
```

- **Request（请求）**：由你构造，说明“使用哪个模型、处理什么输入、遵守什么要求”。
- **Response（响应对象）**：由服务端生成，说明“本次生成的标识、状态、输出和用量”。你通常只解析它，不自行构造它再提交。
- **HTTP response（HTTP 响应）**：传输层概念，包含状态码、响应头和响应体。它的响应体不一定是 Response 对象，也可能是 SSE 事件流或 HTTP 错误对象。

不要发送 `{"request": {...}, "response": {...}}`，也不要把服务端返回的整个 Response 直接作为下一轮请求体。延续对话应使用 `previous_response_id` 或按规则组织历史输入，见第 7 节。

### 1.2 一个最小的 HTTP 往返

以下是普通非流式调用。请求体可以直接使用；API Key 需替换，模型需对你的项目可用：

```http
POST /v1/responses HTTP/1.1
Host: api.openai.com
Authorization: Bearer YOUR_OPENAI_API_KEY
Content-Type: application/json

{
  "model": "gpt-4.1",
  "input": "你好"
}
```

服务端返回示意（省略配置回显等字段，ID 和用量仅作说明）：

```http
HTTP/1.1 200 OK
Content-Type: application/json

{
  "id": "resp_example",
  "object": "response",
  "status": "completed",
  "output": [
    {
      "id": "msg_example",
      "type": "message",
      "role": "assistant",
      "status": "completed",
      "content": [
        {
          "type": "output_text",
          "text": "你好！",
          "annotations": []
        }
      ]
    }
  ],
  "error": null,
  "incomplete_details": null,
  "usage": {
    "input_tokens": 8,
    "input_tokens_details": { "cached_tokens": 0 },
    "output_tokens": 3,
    "output_tokens_details": { "reasoning_tokens": 0 },
    "total_tokens": 11
  }
}
```

这里 `input` 是你提供的任务，`output` 是模型生成的条目集合。HTTP 200 表示这次 HTTP 调用成功；是否生成完成，还需看 `status`。`resp_example` 标识整次响应，`msg_example` 只标识其中一条消息。

### 1.3 请求如何逐层构造？

先写 `model` 和 `input`。需要表达消息角色或多模态内容时，把字符串输入改为条目数组：

```json
{
  "model": "gpt-4.1",
  "instructions": "你是一名网络协议老师，请用简洁的中文回答。",
  "input": [
    {
      "type": "message",
      "role": "user",
      "content": [
        { "type": "input_text", "text": "什么是 HTTP？" }
      ]
    }
  ],
  "max_output_tokens": 512,
  "stream": false
}
```

按从外到内的顺序理解：

| 层级 | 示例字段 | 含义 |
| --- | --- | --- |
| 请求级 | `model` | 选择模型，不放在消息里 |
| 请求级 | `instructions` | 本轮整体行为要求，不是用户正文 |
| 请求级 | `input` | 本次提交的输入；字符串是简单写法，数组可表达多种条目 |
| 条目级 | `input[0].type: "message"` | 这个条目是一条消息；简写消息允许省略 type |
| 消息级 | `role: "user"` | 谁在说话，而不是内容的格式 |
| 消息级 | `content` | 这条消息的内容，可由多个内容片段组成 |
| 内容片段级 | `type: "input_text"` | 这是输入文本片段；图片则使用 input_image 等类型 |
| 内容片段级 | `text` | 真正需要模型阅读的文字 |
| 请求级 | `max_output_tokens` | 生成上限，不是输入长度，也不保证生成到该长度 |
| 请求级 | `stream` | 控制返回方式，不改变用户消息的含义 |

`role` 常见取值为 `user`（用户输入）、`assistant`（历史助手消息）、`system` / `developer`（高优先级指令）。简单调用用 `instructions` 表达整体要求、用 user 消息表达任务即可，不必为了凑齐角色而添加多条消息。

**记住三层关系：`input[]` 是条目，消息条目的 `content[]` 是内容片段，片段的 `text` 才是文字。** 工具结果也是输入条目，但不是普通消息，不应强行加 role/content；见第 6 节。

### 1.4 响应如何逐层理解？

响应与请求并不完全对称：

| 请求中的概念 | 响应中的概念 | 应如何理解 |
| --- | --- | --- |
| `input` | `output` | 输入和生成结果；后者不是原输入的回显 |
| 输入消息 `role: "user"` | 输出消息 `role: "assistant"` | 用户提出任务，助手产生回答 |
| 内容 `type: "input_text"` | 内容 `type: "output_text"` | 输入片段和输出片段使用不同类型 |
| `tools` | `function_call` 等输出条目 | 你声明工具，模型可能提出调用；并非每次都会调用 |
| `text.format` | 消息中的文本内容 | 约束正文格式，不替换外层 Response 结构 |
| `max_output_tokens` | `usage.output_tokens` | 前者是限制，后者是实际用量 |

`output` 是数组，是因为一次生成可能包含推理条目、工具调用和助手消息；`content` 是数组，是因为一条消息可以包含不同内容片段。**不要假设 `output[0].content[0].text` 总是存在。**

普通文本的读取逻辑是：

```text
1. 检查 HTTP 是否成功；失败则解析 HTTP 错误。
2. 检查 Response.status、error、incomplete_details。
3. 按顺序遍历 output，根据每项 type 分派。
4. 对 message 遍历 content：
   - output_text → 读取 text，保留需要的 annotations。
   - refusal → 读取 refusal，作为拒绝处理。
5. 对 function_call → 校验调用并进入工具往返流程，而不是当成正文。
```

外层 `status: "completed"` 表示本次生成结束；消息自己的 status 只描述该消息。即使外层 completed，如果输出是函数调用，你的应用仍可能需要执行函数并发起下一轮请求。

### 1.5 实际构造时的选择顺序

1. **选模型**：确认文本、视觉、工具或推理能力满足需求。
2. **填输入**：简单问题用字符串；多消息或图片、文件用 input 数组。
3. **加要求**：整体行为用 instructions；输出 JSON 格式用 text.format，不要混为一谈。
4. **选上下文**：首轮不必设置；后续按需选显式历史、previous_response_id 或 conversation。
5. **按需加工具和限制**：tools、tool_choice、max_output_tokens 等，不必填满所有可选字段。
6. **选返回方式**：默认普通 JSON；实时显示用 stream；长任务在支持时用 background。
7. **按实际类型解析返回**：不要用普通 JSON 解析器一次性解析整个 SSE 流，也不要把 HTTP 错误对象当作 Response。

新手可先运行第 3.8 节示例 1，再尝试示例 8 的多轮调用和示例 11 的工具往返。完整字段释义见第 3.2 节，详细结构见第 4～5 节。

## 2. 功能与接口

### 2.1 主要功能

| 功能 | 协议表达 |
| --- | --- |
| 文本生成 | 输入消息，返回包含 `output_text` 的助手消息 |
| 多模态输入 | 在支持的模型中使用文本、图像、文件等内容片段 |
| 结构化输出 | 通过 `text.format` 指定 JSON 或 JSON Schema 格式 |
| 函数调用 | 返回 `function_call`，接收 `function_call_output` |
| 内置工具 | 使用搜索、代码执行、图像生成等工具对应的条目与事件 |
| 推理相关输出 | `reasoning` 条目、可选摘要及其他按配置返回的数据 |
| 多轮上下文 | 显式历史、`previous_response_id` 或 Conversation |
| 流式生成 | SSE 事件流，包含生命周期、条目与内容增量 |
| 后台执行 | 后台响应的排队、执行、查询与取消 |
| 用量统计 | `usage` 中的输入、输出及细分 token 数 |

具体功能受模型、工具及请求参数限制，不是所有模型均支持所有能力。

### 2.2 HTTP 入口

基础地址：`https://api.openai.com/v1`。

常规鉴权与 JSON 请求头：

```http
Authorization: Bearer OPENAI_API_KEY
Content-Type: application/json
```

| 方法 | 路径 | 含义 |
| --- | --- | --- |
| POST | `/responses` | 创建响应 |
| GET | `/responses/{response_id}` | 获取可检索的响应 |
| DELETE | `/responses/{response_id}` | 删除已存储响应 |
| POST | `/responses/{response_id}/cancel` | 取消后台响应 |
| GET | `/responses/{response_id}/input_items` | 分页列出响应输入条目 |

这是核心端点子集。查询受存储与保留策略限制；取消接口不能用于任意同步响应。列表接口返回列表封装而非 Response，需要处理 `data` 和分页信息。

非流式创建成功时返回 Response JSON；设置 `stream: true` 时返回 `text/event-stream`。HTTP 请求失败还可能返回错误 JSON，该错误封装不是 Response 对象。

## 3. 接口选择与逐项说明

### 3.1 先区分：HTTP 接口与调用模式

普通生成、流式生成、后台生成、工具调用、结构化输出不是五个不同 URL。它们主要通过同一个 `POST /v1/responses` 的参数组合实现。

| 需求 | 使用接口／配置 | 特点 |
| --- | --- | --- |
| 一次性获得完整结果 | POST `/responses`，不启用 stream/background | 返回完整 Response；使用最简单，但需等待生成结束 |
| 边生成边接收文本或工具进度 | POST `/responses`，`stream: true` | 返回 SSE；需要处理增量与终态事件 |
| 长任务，不希望一直等待 HTTP 生成完成 | POST `/responses`，`background: true` | 先返回后台 Response，再查询状态；受模型和数据保留限制 |
| 后台任务也需要实时事件 | POST `/responses`，同时启用 background 和 stream | 同时具有后台生命周期和流式事件；恢复能力按服务支持情况使用 |
| 获取已保存响应或轮询后台任务 | GET `/responses/{response_id}` | 返回当前 Response 快照，不是重新生成 |
| 停止后台任务 | POST `/responses/{response_id}/cancel` | 尝试取消后台执行；不是撤回已发生的工具副作用 |
| 删除已保存响应 | DELETE `/responses/{response_id}` | 删除响应资源；不是停止生成的替代接口 |
| 查看服务端为某个响应记录的输入 | GET `/responses/{response_id}/input_items` | 返回分页输入条目列表，不是输出列表 |
| 延续上一轮回答 | POST `/responses`，设置 `previous_response_id` | 新建一个响应并关联前序上下文，不修改原响应 |
| 提交函数执行结果 | POST `/responses`，input 包含 `function_call_output` | 通过 call_id 接回工具调用流程 |
| 要求 JSON Schema 输出 | POST `/responses`，设置 `text.format` | 仍返回 Response；正文中的 JSON 需二次解析 |
| 使用图像、文件等输入 | POST `/responses`，input 使用对应内容片段 | 使用同一生成接口；文件上传等资源管理属于其他 API |

以下列出核心接口的路径参数、请求体、查询参数与返回字段。不是所有参数都适用于所有模型，`可选` 也不代表可以与任意参数组合。字段清单覆盖常用接口契约，不宣称穷举 OpenAI 后续增加的端点和字段。

### 3.2 创建响应：POST `/v1/responses`

**适用场景**：发起新任务、延续对话、提交工具结果、生成结构化输出、调用内置工具。

**特点**：核心生成接口。普通模式返回完整 Response；流式模式返回 SSE；后台模式返回可继续查询的响应。调用会创建新的响应，不是更新旧响应。

#### 请求体：输入与上下文

| 字段 | 类型 | 含义与注意事项 |
| --- | --- | --- |
| `model` | string | 模型标识；选择支持目标输入、工具与输出配置的模型 |
| `input` | string 或 InputItem[] | 本次输入；可以是纯文本、消息、工具结果及允许回传的历史条目 |
| `instructions` | string / null | 当前请求的系统／开发者级指令；不等于一条普通用户消息 |
| `previous_response_id` | string / null | 前序响应 ID，用于响应链上下文；不可与 conversation 同时使用 |
| `conversation` | string 或 object / null | 会话 ID 或会话关联对象，例如包含 id 的对象；由服务管理会话上下文 |
| `truncation` | string | 上下文超限时的截断策略，常见为 disabled、auto；自动截断可能丢弃较早上下文 |

普通生成至少需要选择模型并提供合理的任务输入或上下文；精确必填规则应按对应 API 版本验证。

#### 请求体：工具

| 字段 | 类型 | 含义与注意事项 |
| --- | --- | --- |
| `tools` | object[] | 允许模型使用的工具定义；各工具按 type 区分，字段集合不同 |
| `tool_choice` | string 或 object | 工具选择策略；常见字符串为 auto、none、required，也可指定具体工具 |
| `parallel_tool_calls` | boolean | 是否允许模型在一次生成中提出并行工具调用；不代表调用方必须并行执行 |
| `max_tool_calls` | integer | 对内置工具调用次数设置上限；不能理解成应用函数执行次数的通用计数器 |

#### 请求体：生成与输出

| 字段 | 类型 | 含义与注意事项 |
| --- | --- | --- |
| `text` | object | 文本输出配置；包括 format，以及支持时的 verbosity 等设置 |
| `text.format` | object | 格式定义；type 区分普通文本、JSON 对象和 JSON Schema |
| `reasoning` | object | 推理配置；常见子字段为 effort、summary，取值与可用性依模型而定 |
| `max_output_tokens` | integer | 输出 token 上限，包括可见输出和可能的推理 token |
| `temperature` | number | 采样温度；一般越高越随机，但并非所有模型都接受该参数 |
| `top_p` | number | 核采样阈值；通常选择调整它或 temperature，而非同时调整两者 |
| `top_logprobs` | integer | 请求返回的候选 token 对数概率数量；需要配合相关 include 设置并受模型支持限制 |
| `include` | string[] | 选择额外返回字段，如部分工具结果、输出 logprobs 或推理加密内容；不是任意 JSON 字段查询语法 |

#### 请求体：执行、存储与附加信息

| 字段 | 类型 | 含义与注意事项 |
| --- | --- | --- |
| `stream` | boolean | 是否使用 SSE 返回事件 |
| `stream_options` | object / null | 流式传输选项；例如支持版本中的 include_obfuscation，用于流量分析缓解相关填充数据，并非内容本身 |
| `background` | boolean / null | 是否后台运行；需确认模型、数据保留与组织策略兼容性 |
| `store` | boolean / null | 是否保存响应供后续检索等使用；不能仅由此推断所有服务端数据保留行为 |
| `metadata` | object | 调用方附加的键值元数据，用于资源标记，不是模型指令 |
| `service_tier` | string / null | 服务处理档位；可用值与项目权限相关 |
| `safety_identifier` | string | 用于安全监测的最终用户稳定标识；不宜直接传递个人敏感信息 |
| `prompt_cache_key` | string | 提示缓存路由／分组相关标识，不是响应 ID |
| `prompt` | object / null | 引用已管理的提示模板，通常包含 id、可选 version 与 variables |

历史版本还可能包含已弃用字段，例如 `user`。新增字段及缓存等选项应对照实际使用的官方 API 版本，解析时保留未知字段。

#### 返回形式

- 普通模式：Response 对象，字段见第 5 节。
- 流式模式：SSE Event 序列，事件字段见第 8 节。
- 后台模式：Response 对象，初始状态可能为 queued 或 in_progress；随后通过查询获取进展。
- 请求校验、鉴权或限流失败：HTTP 错误及 error 封装，不是正常 Response。

### 3.3 获取响应：GET `/v1/responses/{response_id}`

**适用场景**：读取已保存的结果，轮询后台任务状态，或在支持的条件下读取后台响应事件。

**特点**：只读取已有响应，不消耗一次新的模型生成。资源需仍可检索；响应未保存、已删除或超过可用期限时不能保证读取成功。

| 位置 | 字段 | 类型 | 含义 |
| --- | --- | --- | --- |
| 路径 | `response_id` | string，必填 | 要获取的响应 ID |
| 查询 | `include` | string[]，可选 | 请求附加响应字段；允许值取决于该接口支持范围 |
| 查询 | `stream` | boolean，可选 | 是否以事件流读取；需满足响应和服务的流式检索条件 |
| 查询 | `starting_after` | integer，可选 | 流式读取的事件序号游标，表示从指定 sequence_number 之后继续；不是条目 ID |
| 查询 | `include_obfuscation` | boolean，可选 | 支持时控制流事件的填充字段；仅与流式返回有关 |

没有普通 JSON 请求体。非流式返回 Response；流式读取返回 SSE。断线恢复不应被理解为任何同步请求都能任意时间回放。

后台轮询时，queued、in_progress 表示尚未结束；completed、failed、incomplete、cancelled 应分别处理。HTTP 200 仅表示查询成功，不表示生成任务成功。

### 3.4 删除响应：DELETE `/v1/responses/{response_id}`

**适用场景**：删除不再需要的已存储响应。

**特点**：资源删除操作，不等同于取消正在运行的任务，也不等同于删除关联文件、Conversation 或所有相关数据。

| 位置 | 字段 | 类型 | 含义 |
| --- | --- | --- | --- |
| 路径 | `response_id` | string，必填 | 待删除的响应 ID |

无普通 JSON 请求体。成功返回删除确认对象：

```json
{
  "id": "resp_example",
  "object": "response.deleted",
  "deleted": true
}
```

| 返回字段 | 类型 | 含义 |
| --- | --- | --- |
| `id` | string | 被删除的响应 ID |
| `object` | string | 删除结果对象类型，即 response.deleted |
| `deleted` | boolean | 删除是否成功 |

该结果不是 Response，没有 output、usage 等生成字段。

### 3.5 取消后台响应：POST `/v1/responses/{response_id}/cancel`

**适用场景**：后台任务仍在执行，而调用方不再需要继续生成。

**特点**：用于以 background 模式创建的响应；取消不保证撤销已经执行的外部操作或已经发生的用量。

| 位置 | 字段 | 类型 | 含义 |
| --- | --- | --- | --- |
| 路径 | `response_id` | string，必填 | 要取消的后台响应 ID |

无普通 JSON 请求体。返回 Response 对象，应检查实际 status；不要自行构造“取消成功”的输出条目。任务已经终止、不能取消或资源不存在时，应按实际错误响应处理。

### 3.6 列出输入条目：GET `/v1/responses/{response_id}/input_items`

**适用场景**：检查某次响应的输入条目、排查上下文问题或分页读取输入记录。

**特点**：返回 InputItem 列表，不返回 Response.output，也不是重新提交输入。不能将它视为完整会话导出接口。

| 位置 | 字段 | 类型 | 含义 |
| --- | --- | --- | --- |
| 路径 | `response_id` | string，必填 | 所属响应 ID |
| 查询 | `after` | string，可选 | 分页游标，通常使用上一页末尾条目的 ID |
| 查询 | `limit` | integer，可选 | 每页条目数量；具体上限以接口规范为准 |
| 查询 | `order` | string，可选 | 返回顺序，asc 或 desc |
| 查询 | `include` | string[]，可选 | 请求该列表接口允许附带的数据 |

返回结构：

```text
InputItemList
├── object: "list"
├── data: InputItem[]
├── first_id: string
├── last_id: string
└── has_more: boolean
```

| 返回字段 | 含义 |
| --- | --- |
| `object` | 列表对象类型 |
| `data` | 当前页的输入条目，每项按自身 type 解析 |
| `first_id` | 当前页第一项的标识；空页情况按实际返回处理 |
| `last_id` | 当前页最后一项的标识，可作为后续翻页依据 |
| `has_more` | 是否还有更多条目 |

分页游标 `after` 是条目 ID，而流式恢复的 `starting_after` 是事件序号；两者不可混用。

### 3.7 不属于 Responses 核心端点的相关 API

- **Files API**：上传和管理文件；Responses 可通过 file_id 使用文件。
- **Conversations API**：管理持久会话及其条目；Responses 使用 conversation 关联。
- **Realtime API**：实时双向交互；不是将 Responses 的 stream 打开后的同义名称。
- **Chat Completions API**：另一套请求／响应结构，不能直接复用 choices、messages 等路径来解析 Responses。

### 3.8 各种使用方式的完整示例

以下命令使用 Bash、curl；提取 JSON 字段的部分使用 jq。示例未实际调用服务验证，执行会产生真实请求并可能产生费用。模型和工具需对使用的 OpenAI API 项目可用。

统一准备：

```bash
export OPENAI_API_KEY='替换为你的 API Key'
export OPENAI_BASE_URL='https://api.openai.com/v1'
export OPENAI_MODEL='gpt-4.1'

# 仅为避免重复写请求头；参数是 API 路径和 JSON 请求体。
post_json() {
  curl --fail-with-body -sS "$OPENAI_BASE_URL/$1" \
    -H "Authorization: Bearer $OPENAI_API_KEY" \
    -H 'Content-Type: application/json' \
    -d "$2"
}
```

不要把 API Key 写入版本库。下列 `resp_...`、`file_...`、`call_...` 等 ID 必须来自真实 API 结果，不能照抄占位 ID。

#### 示例 1：普通文本生成

**场景**：等待生成结束后一次性读取答案。

```bash
post_json responses "$(jq -n --arg model "$OPENAI_MODEL" '{
  model: $model,
  instructions: "请用简洁的中文回答。",
  input: "什么是 HTTP？",
  store: true
}')" > response.json

# 读取状态和所有助手文本片段，不假设 output[0] 一定是消息。
jq '.id, .status' response.json
jq -r '.output[] | select(.type == "message") |
  .content[] | select(.type == "output_text") | .text' response.json
export RESPONSE_ID=$(jq -r '.id' response.json)
```

**返回形式**：Response JSON。先检查 status、error 和 incomplete_details，再提取 output；HTTP 成功不保证业务结果完整。

#### 示例 2：流式文本生成

**场景**：实时接收文本和处理进度。

```bash
curl --fail-with-body -N -sS "$OPENAI_BASE_URL/responses" \
  -H "Authorization: Bearer $OPENAI_API_KEY" \
  -H 'Content-Type: application/json' \
  -d "$(jq -n --arg model "$OPENAI_MODEL" '{
    model: $model,
    input: "用三段话介绍 HTTP。",
    stream: true
  }')"
```

**返回形式**：SSE，不是单个 JSON。典型事件节选：

```text
event: response.output_text.delta
data: {"type":"response.output_text.delta","sequence_number":5,"item_id":"msg_example","output_index":0,"content_index":0,"delta":"HTTP"}

```

`curl -N` 关闭输出缓冲，不负责协议解析。应按事件 type 分派，累积 delta，在 done 时校准，处理最终 completed、failed 或 incomplete 事件。

#### 示例 3：后台生成与查询

**场景**：较长的分析任务，不持续等待创建请求完成。

后台模式必须选择支持该功能的模型，下面使用 `o3` 作为示例：

```bash
post_json responses '{
  "model": "o3",
  "input": "分析 HTTP 缓存策略，并给出一致性与性能的权衡。",
  "background": true
}' > background.json

export BACKGROUND_ID=$(jq -r '.id' background.json)
jq '{id, status}' background.json

# 查询一次；实际轮询应设置间隔、总超时并处理限流。
curl --fail-with-body -sS \
  "$OPENAI_BASE_URL/responses/$BACKGROUND_ID" \
  -H "Authorization: Bearer $OPENAI_API_KEY"
```

**返回形式**：创建和普通查询都返回 Response。创建结果可能为 queued/in_progress；后续查询根据 status 判断是否结束，不要一直等待一个已经 failed 的任务。

#### 示例 4：后台生成同时流式接收，并在断线后继续读取

**场景**：长任务既需实时输出，又需在支持的条件下恢复事件读取。

```bash
curl --fail-with-body -N -sS "$OPENAI_BASE_URL/responses" \
  -H "Authorization: Bearer $OPENAI_API_KEY" \
  -H 'Content-Type: application/json' \
  -d '{
    "model": "o3",
    "input": "详细比较三种数据库索引结构。",
    "background": true,
    "stream": true
  }'
```

从事件中的 response.id 记录响应 ID，并保存**已经处理完成**的最后一个 sequence_number。发生断线后，例如：

```bash
export BACKGROUND_STREAM_ID='替换为刚才事件中的响应 ID'
export LAST_SEQUENCE_NUMBER='42' # 替换为实际处理完成的事件序号

curl --fail-with-body -N -sS -G \
  "$OPENAI_BASE_URL/responses/$BACKGROUND_STREAM_ID" \
  -H "Authorization: Bearer $OPENAI_API_KEY" \
  --data-urlencode 'stream=true' \
  --data-urlencode "starting_after=$LAST_SEQUENCE_NUMBER"
```

**返回形式**：SSE。恢复读取受响应创建方式、事件可用期限和服务能力限制；不能用该方法回放任意已完成的普通请求。

#### 示例 5：获取已有响应

**场景**：读取示例 1 中保存的响应，而不是重新生成一次。

```bash
curl --fail-with-body -sS \
  "$OPENAI_BASE_URL/responses/$RESPONSE_ID" \
  -H "Authorization: Bearer $OPENAI_API_KEY"
```

**返回形式**：Response JSON。解析方式与非流式创建结果一致；资源不存在或不可检索时处理 HTTP 错误。

#### 示例 6：取消后台响应

**场景**：示例 3 的任务尚未结束，但不再需要继续生成。

```bash
curl --fail-with-body -sS -X POST \
  "$OPENAI_BASE_URL/responses/$BACKGROUND_ID/cancel" \
  -H "Authorization: Bearer $OPENAI_API_KEY"
```

**返回形式**：Response JSON。检查实际 status；取消不是删除，也不回滚已经发生的工具操作。任务已经结束时按实际 API 返回处理。

#### 示例 7：列出输入条目与翻页

**场景**：检查某个响应使用的输入条目。

```bash
curl --fail-with-body -sS -G \
  "$OPENAI_BASE_URL/responses/$RESPONSE_ID/input_items" \
  -H "Authorization: Bearer $OPENAI_API_KEY" \
  --data-urlencode 'limit=20' \
  --data-urlencode 'order=asc' > inputs.json

jq '{object, first_id, last_id, has_more, data}' inputs.json

if [ "$(jq -r '.has_more' inputs.json)" = true ]; then
  AFTER=$(jq -r '.last_id' inputs.json)
  curl --fail-with-body -sS -G \
    "$OPENAI_BASE_URL/responses/$RESPONSE_ID/input_items" \
    -H "Authorization: Bearer $OPENAI_API_KEY" \
    --data-urlencode 'limit=20' \
    --data-urlencode 'order=asc' \
    --data-urlencode "after=$AFTER"
fi
```

**返回形式**：`object: "list"` 的分页对象。实际条目位于 data，不在 output；继续翻页时保持相同排序。

#### 示例 8：通过前序响应延续对话

**场景**：基于示例 1 的回答追问。

```bash
post_json responses "$(jq -n \
  --arg model "$OPENAI_MODEL" --arg previous "$RESPONSE_ID" '{
    model: $model,
    previous_response_id: $previous,
    instructions: "请用简洁的中文回答。",
    input: "它与 HTTPS 有什么区别？"
  }')"
```

**返回形式**：新的 Response，其 id 与上一轮不同。重新提供本轮 instructions，不假设上轮指令自动继承。

#### 示例 9：显式传递历史，不使用响应链

**场景**：调用方自行管理上下文。

```bash
post_json responses "$(jq -n --arg model "$OPENAI_MODEL" '{
  model: $model,
  input: [
    {role: "user", content: "什么是 HTTP？"},
    {role: "assistant", content: "HTTP 是一种应用层通信协议。"},
    {role: "user", content: "它与 HTTPS 有什么区别？"}
  ]
}')"
```

**返回形式**：Response。此例只是纯文本历史；若历史包含工具调用或推理条目，应按协议保留必要的条目与关联，不要全都转换成聊天文本。

#### 示例 10：使用 Conversation 管理上下文

**场景**：使用会话资源保存跨请求的上下文。

先通过相关 Conversations API 创建会话，再让 Responses 关联该会话：

```bash
post_json conversations '{}' > conversation.json
export CONVERSATION_ID=$(jq -r '.id' conversation.json)

post_json responses "$(jq -n \
  --arg model "$OPENAI_MODEL" --arg conversation "$CONVERSATION_ID" '{
    model: $model,
    conversation: $conversation,
    input: "我正在学习网络协议。"
  }')"

# 等上一轮结束后，再在同一会话中提问。
post_json responses "$(jq -n \
  --arg model "$OPENAI_MODEL" --arg conversation "$CONVERSATION_ID" '{
    model: $model,
    conversation: $conversation,
    input: "根据我刚才说的学习方向，推荐三个知识点。"
  }')"
```

**返回形式**：创建会话返回 Conversation；后两次调用返回 Response。不要同时传 conversation 和 previous_response_id，也不要把会话 ID 当作响应 ID。

#### 示例 11：函数调用的完整往返

**场景**：模型提出调用，由应用执行，再根据结果生成答案。

第一步，声明函数并要求产生调用：

```bash
post_json responses "$(jq -n --arg model "$OPENAI_MODEL" '{
  model: $model,
  input: "北京现在的天气如何？",
  tools: [{
    type: "function",
    name: "get_weather",
    description: "查询城市天气",
    parameters: {
      type: "object",
      properties: {city: {type: "string"}},
      required: ["city"],
      additionalProperties: false
    },
    strict: true
  }],
  tool_choice: {type: "function", name: "get_weather"},
  parallel_tool_calls: false
}')" > tool-response.json

jq '.output[] | select(.type == "function_call") |
  {id, call_id, name, arguments}' tool-response.json
```

第二步，校验 name 和 arguments，再由应用执行。这里用**模拟结果**说明返回协议，不代表实际天气：

```bash
TOOL_RESPONSE_ID=$(jq -r '.id' tool-response.json)
CALL_ID=$(jq -r '.output[] | select(.type == "function_call") |
  .call_id' tool-response.json)

post_json responses "$(jq -n \
  --arg model "$OPENAI_MODEL" \
  --arg previous "$TOOL_RESPONSE_ID" \
  --arg call_id "$CALL_ID" '{
    model: $model,
    previous_response_id: $previous,
    input: [{
      type: "function_call_output",
      call_id: $call_id,
      output: "{\"city\":\"北京\",\"temperature\":18,\"unit\":\"C\",\"simulated\":true}"
    }]
  }')"
```

**返回形式**：两次都返回 Response。第一轮重点解析 function_call，第二轮可包含最终 message 或其他条目。示例简化为一个调用；生产逻辑必须处理未产生调用、拒绝、错误和多个调用，不能只读取第一项。

#### 示例 12：要求符合 JSON Schema 的结果

**场景**：希望结果可以直接作为结构化数据使用。

```bash
post_json responses "$(jq -n --arg model "$OPENAI_MODEL" '{
  model: $model,
  input: "HTTP 的默认端口是多少？",
  text: {format: {
    type: "json_schema",
    name: "protocol_info",
    strict: true,
    schema: {
      type: "object",
      properties: {
        protocol: {type: "string"},
        port: {type: "integer"}
      },
      required: ["protocol", "port"],
      additionalProperties: false
    }
  }}
}')" > structured.json

# 先检查状态与拒绝，再对输出文本做第二次 JSON 解析。
jq '.status, .error, .incomplete_details' structured.json
jq '.output[] | select(.type == "message") | .content[] |
  select(.type == "output_text") | .text | fromjson' structured.json
```

**返回形式**：外层仍是 Response，而不是直接返回 `{ "protocol": "HTTP", "port": 80 }`。上述对象是 output_text.text 内编码的内容。

如果只要求合法 JSON 而不约束具体结构，可将格式改为：

```json
{
  "input": "请以 JSON 对象返回 HTTP 的名称和默认端口。",
  "text": { "format": { "type": "json_object" } }
}
```

这是请求片段，仍需补充 model。JSON 对象模式不等于 JSON Schema 严格校验。

#### 示例 13：图像输入

**场景**：让支持视觉的模型理解图片。

```bash
export IMAGE_URL='https://你的公开资源地址/example.jpg'

post_json responses "$(jq -n \
  --arg model "$OPENAI_MODEL" --arg image "$IMAGE_URL" '{
    model: $model,
    input: [{
      role: "user",
      content: [
        {type: "input_text", text: "描述这张图片。"},
        {type: "input_image", image_url: $image, detail: "auto"}
      ]
    }]
  }')"
```

IMAGE_URL 必须替换为实际可访问且符合服务要求的地址；支持的情况下也可以使用数据 URI 或文件 ID。

**返回形式**：通常为包含文本消息的 Response。输入图片不意味着输出也一定是图片。

#### 示例 14：文件输入

**场景**：分析一个 PDF 文档。

先通过 Files API 上传本地文件；该请求是 multipart，不是 JSON：

```bash
curl --fail-with-body -sS "$OPENAI_BASE_URL/files" \
  -H "Authorization: Bearer $OPENAI_API_KEY" \
  -F 'purpose=user_data' \
  -F 'file=@document.pdf' > file.json

export FILE_ID=$(jq -r '.id' file.json)

post_json responses "$(jq -n \
  --arg model "$OPENAI_MODEL" --arg file_id "$FILE_ID" '{
    model: $model,
    input: [{
      role: "user",
      content: [
        {type: "input_file", file_id: $file_id},
        {type: "input_text", text: "总结这个文档的主要内容。"}
      ]
    }]
  }')"
```

**返回形式**：上传返回 File 对象，生成返回 Response。PDF 支持情况、文件大小和 token 限制依模型及服务要求而定。上传文件属于独立资源，删除 Response 不等于删除文件。

#### 示例 15：使用内置网页搜索

**场景**：回答需要联网获取信息，而不由应用自行执行搜索函数。

```bash
post_json responses "$(jq -n --arg model "$OPENAI_MODEL" '{
  model: $model,
  tools: [{type: "web_search"}],
  tool_choice: "required",
  input: "搜索 OpenAI 官方关于 Responses API 的介绍，并附来源。"
}')"
```

**返回形式**：Response.output 中可能同时出现 web_search_call 和 message。正文引用位于 output_text.annotations；不能只读取文本而丢弃来源。工具类型及可用性需与所用模型和 API 版本匹配。

其他内置工具使用同一创建接口，但各自 tools 配置、权限、资源与结果结构不同，不能简单替换 type 后假定其他字段通用。

#### 示例 16：请求推理摘要

**场景**：使用支持推理的模型，并请求可返回的推理摘要。

```bash
post_json responses '{
  "model": "o3",
  "input": "比较 B 树和哈希索引适用的查询类型。",
  "reasoning": {
    "effort": "medium",
    "summary": "auto"
  }
}'
```

**返回形式**：Response.output 可能含 reasoning 和 message。读取 reasoning.summary 中的 summary_text，不将其混入助手正文。返回摘要并非返回完整内部思维链；摘要仍可能为空。

#### 示例 17：删除已保存的响应

**场景**：完成其他示例后，删除不再需要的响应记录。

```bash
curl --fail-with-body -sS -X DELETE \
  "$OPENAI_BASE_URL/responses/$RESPONSE_ID" \
  -H "Authorization: Bearer $OPENAI_API_KEY"
```

**返回形式**：删除确认对象，例如：

```json
{"id":"resp_example","object":"response.deleted","deleted":true}
```

该操作放在最后，避免先删除后续示例仍要读取的资源。它不负责清理示例中创建的文件和会话。

## 4. 请求结构视图

下列结构树中的 `?` 表示可选字段。为便于阅读省略部分可空类型与扩展字段；结构树不是严格 JSON Schema。

```text
CreateResponseRequest
├── model: string
├── input?: string | InputItem[]
├── instructions?: string | null
├── tools?: ToolDefinition[]
├── tool_choice?: string | object
├── parallel_tool_calls?: boolean
├── text?: object
│   └── format?: object
├── reasoning?: object
├── max_output_tokens?: integer
├── stream?: boolean
├── background?: boolean | null
├── store?: boolean | null
├── previous_response_id?: string | null
├── conversation?: string | object | null
├── include?: string[]
└── metadata?: object
```

### 4.1 输入的两种形式

简单文本输入：

```json
{
  "model": "gpt-4.1",
  "input": "介绍一下 Responses API。"
}
```

消息条目输入：

```json
{
  "model": "gpt-4.1",
  "input": [
    {
      "role": "user",
      "content": [
        { "type": "input_text", "text": "介绍一下 Responses API。" }
      ]
    }
  ]
}
```

模型名仅为示例，使用时需选择可用且支持所需功能的模型。

### 4.2 输入条目视图

`input` 数组不只是聊天消息，还可包含工具结果、历史输出条目及其他协议允许的条目。

```text
InputItem
├── 输入消息
│   ├── type?: "message"           简写消息可省略
│   ├── role: user | assistant | system | developer
│   └── content: string | InputContentPart[]
├── function_call_output
│   ├── type: "function_call_output"
│   ├── call_id: string
│   └── output: string | 协议支持的工具结果内容数组
├── 可回传的历史输出条目
│   └── message / reasoning / function_call 等
└── 其他工具结果、审批响应或引用条目
```

消息的简写形式和完整条目形式存在不同约束，不能把所有输入都强制按输出 message 校验。

### 4.3 输入内容视图

| `type` | 主要字段 | 含义 |
| --- | --- | --- |
| `input_text` | `text` | 文本 |
| `input_image` | `image_url` 或 `file_id`，以及 `detail` | 图像引用或内联图像数据 |
| `input_file` | `file_id`、`file_url` 或 `file_data`，可能带 `filename` | 文件引用或内联数据 |

不同资源字段表示不同传入方式，不要求同时存在。文件类型、大小和模型支持受 API 限制。内容类型表不穷举后续扩展。

### 4.4 生成与格式配置

- `instructions`：当前请求的系统／开发者指令。
- `max_output_tokens`：生成 token 上限，可包含可见输出与推理 token。
- `reasoning`：推理力度、摘要等配置；支持项依模型而定。
- `include`：请求额外返回某些结果字段。
- `text.format`：输出格式，常见类型包括 `text`、`json_object`、`json_schema`。

JSON Schema 配置片段：

```json
{
  "text": {
    "format": {
      "type": "json_schema",
      "name": "answer",
      "strict": true,
      "schema": {
        "type": "object",
        "properties": {
          "answer": { "type": "string" }
        },
        "required": ["answer"],
        "additionalProperties": false
      }
    }
  }
}
```

结构化结果仍可通过 `output_text.text` 中的字符串承载，需要再次进行 JSON 解析。拒绝、失败和输出不完整应单独判断。

## 5. 响应结构视图

### 5.1 Response 对象

```text
Response
├── id: string
├── object: "response"
├── created_at: number                 Unix 秒级时间戳
├── status: string
├── model: string
├── output: OutputItem[]               有序异构数组
├── error: object | null
├── incomplete_details: object | null
├── usage: object | null
├── previous_response_id: string | null
└── 其他关联信息、配置回显和扩展字段
```

常见响应状态：

| 状态 | 含义 |
| --- | --- |
| `queued` | 排队中 |
| `in_progress` | 处理中 |
| `completed` | 本次响应生成完成 |
| `failed` | 失败 |
| `incomplete` | 未完整完成，例如达到输出限制 |
| `cancelled` | 已取消 |

`completed` 不代表整个业务任务完成，也不代表应用函数已经执行。

### 5.2 输出条目视图

```text
OutputItem（按 type 判别）
├── message
│   ├── id: string
│   ├── type: "message"
│   ├── role: "assistant"
│   ├── status: string
│   └── content: OutputContentPart[]
├── reasoning
│   ├── id: string
│   ├── type: "reasoning"
│   ├── summary: SummaryPart[]
│   ├── content?: array
│   └── encrypted_content?: string | null
├── function_call
│   ├── type: "function_call"
│   ├── id?: string
│   ├── call_id: string
│   ├── name: string
│   ├── arguments: string
│   └── status?: string
└── 其他工具条目，各自具有独立结构
```

`output` 不保证只有一项，第一项也不保证是助手消息。不同 Item 的字段集合不同，不可要求所有条目都具有 `role` 或 `content`。

### 5.3 消息内容视图

```text
message.content[]
├── output_text
│   ├── type: "output_text"
│   ├── text: string
│   ├── annotations: Annotation[]
│   └── logprobs?: array
└── refusal
    ├── type: "refusal"
    └── refusal: string
```

`annotations` 包含 URL 引用、文件引用等标注，各种标注按自己的 `type` 区分。不同标注不一定拥有相同的索引字段。

获取助手正文的路径为：

```text
Response.output[]
  → type == "message"
  → content[]
  → type == "output_text"
  → text
```

拒绝内容需从 `refusal` 分支读取。SDK 的 `output_text` 便利属性不等于原始 REST JSON 必定存在顶层 `output_text` 字段。

### 5.4 推理条目视图

```text
reasoning.summary[]
└── { "type": "summary_text", "text": "..." }
```

推理摘要与助手正文分属不同路径。摘要可为空，也可能未请求返回；不能由此推断模型没有进行推理。摘要不是完整内部思维链。`encrypted_content` 是不透明内容，不应当作可读文本解析。

### 5.5 工具条目类别

常见类型包括：

| 类型 | 含义 |
| --- | --- |
| `function_call` | 请求调用应用定义的函数 |
| `web_search_call` | 网页搜索 |
| `file_search_call` | 文件搜索 |
| `code_interpreter_call` | 代码执行 |
| `image_generation_call` | 图像生成 |
| `computer_call` | 计算机操作请求 |
| `mcp_list_tools` | MCP 工具发现 |
| `mcp_call` | MCP 工具调用 |
| `mcp_approval_request` | MCP 审批请求 |

对应输入可包含 `function_call_output`、`computer_call_output`、`mcp_approval_response` 等。工具类型会扩展，不能把所有工具都解析为 `function_call`。

### 5.6 错误和用量

Response 内部错误通常表达为：

```text
error: null | { code: string, message: string }
incomplete_details: null | { reason: string, ... }
```

HTTP 层错误、SSE 的 `error` 事件和 Response 的 `error` 字段属于不同层次，应分别识别。

用量结构：

```text
usage
├── input_tokens: integer
├── input_tokens_details
│   └── cached_tokens: integer
├── output_tokens: integer
├── output_tokens_details
│   └── reasoning_tokens: integer
└── total_tokens: integer
```

细分 token 已包含在对应总量中，不能再次相加。处理中 `usage` 可能尚不可用。

## 6. 工具调用协议

### 6.1 工具定义

请求的 `tools` 声明可用工具。函数定义示例：

```json
{
  "type": "function",
  "name": "get_weather",
  "description": "查询城市天气",
  "parameters": {
    "type": "object",
    "properties": {
      "city": { "type": "string" }
    },
    "required": ["city"],
    "additionalProperties": false
  },
  "strict": true
}
```

这是 `tools` 的一个元素，不是完整请求。Responses 的函数定义字段直接位于该对象上，不应套用 Chat Completions 的嵌套结构。

### 6.2 调用与返回

响应输出条目示例：

```json
{
  "type": "function_call",
  "id": "fc_example",
  "call_id": "call_weather",
  "name": "get_weather",
  "arguments": "{\"city\":\"北京\"}",
  "status": "completed"
}
```

`arguments` 是 JSON 编码的字符串，不是已展开的对象。

调用方执行函数后提交：

```json
{
  "model": "gpt-4.1",
  "previous_response_id": "resp_example",
  "input": [
    {
      "type": "function_call_output",
      "call_id": "call_weather",
      "output": "{\"temperature\":18,\"unit\":\"C\"}"
    }
  ]
}
```

示例 ID 为占位值。工具输出不一定是 JSON；字符串内容应按工具自身约定解释。

### 6.3 交互视图

```mermaid
sequenceDiagram
    participant C as 调用方
    participant O as OpenAI Responses API
    participant F as 应用函数
    C->>O: Request：input + tools
    O-->>C: Response A：function_call
    C->>F: 校验后执行 name(arguments)
    F-->>C: 工具结果
    C->>O: Request：function_call_output + 上下文关联
    O-->>C: Response B：message 或更多调用
```

一次响应可以包含多个调用，调用和返回通过 `call_id` 关联，不通过数组相邻位置关联。服务端内置工具通常由 OpenAI 执行，不使用完全相同的应用函数执行流程。

## 7. 上下文关系视图

Responses 支持不同的上下文组织方式：

1. **显式历史**：在 `input` 中提供需要的历史条目。
2. **响应链**：使用 `previous_response_id` 关联前序响应。
3. **Conversation**：使用会话资源维护上下文条目。

`previous_response_id` 与 `conversation` 不能同时使用。通过前序响应关联时，上一轮 `instructions` 不会自动沿用，应按本轮需要提供。

```text
Conversation（可选的会话资源）
  └── 多次交互的条目

Response A ← previous_response_id ─ Response B
  └── function_call(call_id = X)
          ↕ 通过 call_id 关联
后续 Request
  └── function_call_output(call_id = X)
```

Response、消息、会话、工具调用是不同实体，不能合并成同一个“消息 ID”概念。

## 8. 流式协议视图

### 8.1 SSE 封装

请求设置 `stream: true` 后，返回 SSE 数据。例如：

```text
event: response.output_text.delta
data: {"type":"response.output_text.delta","sequence_number":5,"item_id":"msg_example","output_index":0,"content_index":0,"delta":"你好"}

```

空行结束一个 SSE 事件。网络读取块不等于事件边界：一个事件可能跨多个读取块，一个块也可能包含多个事件。应先进行 SSE 分帧，再解析 `data` 中的 JSON。

JSON 的 `type` 用于区分事件类别。不能把 Chat Completions 的 `choices[].delta` 结构套用到 Responses 流上。

### 8.2 事件载荷视图

| 事件 | 核心载荷 | 含义 |
| --- | --- | --- |
| `response.created` | `response` | 创建响应 |
| `response.queued` | `response` | 响应排队 |
| `response.in_progress` | `response` | 开始或正在处理 |
| `response.completed` | `response` | 响应完成 |
| `response.failed` | `response` | 响应失败 |
| `response.incomplete` | `response` | 响应未完整完成 |
| `response.output_item.added` | `output_index`、`item` | 新增输出条目 |
| `response.output_item.done` | `output_index`、`item` | 输出条目完成 |
| `response.content_part.added` | 条目定位字段、`content_index`、`part` | 新增内容片段 |
| `response.content_part.done` | 条目定位字段、`content_index`、`part` | 内容片段完成 |
| `response.output_text.delta` | 条目／片段定位字段、`delta` | 文本增量 |
| `response.output_text.done` | 条目／片段定位字段、`text` | 完整文本 |
| `response.output_text.annotation.added` | 定位字段、`annotation_index`、`annotation` | 文本标注 |
| `response.refusal.delta` / `done` | 定位字段及拒绝内容 | 拒绝内容增量或完成 |
| `response.function_call_arguments.delta` | 条目定位字段、`delta` | 参数字符串增量 |
| `response.function_call_arguments.done` | 条目定位字段、`arguments` | 完整参数字符串 |
| `response.reasoning_summary_text.delta` | 条目定位字段、`summary_index`、`delta` | 推理摘要增量 |
| 工具专属进度事件 | 具体工具的定位与状态字段 | 工具执行过程 |
| `error` | 错误信息 | 流级错误 |

这是常见事件子集。各事件有独立字段定义，不能假设所有事件都包含 `response`、`item_id`、`delta` 或 `content_index`。

### 8.3 简单文本事件序列

```text
response.created
response.in_progress
response.output_item.added       output[0] = message
response.content_part.added      output[0].content[0] = output_text
response.output_text.delta       delta = "你"
response.output_text.delta       delta = "好"
response.output_text.done        text = "你好"
response.content_part.done      完整内容片段
response.output_item.done       完整消息条目
response.completed              最终 Response
```

这是示意序列，不是固定模板。多个条目可能交错生成；工具条目也可能没有消息内容事件。

`delta` 用于追加，`done` 中的完整值用于确认或校准，不能再次追加，否则会产生重复内容。函数参数的中间 delta 通常不是合法 JSON，应先组装字符串，再解析完整参数。

连接断开不等于响应成功完成。未收到终态时，应区分传输中断与 API 明确给出的完成、失败或未完整完成状态。

## 9. 标识、索引与类型关系视图

### 9.1 标识与索引

| 字段 | 作用域与含义 |
| --- | --- |
| `response.id` | 一次响应的标识 |
| `previous_response_id` | 前序响应标识 |
| `item.id` | 一个条目的标识 |
| `item_id` | 事件引用的条目标识 |
| `call_id` | 函数调用与函数输出之间的关联键 |
| `output_index` | 当前响应 `output` 数组中的位置 |
| `content_index` | 当前消息 `content` 数组中的位置 |
| `summary_index` | 当前推理条目 `summary` 数组中的位置 |
| `sequence_number` | 流式事件的顺序信息，不是时间戳 |

`item.id` 不等于 `call_id`；`output_index` 不是跨响应唯一 ID；`summary_index` 不能作为 `content_index` 使用。

### 9.2 类型判别层级

```text
Response
└── output[i]                         根据 Item.type 判别
    ├── message
    │   └── content[j]                根据 ContentPart.type 判别
    │       └── output_text
    │           └── annotations[k]    根据 Annotation.type 判别
    ├── reasoning
    │   └── summary[j]                根据 SummaryPart.type 判别
    └── function_call / 其他工具类型

SSE Event                             根据 Event.type 判别
├── response                          按 Response 结构解析
├── item                              按 Item.type 继续判别
├── part                              按对应 Part.type 继续判别
└── delta / text / arguments 等        根据具体事件解释
```

同名字段 `type` 在不同层有不同取值集合。例如：

- `function`：请求中的函数工具定义。
- `function_call`：输出中的函数调用条目。
- `response.function_call_arguments.delta`：函数参数增量事件。

三者不能作为同一层对象解析。

## 10. 完整响应示例

下面是省略部分配置回显字段后的响应示例，不是所有字段的完整清单：

```json
{
  "id": "resp_example",
  "object": "response",
  "created_at": 1730000000,
  "status": "completed",
  "model": "gpt-4.1",
  "output": [
    {
      "id": "msg_example",
      "type": "message",
      "status": "completed",
      "role": "assistant",
      "content": [
        {
          "type": "output_text",
          "text": "你好！",
          "annotations": []
        }
      ]
    }
  ],
  "error": null,
  "incomplete_details": null,
  "previous_response_id": null,
  "usage": {
    "input_tokens": 12,
    "input_tokens_details": { "cached_tokens": 0 },
    "output_tokens": 3,
    "output_tokens_details": { "reasoning_tokens": 0 },
    "total_tokens": 15
  }
}
```

示例 ID、时间与用量为说明性数据。

## 11. 协议解析要点

1. **按类型分层解析**：Response、Item、Content Part、Annotation、Event 各自独立。
2. **保留顺序和边界**：不要把所有输出压平成一个字符串。
3. **区分不同文本**：助手正文、拒绝、推理摘要和函数参数位于不同路径。
4. **区分缺失、null 与空值**：它们不是相同的协议状态。
5. **区分状态层级**：Response 完成、Item 完成和应用工具执行成功不是同一件事。
6. **正确处理增量与快照**：delta 追加，done 确认；不得重复追加完整内容。
7. **保留未知类型与字段**：协议扩展不应导致整条响应不可读取。
8. **区分数据来源**：最终 Response 不能还原全部事件、接收时间或完整输入历史。
9. **不要按固定前缀解析 ID**：将 ID 视为不透明字符串，使用字段语义关联。
10. **不要自动执行协议内容**：解析函数调用或代码条目不意味着获准执行它们。

## 12. 官方参考

- [Responses API Reference](https://platform.openai.com/docs/api-reference/responses)
- [迁移到 Responses API](https://platform.openai.com/docs/guides/migrate-to-responses)
- [Streaming responses](https://platform.openai.com/docs/guides/streaming-responses)
- [Function calling](https://platform.openai.com/docs/guides/function-calling)
- [Conversation state](https://platform.openai.com/docs/guides/conversation-state)
- [Structured outputs](https://platform.openai.com/docs/guides/structured-outputs)
- [Using tools](https://platform.openai.com/docs/guides/tools)
- [Reasoning](https://platform.openai.com/docs/guides/reasoning)
- [Background mode](https://platform.openai.com/docs/guides/background)
