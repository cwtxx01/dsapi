#include <gtest/gtest.h>

#include "dsapi/files.hpp"
#include "dsapi/tools.hpp"

namespace {
using namespace dsapi;

TEST(Files, upload_and_retrieve_share_the_file_object) {
    files::UploadRequest upload;
    upload.file() = {"image.png", "image/png", std::string("a\0b", 3)};
    upload.purpose() = "user_data";
    upload.expires_after_anchor() = "created_at";
    upload.expires_after_seconds() = 3600;
    EXPECT_EQ(upload.file().bytes.size(), 3U);
    EXPECT_EQ(upload.expires_after_seconds(), 3600);

    const auto src = Json::parse(R"({"id":"file-x","object":"file","bytes":3,
        "created_at":1700000000,"filename":"image.png","purpose":"user_data",
        "expires_at":1700003600})");
    const auto created = files::UploadResponse::from_json(src);
    EXPECT_EQ(created.bytes(), 3);
    EXPECT_EQ(created.expires_at()->value, 1700003600);
    files::RetrieveRequest retrieve;
    retrieve.file_id() = created.id();
    const auto retrieved = src.get<files::RetrieveResponse>();
    EXPECT_EQ(retrieve.file_id(), retrieved.id());
    EXPECT_EQ(retrieved.to_json(), src);
}

TEST(Files, list_preserves_pagination_and_delete_status) {
    const auto parameters =
        Json::parse(R"({"after":"file-x","limit":3,"order":"asc"})");
    const auto request = files::ListRequest::from_json(parameters);
    EXPECT_EQ(request.limit(), 3);
    EXPECT_EQ(request.to_json(), parameters);

    const auto page_json =
        Json::parse(R"({"object":"list","data":[{"id":"file-x",
        "object":"file","bytes":3,"created_at":1700000000,"filename":"image.png",
        "purpose":"user_data"}],"first_id":"file-x","last_id":"file-x","has_more":false})");
    const auto page = page_json.get<files::ListResponse>();
    EXPECT_FALSE(page.has_more());
    EXPECT_EQ(page.data().at(0).filename(), "image.png");
    EXPECT_EQ(page.to_json(), page_json);

    const auto deletion =
        Json::parse(R"({"id":"file-x","object":"file","deleted":true})");
    files::DeleteRequest request_delete;
    request_delete.file_id() = "file-x";
    const auto deleted = deletion.get<files::DeleteResponse>();
    EXPECT_EQ(deleted.id(), request_delete.file_id());
    EXPECT_TRUE(deleted.deleted());
    EXPECT_EQ(deleted.to_json(), deletion);
}

TEST(Tools, search_and_fetch_round_trip) {
    const auto search =
        Json::parse(R"({"query":"DeepSeek","count":1,"ori_question":null,
        "localization":"cn","need_content":false})");
    EXPECT_EQ(search.get<web_search::Request>().to_json(), search);
    const auto results =
        Json::parse(R"({"results":[{"rerank_score":0.97,"title":"Docs",
        "url":"https://example.com","snippet":"...","summary":"","content":"",
        "site_name":null,"site_icon":null,"date":null,"authority":1}]})");
    const auto response = results.get<web_search::Response>();
    EXPECT_DOUBLE_EQ(response.results().at(0).rerank_score, 0.97);
    EXPECT_FALSE(response.results().at(0).date.value);
    EXPECT_EQ(response.to_json(), results);

    const auto fetch = Json::parse(R"({"url":"https://example.com"})");
    EXPECT_EQ(fetch.get<web_fetch::Request>().url(), "https://example.com");
    const auto fetched = Json::parse(R"({"title":"Docs","content":"# Main"})");
    EXPECT_EQ(fetched.get<web_fetch::Response>().to_json(), fetched);
}

TEST(Tools, ocr_and_asr_carry_files_and_decode_results) {
    ocr::Request ocr;
    ocr.file() = {"doc.png", "image/png", "data"};
    ocr.purpose() = "text_recognition";
    EXPECT_EQ(ocr.purpose(), "text_recognition");
    const auto scan = Json::parse(R"({"id":"ocr-x","object":"ocr","created":1,
        "purpose":"text_recognition","page_count":1,"pages":[{"index":0,
        "text":"hello","finish_reason":"stop"}],"usage":{"input_tokens":1,
        "output_tokens":2,"total_tokens":3}})");
    const auto response = scan.get<ocr::Response>();
    EXPECT_EQ(response.pages().at(0).text, "hello");
    EXPECT_EQ(response.usage().total_tokens, 3);
    EXPECT_EQ(response.to_json(), scan);

    asr::Request asr;
    asr.file() = {"voice.wav", "audio/wav", std::string("a\0b", 3)};
    EXPECT_EQ(asr.file().bytes.size(), 3U);
    const auto speech =
        Json::parse(R"({"request_id":"asr-x","text":"hi","duration_ms":1200})");
    const auto decoded = speech.get<asr::Response>();
    EXPECT_EQ(decoded.duration_ms(), 1200);
    EXPECT_EQ(decoded.to_json(), speech);
}

TEST(Tools, tts_request_and_binary_response) {
    const auto src = Json::parse(
        R"({"text":"hello","format":"pcm","filter_markdown":false})");
    EXPECT_EQ(src.get<tts::Request>().to_json(), src);
    const std::string samples("\0\1\0\2", 4);
    const tts::Response response(tts::AudioFormat::pcm, samples);
    EXPECT_EQ(response.format(), tts::AudioFormat::pcm);
    EXPECT_EQ(response.audio(), samples);
}
}  // namespace
