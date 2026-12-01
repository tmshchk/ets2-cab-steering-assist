# Version 1.0 development / Разработка версии 1.0

This branch is experimental. Version 0.5.0 remains the stable release. Do not publish 1.0 until the in-game checks below pass.

## English

Two modes are selected with F8, then **Apply**, or with `[steering] mode=mouse|keyboard` in the INI. F8 opens the menu during a drive, including while moving; the menu acquires its own pause reference and releases only that reference when closed. Camera and steering input are frozen while the menu is open. The first resumed mouse sample is discarded to avoid a cursor-induced jump. If pause/menu initialization fails, a five-second non-blocking notice explains the failure. F8 / Esc cancels an unapplied choice. Arrow keys select a card and Enter applies it. F8 is reserved for this plugin while it is loaded.

- `mouse` (default): existing mouse steering with keyboard corrections while the game's `camrotate` action is held. Keyboard assignments come from the game as in 0.5.
- `keyboard` (experimental): select **keyboard steering** in the game's Controls settings. Mouse looks around normally. Hold the game's `camrotate` action to take the wheel with the mouse. Release it to return to native keyboard steering and the game's own auto-centering behavior. Pedals are not switched. Keyboard steering is excluded during the mouse grab.

The menu saves the plugin mode; it does not rewrite the game's control-device configuration. Selecting a mismatched mode shows a message asking you to select the matching control mode in game settings. The existing INI keyboard correction rates apply to `mouse` mode; mouse sensitivity in the new mode uses the game's own mouse calculation.

The action is read live from the game and is not hardcoded to RMB or Alt. The menu deliberately omits the physical key label; bindings remain configured inside the game.

Implementation: a second verified hook handles interior camera look input. During a valid mouse grab it skips this look-input routine. The steering hook temporarily calls the game's mouse integrator, with its look pointer disabled and relative/digital steering turned off **only for that call**. A stack guard restores all borrowed flags and pointers. On entry the mouse accumulator is seeded from the current steering state using the inverse of the live steering curve; the entry-frame mouse delta is discarded. On release the original keyboard path runs unchanged. The user has confirmed in-game keyboard/mouse switching and return to center with the game auto-centering option enabled. The revised menu input capture and opening while moving still require an in-game check.

Only ETS2 1.62.3.3 with the existing supported executable SHA256 is accepted. DLL/INI installation requires the game to be fully closed. Back up the installed DLL and INI first. This branch is not a new published release.

### Validation

Automated: `./build.ps1 -UiChecks` builds with warnings as errors, checks the steering curve handoff, invalid INI reload, scoped restoration including exception unwinding, native hook input blocking while the menu is open, discarding the first resumed mouse delta, and real DX11 WARP rendering/state restoration/resize including non-dimming notices. It also renders English/Russian menu previews in `dist`. These checks cannot prove integration with the live game.

Before release, verify in single player:

- Existing `mouse` mode still works; keys rebound in game still work.
- `keyboard` mode: no button = keyboard steering + continuous mouse look; button held = mouse steering + frozen look; release = native auto-centering, including repeated grabs without a jump.
- Gas/brake remain usable in all states, simultaneous steering keys do not override a mouse grab.
- Rebind cab look to RMB, Alt and another key in game; check release transitions.
- Stationary and moving, forward/reverse, different game sensitivities/nonlinearity and enabled/disabled game auto-centering.
- Pause, focus loss, profile changes, camera changes (cab/exterior/free camera), low frame rate, menu open/apply/cancel, fullscreen and resize.
- Save failures do not apply a choice; malformed INI keeps the previous configuration; missing INI gets the default values.

## Русский

Это экспериментальная ветка версии 1.0. Стабильный релиз 0.5.0 сохранён.

**F8** открывает меню во время поездки, в том числе на ходу, и ставит игру на паузу. Пока меню открыто, камера и руль не получают ввод мыши. Закрытие меню снимает только собственную паузу плагина. Если открыть меню с паузой не удастся, появится сообщение на пять секунд; оно не блокирует управление и не затемняет игру. Выберите левую или правую карточку и нажмите **Применить**. Стрелки и Enter также работают; F8 / Esc закрывают меню без применения нового выбора.

- **Руль — мышь**: прежняя логика. Пока удерживается игровая кнопка обзора, можно осматриваться мышью и подруливать клавишами, назначенными в игре.
- **Руль — клавиатура**: в настройках игры нужно выбрать клавиатурное руление. Мышь осматривает кабину без удержания кнопки. Удержание игровой кнопки обзора передаёт руль мыши и останавливает обзор. Отпускание возвращает штатное клавиатурное руление и автоцентрирование игры. Газ и тормоз остаются отдельными.

Меню сохраняет режим плагина в INI, но не меняет тип устройства управления в игровом профиле. Если они не совпадают, меню подсказывает выбрать соответствующий тип управления в игре. Вручную режим задаётся как `mode=mouse` или `mode=keyboard` в разделе `[steering]`. Старые скорости поворота клавиш относятся к первому режиму; мышь во втором режиме использует штатный расчёт чувствительности игры.

Назначение команды обзора читается из игры. ПКМ и Alt не зашиты в плагин. Название физической клавиши в меню не показывается — по согласованному решению интерфейс не содержит этой строки.

Пользователь подтвердил работу нового режима в игре: при удержании кнопки рулит мышь, после отпускания руль возвращается в центр при включённом штатном автоцентрировании. Сборка, проверки блокировки ввода и DX11 пройдены. Обновлённое меню и открытие на ходу ещё требуют игровой проверки; это пока не финальный релиз 1.0. Для установки закройте игру полностью; сохраните текущие DLL и INI для отката.
