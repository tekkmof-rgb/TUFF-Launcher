# TUFF CONTROL CENTER

Premium Windows desktop control center built with C++20 and Qt 6 / Qt Quick.

## Current build (0.2.0)
- Dark graphite interface with violet accents and animated interactive controls.
- Live Windows CPU utilization and physical memory usage.
- CPU / GPU temperature and GPU utilization fields clearly report unavailable until a compatible sensor backend is added; no fake readings.
- Dynamic Island-style compact music/status capsule.
- Steam and Discord launch shortcuts.
- Yandex Music opens through its official web player.
- Weather search and destination routing open current results in the browser.
- Windows x64 CI build with a downloadable ZIP artifact.

## Build
Use Qt 6.8.3 MSVC 2022 x64, CMake 3.24+, and Visual Studio 2022.
The GitHub Actions workflow builds and packages the Windows application automatically.

## Roadmap
Native Windows media-session controls, hardware sensor backends (CPU/GPU temperatures and GPU load), embedded live weather, and an interactive map are planned follow-up integrations.
