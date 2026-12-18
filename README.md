# Mouse & Keyboard Steering for ETS2 & ATS

Switch between steering and looking around with one button.

[![Patreon — Support My Work](https://img.shields.io/badge/Patreon-Support%20My%20Work-FF424D?style=flat&logo=patreon&logoColor=white)](https://www.patreon.com/cw/ingword)

**Steam · Windows x64 · DirectX 11 · v1.1.0**

[English](#english) · [Русский](#русский) · [Download / Скачать](https://github.com/tmshchk/ets2-cab-steering-assist/releases/latest)

## English

**New in v1.1.0 — American Truck Simulator support.** The same DLL now works in both games. Steering was tested in-game on ATS 1.62.3.2.

- American Truck Simulator **1.62.3.2** (Steam Build 27377655)
- Euro Truck Simulator 2 **1.62.4.2** (Steam Build 27379130)

### Why I made this

I play ETS2 with a keyboard and mouse, using the mouse to steer. Holding the cab-look button freezes steering, which makes junctions and roundabouts awkward: I want to check traffic and still adjust my turn. I couldn't find a solution online, and assigning extra steering keys in the game didn't solve it, so I wrote this plugin.

**Mouse & Keyboard Steering gives you two ways to share steering and cab look between the mouse and keyboard.** It changes steering and look input; throttle, brake, gears and other controls stay with the game. It needs no injector or virtual-controller driver.

### First configure the game, then the plugin

**Choose your control mode in the game first. The plugin's F8 menu does not change the game's control-device setting. Both settings must match.**

| First, in the game’s Controls | Then, in the F8 menu | Look button released | Look button held |
| --- | --- | --- | --- |
| **Keyboard + mouse steering** | **Mouse steering** | Mouse steers normally. | Mouse looks around; the game's steering keys make corrections. |
| **Keyboard** | **Keyboard steering** | Keyboard steers; mouse looks around freely. | Mouse steers; cab look is frozen. Release to return to keyboard steering and game auto-centering, if enabled. |

Assign **Steer left**, **Steer right** and the **cab-look action** inside the game. The plugin follows these actions, so RMB, Alt or another look binding can be used. Keys do not need to be entered in the INI. If A/D are already your indicators, resolve conflicting bindings in the game yourself.

In mouse-steering mode, releasing a correction key keeps the resulting steering position until further input. Opposite correction keys cancel each other. In keyboard-steering mode, the mouse takes over steering while the look button is held; keyboard steering resumes on release. Auto-centering is the game's own behavior: enable its centering option if you want the wheel to return to center.

![English steering-mode menu](docs/images/menu-en.png)

*Illustration restored with AI from a phone photograph of the in-game menu.*

### Download and install

1. Download **[ETS2-ATS-Mouse-Keyboard-Steering-v1.1.0-win64.zip](https://github.com/tmshchk/ets2-cab-steering-assist/releases/download/v1.1.0/ETS2-ATS-Mouse-Keyboard-Steering-v1.1.0-win64.zip)** from [Releases](https://github.com/tmshchk/ets2-cab-steering-assist/releases/latest). GitHub's automatic **Source code** archives are for building, not installation.
2. Completely close the game. Extract `cab_steering_assist.dll` and `cab_steering_assist.ini` into `<game folder>/bin/win_x64/plugins/`. Create `plugins` if needed. This is the game installation, not the Documents mod folder.
3. Start the game and choose **Keyboard** or **Keyboard + mouse steering** in the game's Controls settings. Assign your steering and cab-look keys in the game.
4. Return to the drive, press **F8**, select the matching card and click **Apply**.

**Updating from 0.5:** replace the DLL while the game is closed and keep your existing INI to preserve your rates. A missing `mode` setting defaults to `mouse`, keeping the previous behavior. Remove old diagnostic `steer_probe.dll` / `native_steer_probe.dll` files if you used them. Other plugins can stay installed.

### F8 menu

F8 opens settings while parked or driving and pauses the game. Camera and steering input are blocked while the menu is open. Click a card and **Apply** to save the selection; **F8 / Esc** closes without applying a pending choice. Arrow keys and Enter also work. Closing the menu releases the plugin's pause; the first mouse sample is discarded to avoid a cursor-induced jump. If the menu cannot open with a pause, a brief message explains the failure.

The menu uses Russian when the game language is Russian, and English otherwise. F8 is reserved for the plugin. Applying a card saves the plugin mode only: to change the game's control type, close the menu and change it in the game first.

### INI settings

Edit `cab_steering_assist.ini` beside the DLL. The supplied defaults are:

```ini
[steering]
enabled=1
mode=mouse
input_source=game
low_speed_rate=0.50
high_speed_rate=0.15
high_speed_kmh=60
```

| Setting | What it changes |
| --- | --- |
| `enabled` | `1` enables the steering assist; `0` disables it. |
| `mode` | `mouse` or `keyboard`; also saved by the F8 menu. Match the game's control mode. |
| `input_source` | Leave as `game` to use in-game steering assignments. |
| `low_speed_rate` | Keyboard correction rate at zero speed: `0.50` is about 2 seconds from center to full internal steering position. |
| `high_speed_rate` | Correction rate at the speed threshold and above: `0.15` is about 6.7 seconds from center to full internal position. |
| `high_speed_kmh` | Speed threshold in km/h; default `60`. |

**The three rate settings affect keyboard corrections in Mouse steering mode only.** Keyboard steering mode uses the game's own keyboard response, mouse sensitivity and centering. The plugin does not change pedals or the game's sensitivity sliders.

Rates interpolate smoothly between zero speed and the threshold. With the defaults, the rate at 30 km/h is `0.325`; reverse uses absolute speed. Higher values turn faster; lower values make finer corrections. Set both rates equal for a constant correction rate. These are fractions of the internal steering axis per second, not wheel degrees; nonlinearity and vehicle response also affect the result.

Use decimal points. Rates accept `0.01`–`3.00`, with `high_speed_rate` no greater than `low_speed_rate`. The threshold accepts `1`–`200`. Valid INI changes reload in roughly one second; invalid changes keep the last valid configuration. Defaults are fixed, not imported from the game. A missing INI is created with defaults when possible.

### Compatibility and troubleshooting

ATS 1.62.3.2 (Steam build 27377655) supports both steering modes. Confirmed in-game on **ETS2 1.62.4.2** (Steam build 27379130) and previously on **1.62.3.3**, Windows x64 / DirectX 11. The **1.62.2.1** profile has offline verification only. Supported executable SHA-256 hashes:

```text
ATS  1.62.3.2  5b464cd13bfe4a1602de1bb9fdad8ef23f2b7a371ae48e9bfcb3634f326291c0
ETS2 1.62.4.2  a94f930a4321ec4f1e984e4550b72667af50e8ae0a0cb9057c22dfa69755c485
ETS2 1.62.3.3  055ec5343d53bd427de54b06eca74937f0d348dbb0c5d71862edddcf45e2db66
ETS2 1.62.2.1  ad151f65251c575bb2517125cc8cc2008236658e2aeabe34fe5b613e253ff2c6
```

Other executable builds are rejected automatically; a game update may require a plugin update. Multiplayer compatibility has not been verified. This is an unofficial project, not affiliated with SCS Software.

If steering does not work, first check that the game control type matches the F8 card, then check in-game assignments and `cab_steering_assist.log` beside the DLL. If centering is missing in Keyboard steering mode, check the game's centering option. To uninstall, close the game and remove the DLL. The plugin does not rewrite your game profile.

[MIT license](LICENSE.txt) · [MinHook license](MINHOOK-LICENSE.txt) · [SCS SDK license](SCS-SDK-LICENSE.txt) · [Build instructions](BUILDING.md)

### ☕ Fuel the Development

My truck runs on diesel, but I run on coffee.

All my mods and plugins are free and always will be. If you enjoy my work, consider buying me a virtual coffee on Patreon.

- $1 — A Little Thank You
- $5 — Buy Me a Coffee
- $10 — Coffee & Cookies

**[Support me on Patreon](https://www.patreon.com/cw/ingword)**

No paywalls. Just coffee, code, and trucks. 🚛

---

## Русский

**Новое в v1.1.0 — поддержка American Truck Simulator.** Одна DLL теперь работает в обеих играх. Руление проверено в игре на ATS 1.62.3.2.

- American Truck Simulator **1.62.3.2** (Steam Build 27377655)
- Euro Truck Simulator 2 **1.62.4.2** (Steam Build 27379130)

### Зачем я сделал этот плагин

Я играю в ETS2 с клавиатуры и мыши: мышью поворачиваю руль. Когда зажимаю кнопку обзора из кабины, руление блокируется. На перекрёстках и кольцевом движении это неудобно: хочется посмотреть по сторонам и при этом продолжать корректировать поворот. Готового решения я не нашёл, а назначение дополнительных клавиш руления в самой игре не помогло. Поэтому написал этот плагин.

**В Mouse & Keyboard Steering есть два способа разделить руление и обзор между мышью и клавиатурой.** Плагин меняет обработку руля и обзора; газ, тормоз, передачи и остальные действия остаются за игрой. Инжектор и виртуальный контроллер не нужны.

### Сначала настройте игру, затем плагин

**Первым делом выберите тип управления в настройках игры. Меню плагина по F8 не переключает игровое устройство управления. Настройка игры и выбранная карточка должны совпадать.**

| Сначала в настройках игры | Затем в меню F8 | Кнопка обзора отпущена | Кнопка обзора зажата |
| --- | --- | --- | --- |
| **Клавиатура + мышь для руления** | **Руль — мышь** | Мышь управляет рулём. | Мышь осматривает кабину, а назначенные в игре клавиши позволяют подруливать. |
| **Клавиатура** | **Руль — клавиатура** | Клавиатура управляет рулём, мышь свободно осматривает кабину. | Мышь управляет рулём, обзор зафиксирован. После отпускания возвращаются клавиатурное руление и штатное автоцентрирование, если оно включено. |

Клавиши **«Поворот налево»**, **«Поворот направо»** и **обзор из кабины** назначаются внутри игры. Плагин читает игровые команды: обзор может быть на ПКМ, Alt или другой кнопке. Вводить названия клавиш в INI не нужно. Если A/D уже отвечают за поворотники, конфликт назначений нужно устранить в игре самостоятельно.

В режиме «Руль — мышь» отпускание клавиши коррекции сохраняет получившееся положение руля до следующего ввода. Две противоположные клавиши взаимно отменяют коррекцию. В режиме «Руль — клавиатура» удержание кнопки обзора передаёт руль мыши; отпускание возвращает его клавиатуре. **Возврат руля в центр выполняет сама игра — для этого включите её настройку центрирования.**

![Меню выбора режима на русском](docs/images/menu-ru.png)

*Иллюстрация восстановлена с помощью ИИ из фотографии игрового меню, снятой на телефон.*

### Скачать и установить

1. Скачайте **[ETS2-ATS-Mouse-Keyboard-Steering-v1.1.0-win64.zip](https://github.com/tmshchk/ets2-cab-steering-assist/releases/download/v1.1.0/ETS2-ATS-Mouse-Keyboard-Steering-v1.1.0-win64.zip)** из [релизов](https://github.com/tmshchk/ets2-cab-steering-assist/releases/latest). Автоматические архивы GitHub **Source code** содержат исходники, а не готовую DLL.
2. Полностью закройте игру. Распакуйте `cab_steering_assist.dll` и `cab_steering_assist.ini` в `<папка установки игры>/bin/win_x64/plugins/`. Если папки `plugins` нет, создайте её. Это папка установленной игры, а не каталог модов в «Документах».
3. Запустите игру и выберите в настройках игры **«Клавиатура»** или **«Клавиатура + мышь для руления»**. Там же назначьте клавиши руления и обзора.
4. Вернитесь в поездку, нажмите **F8**, выберите соответствующую карточку и нажмите **«Применить»**.

**Обновление с 0.5:** замените DLL при закрытой игре, а свой INI сохраните — так останутся ваши скорости подруливания. Если `mode` отсутствует, используется `mouse`: прежнее поведение сохраняется. Если вы пользовались диагностическими версиями, удалите старые `steer_probe.dll` / `native_steer_probe.dll`. Остальные плагины удалять не нужно.

### Меню по F8

F8 открывает настройки на стоянке и на ходу, ставя игру на паузу. Пока меню открыто, камера и руль не получают ввод. Выберите карточку и нажмите **«Применить»**, чтобы сохранить режим. **F8 / Esc** закрывают меню без применения нового выбора. Также работают стрелки и Enter. После закрытия снимается пауза плагина; первый мышиный отсчёт пропускается, чтобы движение курсора не вызвало рывок. Если меню не удастся открыть с паузой, появится краткое сообщение.

При русском языке игры меню тоже русское, при остальных — английское. F8 зарезервирована плагином. Кнопка «Применить» сохраняет только режим плагина: для смены типа управления сначала измените его в самой игре.

### Настройки INI

Файл `cab_steering_assist.ini` лежит рядом с DLL. Стартовые значения:

```ini
[steering]
enabled=1
mode=mouse
input_source=game
low_speed_rate=0.50
high_speed_rate=0.15
high_speed_kmh=60
```

| Параметр | На что влияет |
| --- | --- |
| `enabled` | `1` включает помощь в рулении, `0` отключает. |
| `mode` | `mouse` или `keyboard`; также сохраняется через меню F8. Должен соответствовать настройке игры. |
| `input_source` | Оставьте `game`, чтобы использовать игровые назначения клавиш. |
| `low_speed_rate` | Скорость подруливания клавишами при нулевой скорости: `0.50` — примерно 2 секунды от центра до крайнего внутреннего положения руля. |
| `high_speed_rate` | Скорость коррекции при достижении порога и выше: `0.15` — примерно 6,7 секунды от центра до крайнего внутреннего положения. |
| `high_speed_kmh` | Порог скорости в км/ч; по умолчанию `60`. |

**Три параметра скорости относятся только к подруливанию клавишами в режиме «Руль — мышь».** Режим «Руль — клавиатура» использует штатный отклик клавиатуры, чувствительность мыши и центрирование игры. Плагин не меняет педали и игровые ползунки чувствительности.

Между нулевой скоростью и порогом скорость коррекции меняется плавно. Со стандартными значениями на 30 км/ч она равна `0.325`; задний ход учитывается по модулю скорости. Чем больше значение, тем быстрее поворачивается руль. Одинаковые значения обоих параметров дают постоянную скорость подруливания. Это доли внутренней оси за секунду, а не градусы поворота; на результат также влияют нелинейность и реакция грузовика.

В числах используйте точку. Скорости принимают значения `0.01`–`3.00`, причём `high_speed_rate` не должна превышать `low_speed_rate`. Порог — `1`–`200`. Корректные изменения INI подхватываются примерно за секунду; при ошибке остаётся последняя рабочая конфигурация. Стартовые значения фиксированы и не копируются из игры. При отсутствии INI плагин по возможности создаёт его со стандартными значениями.

### Совместимость и решение проблем

В ATS 1.62.3.2 (Steam Build 27377655) доступны оба режима руления. Работа подтверждена в игре на **ETS2 1.62.4.2** (Steam Build 27379130) и ранее на **1.62.3.3**, Windows x64 / DirectX 11. Профиль **1.62.2.1** проверен только офлайн. Поддерживаемые SHA-256 игрового EXE:

```text
ATS  1.62.3.2  5b464cd13bfe4a1602de1bb9fdad8ef23f2b7a371ae48e9bfcb3634f326291c0
ETS2 1.62.4.2  a94f930a4321ec4f1e984e4550b72667af50e8ae0a0cb9057c22dfa69755c485
ETS2 1.62.3.3  055ec5343d53bd427de54b06eca74937f0d348dbb0c5d71862edddcf45e2db66
ETS2 1.62.2.1  ad151f65251c575bb2517125cc8cc2008236658e2aeabe34fe5b613e253ff2c6
```

Другие сборки EXE автоматически отклоняются; после обновления игры может потребоваться обновление плагина. Совместимость с мультиплеером не проверена. Это неофициальный проект, не связанный с SCS Software.

Если руление не работает, сначала сверьте тип управления в игре с карточкой F8, затем игровые назначения и `cab_steering_assist.log` рядом с DLL. Если в клавиатурном режиме руль не возвращается в центр, проверьте настройку центрирования в игре. Для удаления закройте игру и удалите DLL. Плагин не переписывает игровой профиль.

[Лицензия MIT](LICENSE.txt) · [Лицензия MinHook](MINHOOK-LICENSE.txt) · [Лицензия SCS SDK](SCS-SDK-LICENSE.txt) · [Сборка из исходников](BUILDING.ru.md)

### ☕ Топливо для разработки

Мой грузовик работает на дизеле, а я — на кофе.

Все мои моды и плагины бесплатны и всегда такими останутся. Если вам нравится моя работа, можно угостить меня виртуальным кофе на Patreon. Это исключительно добровольная финансовая поддержка автора.

- $1 — Небольшое спасибо
- $5 — Угостить кофе
- $10 — Кофе с печеньем

**[Поддержать автора на Patreon](https://www.patreon.com/cw/ingword)**

Никаких платных барьеров. Только кофе, код и грузовики. 🚛
