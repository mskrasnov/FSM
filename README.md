<div align="center">
  <img src="https://raw.githubusercontent.com/mskrasnov/FSM/refs/heads/master/ferrix-app/data/com.mskrasnov.Ferrix.svg" width="200">
  <h1>FSM — Swiss Army Knife for Linux Hardware Diagnostics</h1>
  <p><b>A modern program for getting information about computer hardware and installed software.</b></p>

  [![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](https://www.gnu.org/licenses/gpl-3.0) [![C++](https://img.shields.io/badge/Made%20with-C%2B%2B-00599C?logo=cplusplus)](https://isocpp.org/) [![Qt6](https://img.shields.io/badge/Made%20with-Qt6-41CD52?logo=qt)](https://www.qt.io/) [![Support me](https://img.shields.io/badge/Donate_me-Boosty-orange)](https://boosty.to/mskrasnov) [![Star this repo!](https://img.shields.io/github/stars/mskrasnov/fsm?style=social)](https://github.com/mskrasnov/FSM/stargazers)
</div>

## Status

> **⚠️ Work in progress.**
> FSM is being rewritten from Rust/iced to C++/Qt6. The previous Rust version is still available in the repository history and in the [releases](https://github.com/mskrasnov/FSM/releases), but this branch is a fresh start.
>
> Current state:
> - `ferrix-lib` — active development (data collection: CPU, memory, DMI, EDID, etc.);
> - `ferrix-app` — early prototyping (GUI on Qt6 Widgets);
> - No feature is considered stable yet; the API and UI may change at any time.

## What is FSM?

FSM is a system profiler for GNU/Linux: it collects and displays information about computer hardware and installed software.

Planned capabilities include:

- CPU and RAM utilisation charts;
- CPU information: model, topology, frequencies, instruction-set flags, vulnerabilities;
- Memory information: total, free, used, cache, buffers, swap, kernel structures;
- Filesystems: mount points, mount options, size, type;
- DMI tables, EDID, WMI;
- Users, groups, `systemd` services;
- Network interfaces, batteries, firmware;
- Export of collected data to HTML, Plain Text, JSON and XML.

## Building from source

**Dependencies:**

- CMake >= 3.21;
- C++17-capable compiler (GCC >= 11 or Clang >= 14);
- Qt 6 (Core, Widgets, Gui);
- Linux with `glibc`, `dbus` and `systemd`.

```bash
git clone https://github.com/mskrasnov/FSM
cd        ./FSM
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## Technology stack

- **OS:** Linux with `glibc`, `dbus` and `systemd`;
- **Programming language:** C++17;
- **GUI:** Qt 6 Widgets;
- **Build system:** CMake.

## ❤️ Support FSM

Developing FSM takes time and passion. If you find it useful, please consider supporting its development:

- **Star ⭐ this repo!** It helps others discover FSM;
- **Write comments, questions, bug reports, or suggestions** for new functionality in [issues](https://github.com/mskrasnov/FSM/issues/new).
- If you are from Russia, **send me a donation 💰** in [Boosty](https://boosty.to/mskrasnov). This will help me keep my enthusiasm alive, as well as pay my internet bills so that I can continue working on FSM.
- **Spread the word!** Tell friends, post on forums.

## License

Ferrix System Monitor is free and open-source software distributed under the GNU General Public License v3.0. See [LICENSE](LICENSE) file for details.
