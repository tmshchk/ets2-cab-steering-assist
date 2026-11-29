# Cab Steering Assist — source code / исходники

Source package for Cab Steering Assist 0.5.0.
Пакет исходников Cab Steering Assist 0.5.0.

Plugin and user documentation / плагин и инструкция:
https://github.com/tmshchk/ets2-cab-steering-assist

## Build / Сборка

Windows x64; tested with Clang 20.1.3 and MinGW headers/libraries from Windhawk.
Проверена сборка Clang 20.1.3 с заголовками и библиотеками MinGW из Windhawk.

```powershell
./build.ps1
# Optional compiler directory / другая папка компилятора:
./build.ps1 -CompilerRoot 'C:\path\to\compiler\bin'
```

The compiler directory must contain clang++.exe and clang-20.exe and a working
x86_64-w64-windows-gnu toolchain. No MSVC build has been verified.
Скрипт собирает DLL и запускает проверки. Результат находится в dist.
Он не устанавливает DLL в игру и не меняет профиль.

All required MinHook sources and SCS SDK headers are included.
Зависимости включены: MinHook 1.3.4 и заголовки SCS SDK 1.17.

The implementation is restricted to the EXE hash documented in plugin.cpp.
Поддерживается только проверенный хеш EXE ETS2 1.62.3.3, указанный в plugin.cpp.

Compiler file-prefix mapping prevents this project's absolute source paths from
being embedded through __FILE__ in newly built binaries.
Абсолютные пути этой папки заменяются относительными при сборке.

## Contents / Состав

- plugin.cpp: telemetry, native hook and game steering action lookup.
- config.hpp: INI reading and validation.
- steering.hpp: speed-dependent steering calculations.
- selftest.cpp: calculation and configuration parser checks.
- build.ps1: the single build script / единственный скрипт сборки.
- exports.def, cab_steering_assist.ini: DLL exports and default configuration.
- vendor/: dependencies with their original copyright and license notices.

## License / Лицензии

Project: MIT, LICENSE.txt. MinHook: MINHOOK-LICENSE.txt.
SCS SDK: SCS-SDK-LICENSE.txt. Original third-party attribution is preserved.

This package contains no Git history, profiles, logs, saves or local backups.
Пакет не содержит истории Git, профилей, журналов, сохранений и резервных копий.
