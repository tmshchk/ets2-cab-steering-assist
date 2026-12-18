# Сборка Mouse & Keyboard Steering (ETS2 / ATS)

[English](BUILDING.md) | **Русский**

В исходники включены MinHook 1.3.4 и заголовки SCS SDK 1.17.
Проверена сборка на Windows x64 компилятором Clang 20.1.3 с заголовками и
библиотеками MinGW из Windhawk. Сборка MSVC не проверялась.

```powershell
./build.ps1
# Либо укажите папку с clang++.exe и clang-20.exe:
./build.ps1 -CompilerRoot 'C:\path\to\compiler\bin'
```

Скрипт собирает DLL, выполняет проверки расчётов и разбора настроек и сохраняет
результат в `dist`. Он не устанавливает плагин и не меняет игровые профили.
При компиляции абсолютные пути этой папки заменяются относительными, чтобы они
не попадали в новые бинарные файлы.

Поддерживаемый хеш EXE указан в [README.ru.md](README.ru.md).

Лицензии: [проект](LICENSE.txt), [MinHook](MINHOOK-LICENSE.txt), [SCS SDK](SCS-SDK-LICENSE.txt).

Для меню версии 1.0 выполните `./build.ps1 -UiChecks`: проверяется DX11 WARP и создаются русское и английское превью меню. См. [заметки для разработчиков](DEVELOPMENT.md).
