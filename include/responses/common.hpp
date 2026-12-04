/******************************************
 * @file        common.hpp
 * @brief
 * @author      cwtxx
 * @date        26-12-04
 ******************************************/
#ifndef RESPONSES_COMMON_HPP__
#define RESPONSES_COMMON_HPP__

#include <string>
#include <string_view>
#include <utility>

namespace responses {
inline namespace v1 {
inline constexpr char RESPONSES_PATH[] = "/v1/responses";
inline constexpr char CONTENT_TYPE_JSON[] = "application/json";
inline constexpr char CONTENT_TYPE_STREAM[] = "text/event-stream";

// Request fields.
inline constexpr char K_MODEL[] = "model";
inline constexpr char K_INPUT[] = "input";
inline constexpr char K_INSTRUCTIONS[] = "instructions";
inline constexpr char K_PREVIOUS_RESPONSE_ID[] = "previous_response_id";
inline constexpr char K_CONVERSATION[] = "conversation";
inline constexpr char K_TRUNCATION[] = "truncation";
inline constexpr char K_TOOLS[] = "tools";
inline constexpr char K_TOOL_CHOICE[] = "tool_choice";
inline constexpr char K_PARALLEL_TOOL_CALLS[] = "parallel_tool_calls";
inline constexpr char K_MAX_TOOL_CALLS[] = "max_tool_calls";
inline constexpr char K_TEXT[] = "text";
inline constexpr char K_FORMAT[] = "format";
inline constexpr char K_REASONING[] = "reasoning";
inline constexpr char K_MAX_OUTPUT_TOKENS[] = "max_output_tokens";
inline constexpr char K_TEMPERATURE[] = "temperature";
inline constexpr char K_TOP_P[] = "top_p";
inline constexpr char K_TOP_LOGPROBS[] = "top_logprobs";
inline constexpr char K_INCLUDE[] = "include";
inline constexpr char K_STREAM[] = "stream";
inline constexpr char K_STREAM_OPTIONS[] = "stream_options";
inline constexpr char K_INCLUDE_OBFUSCATION[] = "include_obfuscation";
inline constexpr char K_BACKGROUND[] = "background";
inline constexpr char K_STORE[] = "store";
inline constexpr char K_METADATA[] = "metadata";
inline constexpr char K_SERVICE_TIER[] = "service_tier";
inline constexpr char K_SAFETY_IDENTIFIER[] = "safety_identifier";
inline constexpr char K_PROMPT_CACHE_KEY[] = "prompt_cache_key";
inline constexpr char K_PROMPT[] = "prompt";

// Response, item, and content fields.
inline constexpr char K_ID[] = "id";
inline constexpr char K_OBJECT[] = "object";
inline constexpr char K_CREATED_AT[] = "created_at";
inline constexpr char K_STATUS[] = "status";
inline constexpr char K_OUTPUT[] = "output";
inline constexpr char K_ERROR[] = "error";
inline constexpr char K_INCOMPLETE_DETAILS[] = "incomplete_details";
inline constexpr char K_USAGE[] = "usage";
inline constexpr char K_TYPE[] = "type";
inline constexpr char K_ROLE[] = "role";
inline constexpr char K_CONTENT[] = "content";
inline constexpr char K_ANNOTATIONS[] = "annotations";
inline constexpr char K_LOGPROBS[] = "logprobs";
inline constexpr char K_REFUSAL[] = "refusal";
inline constexpr char K_SUMMARY[] = "summary";
inline constexpr char K_ENCRYPTED_CONTENT[] = "encrypted_content";
inline constexpr char K_CALL_ID[] = "call_id";
inline constexpr char K_NAME[] = "name";
inline constexpr char K_ARGUMENTS[] = "arguments";
inline constexpr char K_DESCRIPTION[] = "description";
inline constexpr char K_PARAMETERS[] = "parameters";
inline constexpr char K_STRICT[] = "strict";
inline constexpr char K_IMAGE_URL[] = "image_url";
inline constexpr char K_FILE_ID[] = "file_id";
inline constexpr char K_FILE_URL[] = "file_url";
inline constexpr char K_FILE_DATA[] = "file_data";
inline constexpr char K_FILENAME[] = "filename";
inline constexpr char K_DETAIL[] = "detail";
inline constexpr char K_EFFORT[] = "effort";
inline constexpr char K_SCHEMA[] = "schema";
inline constexpr char K_CODE[] = "code";
inline constexpr char K_MESSAGE[] = "message";
inline constexpr char K_REASON[] = "reason";
inline constexpr char K_INPUT_TOKENS[] = "input_tokens";
inline constexpr char K_INPUT_TOKENS_DETAILS[] = "input_tokens_details";
inline constexpr char K_CACHED_TOKENS[] = "cached_tokens";
inline constexpr char K_OUTPUT_TOKENS[] = "output_tokens";
inline constexpr char K_OUTPUT_TOKENS_DETAILS[] = "output_tokens_details";
inline constexpr char K_REASONING_TOKENS[] = "reasoning_tokens";
inline constexpr char K_TOTAL_TOKENS[] = "total_tokens";

// List responses and streaming event fields.
inline constexpr char K_DATA[] = "data";
inline constexpr char K_FIRST_ID[] = "first_id";
inline constexpr char K_LAST_ID[] = "last_id";
inline constexpr char K_HAS_MORE[] = "has_more";
inline constexpr char K_DELETED[] = "deleted";
inline constexpr char K_RESPONSE[] = "response";
inline constexpr char K_ITEM[] = "item";
inline constexpr char K_PART[] = "part";
inline constexpr char K_ITEM_ID[] = "item_id";
inline constexpr char K_OUTPUT_INDEX[] = "output_index";
inline constexpr char K_CONTENT_INDEX[] = "content_index";
inline constexpr char K_SUMMARY_INDEX[] = "summary_index";
inline constexpr char K_ANNOTATION_INDEX[] = "annotation_index";
inline constexpr char K_ANNOTATION[] = "annotation";
inline constexpr char K_SEQUENCE_NUMBER[] = "sequence_number";
inline constexpr char K_DELTA[] = "delta";
// Query parameter names (also treated as keys).
inline constexpr char K_AFTER[] = "after";
inline constexpr char K_LIMIT[] = "limit";
inline constexpr char K_ORDER[] = "order";
inline constexpr char K_STARTING_AFTER[] = "starting_after";

// Common SSE event types.
inline constexpr char EVENT_RESPONSE_CREATED[] = "response.created";
inline constexpr char EVENT_RESPONSE_QUEUED[] = "response.queued";
inline constexpr char EVENT_RESPONSE_IN_PROGRESS[] = "response.in_progress";
inline constexpr char EVENT_RESPONSE_COMPLETED[] = "response.completed";
inline constexpr char EVENT_RESPONSE_FAILED[] = "response.failed";
inline constexpr char EVENT_RESPONSE_INCOMPLETE[] = "response.incomplete";
inline constexpr char EVENT_OUTPUT_ITEM_ADDED[] = "response.output_item.added";
inline constexpr char EVENT_OUTPUT_ITEM_DONE[] = "response.output_item.done";
inline constexpr char EVENT_CONTENT_PART_ADDED[] =
    "response.content_part.added";
inline constexpr char EVENT_CONTENT_PART_DONE[] = "response.content_part.done";
inline constexpr char EVENT_OUTPUT_TEXT_DELTA[] = "response.output_text.delta";
inline constexpr char EVENT_OUTPUT_TEXT_DONE[] = "response.output_text.done";
inline constexpr char EVENT_OUTPUT_TEXT_ANNOTATION_ADDED[] =
    "response.output_text.annotation.added";
inline constexpr char EVENT_REFUSAL_DELTA[] = "response.refusal.delta";
inline constexpr char EVENT_REFUSAL_DONE[] = "response.refusal.done";
inline constexpr char EVENT_FUNCTION_CALL_ARGUMENTS_DELTA[] =
    "response.function_call_arguments.delta";
inline constexpr char EVENT_FUNCTION_CALL_ARGUMENTS_DONE[] =
    "response.function_call_arguments.done";
inline constexpr char EVENT_REASONING_SUMMARY_TEXT_DELTA[] =
    "response.reasoning_summary_text.delta";
inline constexpr char EVENT_ERROR[] = "error";

// Common discriminator values (distinct from the identically named keys).
inline constexpr char OBJECT_RESPONSE[] = "response";
inline constexpr char OBJECT_RESPONSE_DELETED[] = "response.deleted";
inline constexpr char OBJECT_LIST[] = "list";
inline constexpr char STATUS_QUEUED[] = "queued";
inline constexpr char STATUS_IN_PROGRESS[] = "in_progress";
inline constexpr char STATUS_COMPLETED[] = "completed";
inline constexpr char STATUS_FAILED[] = "failed";
inline constexpr char STATUS_INCOMPLETE[] = "incomplete";
inline constexpr char STATUS_CANCELLED[] = "cancelled";
inline constexpr char ROLE_USER[] = "user";
inline constexpr char ROLE_ASSISTANT[] = "assistant";
inline constexpr char ROLE_SYSTEM[] = "system";
inline constexpr char ROLE_DEVELOPER[] = "developer";
inline constexpr char TYPE_MESSAGE[] = "message";
inline constexpr char TYPE_REASONING[] = "reasoning";
inline constexpr char TYPE_FUNCTION[] = "function";
inline constexpr char TYPE_FUNCTION_CALL[] = "function_call";
inline constexpr char TYPE_FUNCTION_CALL_OUTPUT[] = "function_call_output";
inline constexpr char TYPE_INPUT_TEXT[] = "input_text";
inline constexpr char TYPE_INPUT_IMAGE[] = "input_image";
inline constexpr char TYPE_INPUT_FILE[] = "input_file";
inline constexpr char TYPE_OUTPUT_TEXT[] = "output_text";
inline constexpr char TYPE_REFUSAL[] = "refusal";
inline constexpr char TYPE_SUMMARY_TEXT[] = "summary_text";
inline constexpr char TYPE_WEB_SEARCH_CALL[] = "web_search_call";
inline constexpr char TYPE_FILE_SEARCH_CALL[] = "file_search_call";
inline constexpr char TYPE_CODE_INTERPRETER_CALL[] = "code_interpreter_call";
inline constexpr char TYPE_IMAGE_GENERATION_CALL[] = "image_generation_call";
inline constexpr char TYPE_COMPUTER_CALL[] = "computer_call";
inline constexpr char TYPE_MCP_LIST_TOOLS[] = "mcp_list_tools";
inline constexpr char TYPE_MCP_CALL[] = "mcp_call";
inline constexpr char TYPE_MCP_APPROVAL_REQUEST[] = "mcp_approval_request";
inline constexpr char TYPE_COMPUTER_CALL_OUTPUT[] = "computer_call_output";
inline constexpr char TYPE_MCP_APPROVAL_RESPONSE[] = "mcp_approval_response";
inline constexpr char FORMAT_TEXT[] = "text";
inline constexpr char FORMAT_JSON_OBJECT[] = "json_object";
inline constexpr char FORMAT_JSON_SCHEMA[] = "json_schema";
inline constexpr char TOOL_CHOICE_AUTO[] = "auto";
inline constexpr char TOOL_CHOICE_NONE[] = "none";
inline constexpr char TOOL_CHOICE_REQUIRED[] = "required";
inline constexpr char TRUNCATION_DISABLED[] = "disabled";
inline constexpr char TRUNCATION_AUTO[] = "auto";

std::pair<std::string, std::string> make_auth(std::string_view api_key);

}  // namespace v1
}  // namespace responses

#endif  // RESPONSES_COMMON_HPP__