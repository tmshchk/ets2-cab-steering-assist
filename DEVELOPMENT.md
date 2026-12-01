# Version 1.0 development / Разработка версии 1.0

This branch is experimental. Version 0.5.0 remains the stable release. Do not publish 1.0 until the in-game checks below pass.

## English

Two modes are selected with F8, then **Apply**, or with `[steering] mode=mouse|keyboard` in the INI. F8 opens the menu only while the truck is stopped; the menu acquires its own pause reference and releases only that reference when closed. F8 / Esc cancels an unapplied choice. Arrow keys select a card and Enter applies it. F8 is reserved for this plugin while it is loaded.

- `mouse` (default): existing mouse steering with keyboard corrections while the game's `camrotate` action is held. Keyboard assignments come from the game as in 0.5.
- `keyboard` (experimental): select **keyboard steering** in the game's Controls settings. Mouse looks around normally. Hold the game's `camrotate` action to take the wheel with the mouse. Release it to return to native keyboard steering and the game's own auto-centering behavior. Pedals are not switched. Keyboard steering is excluded during the mouse grab.

The menu saves the plugin mode; it does not rewrite the game's control-device configuration. Selecting a mismatched mode shows a message asking you to select the matching control mode in game settings. The existing INI keyboard correction rates apply to `mouse` mode; mouse sensitivity in the new mode uses the game's own mouse calculation.

The action is read live from the game and is not hardcoded to RMB or Alt. Displaying its assigned physical key name is still pending; the menu honestly reports that the label is unavailable. An unavailable label must never be treated as an unassigned action.

Implementation: a second verified hook handles interior camera look input. During a valid mouse grab it skips this look-input routine. The steering hook temporarily calls the game's mouse integrator, with its look pointer disabled and relative/digital steering turned off **only for that call**. A stack guard restores all borrowed flags and pointers. On entry the mouse accumulator is seeded from the current steering state using the inverse of the live steering curve; the entry-frame mouse delta is discarded. On release the original keyboard path runs unchanged. These are implementation intentions; actual auto-centering and handoff feel require the in-game checks.

Only ETS2 1.62.3.3 with the existing supported executable SHA256 is accepted. DLL/INI installation requires the game to be fully closed. Back up the installed DLL and INI first. This branch is not a new published release.

### Validation

Automated: `./build.ps1 -UiChecks` builds with warnings as errors, checks the steering curve handoff, invalid INI reload, scoped restoration including exception unwinding, and real DX11 WARP rendering/state restoration/resize. It also renders English/Russian menu previews in `dist`. These checks cannot prove integration with the live game.

Before release, verify in single player:

- Existing `mouse` mode still works; keys rebound in game still work.
- `keyboard` mode: no button = keyboard steering + continuous mouse look; button held = mouse steering + frozen look; release = native auto-centering, including repeated grabs without a jump.
- Gas/brake remain usable in all states, simultaneous steering keys do not override a mouse grab.
- Rebind cab look to RMB, Alt and another key in game; check release transitions.
- Stationary and moving, forward/reverse, different game sensitivities/nonlinearity and enabled/disabled game auto-centering.
- Pause, focus loss, profile changes, camera changes (cab/exterior/free camera), low frame rate, menu open/apply/cancel, fullscreen and resize.
- Save failures do not apply a choice; malformed INI keeps the previous configuration; missing INI gets the default values.
- Resolve the in-game physical-key label or explicitly document its absence before the final 1.0 UI.

## Русский

Это экспериментальная ветка версии 1.0. Стабильный релиз 0.5.0 сохранён.

**F8** открывает меню на стоящем грузовике и ставит игру на паузу. Выберите левую или правую карточку и нажмите **Применить**. Стрелки и Enter также работают; F8 / Esc закрывают меню без применения нового выбора.

- **Руль — мышь**: прежняя логика. Пока удерживается игровая кнопка обзора, можно осматриваться мышью и подруливать клавишами, назначенными в игре.
- **Руль — клавиатура**: в настройках игры нужно выбрать клавиатурное руление. Мышь осматривает кабину без удержания кнопки. Удержание игровой кнопки обзора передаёт руль мыши и останавливает обзор. Отпускание возвращает штатное клавиатурное руление и автоцентрирование игры. Газ и тормоз остаются отдельными.

Меню сохраняет режим плагина в INI, но не меняет тип устройства управления в игровом профиле. Если они не совпадают, меню подсказывает выбрать соответствующий тип управления в игре. Вручную режим задаётся как `mode=mouse` или `mode=keyboard` в разделе `[steering]`. Старые скорости поворота клавиш относятся к первому режиму; мышь во втором режиме использует штатный расчёт чувствительности игры.

Назначение команды обзора читается из игры. ПКМ и Alt не зашиты в плагин. Название физической клавиши пока не извлекается: интерфейс сообщает именно об отсутствии названия, а не об отсутствии назначения.

Сборка и автоматические проверки пройдены, но игровой тест нового режима ещё не выполнен. До подтверждения обзора, автоцентрирования, переходов и меню это не готовый релиз 1.0. Для установки закройте игру полностью; сохраните текущие DLL и INI для отката.
