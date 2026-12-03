# IsoProcess PhysLab

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)
![CMake](https://img.shields.io/badge/CMake-3.25%2B-green.svg)
![Platform](https://img.shields.io/badge/platform-macOS%20%7C%20Linux%20%7C%20Windows-lightgrey.svg)
![License](https://img.shields.io/badge/license-GPL--3.0-yellow.svg)

A desktop teaching tool for the ideal-gas laws. Choose an isothermal,
isobaric, or isochoric process, adjust the state, and record a measurement.
The graph and data table show how pressure, volume, and temperature relate.

## Requirements

- CMake 3.25+, a C++17 compiler, and Git.
- An internet connection on the first GUI build; CMake fetches Raylib 5.5.
- On Linux, install the desktop build dependencies listed in the [Raylib Linux guide](https://github.com/raysan5/raylib/wiki/Working-on-GNU-Linux).
- On macOS, install the Xcode command line tools. On Windows, use a Visual
  Studio C++ toolchain (run the commands in Developer PowerShell).

## Build and run

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
```

On Linux and macOS with a single-config generator, run `./build/isoprocess_lab`.
With the Visual Studio generator, run `.\build\Release\isoprocess_lab.exe`.
If using Ninja on Windows, run `.\build\isoprocess_lab.exe` instead.

Use a period as the decimal separator. Initial values must be whole numbers;
the model clamps them to 5–25 L, 40–250 kPa, and −50–100 °C. Manual experiment
rows allow decimals with positive volume and pressure and temperature strictly
above absolute zero (−273.15 °C). Recorded simulated pressure may include noise.

## Test the model without Raylib

```sh
cmake -S . -B build-model -DISOPROCESS_BUILD_GUI=OFF
cmake --build build-model --config Debug
ctest --test-dir build-model -C Debug --output-on-failure --no-tests=error
```

## Continuous integration and builds

GitHub Actions runs for pull requests to `main`, new commits on `main`, and
manual runs from the **Actions** tab. This workflow builds with CMake and runs CTest, including the gas-law model tests.
For a successful platform job, download its artifact from the run's **Artifacts**
section: Linux x86-64, macOS Apple Silicon, or Windows x64. Extract the downloaded ZIP,
then extract the archive it contains and run the executable.
The archives include the executable, README and license; they are unsigned,
are retained for 14 days, and do not trigger a public GitHub Release.
The tests exercise the model without opening a desktop window.

## 📄 License

**GNU General Public License v3.0 or later** — see [LICENSE](LICENSE) or <https://www.gnu.org/licenses/gpl-3.0.html>.

```
Copyright (C) 2026 Alexander Sharzhukov
```

This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

---

## 👤 Author

**Alexander Sharzhukov**

- Website Portfolio: [sharzhukov.com](https://sharzhukov.com)
- Website Product: [clashcloud.dev](https://clashcloud.dev)
- GitHub: [@Sharzhukov](https://github.com/Sharzhukov)
- Email: [admin@sharzhukov.com](mailto:admin@sharzhukov.com)