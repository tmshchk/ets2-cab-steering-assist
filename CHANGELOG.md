# Changelog / История изменений

## v1.1.0

**New in v1.1.0 — American Truck Simulator support.** The same DLL now works in both games. Steering was tested in-game on ATS 1.62.3.2.

**Новое в v1.1.0 — поддержка American Truck Simulator.** Одна DLL теперь работает в обеих играх. Руление проверено в игре на ATS 1.62.3.2.

## v1.0.2

Added the Steam Windows x64 profile for ETS2 1.62.4.2 (build 27379130), confirmed in-game.

Добавлен профиль Steam Windows x64 для ETS2 1.62.4.2 (Build 27379130). Работа подтверждена в игре.

## 1.0.2-dev — Experimental build / Экспериментальная сборка — 2026-12-08

### English

> **EXPERIMENTAL — ETS2 1.62.2.1 players: please test this build.** Automated checks and offline comparison of the original Steam EXEs passed, but support for 1.62.2.1 has not yet been confirmed in-game. Keep your previous DLL so you can roll back if needed.

- Added an exact Steam Windows x64 profile for **ETS2 1.62.2.1**, preserving the existing **1.62.3.3** profile.
- Added per-build addresses for steering, camera input, bindings, language and menu pause handling.
- The plugin log now includes the EXE SHA-256, selected game version and the precise reason for verification failure. Unknown EXEs still receive no hooks.

Download the [experimental DLL](experimental/cab_steering_assist.dll). Completely close ETS2, back up your installed DLL, replace only `cab_steering_assist.dll` in `bin/win_x64/plugins/`, and keep your existing INI.

Please test both F8 steering modes, mouse takeover with the cab-look button (usually RMB), repeated presses while turning, return to keyboard steering, and menu pause/apply/cancel. If it fails, report the behavior and provide `cab_steering_assist.log`, including the EXE hash.

### Русский

> **ЭКСПЕРИМЕНТАЛЬНАЯ СБОРКА — просим игроков с ETS2 1.62.2.1 протестировать обновление.** Автоматические проверки и сравнение оригинальных Steam EXE пройдены, но работа на 1.62.2.1 ещё не подтверждена в игре. Сохраните предыдущую DLL для возможного отката.

- Добавлен отдельный профиль Steam Windows x64 для **ETS2 1.62.2.1** с сохранением поддержки **1.62.3.3**.
- Для каждой сборки используются свои адреса руления, камеры, назначений кнопок, языка и паузы меню.
- В журнал теперь выводятся SHA-256 EXE, определённая версия игры и точная причина отказа проверки. Неизвестные EXE по-прежнему отклоняются.

Скачайте [экспериментальную DLL](experimental/cab_steering_assist.dll). Полностью закройте ETS2, сохраните установленную DLL и замените только `cab_steering_assist.dll` в `bin/win_x64/plugins/`. Свой INI с настройками оставьте.

Проверьте оба режима F8, включение мышиного управления кнопкой обзора (обычно ПКМ), повторные нажатия в повороте, возврат к клавиатуре и паузу/применение/отмену в меню. Если возникнет ошибка, опишите поведение и приложите `cab_steering_assist.log` с хешем EXE.

### ☕ Support My Work

All my plugins are free and always will be. If you'd like to support future updates and new projects, you can [buy me a coffee on Patreon](https://www.patreon.com/cw/ingword).

No paywalls. Just coffee, code, and trucks. 🚛

## 1.0.1 — 2026-12-02

- Fixed keyboard-mode mouse takeover centering the wheel on every cab-look press. Seed the mouse accumulator from SDK effective steering (including digital-input interpolation), rather than controller +0x1e2c, which is a correction term. Invalid or unavailable effective steering leaves native keyboard control active.
- Исправлен сброс руля в центр при нажатии кнопки обзора в режиме клавиатуры: начальный угол мыши берётся из фактического руления SDK с учётом плавного поворота клавиатурой, а не из служебной поправки +0x1e2c. При недоступном или некорректном значении сохраняется штатное управление клавиатурой.

## 1.0.0 — 2026-12-01

## English

ETS2 Mouse & Keyboard Steering 1.0 adds a second steering mode and an in-game F8 settings menu.

**Important: configure ETS2 first, then select the matching mode in the plugin.** The F8 menu does not change the game's control-device setting.

| ETS2 Controls setting | F8 selection | What it does |
| --- | --- | --- |
| Keyboard + mouse steering | Mouse steering | Mouse steers normally. Hold the cab-look action to look around and make keyboard steering corrections. |
| Keyboard | Keyboard steering | Keyboard steers and mouse looks freely. Hold the cab-look action to steer with the mouse; release to return to keyboard steering and the game's own auto-centering, if enabled. |

