#include "zeus/file_output.h"
#include <cstdio>
#include <random>
#ifdef _WIN32
#include <windows.h>
#else
#include <fcntl.h>
#include <unistd.h>
#endif

namespace zeus {
bool save_atomic(const std::filesystem::path& destination, std::string_view bytes) {
    namespace fs = std::filesystem;
    // An exclusive sibling keeps a failed write from truncating the destination.
    std::random_device random;
    auto temp = destination.parent_path() / (".zeus-" + std::to_string(random()) + ".tmp");
#ifdef _WIN32
    const auto file = CreateFileW(temp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
                                  FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    bool ok = bytes.size() <= MAXDWORD && WriteFile(file, bytes.data(),
        static_cast<DWORD>(bytes.size()), &written, nullptr) && written == bytes.size() &&
        FlushFileBuffers(file);
    ok = CloseHandle(file) && ok;
    if (ok && MoveFileExW(temp.c_str(), destination.c_str(),
                          MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) return true;
#else
    const int fd = open(temp.c_str(), O_CREAT | O_EXCL | O_WRONLY, 0600);
    if (fd < 0) return false;
    auto* file = fdopen(fd, "wb");
    if (file) {
        const bool ok = fwrite(bytes.data(), 1, bytes.size(), file) == bytes.size() &&
                        fflush(file) == 0 && fsync(fd) == 0;
        if (fclose(file) == 0 && ok && std::rename(temp.c_str(), destination.c_str()) == 0)
            return true;
    } else {
        close(fd);
    }
#endif
    std::error_code ignored;
    fs::remove(temp, ignored);
    return false;
}
}
