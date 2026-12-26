<div align="center">
  <img src="https://raw.githubusercontent.com/mskrasnov/FSM/refs/heads/master/ferrix-app/data/com.mskrasnov.Ferrix.svg" width="200">
  <h1>FSM — Swiss Army Knife for Linux Hardware Diagnostics</h1>
  <p><b>A modern program for getting information about computer hardware and
        installed software.</b></p>

[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](https://www.gnu.org/licenses/gpl-3.0)
[![GitHub Release](https://img.shields.io/github/v/release/mskrasnov/ferrix?logo=github&color=lightgray)](https://github.com/mskrasnov/ferrix/releases)
[![Support me](https://img.shields.io/badge/Donate_me-Boosty-orange)](https://boosty.to/mskrasnov)
[![All downloads](https://img.shields.io/github/downloads/mskrasnov/fsm/total)](https://github.com/mskrasnov/FSM/releases)
[![Star this repo!](https://img.shields.io/github/stars/mskrasnov/fsm?style=social)](https://github.com/mskrasnov/FSM/stargazers)

  <img src="https://mskrasnov.github.io/fsm/screens/sysmon-new.png" width="45%">
  <img src="https://mskrasnov.github.io/fsm/screens/firmware.png" width="45%">

  <p><small><a href="https://mskrasnov.github.io/fsm/gallery.html">
    Other screenshots
  </a></small></p>
</div>

## What is FSM?

FSM is a modern system profiler for Linux. Is a program for obtaining
information about computer hardware and software.

<a href="https://github.com/mskrasnov/FSM/releases/download/v0.7.1/Ferrix.System.Monitor-v0.7.1-x86_64.AppImage"><img src="./fxapp/data/download-appimage-banner.svg" width="364" height="112"></a>

## Installation

[![](https://img.shields.io/github/downloads/mskrasnov/fsm/total?color=red)](https://github.com/mskrasnov/FSM/releases)
[![](https://img.shields.io/github/downloads/mskrasnov/fsm/latest/total?color=green)](https://github.com/mskrasnov/FSM/releases/latest)

You can use the universal AppImage package (no installation required) or install
the deb/rpm packages (for Debian/Ubuntu or Fedora/RHEL).

### Building from source code

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=[Debug,Release,MinSizeRel]
cmake --build build -j16
```

## TROUBLESHOOTING

See [FSM Home Page](https://mskrasnov.github.io/fsm/index.html#troubleshooting)
for details.

## Technology stack

- **OS:** Linux with `glibc`, `dbus` and `systemd`;
- **Programming language:** C++20;
- **GUI:** Qt 6;
- **Hardware:** modern PC or laptop;

## ❤️ Support FSM

Developing FSM takes time and passion. If you find it useful, please consider
supporting its development:

- Star this repo! It helps others discover FSM;
- Write comments, questions, bug reports, or suggestions for new functionality
  in [issues](https://github.com/mskrasnov/FSM/issues/new);
- If you are from Russia, send me a donation in
  [Boosty](https://boosty.to/mskrasnov). This will help me keep my enthusiasm
  alive, as well as pay my internet bills so that I can continue working on FSM;
- Spread the world! Tell friends, post on the forums.

## License

FSM is free and open-source software distributed under the GNU General Public
License v3.0. See [LICENSE](LICENSE) file for details.
