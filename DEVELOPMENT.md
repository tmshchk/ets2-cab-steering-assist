# Developer notes / Заметки для разработчиков

## English

Version 1.0 adds two control modes and the F8 menu. The user's in-game validation confirmed mouse/keyboard handoff, native centering when enabled, menu input capture, opening while driving with a pause, and the final menu layout. This is a Windows x64 / DirectX 11 plugin for the exact ETS2 executable hash in README. Do not infer support for other builds or multiplayer from these checks.

`./build.ps1 -UiChecks` builds with warnings as errors and checks non-linear steering handoff, INI validation, temporary controller-state restoration, menu input blocking and the first resumed mouse sample, DX11 WARP rendering/state restoration/resize, and non-dimming notices. It also renders menu previews. Automated checks supplement the live-game tests; they do not prove compatibility with other game builds.

The new mode temporarily borrows the native mouse integrator for a validated controller call. A stack guard restores the relative/digital steering flag, mouse-steering flag and input pointers before returning. Cab look input has a separate verified hook. On release the native keyboard path handles centering. No game-profile expressions or saved device settings are rewritten.

For future changes, recheck both modes, in-game rebinding, moving/stationary use, pause/focus changes, camera/profile changes, invalid INI handling and menu open/apply/cancel. Install DLLs only while ETS2 is fully closed. Back up the current DLL and INI before installation.

User documentation is maintained in the bilingual README.md. README.en.md and README.ru.md preserve links from earlier versions. Release instructions, including the required voluntary Patreon footer, are in AGENTS.md.

## Русский

В версии 1.0 реализованы два режима и меню F8. Пользователь подтвердил переключение клавиатуры и мыши, штатное центрирование при включённой настройке игры, блокировку ввода в меню, открытие на ходу с паузой и итоговый интерфейс. Поддерживается только указанная в README сборка ETS2 для Windows x64 / DirectX 11.

`./build.ps1 -UiChecks` выполняет расчётные проверки, проверки INI и восстановления временных полей контроллера, блокировки ввода меню и первого мышиного отсчёта после закрытия, а также реальную отрисовку DX11 WARP с восстановлением графического состояния и сменой размера окна. Эти проверки не заменяют тест в игре.

При дальнейших изменениях проверяйте оба режима, переназначение кнопок, движение и стоянку, паузу и потерю фокуса, смену камеры и профиля, ошибки INI и действия меню. DLL устанавливается только при полностью закрытой игре с резервной копией текущих DLL и INI.

Пользовательская инструкция находится в одном двуязычном README.md. Файлы README.en.md и README.ru.md оставлены для старых ссылок. Правила публикации релизов и обязательный блок добровольной поддержки автора — в AGENTS.md.
