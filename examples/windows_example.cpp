#include <windows.h>

#include <filesystem>
#include <memory>
#include <nlohmann/json.hpp>
#include <stdexcept>
#include <string>
#include <system_error>

namespace example {
// Quote one argv element for the Windows C runtime (not cmd.exe).
inline std::wstring quote_arg(const std::wstring& arg) {
    std::wstring result = L"\"";
    std::size_t slashes = 0;
    for (wchar_t ch : arg) {
        if (ch == L'\\') {
            ++slashes;
            continue;
        }
        result.append(ch == L'\"' ? 2 * slashes + 1 : slashes, L'\\');
        result += ch;
        slashes = 0;
    }
    result.append(2 * slashes, L'\\');
    return result + L'\"';
}

nlohmann::json call_script(const char* name, const nlohmann::json& request) {
    namespace fs = std::filesystem;
    const auto script = fs::path(DSAPI_EXAMPLE_SCRIPTS_DIR) / name;
    const auto payload = request.dump(-1, ' ', true);
    using Handle = std::unique_ptr<void, decltype(&CloseHandle)>;
    auto fail = [](const char* what) {
        throw std::system_error(static_cast<int>(GetLastError()),
                                std::system_category(), what);
    };
    SECURITY_ATTRIBUTES security{sizeof(SECURITY_ATTRIBUTES), nullptr, TRUE};
    HANDLE read_end, write_end;
    if (!CreatePipe(&read_end, &write_end, &security, 0)) fail("CreatePipe");
    Handle reader(read_end, CloseHandle), writer(write_end, CloseHandle);
    if (!SetHandleInformation(reader.get(), HANDLE_FLAG_INHERIT, 0))
        fail("SetHandleInformation");

    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    startup.dwFlags = STARTF_USESTDHANDLES;
    startup.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    startup.hStdError = GetStdHandle(STD_ERROR_HANDLE);
    startup.hStdOutput = writer.get();
    PROCESS_INFORMATION child{};
    // The caller supplies ASCII-escaped JSON, so widening it is lossless.
    auto command = L"python.exe -X utf8 " + quote_arg(script.wstring()) + L" " +
                   quote_arg(std::wstring(payload.begin(), payload.end()));
    if (!CreateProcessW(nullptr, command.data(), nullptr, nullptr, TRUE, 0,
                        nullptr, nullptr, &startup, &child))
        fail("start python.exe");
    Handle process(child.hProcess, CloseHandle),
        thread(child.hThread, CloseHandle);
    writer.reset();

    // Drain before waiting: the JSON response can exceed the pipe buffer.
    std::string output;
    char buf[4096];
    DWORD count;
    while (ReadFile(reader.get(), buf, sizeof(buf), &count, nullptr)) {
        output.append(buf, count);
    }
    if (GetLastError() != ERROR_BROKEN_PIPE) fail("read Python stdout");
    if (WaitForSingleObject(process.get(), INFINITE) != WAIT_OBJECT_0)
        fail("wait for Python");
    DWORD status;
    if (!GetExitCodeProcess(process.get(), &status))
        fail("get Python exit status");
    if (status != 0)
        throw std::runtime_error(std::string(name) + " exited with code " +
                                 std::to_string(status));
    return nlohmann::json::parse(output);
}
}  // namespace example
