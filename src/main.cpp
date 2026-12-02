#include "main-window.h"
#include <slint.h>
#include <algorithm>
#include <chrono>
#include <string>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#include <shellapi.h>
#endif

#ifdef _WIN32
namespace {
void open_uri(const wchar_t *uri)
{
    ShellExecuteW(nullptr, L"open", uri, nullptr, nullptr, SW_SHOWNORMAL);
}

struct SystemSnapshot {
    FILETIME idle{}, kernel{}, user{};
    bool initialized{false};
};

int cpu_usage(SystemSnapshot &previous)
{
    FILETIME idle{}, kernel{}, user{};
    if (!GetSystemTimes(&idle, &kernel, &user)) return 0;
    auto ticks = [](const FILETIME &v) {
        return (static_cast<unsigned long long>(v.dwHighDateTime) << 32) | v.dwLowDateTime;
    };
    int result = 0;
    if (previous.initialized) {
        const auto total = (ticks(kernel) - ticks(previous.kernel)) +
                           (ticks(user) - ticks(previous.user));
        const auto idle_delta = ticks(idle) - ticks(previous.idle);
        if (total) result = static_cast<int>(100.0 * (total - idle_delta) / total);
    }
    previous = {idle, kernel, user, true};
    return (std::clamp)(result, 0, 100);
}

std::string memory_usage()
{
    MEMORYSTATUSEX status{};
    status.dwLength = sizeof(status);
    if (!GlobalMemoryStatusEx(&status)) return "—";
    return std::to_string(status.dwMemoryLoad) + "%";
}
}
#endif

int main()
{
    auto window = MainWindow::create();

#ifdef _WIN32
    SystemSnapshot snapshot;
    auto refresh = [window, &snapshot]() {
        window->set_cpu_value(slint::SharedString(std::to_string(cpu_usage(snapshot)) + "%"));
        window->set_memory_value(slint::SharedString(memory_usage()));
    };
    refresh();

    slint::Timer refresh_timer;
    refresh_timer.start(slint::TimerMode::Repeated, std::chrono::milliseconds(1500), refresh);

    window->on_launch_steam([] { open_uri(L"steam://open/main"); });
    window->on_launch_discord([] { open_uri(L"discord://"); });
    window->on_open_music([] { open_uri(L"https://music.yandex.ru/"); });
    window->on_open_settings([] { open_uri(L"ms-settings:"); });
#else
    window->set_cpu_value("Windows only");
    window->set_memory_value("Windows only");
    window->on_launch_steam([] {});
    window->on_launch_discord([] {});
    window->on_open_music([] {});
    window->on_open_settings([] {});
#endif

    window->on_navigate([window](slint::SharedString page) {
        window->set_current_page(page);
    });

    return window->run();
}

#ifdef _WIN32
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    return main();
}
#endif
