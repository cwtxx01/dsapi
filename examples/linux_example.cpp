#include <nlohmann/json.hpp>
#include <string>

#include <cerrno>
#include <cstdio>
#include <memory>
#include <stdexcept>
#include <sys/wait.h>
#include <unistd.h>

namespace example {
nlohmann::json call_script(const char* name, const nlohmann::json& request) {
    const auto path = std::string(DSAPI_EXAMPLE_SCRIPTS_DIR) + '/' + name;
    const auto payload = request.dump();
    // Capture stdout only; SDK errors on stderr remain visible.
    using File = std::unique_ptr<std::FILE, decltype(&std::fclose)>;
    File output(std::tmpfile(), std::fclose);
    if (!output) throw std::runtime_error("could not open temporary stream");

    const auto pid = fork();
    if (pid == -1) {
        throw std::runtime_error("could not start Python script");
    }
    if (pid == 0) {
        if (dup2(fileno(output.get()), STDOUT_FILENO) == -1) {
            std::perror("redirect Python script");
            _exit(1);
        }
        execlp("python3", "python3", path.c_str(), payload.c_str(),
               static_cast<char*>(nullptr));
        std::perror("start python3");
        _exit(127);
    }

    int status;
    pid_t waited;
    do {
        waited = waitpid(pid, &status, 0);
    } while (waited == -1 && errno == EINTR);
    if (waited == -1 || !WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        throw std::runtime_error(std::string(name) + " failed (see stderr above)");
    }
    if (std::fseek(output.get(), 0, SEEK_SET) != 0) {
        throw std::runtime_error("could not read response JSON");
    }
    return nlohmann::json::parse(output.get());
}
}  // namespace example
