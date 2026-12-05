#include <gtest/gtest.h>

#include "dsapi/chat.hpp"
#include "dsapi/fim.hpp"
#include "dsapi/messages.hpp"
#include "dsapi/responses.hpp"

namespace {
using namespace dsapi;

TEST(Chat, request_round_trip_distinguishes_absent_null_and_false) {
    const auto src = Json::parse(R"({
        "model":"deepseek-flash", "stream":false, "temperature":null,
        "messages":[{"role":"user","content":[{"type":"text","text":"Hello"},
            {"type":"file","file_id":"file-x"}]}],
        "tools":[{"type":"function","function":{"name":"get_weather",
                  "parameters":{"type":"object"}}}],
        "tool_choice":{"type":"function","function":{"name":"get_weather"}},
        "new_option":{"mode":1}
    })");
    auto request = src.get<chat::Request>();
    ASSERT_TRUE(request.stream() && request.stream()->value);
    EXPECT_FALSE(*request.stream()->value);
    ASSERT_TRUE(request.temperature());
    EXPECT_FALSE(request.temperature()->value);
    EXPECT_FALSE(request.top_p());
    EXPECT_EQ(request.messages().at(0).content->at(1).at("file_id"), "file-x");
    EXPECT_EQ(request.to_json(), src);
    request.temperature().reset();
    EXPECT_FALSE(request.to_json().contains("temperature"));
    request.temperature() = dsapi::Nullable<double>{nullptr};
    EXPECT_TRUE(request.to_json().at("temperature").is_null());
}

TEST(Chat, parses_tool_calls_and_usage) {
    const auto src = Json::parse(R"({
        "id":"abc", "object":"chat.completion", "created":1793084842,
        "model":"deepseek-flash", "system_fingerprint":"fp",
        "choices":[{"index":0,"finish_reason":"tool_calls","logprobs":null,
            "message":{"role":"assistant","content":null,
                "tool_calls":[{"id":"call0","type":"function",
                    "function":{"name":"get_weather","arguments":"{}"}}]}}],
        "usage":{"prompt_tokens":7,"completion_tokens":11,"total_tokens":18,
                 "prompt_tokens_details":{"cached_tokens":0},
                 "prompt_cache_hit_tokens":0,"prompt_cache_miss_tokens":7}
    })");
    const auto response = chat::Response::from_json(src);
    const auto& message = response.choices().at(0).message;
    EXPECT_FALSE(message.content.value);
    ASSERT_TRUE(message.tool_calls && message.tool_calls->value);
    EXPECT_EQ(message.tool_calls->value->at(0).function.name, "get_weather");
    EXPECT_EQ(response.usage()->value->total_tokens, 18);
    EXPECT_EQ(Json(response), src);
}

TEST(Chat, stream_chunk_preserves_null_usage) {
    const auto src = Json::parse(R"({"id":"c","object":"chat.completion.chunk",
        "created":1,"model":"deepseek-flash","choices":[{"index":0,
        "finish_reason":null,"delta":{"content":"Hi"}}],"usage":null})");
    const auto chunk = src.get<chat::StreamResponse>();
    EXPECT_EQ(chunk.choices().at(0).delta.content->value, "Hi");
    EXPECT_FALSE(chunk.choices().at(0).finish_reason.value);
    ASSERT_TRUE(chunk.usage());
    EXPECT_FALSE(chunk.usage()->value);
    EXPECT_EQ(chunk.to_json(), src);
}

TEST(Fim, uses_post_and_parses_stream_chunks_as_completion_objects) {
    EXPECT_EQ(FIM_METHOD, HttpMethod::post);
    EXPECT_STREQ(FIM_PATH, "/beta/completions");
    const auto request =
        Json::parse(R"({"model":"deepseek-flash","prompt":"a + ",
        "suffix":";","stop":["\n"],"stream_options":{"include_usage":true}})");
    EXPECT_EQ(fim::Request::from_json(request).to_json(), request);

    const auto chunk =
        Json::parse(R"({"id":"f","object":"text_completion","created":3,
        "model":"deepseek-flash","choices":[{"index":0,"text":"b",
        "finish_reason":null,"logprobs":null}]})");
    EXPECT_EQ(fim::Response::from_json(chunk).choices().at(0).text, "b");
    EXPECT_EQ(fim::Response::from_json(chunk).to_json(), chunk);
}