### What's new

- **Keyboard steering mode:** hold the game's cab-look button to take the wheel with the mouse. Throttle and brake remain unchanged.
- **Native auto-centering on release:** enable the centering option in ETS2 to have the wheel return to center in Keyboard steering mode.
- **F8 menu:** choose between two cards and apply the mode. It opens while parked or driving with a game pause; camera and steering input are frozen in the menu.
- **Clean handoff:** the first mouse sample after closing the menu is discarded to avoid a cursor-induced jump.
- **Russian / English interface**, paragraph spacing, and visible messages if the menu cannot open.
- **Mode saved in INI.** Existing keyboard correction rates remain configurable there; keys and the cab-look action are assigned inside ETS2.
- **Updated bilingual README** with both modes, setup order, installation, INI explanations and restored images of the menu.

### Download and update

Download **ETS2-Mouse-Keyboard-Steering-v1.0.0-win64.zip** below. Completely close ETS2 and extract the DLL/INI into `<ETS2 installation>/bin/win_x64/plugins/`.

When updating from 0.5, replace the DLL and **keep your existing INI** to preserve your rates. A missing `mode` key defaults to `mouse`, keeping the old behavior. First choose Keyboard or Keyboard + mouse steering in ETS2, then return to the drive and select the matching F8 card.

Tested in single-player on Windows x64, DirectX 11, **ETS2 1.62.3.3**, with the exact executable hash documented in the [README](https://github.com/tmshchk/ets2-cab-steering-assist#english). Other executable builds are rejected; multiplayer compatibility has not been verified. GitHub's automatic Source code archives contain source files, not a ready-to-install DLL.

---

## Русский

ETS2 Mouse & Keyboard Steering 1.0 добавляет второй режим руления и игровое меню настроек по F8.

**Важно: сначала выберите тип управления в самой ETS2, затем соответствующий режим в плагине.** Меню F8 не переключает игровое устройство управления.

| Настройка ETS2 | Карточка F8 | Как работает |
| --- | --- | --- |
| Клавиатура + мышь для руления | Руль — мышь | Обычно рулит мышь. При удержании кнопки обзора можно осматриваться мышью и подруливать клавишами. |
| Клавиатура | Руль — клавиатура | Клавиатура рулит, мышь свободно осматривает кабину. Удержание кнопки обзора передаёт руль мыши; отпускание возвращает клавиатурное руление и штатное центрирование, если оно включено. |

### Что изменилось

- **Режим «Руль — клавиатура»:** удерживайте назначенную в игре кнопку обзора, чтобы временно рулить мышью. Газ и тормоз остаются отдельными.
- **Штатное автоцентрирование после отпускания:** для возврата руля в центр включите настройку центрирования в игре.
- **Меню F8:** две карточки и кнопка «Применить». Открывается на стоянке и на ходу, ставя игру на паузу; камера и руль в меню не получают ввод.
- **Возврат к поездке без движения от курсора:** первый мышиный отсчёт после закрытия меню пропускается.
- **Русский и английский интерфейс**, отступы между описаниями и сообщения об ошибке открытия меню.
- **Режим сохраняется в INI.** Скорости подруливания клавишами по-прежнему настраиваются там; сами клавиши и кнопка обзора назначаются в ETS2.
- **Обновлён единый двуязычный README:** оба режима, порядок настройки, установка, параметры INI и обработанные изображения меню.

### Скачать и обновить

Скачайте **ETS2-Mouse-Keyboard-Steering-v1.0.0-win64.zip** ниже. Полностью закройте ETS2 и распакуйте DLL/INI в `<папка установки ETS2>/bin/win_x64/plugins/`.

При обновлении с 0.5 замените DLL, а **свой INI сохраните**, чтобы оставить скорости подруливания. Если `mode` отсутствует, используется `mouse` — прежнее поведение. Сначала выберите в ETS2 клавиатуру или клавиатуру с мышью для руления, затем вернитесь в поездку и выберите соответствующую карточку F8.

Проверено в одиночной игре: Windows x64, DirectX 11, **ETS2 1.62.3.3**, только указанный в [README](https://github.com/tmshchk/ets2-cab-steering-assist#русский) хеш EXE. Другие сборки отклоняются, совместимость с мультиплеером не проверена. Автоматические архивы Source code содержат исходники, а не готовую DLL.

## 0.5.0

Original mouse-steering mode with in-game keyboard bindings and configurable correction rates. / Исходный режим руления мышью с игровыми назначениями клавиш и настраиваемой скоростью коррекции.

[Release / Релиз 0.5.0](https://github.com/tmshchk/ets2-cab-steering-assist/releases/tag/v0.5.0)