TEST(Messages, requests_and_content_blocks_round_trip) {
    const auto request =
        Json::parse(R"({"model":"deepseek-flash","max_tokens":512,
        "messages":[{"role":"user","content":"Hello"}],
        "thinking":{"type":"enabled","budget_tokens":null},
        "output_config":{"effort":"high"},"metadata":{"user_id":"test"}})");
    EXPECT_EQ(messages::Request::from_json(request).to_json(), request);

    const auto src =
        Json::parse(R"({"id":"m","type":"message","role":"assistant",
        "model":"deepseek-flash","content":[{"type":"thinking","thinking":"...",
        "signature":"opaque"},{"type":"text","text":"Hi"}],"stop_reason":"end_turn",
        "stop_sequence":null,"usage":{"input_tokens":12,"cache_creation_input_tokens":0,
        "cache_read_input_tokens":0,"output_tokens":3,"service_tier":"standard"}})");
    const auto response = messages::Response::from_json(src);
    EXPECT_EQ(response.content().at(0).signature->value, "opaque");
    EXPECT_EQ(response.content().at(1).text, "Hi");
    EXPECT_EQ(response.to_json(), src);
}

TEST(Messages, parses_single_stream_event_and_errors) {
    const auto src = Json::parse(R"({"type":"content_block_delta","index":0,
        "delta":{"type":"input_json_delta","partial_json":"{"}})");
    const auto delta = src.get<messages::StreamEvent>();
    ASSERT_TRUE(delta.delta());
    EXPECT_EQ(delta.delta()->partial_json, "{");
    EXPECT_EQ(delta.to_json(), src);
    const auto stop =
        Json({{"type", "message_stop"}}).get<messages::StreamEvent>();
    EXPECT_TRUE(stop.is_terminal());
    const auto err = messages::ErrorResponse::from_json(Json::parse(
        R"({"type":"error","error":{"type":"invalid_request_error","message":"bad request"}})"));
    EXPECT_EQ(err.error().type, "invalid_request_error");
}

TEST(Responses, existing_accessors_and_json_conversions) {
    responses::Request request;
    request.model() = "deepseek-flash";
    request.input() = "Hello";
    request.stream(false);
    request.reasoning().effort = "none";
    request.title().enabled = false;
    request.safety_check().level = "high";
    request.max_output_tokens(32);
    const Json wire = request;
    EXPECT_EQ(wire, Json::parse(R"({"model":"deepseek-flash","input":"Hello",
        "stream":false,"reasoning":{"effort":"none"},"title":{"enabled":false},
        "safety_check":{"level":"high"},"max_output_tokens":32})"));
    const auto parsed = wire.get<responses::Request>();
    EXPECT_EQ(parsed.safety_check().level, "high");
    EXPECT_EQ(parsed.max_output_tokens(), 32);
    EXPECT_EQ(parsed.top_logprobs(), missing_value<int64_t>());
    EXPECT_EQ(parsed.to_json(), wire);

    const auto nullable = Json::parse(R"({"model":"deepseek-flash","input":[
        {"type":"message","role":"user","content":"Hi"}],"tools":null,"stream":null})");
    nullable.get_to(request);
    const auto& const_request = request;
    EXPECT_TRUE(const_request.tools().empty());
    EXPECT_FALSE(const_request.stream());
    EXPECT_EQ(request.to_json(), nullable);
}

TEST(Responses, parses_terminal_response_and_preserves_extensions) {
    const auto src =
        Json::parse(R"({"type":"response.completed","sequence_number":17,
        "response":{"id":"r","object":"response","model":"deepseek-flash",
        "created_at":1,"status":"completed","background":false,"error":null,
        "output":[{"type":"message","phase":"final_answer","content":[{
        "type":"output_text","text":"Hi","annotations":[]}]}],"usage":null}})");
    const auto event = src.get<responses::StreamEvent>();
    EXPECT_TRUE(event.is_terminal());
    EXPECT_EQ(event.sequence_number(), 17);
    ASSERT_TRUE(event.response());
    EXPECT_EQ(event.response()->output().at(0).content->at(0).at("text"), "Hi");
    EXPECT_EQ(event.response()->output().at(0).extra.at("phase"),
              "final_answer");
    EXPECT_EQ(event.to_json(), src);
}

TEST(JsonParsing, rejects_missing_required_fields_and_wrong_object_types) {
    EXPECT_THROW(Json::object().get<chat::Request>(),
                 Json::out_of_range);
    EXPECT_THROW(Json::array().get<responses::Response>(), Json::type_error);
    EXPECT_THROW(Json({{"model", 1}, {"prompt", "hello"}}).get<fim::Request>(),
                 Json::type_error);
}
}  // namespace
