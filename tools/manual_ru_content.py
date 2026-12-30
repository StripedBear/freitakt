# FREITAKT: the text of the Russian user manual (HTML fragments), built by tools/make_manual_html.py.
# Markers: {{PANEL}} the panel schematic; {{shot:FILE|caption}} a screenshot; {{screen:FILE|caption}} ... {{/screen}}
# a screenshot with its description at the right. FILE is relative to build/ui_shots.
# Every combo here was checked against firmware/src at f148566 (ui_input.c, ui.c, ui_tools.c, cue.c, seq.c, ...).

CONTENT = r'''
<h2 id="intro">1. Коротко о FREITAKT</h2>

<p><b>FREITAKT</b> — облегчённая версия прошивки Hortator/Felucca для грувбокса <b>M-VAVE FM-1</b>.
Она превращает FM-1 в драм-машину в духе Elektron Model:Cycles: <b>6 треков</b>, у каждого своя
<b>машина</b> (модель звука), свои фильтр, инсерт-эффект, посылы, LFO и арпеджиатор/ретриггер. Секвенсор хранит
<b>4 паттерна (A–D) × 8 вариаций</b>. У каждого трека своя длина (до 64 шагов) и свой шаг сетки, включая
FIT-деления для полиритмов. Ещё есть общая длина Master Length, цепочки паттернов,
<b>parameter lock</b>-и и <b>machine lock</b>-и на шагах, live-запись, MIDI OUT, режим MIDI-клавиатуры и Bluetooth MIDI.</p>

<p>Названия «форм» в этом руководстве взяты из Model:Cycles: <b>паттерн</b> (A–D), <b>вариация</b> (1–8),
<b>трек</b> (T1–T6), <b>шаг</b>, <b>parameter lock</b> (значение ручки на одном шаге),
<b>machine lock</b> (другая машина на одном шаге). Надписи экрана приводятся как есть, моноширинным шрифтом:
<code>LEN</code>, <code>CLEAR T1</code>.</p>

<div class="note"><b>Обозначения.</b> <kbd>SEQ</kbd> — кнопка, <kbd class="k">KNOB 1</kbd> — ручка или клавиша.
«<kbd>SAVE</kbd> + <kbd>REC</kbd>» значит «держать SAVE и нажать REC».
«Белая 1–16» — белые клавиши слева направо (F3 … G5), «чёрная 1–11» — чёрные слева направо (F#3 … F#5).
«Тап» — короткое нажатие, «удержание» — нажать и держать (время указано, где оно важно).</div>

<h3 id="panel">Карта панели</h3>
{{PANEL}}
<p>Схема упрощена: расположение примерное, надписи как на панели FM-1.</p>

<table>
<thead><tr><th>Орган</th><th>Что делает</th></tr></thead>
<tbody>
<tr><td><kbd class="k">MASTER</kbd></td><td>Громкость (динамик, наушники). Аналоговая ручка, прошивка её не читает.</td></tr>
<tr><td><kbd class="k">SELECT</kbd> (энкодер)</td><td>Листает страницы текущего раздела вперёд/назад, на краях останавливается.
На TRACKS задаёт темп. В меню, в карусели SAVE и в списке пресетов прокручивает пункты.</td></tr>
<tr><td><kbd class="k">ALGORITHM</kbd> (энкодер)</td><td>При включённом KEYS (SEL горит) выбирает трек T1–T6 на любой странице. При выключенном KEYS — <b>NOTE</b> выбранного трека, как ручка NOTE на SOUND 1: с удержанными шагами задаёт их ноты, без них — ноту трека (её получают новые шаги). Всплывающее окно показывает <code>NOTE C#4</code> / <code>STEP 5 NOTE C#4</code>, <kbd>OCT-</kbd> отменяет. Трек всегда выбирается через <kbd>SEL</kbd> + чёрная 1–6. В MIDI LEARN — NEXT / PREV TRACK.</td></tr>
<tr><td><kbd class="k">PRESETS</kbd> (энкодер)</td><td>Каждый щелчок загружает в выбранный трек следующий или предыдущий пресет; вместо страницы на весь экран появляется список пресетов, страница возвращается через 1,5 с после последнего щелчка.</td></tr>
<tr><td><kbd class="k">KNOB 1–4</kbd></td><td>Четыре строки текущей страницы, сверху вниз.</td></tr>
<tr><td><kbd>HOME</kbd></td><td>Тап: экран HOME ⇄ TRACKS (с любой другой страницы — тот из них, что был последним). Удержание 0,7 с: меню устройства.</td></tr>
<tr><td><kbd>EDIT</kbd></td><td>Звук выбранного трека: страницы SOUND (у ARP своя кнопка). Срабатывает на нажатии. Удержание 0,4 с: список пресетов.</td></tr>
<tr><td><kbd>FX</kbd></td><td>Тап: страницы фильтра, посылов, инсерта и компрессора. Удержание 0,4 с: PERFORM.</td></tr>
<tr><td><kbd>LFO</kbd></td><td>Страницы LFO и его назначений (DEST).</td></tr>
<tr><td><kbd>SEQ</kbd></td><td>Страница PATTERN (LEN / DIV / SWG / MLEN). Удержание + чёрная 1–6: mute.</td></tr>
<tr><td><kbd>GLO</kbd></td><td>Тап: глобальные страницы (MIDI OUT, дилей, реверб, хорус). Удержание + клавиши: смена паттерна или вариации, цепочка.</td></tr>
<tr><td><kbd>SAVE</kbd></td><td>Тап: карусель PROJECT / TOOLS / COPY. Удержание: карта переключения паттернов и вариаций; копирование трека.</td></tr>
<tr><td><kbd>ENV</kbd></td><td>Страница огибающих выбранного трека: ATTACK / DECAY машины (у SAMPL — ATK DECAY SUS REL) и FDEC — спад огибающей фильтра (см. <a href="#env">ENV</a>). Повторное нажатие — следующая страница ENV, если есть.</td></tr>
<tr><td><kbd>SEL</kbd></td><td>Тап: KEYS (горит: клавиатура играет трек по нотам) ⇄ STEPS (не горит: белые клавиши — шаги выбранного трека на любой странице). Удержание + чёрная 1–6: выбор трека.</td></tr>
<tr><td><kbd>ARP</kbd></td><td>Короткое нажатие (на отпускании, без клавиш, ручек и других кнопок): страница ARP 1 выбранного трека; ещё раз — ARP 2 (у барабанов её нет, остаётся ARP 1). Пока открыта страница ARP, светодиод ARP горит. + чёрная 1–6 — solo, + F#5 — режим solo; при включённом KEYS (горит SEL) + белая клавиша — живой ретриггер её ноты (такое нажатие страницу не открывает).</td></tr>
<tr><td><kbd>PLAY</kbd> / <kbd>REC</kbd></td><td>Старт/стоп. REC: запись (см. раздел 6); удержание 0,4 с — FILL.</td></tr>
<tr><td><kbd>OCT-</kbd> / <kbd>OCT+</kbd></td><td>Зависят от экрана: банк шагов (на PATTERN и TRACKS), октава, «назад/да», отмена правки (см. раздел 3).</td></tr>
<tr><td>Белые 1–16</td><td>При выключенном KEYS — шаги выбранного трека (16 шагов показанного банка) на любой странице.</td></tr>
<tr><td>Чёрные 1–11</td><td>В комбинациях: 1–6 — треки, 1–8 — вариации. На PERFORM: эффекты.</td></tr>
</tbody></table>

<h3 id="splash">Заставка и стартовый экран</h3>
{{screen:fixes/splash_3_name.png|Заставка}}
<p>После включения около 3 с показывается заставка <code>FREITAKT</code> с подписью
<code>FORM FOLGT FUNCTION</code>. Любая клавиша, кнопка или ручка пропускает её и больше ничего не делает.</p>
<p>Затем загружается последний сохранённый паттерн, транспорт остановлен, на экране TRACKS.
Если паттерн загрузить не удалось, появляется вопрос <code>LOAD FAILED: SLOT A</code> / <code>START NEW PROJECT?</code>:
<kbd>OCT+</kbd> — да, <kbd>OCT-</kbd> — нет.</p>
<p>Если при включении держать <kbd>SEQ</kbd>, прошивка стартует в безопасном режиме (см. <a href="#safety">раздел 8</a>).</p>
{{/screen}}

<h2 id="quick">2. Быстрый старт</h2>
<ol>
<li><b>Включите</b> FM-1. После заставки откроется экран TRACKS со списком из шести треков.</li>
<li><b>Выберите трек</b>: <kbd>SEL</kbd> + чёрная 1–6, или <kbd class="k">ALGORITHM</kbd> при включённом KEYS,
или на TRACKS повернуть <kbd class="k">KNOB 1</kbd>. Выбранный трек помечен <code>&gt;</code>.</li>
<li><b>Поставьте шаги.</b> Нажмите <kbd>SEQ</kbd>, откроется страница PATTERN. Белые клавиши — 16 шагов выбранного трека:
тап включает или выключает шаг. Длинным треком (LEN &gt; 16) управляют банки: <kbd>OCT+</kbd> / <kbd>OCT-</kbd>.
То же можно делать прямо на TRACKS, пока ни один трек не взведён на запись.</li>
<li><b>Запустите</b>: <kbd>PLAY</kbd>. Повторное нажатие останавливает.</li>
<li><b>Смените машину.</b> <kbd>EDIT</kbd> открывает первую страницу звука, <kbd class="k">KNOB 1</kbd> (<code>MODEL</code>) выбирает машину,
<kbd class="k">KNOB 2</kbd> — NOTE трека, <kbd class="k">KNOB 3</kbd> — PITCH; DECAY — на странице <kbd>ENV</kbd>. Быстрее: крутите <kbd class="k">PRESETS</kbd>, каждый щелчок — новый пресет.</li>
<li><b>Настройте шаг.</b> Вернитесь на <kbd>SEQ</kbd>, держите белую клавишу шага и крутите ручки:
<kbd class="k">KNOB 1</kbd> PROB (вероятность или условие), <kbd class="k">KNOB 2</kbd> RATCH (рэтчет 1–4),
<kbd class="k">KNOB 3</kbd> SLIDE (скольжение локов), <kbd class="k">KNOB 4</kbd> NUDGE (сдвиг во времени).
Акцент также ставится через <kbd>OCT+</kbd> + шаг. Ноту шага задаёт <kbd class="k">ALGORITHM</kbd> (KEYS выключен).</li>
<li><b>Темп и свинг.</b> <kbd>HOME</kbd> переключает на экран HOME: <kbd class="k">KNOB 1</kbd> — BPM, <kbd class="k">KNOB 2</kbd> — общий свинг.</li>
<li><b>Сохраните.</b> Остановите воспроизведение, тапните <kbd>SAVE</kbd> (страница <code>PROJECT 1/3</code>),
выберите букву паттерна <kbd class="k">KNOB 1</kbd> и поверните <kbd class="k">KNOB 4</kbd> два щелчка подряд
(первый показывает <code>AGAIN: SAVE</code>).</li>
</ol>
<div class="warn"><b>Автосохранения нет.</b> Правки живут в памяти до <kbd>SAVE</kbd>. После выключения
загрузится последняя сохранённая версия. Во время воспроизведения сохранить нельзя: <code>STOP TO SAVE</code>.</div>

<h2 id="screens">3. Экраны</h2>

<h3 id="rules">Общие правила</h3>
<ul>
<li><b>Страницы-списки.</b> Почти все экраны состоят из четырёх строк <code>ИМЯ значение</code>, по одной на ручку
<kbd class="k">KNOB 1–4</kbd> сверху вниз. Заголовка и номера страницы на экране нет: страницу узнают по строкам.
Номера в этом руководстве («FILTER 1») нужны только для ориентира.</li>
<li><b>Навигация.</b> Повторное нажатие кнопки раздела открывает следующую страницу по кругу.
<kbd class="k">SELECT</kbd> листает вперёд/назад без зацикливания. При возврате в раздел открывается страница, которая была в нём последней.
<kbd>EDIT</kbd> и <kbd>LFO</kbd> срабатывают на нажатии, <kbd>FX</kbd>, <kbd>GLO</kbd>, <kbd>SAVE</kbd> и <kbd>SEQ</kbd> — на отпускании
(так их можно держать для комбинаций).</li>
<li><b>Всплывающее окно ручки.</b> При повороте ручки весь экран показывает имя параметра и крупное значение
(значение лока и ноты удержанного шага — инверсно). Окно закрывается через 1,5 с после последнего поворота.
Пока оно открыто, <kbd>OCT-</kbd> — <b>отмена</b>: параметр возвращается к значению до начала поворотов (у NOTE — ноты всех удержанных шагов). Если в течение 5 с снова крутить ту же ручку, это продолжение тех же поворотов: отмена вернёт значение, которое было до первого.</li>
<li><b>Белые клавиши</b> при выключенном KEYS (SEL не горит) — шаги выбранного трека на любой странице: HOME, TRACKS (пока ничего
не взведено), EDIT, FX, LFO, GLO, SAVE. Тап включает шаг, удержание шага + ручка ставит лок (на PATTERN и TRACKS — PROB / RATCH / ACC / NUDGE),
работает копирование шагов. Свои клавиши остаются у меню, NAME, списка пресетов (клавиши играют), PERFORM, комбинаций с удержанной кнопкой,
TRACKS со взведённым треком (клавиши пишут удары) и COMP (переключатели DUCK).</li>
<li><b>Банк на клавишах.</b> На PATTERN и TRACKS банк выбирают <kbd>OCT-</kbd>/<kbd>OCT+</kbd>. Выбранный банк остаётся на всех страницах,
и во время игры тоже (в верхней строке <code>BANK n</code>), поэтому лок на SOUND ставится на шаг этого банка. <kbd>OCT+</kbd> на последнем банке
возвращает режим следования: во время игры клавиши показывают банк, где сейчас курсор выбранного трека; пока удержан шаг, банк не меняется.
На остальных страницах <kbd>OCT-</kbd>/<kbd>OCT+</kbd> сохраняют свои функции (отмена в окне ручки, RATE MODE на LFO).</li>
<li><b>Верхняя строка</b> (на страницах-списках): справа батарея.
Слева значок записи: полный — выбранный трек взведён, кольцо — взведён другой трек.
Дальше текст: строка MIDI LEARN, карта переключения <code>CUE A1*</code>, <code>FILL</code> или <code>LOCK STEP n</code>.</li>
</ul>

{{shot:popup.png|Всплывающее окно ручки}}

<h3 id="home">HOME</h3>
{{screen:00_home.png|HOME}}
<p><b>Как открыть:</b> тап <kbd>HOME</kbd>. Если открыт TRACKS — ещё один тап <kbd>HOME</kbd>.</p>
<p>Минимальный экран для игры: вверху загрузка процессора <code>CPU</code> и батарея, крупно темп <code>BPM 120</code>
и строка состояния <code>P1 V2 T6 L1</code>:</p>
<ul>
<li><code>P</code> — паттерн (1–4 = A–D; <code>P-</code> — ничего не загружено);</li>
<li><code>V</code> — вариация;</li>
<li><code>T</code> — выбранный трек;</li>
<li><code>L</code> — банк шагов на клавишах.</li>
</ul>
<p>Пока играет цепочка, ниже выводится строка <code>CH A1 B3 …</code> (до 6 звеньев): текущее звено инверсно, следующее подчёркнуто.</p>
<p>При внешнем клоке вместо <code>BPM</code> показывается источник и измеренный темп: <code>USB 120</code>, <code>TRS 98</code>.</p>
<table><thead><tr><th>Орган</th><th>Действие</th></tr></thead><tbody>
<tr><td><kbd class="k">KNOB 1</kbd></td><td>BPM 40–240. При внешнем клоке показывает <code>CLK USB</code> и т. п., темп не меняется.</td></tr>
<tr><td><kbd class="k">KNOB 2</kbd></td><td>Общий SWING 0–100 % (видно только во всплывающем окне).</td></tr>
<tr><td><kbd class="k">KNOB 3/4</kbd>, <kbd class="k">SELECT</kbd></td><td>Ничего.</td></tr>
<tr><td>Белые 1–6</td><td>Выбрать и проиграть трек 1–6.</td></tr>
</tbody></table>
{{/screen}}
<div class="shots">{{shot:popup_home_bpm.png|HOME: поворот KNOB 1}}{{shot:home_clk_usb.png|HOME при клоке по USB}}</div>
<p>В режиме MIDI-клавиатуры строка состояния HOME меняется на <code>MIDI KBD CH1 OCT+1</code> (см. <a href="#midikbd">раздел 6</a>).</p>

<h3 id="tracks">TRACKS (микшер)</h3>
{{screen:24_tracks.png|TRACKS}}
<p><b>Как открыть:</b> тап <kbd>HOME</kbd> на экране HOME. Этот экран открывается после включения.</p>
<p>Шесть строк, по одной на трек: номер, отметка записи (квадрат: залитый, пока играет; контур, пока стоит),
машина и справа мелко имя пресета (<code>*</code> — пресет изменён). Выбранный трек отмечен <code>&gt;</code>.
Заглушённый трек (MUTE, LEVEL 0 или solo другого трека) показан инверсно.</p>
<table><thead><tr><th>Орган</th><th>Действие</th></tr></thead><tbody>
<tr><td><kbd class="k">KNOB 1</kbd></td><td>Выбор трека.</td></tr>
<tr><td><kbd class="k">KNOB 2</kbd></td><td>LEVEL трека. Первый поворот на заглушённом треке только снимает mute.</td></tr>
<tr><td><kbd class="k">KNOB 3</kbd></td><td>LEN трека (шаги).</td></tr>
<tr><td><kbd class="k">KNOB 4</kbd></td><td>PAN.</td></tr>
<tr><td><kbd class="k">SELECT</kbd></td><td>Темп (BPM) с ускорением.</td></tr>
<tr><td>Белые 1–16</td><td>Шаги выбранного трека, пока ни один трек не взведён на запись.</td></tr>
<tr><td><kbd>OCT-</kbd> / <kbd>OCT+</kbd></td><td>Предыдущий / следующий банк шагов (если ни один трек не взведён).</td></tr>
<tr><td><kbd>REC</kbd> (тап)</td><td>Взвести / снять запись выбранного трека.</td></tr>
</tbody></table>
{{/screen}}
{{shot:tracks_muted.png|TRACKS: T3 заглушён, выбран T2}}

<h3 id="sound">EDIT: страницы SOUND</h3>
<div class="shots">{{shot:01_sound.png|SOUND 1 (K909)}}{{shot:02_sound_2.png|SOUND 2}}{{shot:03_sound_3.png|SOUND 3}}{{shot:93_sound_kboom.png|SOUND 1 машины BOOM}}</div>
<p><b>Как открыть:</b> <kbd>EDIT</kbd>; повторные нажатия листают страницы SOUND (страниц ARP в этом цикле нет). Удержание <kbd>EDIT</kbd> 0,4 с открывает список пресетов.</p>
<p>Вверху нарисована форма удара трека. Страницы — список параметров по четыре на страницу:
<code>MODEL</code>, <code>NOTE</code>, ручки машины (первая — <code>PITCH</code>; ручки огибающей — DECAY, ATTACK — живут на странице ENV), затем
<code>LVL</code> (громкость), <code>PAN</code>, <code>MNOTE</code> (MIDI-нота трека, раньше называлась NOTE), <code>CHOKE</code> (группа глушения OFF/1–4)
и <code>PRIO</code> (приоритет голоса HIGH/LOW). Число страниц зависит от машины; у SAMPL их пять
(5: PLAY CUT LOOP).</p>
<h3 id="env">ENV: страница огибающих</h3>
<div class="shots">{{shot:env/c808.png|ENV (ударная)}}{{shot:env/sampl_1.png|ENV 1 (SAMPL)}}{{shot:env/sampl_2.png|ENV 2 (SAMPL)}}{{shot:env/chord.png|ENV (CHORD)}}</div>
<p><b>Как открыть:</b> <kbd>ENV</kbd>; повторное нажатие — следующая страница ENV, если она есть (светодиод ENV горит).
Ручки огибающей выбранного трека собраны в один список (тот же попап ручки, локи, MOTION и MIDI LEARN; звук не изменился, переехали только ручки):</p>
<table><thead><tr><th>Машина</th><th>ENV 1</th><th>ENV 2</th></tr></thead><tbody>
<tr><td>ударные, FM, TRX, ACID</td><td><code>DECAY</code>, <code>FDEC</code></td><td>—</td></tr>
<tr><td>SAMPL</td><td><code>ATK</code>, <code>DECAY</code>, <code>SUS</code>, <code>REL</code></td><td><code>FDEC</code></td></tr>
<tr><td>CHORD</td><td><code>ATTACK</code>, <code>DECAY</code>, <code>FDEC</code></td><td>—</td></tr>
</tbody></table>
<p><code>FDEC</code> — спад огибающей фильтра (5 мс – 2 с, по умолчанию 40 ≈ 32 мс), которой ручка ENV на странице FILTER сдвигает срез.
Если сменить машину, стоя на ENV 2, а у новой второй страницы нет, экран вернётся на ENV 1.</p>
<p><code>NOTE</code> (<kbd class="k">KNOB 2</kbd> на SOUND 1) показывается названием ноты (<code>C#4</code>, от C-1 до G9).
Без удержанных шагов это нота трека: её получает каждый новый включённый шаг, у всех машин, и у ударных (они играют её
с транспонированием от C4). С удержанными шагами (KEYS выключен, любая страница) ручка пишет ноту во все удержанные шаги сразу. Нота трека
ставится и клавишей в режиме KEYS; после LOAD и очистки паттерна — снова C4. Это не звуковая ручка: без локов, motion, пресетов и MIDI LEARN.</p>
<p><code>NLEN</code> (длина ноты; <kbd class="k">KNOB 3</kbd> на SOUND 1 у ACID, SAMPL и CHORD — там порядок MODEL, NOTE, NLEN, PITCH;
у ударных гейта нет, и ручки там нет) — сколько держится нота удара, в шагах трека (с его DIV, FIT и свингом, как LEN в Model:Cycles):
<code>1 2 3 4 6 8 12 16 24 32 48 64</code> или <code>INF</code> (до следующего удара трека или STOP). 1 (по умолчанию) — как было раньше.
ACID держит ноту через следующие шаги и закрывает её по GATE в последнем; SAMPL (с SUS больше 0) и CHORD держат уровень SUS, затем REL / DECAY.
Новый удар трека обрывает ноту. SLIDE и TIE у ACID работают как раньше; ролл (ARP / RTRG) и шаг с RATCH играют свои короткие удары.
Ставится parameter lock на шаг (зажать шаг и крутить ручку), пишется в motion, доступна MIDI LEARN, уходит в MIDI OUT (время Note Off), сохраняется в проекте.</p>
<p><code>MODEL</code> показывает машину и имя пресета. Поворот <kbd class="k">KNOB 1</kbd> перебирает 46 машин по кругу:</p>
<p class="mono">BDTRX SDTRX TMTRX CGTRX CPTRX RSTRX CBTRX CHTRX OHTRX CYTRX SHTRX CLTRX B2TRX ·
BDEFM SDEFM TMEFM CPEFM RSEFM CBEFM HHEFM CYEFM · BOOM PUNCH SNAP CRACK METAL HISS SKIN FM ACID CHORD SAMPL ·
K808 K909 S808 S909 C808 C909 HATC HATO CYMB COWB TOM CONGA RIM CLAVE</p>
<p>У всех машин первые ручки — <code>PITCH</code> (строй машины, −24…+24 полутона, показывается со знаком; раньше TUNE) и <code>DECAY</code>. Белые 1–6 выбирают трек.
С удержанным шагом (KEYS выключен) ручки ставят parameter lock, а <code>MODEL</code> — machine lock (см. <a href="#locks">раздел 4</a>).</p>
<p><b>CHORD</b> — полифоническая машина аккордов (как CHORD в Elektron Model:Cycles): до четырёх осцилляторов играют аккорд
от ноты (PITCH + NOTE шага, клавиша KEYS или MIDI-нота; C4 — корень при PITCH 0). Ручки по порядку: <code>PITCH</code>, <code>CHORD</code>,
<code>INV</code>, <code>DECAY</code>, <code>WAVE</code>, <code>TONE</code>, <code>ATTACK</code>, <code>DETUNE</code> (на SOUND 1 — MODEL, NOTE, NLEN, PITCH).</p>
<ul>
<li><code>CHORD</code> — форма: MAJ (0 4 7), MIN (0 3 7), 7 (0 4 7 10), MIN7 (0 3 7 10), MAJ7 (0 4 7 11), SUS2 (0 2 7), SUS4 (0 5 7),
DIM (0 3 6), 6 (0 4 7 9), 9 (0 4 10 14: прима, терция, септима, нона — квинта выброшена, чтобы уложиться в 4 ноты), OCT (0 12), 5TH (0 7).</li>
<li><code>INV</code> 0–3 — обращение: каждое деление переносит нижнюю ноту на октаву вверх (MAJ от C с INV 1 — E G C).</li>
<li><code>DECAY</code> — затухание после закрытия гейта, 5 мс … ~4 с; <code>ATTACK</code> — нарастание 1 мс … 2 с (доигрывает до конца даже на коротком шаге).</li>
<li><code>WAVE</code> — SAW, SQR (с подавлением алиасинга) или SIN; <code>TONE</code> — мягкий ФНЧ (~100 Гц на 0, открыт на 127);
<code>DETUNE</code> — лёгкая расстройка нот аккорда (до ~30 центов на крайних), корень остаётся в строю.</li>
<li>Гейт — как у SAMPL с SUS: аккорд держится NLEN шагов (по умолчанию 1; у ролла — GATE повтора), через TIE-шаги и пока держится клавиша, пэд или MIDI-нота; затем DECAY.</li>
<li><b>Один аккорд на всю машину.</b> Движок аккорда один: новый удар CHORD с любого трека (его MODEL или machine lock шага) заменяет звучащий
аккорд с коротким затуханием, без щелчка. Аккорд звучит через трек последнего удара (его LEVEL, PAN, FILTER, INSERT, посылы FX);
остальные треки играют как обычно. Нагрузка на процессор — не больше одного аккорда из 4 нот (примерно как один голос ACID).</li>
<li>С MODE: RTRG повторяет весь аккорд; ARP1 играет ноты аккорда по одной (форма и INV самой машины, ручка CHORD страницы ARP не используется);
ARP2 по клавишам KEYS играет целый аккорд на каждой удержанной клавише по очереди. MIDI OUT шлёт ноты аккорда (до четырёх вместе), с ARP1 — по одной.</li>
</ul>

<h3 id="presets">Пресеты</h3>
<div class="shots">{{shot:presets/06_list.png|Список пресетов (удержание EDIT)}}{{shot:presets/01_popup.png|Экран пресетов (энкодер PRESETS)}}</div>
<p><b>Энкодер <kbd class="k">PRESETS</kbd></b> на любой странице загружает в выбранный трек следующий или предыдущий пресет
и показывает отдельный экран на весь дисплей (страница под ним скрыта): сверху банк и трек, в середине
крупно на инверсной полосе текущий пресет, по три пресета выше и ниже, справа названия машин; пунктир — граница банка.
Экран исчезает через 1,5 с после последнего щелчка (или сразу при другом действии — смене трека, открытии списка,
меню), и страница рисуется заново целиком.</p>
<p><b>Список пресетов</b> (удержание <kbd>EDIT</kbd> 0,4 с) — банки MD / MODERN / CLASSIC / USER (96 пользовательских ячеек):</p>
<table><thead><tr><th>Орган</th><th>Действие</th></tr></thead><tbody>
<tr><td><kbd class="k">KNOB 1</kbd> / <kbd class="k">PRESETS</kbd></td><td>Курсор; выбранный пресет сразу звучит (прослушивание).</td></tr>
<tr><td><kbd class="k">KNOB 2</kbd> / <kbd class="k">SELECT</kbd></td><td>Банк.</td></tr>
<tr><td><kbd class="k">ALGORITHM</kbd>, белые 1–6</td><td>Трек.</td></tr>
<tr><td><kbd>OCT+</kbd></td><td>LOAD — загрузить в трек.</td></tr>
<tr><td><kbd>SAVE</kbd></td><td>Сохранить звук трека в новую ячейку USER; повторное нажатие в течение 1,5 с — поверх выбранной.</td></tr>
<tr><td><kbd>OCT-</kbd> дважды</td><td>Удалить пользовательский пресет.</td></tr>
<tr><td><kbd>EDIT</kbd> / <kbd>HOME</kbd></td><td>Выйти. <kbd>PLAY</kbd> работает как обычно.</td></tr>
</tbody></table>

<h3 id="arp">ARP: страницы ARP (арпеджиатор и ретриггер)</h3>
{{screen:04_arp.png|ARP 1}}
<p><b>Как открыть:</b> коротко нажмите <kbd>ARP</kbd> (срабатывает на отпускании). Следующее нажатие <kbd>ARP</kbd> на ARP 1 откроет ARP 2
(у барабанов ARP 2 нет — остаётся ARP 1); <kbd>SELECT</kbd> тоже листает ARP 1 / 2. Пока открыта страница ARP, светодиод ARP горит.
В цикле <kbd>EDIT</kbd> страниц ARP больше нет.</p>
<table><thead><tr><th>Ручка</th><th>ARP 1</th><th>ARP 2 (только у ACID, SAMPL, FM, SKIN, CHORD)</th></tr></thead><tbody>
<tr><td>1</td><td><code>MODE</code>: OFF / RTRG / ARP1 / ARP2 (ARP1 и ARP2 — только у машин с высотой тона)</td><td><code>DIR</code>: UP DOWN UPDN RND</td></tr>
<tr><td>2</td><td><code>RATE</code>: 1/4 4T 1/8 8T 1/16 16T 1/32 (по умолчанию 1/16)</td><td><code>CHORD</code>: OCT 5TH MAJ MIN SUS4 MAJ7 MIN7 DOM7 (ARP2 его не использует)</td></tr>
<tr><td>3</td><td><code>GATE</code>: 0–100 % (50)</td><td><code>RANGE</code>: 1–4 октавы</td></tr>
<tr><td>4</td><td><code>FADE</code>: −64…+63 (затухание или нарастание повторов)</td><td>—</td></tr>
</tbody></table>
{{/screen}}

<h3 id="fx">FX: фильтр, посылы, инсерт, компрессор</h3>
<p><b>Как открыть:</b> тап <kbd>FX</kbd> (срабатывает на отпускании); повторные тапы листают 6 страниц по кругу.
Удержание <kbd>FX</kbd> 0,4 с открывает PERFORM (см. ниже). Страницы 1–4 относятся к выбранному треку, COMP — общий.</p>
<div class="shots">{{shot:06_filter.png|FILTER}}{{shot:07_fx.png|FX (посылы)}}{{shot:08_insert.png|INSERT 1}}{{shot:09_insert_2.png|INSERT 2}}{{shot:10_comp.png|COMP 1}}{{shot:11_comp_2.png|COMP 2}}</div>
<table><thead><tr><th>Страница</th><th>KNOB 1</th><th>KNOB 2</th><th>KNOB 3</th><th>KNOB 4</th></tr></thead><tbody>
<tr><td>FILTER</td><td><code>TYPE</code> OFF LP BP HP NOT</td><td><code>CUT</code> срез (до 16 кГц)</td><td><code>RESO</code> 0–127</td><td><code>ENV</code> −64…+63 (огибающая на срез)</td></tr>
<tr><td>FX (посылы)</td><td><code>DST</code> дисторшн</td><td><code>CHO</code> хорус</td><td><code>DLY</code> дилей</td><td><code>REV</code> реверб</td></tr>
<tr><td>INSERT 1</td><td><code>TYPE</code> OFF SOFT HARD FOLD FUZZ CRUSH PHASR FLANG CHOR</td><td colspan="3">A / B / C, названия зависят от TYPE:
SOFT/HARD/FOLD/FUZZ — DRIVE TONE LEVEL; CRUSH — BITS RATE LPF; PHASR/FLANG/CHOR — RATE DEPTH FDBK</td></tr>
<tr><td>INSERT 2</td><td><code>MIX</code> (100 %)</td><td><code>SRR</code> понижение частоты дискретизации (OFF или частота)</td><td>—</td><td>—</td></tr>
<tr><td>COMP 1</td><td><code>SRC</code> OFF / T1–T6 — трек-источник дакинга</td><td><code>THRSH</code></td><td><code>RATIO</code></td><td><code>REL</code></td></tr>
<tr><td>COMP 2</td><td><code>ATK</code></td><td><code>KNEE</code> HARD/SOFT</td><td><code>MKUP</code> подъём</td><td><code>GHOST</code> MUTE / KEEP / HIDE</td></tr>
</tbody></table>
<p>На страницах COMP белые 1–6 включают и выключают <b>DUCK</b> для треков 1–6, то есть какие треки «приседают» от источника.
<code>GHOST</code> задаёт поведение заглушённого источника: MUTE — дакинга нет, KEEP — дакинг остаётся,
HIDE — источник никогда не слышен, только качает остальные.</p>

<h3 id="perform">PERFORM</h3>
{{screen:perform/map.png|PERFORM}}
<p><b>Как открыть:</b> держите <kbd>FX</kbd> 0,4 с (или <kbd>FX</kbd> + клавиша/ручка); экран живёт, пока <kbd>FX</kbd> удержана.
В меню пункт <code>PERFORM</code> = <code>PAGE</code> оставляет экран открытым после отпускания;
закрывается тапом <kbd>HOME</kbd> или сменой страницы.</p>
<p><b>Экран:</b> все эффекты крупно на одном листе — сверху FILT, CRUSH, THROW, DEPTH со значениями, ниже эффекты клавиш. При повороте ручки на 1,5 с появляется крупный экран параметра (например <code>FILTER</code> / <code>LPF 40</code>); пока удержана клавиша эффекта — крупный экран этого эффекта (например <code>TAPE STOP</code>, <code>REPEAT T3 · 1/16</code>).</p>
<table><thead><tr><th>Орган</th><th>Действие</th></tr></thead><tbody>
<tr><td><kbd class="k">KNOB 1–4</kbd></td><td>FILT (0 — выкл., влево LPF, вправо HPF), CRUSH, THROW (вброс в дилей/реверб), DEPTH (при OCT UP/DN — SHIMR)</td></tr>
<tr><td><kbd class="k">FX</kbd> + поворот <kbd class="k">SELECT</kbd></td><td>вернуть в 0 (OFF) ту ручку FX, которую крутили последней</td></tr>
<tr><td><kbd class="k">FX</kbd> + поворот <kbd class="k">PRESETS</kbd></td><td>сбросить все четыре FILT, CRUSH, THROW, DEPTH</td></tr>
<tr><td><kbd class="k">FX</kbd> + <kbd class="k">OCT+</kbd></td><td>SNAPSHOT: запомнить звук всех треков (машина, SOUND, ENV, FILTER, LFO, FX, ARP, уровень, панорама) и ручки FX. Только в памяти, при выключении теряется</td></tr>
<tr><td><kbd class="k">FX</kbd> + <kbd class="k">OCT−</kbd></td><td>RELOAD: вернуть звук к снимку (как TEMP SAVE / RELOAD в Model:Cycles). Шаги, локи, mute и длины не трогаются</td></tr>
<tr><td><kbd class="k">FX</kbd> + <kbd class="k">REC</kbd></td><td>СЦЕНА B: запомнить звук как вторую сцену (FX + OCT+ — сцена A). Только в памяти</td></tr>
<tr><td><kbd class="k">FX</kbd> + крутить ALGORITHM</td><td>Кроссфейдер A ↔ B: все плавные ручки едут между сценой A и сценой B. Переключатели (машина, тип фильтра, режим ARP) не меняются</td></tr>
<tr><td>FX в проекте</td><td>положения FILT, CRUSH, THROW, DEPTH сохраняются с проектом (SAVE) и восстанавливаются при LOAD. Смена паттерна во время игры их не меняет</td></tr>
<tr><td>Чёрные 1–10</td><td>REPEAT 1/8, 1/16, 1/32, REVERSE, TAPE STOP, LPF, HPF, FREEZE, OCT UP, OCT DN — пока клавиша удержана</td></tr>
<tr><td>Белые 1–6</td><td>REPEAT STEP: повтор текущего шага трека 1–6</td></tr>
<tr><td>Белые 13–16</td><td>Частота повтора 1/4, 1/8, 1/16, 1/32</td></tr>
<tr><td><kbd class="k">SELECT</kbd>, <kbd class="k">ALGORITHM</kbd>, <kbd class="k">PRESETS</kbd></td><td>Игнорируются</td></tr>
</tbody></table>
{{/screen}}

<h3 id="pattern">SEQ: PATTERN</h3>
{{screen:12_pattern.png|PATTERN}}
<p><b>Как открыть:</b> <kbd>SEQ</kbd> (на отпускании). В разделе SEQ одна страница.</p>
<table><thead><tr><th>Ручка</th><th>Строка</th><th>Значения</th></tr></thead><tbody>
<tr><td>1</td><td><code>LEN</code></td><td>Длина трека 1–64 шага (16)</td></tr>
<tr><td>2</td><td><code>DIV</code></td><td>4BAR 2BAR 1/1 1/2 1/4 1/8 8T <b>1/16</b> 16T 1/32, затем FIT: F4BR F2BR FBAR F1/2</td></tr>
<tr><td>3</td><td><code>SWG</code></td><td>Свинг трека 0–100 %</td></tr>
<tr><td>4</td><td><code>MLEN</code></td><td>Master Length: OFF или 2–1024 шестнадцатых (общий для паттерна)</td></tr>
</tbody></table>
<p>Белые клавиши — шаги выбранного трека. Удержанный шаг и ручки задают PROB / RATCH / ACC / NUDGE, а <kbd class="k">ALGORITHM</kbd> (KEYS выключен) — ноту шага
(см. <a href="#steps">раздел 4</a>). <kbd>OCT-</kbd>/<kbd>OCT+</kbd> переключают банк.</p>
{{/screen}}
{{shot:seq/20_step_held_prob.png|Удержанный шаг + KNOB 1 (PROB)}}

<h3 id="lfo">LFO</h3>
<div class="shots">{{shot:21_lfo.png|LFO 1}}{{shot:22_lfo_2.png|LFO 2 (страница)}}{{shot:23_dest.png|DEST}}</div>
<p><b>Как открыть:</b> <kbd>LFO</kbd>; повторные нажатия листают 3 страницы. У каждого трека один LFO с четырьмя назначениями.</p>
<table><thead><tr><th>Страница</th><th>KNOB 1</th><th>KNOB 2</th><th>KNOB 3</th><th>KNOB 4</th></tr></thead><tbody>
<tr><td>1 (с формой волны)</td><td><code>WAVE</code> SQUAR SAW RSAW SINE TRI S&amp;H WANDR EXP+ EXP- RWALK</td><td><code>RATE</code> (в SYNC: от 8BAR до 1/64, с пунктирными и триолями)</td><td><code>MORPH</code></td><td><code>PHASE</code></td></tr>
<tr><td>2</td><td><code>TRIG</code> FREE / HIT / PLAY</td><td><code>MODE</code> SYNC / HZ / TIME</td><td>—</td><td>—</td></tr>
<tr><td>DEST</td><td><code>SLOT</code> назначение 1–4</td><td><code>SRC</code> LFO1 / OFF</td><td><code>DEST</code> куда</td><td><code>DEPTH</code> −64…+64</td></tr>
</tbody></table>
<p>DEST может быть: ручка машины, LVL, PAN, F.CUT, F.RES, SRR, посылы DST/CHO/DLY/REV, MIX и A/B/C инсерта.
На страницах LFO <kbd>OCT+</kbd> переключает режим RATE: SYNC → HZ → TIME. TRIG: FREE — свободный бег, HIT — рестарт на каждом ударе трека,
PLAY — рестарт по PLAY.</p>

<h3 id="glo">GLO: MIDI OUT, дилей, реверб, хорус</h3>
<p><b>Как открыть:</b> короткий тап <kbd>GLO</kbd> (меньше 0,4 с, без клавиш); повторные тапы листают 5 страниц.
Удержание <kbd>GLO</kbd> с клавишами управляет паттернами (см. <a href="#patterns">раздел 5</a>).</p>
<div class="shots">{{shot:13_midi out.png|MIDI OUT}}{{shot:14_dly.png|DLY 1}}{{shot:15_dly_2.png|DLY 2}}{{shot:16_reverb.png|REVERB}}{{shot:17_chorus.png|CHORUS}}</div>
<table><thead><tr><th>Страница</th><th>KNOB 1</th><th>KNOB 2</th><th>KNOB 3</th><th>KNOB 4</th></tr></thead><tbody>
<tr><td>MIDI OUT</td><td><code>OUT</code> OFF / USB (/ BLE / BOTH)</td><td><code>T1CH</code>…<code>T6CH</code> канал выбранного трека, OFF/1–16</td><td><code>KBD</code> OFF / TRK / 1–16</td><td><code>LOCL</code> ON/OFF</td></tr>
<tr><td>DLY 1</td><td><code>TIME</code> (1/8; есть пунктирные и триоли)</td><td><code>FDBK</code></td><td><code>COLR</code></td><td><code>MIX</code></td></tr>
<tr><td>DLY 2</td><td><code>MODE</code> NORM / PING</td><td>—</td><td>—</td><td>—</td></tr>
<tr><td>REVERB</td><td><code>TYPE</code> ROOM / SPRNG / HALL</td><td><code>SIZE</code></td><td><code>DAMP</code></td><td>—</td></tr>
<tr><td>CHORUS</td><td><code>CRT</code> частота</td><td><code>CDP</code> глубина</td><td>—</td><td>—</td></tr>
</tbody></table>
<div class="shots">{{shot:glo_delay_time_dotted.png|DLY: пунктирное время}}{{shot:glo_reverb_hall.png|REVERB: HALL}}</div>

<h3 id="save">SAVE: PROJECT, TOOLS, COPY</h3>
<p><b>Как открыть:</b> тап <kbd>SAVE</kbd>; повторные тапы листают карусель из трёх страниц (<code>PROJECT 1/3</code>,
<code>TOOLS 2/3</code>, <code>COPY 3/3</code>). В карусели крупно показан текущий пункт между стрелками, под ним значение и пояснение,
внизу подсказки по кнопкам. <kbd class="k">SELECT</kbd> прокручивает пункты по кругу.</p>
<p><b>Защита от случайностей:</b> LOAD, SAVE, PASTE и все действия TOOLS требуют двух щелчков ручки в течение примерно 1,5 с.
Первый щелчок показывает <code>AGAIN: …</code>.</p>
<div class="shots">{{shot:18_project.png|PROJECT}}{{shot:19_tools.png|TOOLS}}{{shot:20_copy.png|COPY}}</div>
<table><thead><tr><th>Страница</th><th>KNOB 1</th><th>KNOB 2</th><th>KNOB 3</th><th>KNOB 4</th></tr></thead><tbody>
<tr><td>PROJECT</td><td>Паттерн A–D (на экране <code>SLOT</code>); значение — имя, <code>EMPTY</code> или <code>USED</code></td><td><code>NAME</code>: поворот вправо — переименовать</td><td><code>LOAD</code> ×2</td><td><code>SAVE</code> ×2</td></tr>
<tr><td>TOOLS</td><td>CLEAR TRACK: шаги, motion и локи трека</td><td>INIT SOUND: звук трека по умолчанию</td><td>CLEAR ALL: все треки (шаги, LEN, DIV, SWG)</td><td>INIT ALL: всё (сохранённые паттерны и настройки остаются)</td></tr>
<tr><td>COPY</td><td>Паттерн A–D</td><td><code>COPY</code></td><td><code>PASTE</code> ×2</td><td><code>LEARN</code> — MIDI LEARN вкл/выкл</td></tr>
</tbody></table>
<p>На странице TOOLS каждое действие делает своя ручка: первый поворот показывает действие и <code>AGAIN:</code>, второй выполняет.</p>
<p><b>Вопросы.</b> SAVE в другую букву, если в памяти несохранённые правки, спрашивает <code>OVERWRITE B*?</code>;
LOAD с несохранёнными правками спрашивает <code>DISCARD EDITS?</code>. <kbd>OCT+</kbd> — YES, <kbd>OCT-</kbd> — NO.</p>
<div class="shots">{{shot:save_project_overwrite.png|OVERWRITE?}}{{shot:save_project_discard.png|DISCARD EDITS?}}</div>
<p><b>Имя</b> (<kbd class="k">KNOB 2</kbd> на PROJECT): белые клавиши вводят буквы мультитапом, чёрные — F# ←, G# пробел, A# →, C# удалить, D# ABC/123;
<kbd class="k">KNOB 1</kbd> двигает курсор, <kbd class="k">KNOB 2</kbd> меняет символ; <kbd>OCT+</kbd> — записать, <kbd>OCT-</kbd> или <kbd>HOME</kbd> — отмена.</p>

<h3 id="menu">Меню устройства</h3>
<div class="shots">{{shot:90_menu.png|MENU: COLOR}}{{shot:91_menu_clock.png|MENU: CLOCK}}</div>
<p><b>Как открыть:</b> держите <kbd>HOME</kbd> 0,7 с. Закрыть — <kbd>OCT-</kbd> или снова удержание <kbd>HOME</kbd>.
<kbd class="k">SELECT</kbd> прокручивает пункты по кругу, <kbd class="k">KNOB 1</kbd> задаёт значение, <kbd>OCT+</kbd> переключает его по кругу.
Настройки устройства сохраняются отдельно от паттернов.</p>
<table><thead><tr><th>Пункт</th><th>Значения</th><th>Смысл</th></tr></thead><tbody>
<tr><td>COLOR</td><td>8 тем (ORANGE по умолчанию)</td><td>Цвет экрана</td></tr>
<tr><td>SPEAKER EQ</td><td>FLAT / LOWCUT / BASS+</td><td>Коррекция для встроенного динамика</td></tr>
<tr><td>USB LEVEL</td><td>MASTER / FIXED</td><td>Следует ли USB-аудио ручке MASTER</td></tr>
<tr><td>PERFORM</td><td>HOLD / PAGE</td><td>PERFORM только пока FX удержана, или остаётся открытым</td></tr>
<tr><td>ACCEL</td><td>OFF / ON</td><td>Ускорение ручек</td></tr>
<tr><td>BACKLIGHT</td><td>OFF DIM LO DIM HI INV INV LO INV HI</td><td>Подсветка клавиш</td></tr>
<tr><td>CLOCK</td><td>INT / USB / TRS (/ BLE / LINK)</td><td>Источник темпа</td></tr>
<tr><td>MIDI SYNC</td><td>OFF / USB (/ BLE / BOTH)</td><td>Отправка MIDI-клока и старт/стоп</td></tr>
<tr><td>MIDI CHANNEL</td><td>1–16 (10)</td><td>Входной канал</td></tr>
<tr><td>MIDI ROUTE</td><td>NOTE / SEL / TRACK</td><td>Куда идут входящие ноты: NOTE — ноты канала MIDI CHANNEL играют трек с таким же MNOTE; SEL — выбранный трек хроматически; TRACK — каналы 1–6 играют треки 1–6 хроматически</td></tr>
<tr><td>USB MIDI</td><td>только чтение</td><td>Состояние USB-соединения</td></tr>
<tr><td>METRONOME</td><td>OFF / LOW / MID / HIGH</td><td>Щелчок на четвертях, пока идёт транспорт</td></tr>
<tr><td>MUTE MODE</td><td>NOW / BAR</td><td>Mute сразу или со следующего такта</td></tr>
<tr><td>MIDI THRU</td><td>OFF / ON</td><td>Пропуск входящего MIDI на выход</td></tr>
<tr><td>REC QUANT</td><td>1/16 / 1/8 / 1/32 / OFF</td><td>Квантование live-записи</td></tr>
<tr><td>HARDWARE CALIBRATION</td><td><kbd>OCT+</kbd> START</td><td>Обучение кнопок и ручек</td></tr>
<tr><td>BLUETOOTH</td><td><kbd>OCT+</kbd> OPEN</td><td>Страница Bluetooth (только в сборке с Bluetooth)</td></tr>
</tbody></table>

<h2 id="seq">4. Секвенсор</h2>

<h3 id="steps">Шаги, банки, свойства шага</h3>
<p>У каждого трека до <b>64 шагов</b>. Белые клавиши показывают 16 шагов текущего банка, число банков зависит от LEN
(LEN 20 — два банка). При выключенном KEYS белые клавиши — шаги на любой странице (на TRACKS — пока ни один трек не взведён;
кроме COMP, списка пресетов, меню и NAME).</p>
<ul>
<li><b>Тап</b> по шагу включает или выключает его (на отпускании). Выключенный шаг сбрасывается в обычный.</li>
<li><b>Удержание</b> 0,3 с включает выключенный шаг и делает его «удержанным»: ручки меняют свойства шага.</li>
<li><kbd>OCT+</kbd> + шаг ставит или снимает <b>акцент</b> (выключенный шаг включается с акцентом). Пока <kbd>OCT+</kbd> удержана,
горят только акцентированные шаги.</li>
<li><b>Банки:</b> на PATTERN и TRACKS <kbd>OCT-</kbd> — предыдущий банк (сразу), <kbd>OCT+</kbd> — следующий (на отпускании,
если не ставили акцент). На других страницах во время игры банк следует за курсором выбранного трека (пока удержан шаг — стоит),
а при остановке показан последний выбранный.</li>
</ul>
<table><thead><tr><th>Удержанный шаг + ручка (PATTERN, TRACKS)</th><th>Значения</th></tr></thead><tbody>
<tr><td><kbd class="k">KNOB 1</kbd> PROB</td><td>0 %, 5–100 % шагом 5 %, 1-SHOT (один раз после PLAY), условия A/B: 1/2 … 8/8 (сыграть в A-м из каждых B проходов), FILL, !FILL</td></tr>
<tr><td><kbd class="k">KNOB 2</kbd> RATCH</td><td>1–4 удара на шаг</td></tr>
<tr><td><kbd class="k">KNOB 3</kbd> SLIDE</td><td>Вправо — включить, влево — выключить. Локи шага плавно перетекают за время шага к значениям следующего включённого шага (к его локам, а если их нет — к значениям ручек), как parameter slide у Elektron. Скользят только плавные параметры, не списки и не переключатели. Акцент ставится через <kbd>OCT+</kbd> + шаг</td></tr>
<tr><td><kbd class="k">KNOB 4</kbd> NUDGE</td><td>−50…+50 сотых шага: раньше / позже</td></tr>
<tr><td><kbd class="k">ALGORITHM</kbd> NOTE (KEYS выключен)</td><td>Нота шага, C-1…G9; все удержанные шаги получают одну ноту (как trig note в Model:Cycles).
Окно: <code>STEP 5 NOTE C#4</code> или <code>3 STEPS NOTE C#4</code>, инверсно; <kbd>OCT-</kbd> возвращает ноты всех шагов</td></tr>
</tbody></table>
<p><b>Нота нового шага</b> — NOTE трека: последнее значение <kbd class="k">ALGORITHM</kbd> (без удержанных шагов), ручки NOTE на SOUND 1 или клавиши KEYS. Работает на любой машине.</p>
<p><b>FILL:</b> держите <kbd>REC</kbd> 0,4 с на любой странице. Пока кнопка удержана, играют шаги с условием FILL, а шаги !FILL молчат.
В верхней строке горит <code>FILL</code>.</p>

<h3 id="len">LEN, DIV, FIT: полиметрия и полиритмия</h3>
<p>У каждого трека своя длина <code>LEN</code> и свой шаг сетки <code>DIV</code> (страница PATTERN). Длина шага в долях:
1/16 = ¼ доли, 1/8 = ½, 1/4 = 1, 8T = ⅓, 16T = ⅙, 1/32 = ⅛, 1/2 = 2, 1/1 = 4, 2BAR = 8, 4BAR = 16.</p>
<p><b>FIT-деления</b> (F1/2, FBAR, F2BR, F4BR) растягивают <i>все</i> LEN шагов трека ровно на 2, 4, 8 или 16 долей,
без накопления ошибки. Если поменять LEN во время игры, трек пересчитывается под новую длину.</p>
<div class="note"><b>Пример полиметрии.</b> T1: LEN 16, 1/16. T2: LEN 12, 1/16. MLEN OFF. T2 повторяется каждые 3 доли,
T1 — каждый такт; совпадают через 3 такта.<br>
<b>Пример полиритмии.</b> T1: LEN 4, 1/16 (четыре удара на долю). T2: LEN 3, FBAR — три равных удара на такт (триоль половинными).
LEN 5 F1/2 — квинтоль на полтакта; LEN 7 F4BR — 7 шагов на 4 такта.</div>
<p><b>Master Length</b> (<code>MLEN</code>, общий для паттерна) считает шестнадцатые от старта. Каждые MLEN шестнадцатых
все треки начинаются заново с первого шага, даже если ничего не стоит в очереди. Пример: при MLEN 16 трек
LEN 12 играет шаги 1–12, затем 1–4, и всё рестартует.
Без MLEN треки бегут свободно (настоящая полиметрия). Отложенная смена паттерна при MLEN происходит на его границе,
а без MLEN — в конце самого длинного трека (LEN × DIV).</p>

<h3 id="swing">Свинг</h3>
<p>Свингов два: общий (HOME, <kbd class="k">KNOB 2</kbd>) и свой у каждого трека (PATTERN, <code>SWG</code>).
Они складываются, максимум 100. Чётные шаги сдвигаются позже, нечётные раньше: SWG 50 даёт пары 1,2 / 0,8 шага,
SWG 100 — 1,4 / 0,6. С FIT-делением мера — длина своего шага.</p>

<h3 id="locks">Parameter lock и machine lock</h3>
{{screen:locks/sound_held.png|Шаг 5 удержан на странице SOUND}}
<ol>
<li>Выключите KEYS (тап <kbd>SEL</kbd>, SEL не горит). Белые клавиши — шаги выбранного трека на любой странице.</li>
<li>Откройте страницу с нужным параметром (EDIT, FX, LFO, ARP).</li>
<li>Держите шаг и крутите ручку. Шаг включится, если был выключен, а значение запишется только в него.
В верхней строке видно <code>LOCK STEP n</code>, значение лока показывается инверсно.</li>
</ol>
<p><b>Machine lock:</b> держите шаг и крутите <code>MODEL</code> (SOUND, <kbd class="k">KNOB 1</kbd>). Сообщение — <code>MLOCK STEP n МАШИНА</code>.
ACID пропускается. Возврат к собственной машине трека снимает machine lock (<code>MLOCK STEP n OFF</code>).</p>
<p><b>Что можно залочить:</b> ручки машины, LVL, PAN, посылы, CUT/RESO/ENV/DECAY фильтра, SRR, A/B/C/MIX инсерта,
ATK/SUS/REL (на ENV) и PLAY/CUT/LOOP сэмплера, RATE/MORPH/DEPTH LFO, все параметры ARP, MODEL (machine lock).
Нельзя: типы (фильтра, инсерта), глобальные параметры. Ручка, которую залочить нельзя, при удержанном шаге ничего не делает.</p>
<p><b>Как стереть:</b></p>
<ul>
<li>шаг + тап <kbd>OCT-</kbd> — локи этого шага на четырёх ручках текущей страницы (<code>STEP n LOCKS CLEARED</code>);</li>
<li>шаг + удержание <kbd>OCT-</kbd> 0,6 с — все локи шага (<code>STEP n ALL CLEARED</code>);</li>
<li>тап, выключающий триг, тоже стирает все его локи (и machine lock); включённый снова, шаг будет без локов;</li>
<li><kbd>REC</kbd> + <kbd>SEL</kbd> 5 с — весь трек (см. ниже).</li>
</ul>
<p>На паттерн отводится 1024 события локов и motion на все треки; при переполнении — <code>LOCKS FULL</code> / <code>MOTION FULL</code>.</p>
{{/screen}}
{{shot:popup_lock.png|Значение лока во всплывающем окне — инверсно}}

<h3 id="arpseq">ARP и RTRG в секвенсоре</h3>
<p><b>RTRG</b> (ретриггер) — дробь одного удара на всё время шага с частотой RATE. <b>ARP1</b> (только ACID, SAMPL, FM, SKIN, CHORD; у CHORD — ноты его собственного аккорда) играет аккорд CHORD
от ноты шага в направлении DIR на RANGE октав. <b>ARP2</b> — классический арпеджиатор по удержанным клавишам в режиме KEYS; на шаге (одна нота) звучит как ARP1.
Старое значение ARP в проектах открывается как ARP1; на барабанах ARP1/ARP2 звучат как RTRG. Ролл длится от удара до конца шага (с учётом TIE) или до следующего удара и заменяет RATCH. Ручка NLEN (KNOB 3 на SOUND 1 у ACID, SAMPL и CHORD) растягивает ролл на несколько шагов: при NLEN 4 арпеджио/ретриггер идёт 4 шага по пустым шагам, при INF — до следующего удара. Удар внутри NLEN обрывает ролл и начинает свой.
RATE считается от длины шага трека (со свингом и FIT). FADE гасит или поднимает повторы. Все параметры ARP можно лочить по шагам.</p>

<h3 id="leds">Светодиоды клавиш</h3>
<table><thead><tr><th>Состояние</th><th>Белые (шаги)</th><th>Чёрные 1–6</th></tr></thead><tbody>
<tr><td><b>Горит</b></td><td>Шаг включён</td><td>Выбранный трек</td></tr>
<tr><td><b>Мигает</b> (250 мс)</td><td>У шага есть parameter lock или machine lock</td><td>—</td></tr>
<tr><td><b>Дышит</b> (плавно)</td><td>—</td><td>Трек взведён на запись</td></tr>
<tr><td><b>Подмигивает</b> (горит с короткой паузой раз в секунду)</td><td>—</td><td>Выбранный и взведённый трек</td></tr>
<tr><td><b>Вспыхивает</b> (50 мс на каждый удар)</td><td>—</td><td>Звучит удар трека: тёмная клавиша загорается, клавиша выбранного трека на миг гаснет</td></tr>
<tr><td>Инверсия</td><td>Бегущий курсор (текущий шаг выбранного трека)</td><td>—</td></tr>
<tr><td>Темно</td><td>Шаг выключен или за пределами LEN</td><td>Невыбранный трек между ударами</td></tr>
</tbody></table>
<p>Чёрные клавиши 1–6 вспыхивают при каждом слышимом ударе своего трека, как кнопки треков на Model:Cycles: от секвенсора,
ретриггера, ARP, CHORD и от нот, сыгранных на клавишах (и при остановленном воспроизведении). Заглушённый трек и трек,
приглушённый соло, не вспыхивают. Так клавиши ведут себя везде, где они ничем не заняты: на всех страницах с шагами
на белых клавишах, на COMP и на TRACKS со взведённой записью. В KEYS чёрные клавиши вообще не вспыхивают: там это
клавиши пианино, и горят только нажатые (выбранный трек не подсвечен, вспышек от ударов нет).
Пока зажат модификатор (GLO, SEQ, ARP, SEL, SAVE), а также в меню, NAME, списке PRESETS и в PERFORM у клавиш своя
подсветка.</p>
<p>Клавиши 1, 5, 9, 13 слегка подсвечены как метки долей (зависит от BACKLIGHT). Пока удержана кнопка комбинации, чёрные 1–6 показывают:
<kbd>SEQ</kbd> — слышимые треки (mute в ожидании такта мигает), <kbd>ARP</kbd> — solo (F#5 горит, если MOMENTARY), <kbd>SEL</kbd> — выбранный трек.
Кнопки: <kbd>PLAY</kbd> мигает при игре, <kbd>REC</kbd> горит, если что-то взведено, <kbd>SEL</kbd> — режим KEYS,
<kbd>OCT-</kbd>/<kbd>OCT+</kbd> дышат, если есть предыдущий/следующий банк.</p>

<h3 id="copy">Копирование, вставка, очистка</h3>
<table><thead><tr><th>Комбинация</th><th>Что делает</th></tr></thead><tbody>
<tr><td>шаг(и) + <kbd>REC</kbd></td><td>Скопировать шаги от младшего до старшего удержанного (в пределах LEN) с локами: <code>COPIED 3-8</code></td></tr>
<tr><td>шаг + <kbd>PLAY</kbd></td><td>Вставить копию целиком с этого шага; всё, что за LEN, отбрасывается</td></tr>
<tr><td>несколько шагов + <kbd>PLAY</kbd></td><td>Заполнить диапазон: копия повторяется или обрезается. Старые локи целевых шагов стираются</td></tr>
<tr><td><kbd>SAVE</kbd> + <kbd>REC</kbd></td><td>Скопировать выбранный трек (шаги, локи, LEN/DIV/SWG): <code>COPIED T3</code></td></tr>
<tr><td><kbd>SAVE</kbd> + <kbd>PLAY</kbd></td><td>Вставить в выбранный трек: <code>PASTED T5</code></td></tr>
<tr><td><kbd>GLO</kbd> + <kbd>REC</kbd></td><td>Скопировать паттерн (все треки текущей вариации)</td></tr>
<tr><td><kbd>GLO</kbd> + <kbd>PLAY</kbd></td><td>Вставить паттерн в текущую вариацию</td></tr>
<tr><td><kbd>REC</kbd> + <kbd>SEL</kbd> 5 с</td><td>Очистить выбранный трек (шаги, motion, локи). Идёт отсчёт <code>CLEAR T1</code> 5→1; отпустите любую кнопку — отмена</td></tr>
<tr><td>SAVE → COPY</td><td>Копирование паттерна в другую букву (A–D)</td></tr>
</tbody></table>
<p>В этих комбинациях REC не взводит запись и не включает FILL, PLAY не запускает транспорт. Буфер обмена живёт до выключения.</p>
{{shot:92_clear_countdown.png|Отсчёт очистки трека}}

<h2 id="patterns">5. Паттерны, вариации, цепочки</h2>
<p>В памяти <b>4 паттерна A–D</b>, у каждого <b>8 вариаций</b>. Паттерн хранит звуки треков, вариации, локи и motion,
MLEN, эффекты. Вариации — разные партии шагов одного паттерна.</p>
<h3 id="cue">Переключение</h3>
<table><thead><tr><th>Комбинация</th><th>Действие</th></tr></thead><tbody>
<tr><td><kbd>GLO</kbd> + белая 1–4</td><td>Поставить в очередь паттерн A–D</td></tr>
<tr><td><kbd>GLO</kbd> + чёрная 1–8</td><td>Поставить в очередь вариацию 1–8 (паттерна в очереди или текущего)</td></tr>
<tr><td><kbd>SAVE</kbd> удерживать 0,4 с (или <kbd>SAVE</kbd> + клавиша)</td><td>Карта переключения: те же клавиши, в верхней строке <code>CUE A1*</code></td></tr>
<tr><td>Та же клавиша ещё раз</td><td>Переключить на следующем шаге</td></tr>
<tr><td>Клавиша играющего паттерна/вариации</td><td>Отменить очередь</td></tr>
</tbody></table>
<p>Когда транспорт стоит, переключение мгновенное. При игре — в конце самого длинного трека или на границе MLEN;
затем все треки начинают с первого шага. <kbd>PLAY</kbd> (стоп) сбрасывает очередь. Пустой паттерн выбрать нельзя (<code>SLOT A EMPTY</code>).</p>
<p><b>Подсветка в карте:</b> белые — паттерн есть (горит), загружен (подмигивает), в очереди (мигает), с несохранёнными правками (дышит);
чёрные — вариация есть (горит), играет (подмигивает), в очереди (мигает).</p>
<h3 id="chain">Цепочки</h3>
<p>Держите <kbd>GLO</kbd> и нажмите <b>две или больше</b> белых 1–4 по порядку. Чёрная клавиша после белой задаёт вариацию этого звена.
Цепочка включается при отпускании <kbd>GLO</kbd>. Пример: <kbd>GLO</kbd> + A, чёрная 1, B, чёрная 3, A, чёрная 2 → <code>A1 B3 A2</code>.</p>
<ul>
<li>До 16 звеньев, повторы разрешены. Каждое звено играет одну длину паттерна (или одну MLEN), затем цепочка идёт по кругу. Пустые паттерны пропускаются.</li>
<li>Цепочка видна на HOME строкой <code>CH A1 B3 A2</code>: текущее звено инверсно, следующее подчёркнуто.</li>
<li>Заканчивается по стопу, LOAD, одиночному переключению паттерна или вариации.</li>
<li>Цепочка не сохраняется.</li>
</ul>

<h2 id="perfmidi">6. Mute, solo, запись, MIDI, Bluetooth</h2>
<h3 id="mute">Mute и solo</h3>
<table><thead><tr><th>Комбинация</th><th>Действие</th></tr></thead><tbody>
<tr><td><kbd>SEQ</kbd> + чёрная 1–6</td><td>Mute трека 1–6: сразу или со следующего такта (меню MUTE MODE)</td></tr>
<tr><td><kbd>ARP</kbd> + чёрная 1–6</td><td>Solo трека: TOGGLE (вкл/выкл) или MOMENTARY (пока клавиша удержана)</td></tr>
<tr><td><kbd>ARP</kbd> + F#5 (чёрная 11)</td><td>Переключить режим solo TOGGLE / MOMENTARY (сохраняется)</td></tr>
<tr><td><kbd>ARP</kbd> + белая (KEYS вкл)</td><td>Не solo: живой ретриггер ноты клавиши (см. «Режим KEYS»)</td></tr>
<tr><td><kbd>SEL</kbd> + чёрная 1–6</td><td>Выбрать трек</td></tr>
</tbody></table>

<h3 id="rec">Запись</h3>
<ul>
<li><b>TRACKS</b>: тап <kbd>REC</kbd> взводит или снимает запись выбранного трека (<code>T3 REC ARMED</code>).</li>
<li><b>Любая другая страница</b>: тап <kbd>REC</kbd> — <b>REC ALL</b>, взведены все треки. Повторный тап возвращает прежнее состояние. При выключенном KEYS белые клавиши вне TRACKS — шаги и удары не пишут; играть и писать — на TRACKS или в KEYS.</li>
<li>REC не запускает транспорт. Запись начинается, когда идёт <kbd>PLAY</kbd>.</li>
<li>Играйте треки белыми 1–6 на TRACKS, нотами в режиме KEYS или с внешнего MIDI: удары ложатся на шаги взведённых треков,
квантование — меню REC QUANT (OFF сохраняет вашу точность через NUDGE). При выключенном KEYS вне TRACKS белые клавиши — шаги, там пальцами не записать.</li>
<li><b>Длина ноты:</b> удержанная клавиша на ACID пишет TIE-шаги (и SLIDE при легато); на SAMPL и CHORD — NLEN шага локом, ближайшее значение к тому, сколько держали клавишу (без лока, если оно равно NLEN трека).</li>
<li><b>Motion:</b> повороты ручек записываются, если выбранный трек взведён и идёт воспроизведение.</li>
</ul>

<h3 id="keys">Режим KEYS</h3>
<p>KEYS включён при старте (горит SEL); тап <kbd>SEL</kbd> выключает и включает его. Пока горит SEL, все 27 клавиш играют выбранный трек хроматически на любой странице, секвенсер клавишами не управляется.
<kbd>OCT-</kbd>/<kbd>OCT+</kbd> — октава −2…+2. Когда SEL не горит, белые клавиши — шаги на любой странице.</p>
<p><b>MODE трека в KEYS.</b> MODE выбранного трека (страница ARP) действует и на клавиши. RTRG повторяет удержанную ноту с частотой RATE (с GATE и FADE), пока клавиша нажата.
ARP1 арпеджирует ноту удержанной клавиши; новая клавиша (моно, легато как обычно) начинает арпеджио с новой ноты. ARP2 арпеджирует все удержанные клавиши (до 8),
отсортированные по высоте, в порядке DIR на RANGE октав; добавление и отпускание клавиш меняет набор нот, не сбивая ритм, а отпускание последней останавливает арпеджио
(гейт последней ноты доигрывает). Темп и свинг — как у трека: при игре по шагам трека, при остановке — свободно в темпе от момента нажатия. Отпускание, STOP,
смена трека или выход из KEYS останавливают ролл. Повторы не идут в MIDI OUT; при записи пишется нажатая нота, а не повторы (их потом играет MODE шага).</p>
<p><b>Живой ретриггер: ARP + белая клавиша.</b> Пока горит SEL, удерживайте <kbd>ARP</kbd> и белую клавишу (в любом порядке): нота клавиши повторяется
с частотой RATE трека как RTRG, какой бы MODE ни стоял (OFF, RTRG, ARP1 или ARP2; барабаны тоже), с GATE, FADE и свингом трека. Если <kbd>ARP</kbd> нажата
после клавиши, первый повтор звучит через один шаг RATE. Отпустили <kbd>ARP</kbd> — повторы прекращаются, клавиша звучит как обычная удержанная
(звучащая нота ACID остаётся удержанной) и заканчивается, когда её отпустите. Если зажато несколько белых клавиш, повторяется последняя.
Повторы не записываются и не идут в MIDI OUT (сама нажатая нота пишется как обычно); такое удержание ARP страницу ARP не открывает.
<kbd>ARP</kbd> + чёрные — по-прежнему solo; когда SEL не горит, ARP + белая ничего не делает.</p>

<h3 id="midiout">MIDI OUT</h3>
<p>Страница GLO → MIDI OUT. <code>OUT</code> — куда слать (USB; в сборке с Bluetooth ещё BLE/BOTH). <code>T1CH…T6CH</code> — канал выбранного трека
(OFF — трек не отправляет). Отправляется то, что играет секвенсор: шаги, рэтчеты, NUDGE, роллы ARP/RTRG.
Машины с высотой тона шлют сыгранную ноту, ударные — MNOTE трека. Velocity 127 (акцент) или 96. Клок и старт/стоп — меню MIDI SYNC.</p>

<h3 id="midikbd">MIDI-клавиатура</h3>
<p>На MIDI OUT поставьте <code>KBD</code> в TRK (канал выбранного трека) или 1–16. Режим KEYS включится сам, и 27 клавиш начнут слать ноты
(velocity 100) в USB и, если есть связь, в Bluetooth. <kbd>OCT-</kbd>/<kbd>OCT+</kbd> — октава −4…+4. <code>LOCL OFF</code> глушит собственный звук FM-1.
HOME показывает <code>MIDI KBD CH1 OCT+1</code> (<code>CH-</code>, если канал трека OFF).</p>

<h3 id="midiin">MIDI-вход, клок, MIDI LEARN</h3>
<p>Меню: CLOCK (INT / USB / TRS …), MIDI CHANNEL, MIDI ROUTE, MIDI THRU. <b>MIDI LEARN:</b> SAVE → COPY, <kbd class="k">KNOB 4</kbd> LEARN ON.
Затем выберите цель (повернуть ручку, нажать PLAY, REC, ALGORITHM или клавишу PERFORM) и пошлите CC с контроллера.
<kbd>OCT-</kbd> стирает привязку цели (без цели — вопрос <code>CLEAR ALL LEARNED?</code>), <kbd>OCT+</kbd> — готово.</p>

<h3 id="bt">Bluetooth MIDI</h3>
{{screen:bt/00_menu.png|MENU: BLUETOOTH}}
<p><b>В FREITAKT пока недоступно.</b> Этот раздел унаследован от Hortator, на котором основан FREITAKT. Сборка FREITAKT с Bluetooth ещё в разработке: в текущих релизах есть только обычная USB-версия, файла <code>-bluetooth.fwsc</code> нет. Она выйдет после полноценной проверки на устройстве. Пока экспериментальная Bluetooth-сборка есть в релизах оригинального Hortator: https://github.com/DeadActive/hortator/releases</p>
<p>Только в сборке с Bluetooth. Меню (удержание <kbd>HOME</kbd>) → пункт <code>BLUETOOTH</code> → <kbd>OCT+</kbd> OPEN.
На этой странице включается Bluetooth, роль, автостарт и сохранённые устройства; <kbd>OCT-</kbd> — назад, <kbd>OCT+</kbd> — OK.
Для компьютера или планшета FM-1 виден как <b>Felucca FM-1</b>. Сообщения <code>BT CONNECTED</code> / <code>BT LOST</code>.
AUTOSTART включает Bluetooth через 5 с после старта. Если держать <kbd>OCT-</kbd> + <kbd>OCT+</kbd> в этот момент,
автостарт пропускается; в безопасном режиме Bluetooth не включается.</p>
{{/screen}}

<h2 id="cheat">7. Сводная таблица комбинаций</h2>
<table class="cheat"><thead><tr><th>Тема</th><th>Комбинация</th><th>Действие</th></tr></thead><tbody>
<tr><td rowspan="9">Навигация</td><td><kbd>HOME</kbd></td><td>HOME ⇄ TRACKS</td></tr>
<tr><td><kbd>HOME</kbd> 0,7 с</td><td>Меню устройства</td></tr>
<tr><td><kbd>EDIT</kbd> / удержание 0,4 с</td><td>SOUND / список пресетов</td></tr>
<tr><td><kbd>ARP</kbd> (короткое нажатие)</td><td>Страницы ARP 1 / 2</td></tr>
<tr><td><kbd>FX</kbd> / удержание 0,4 с</td><td>Страницы FX / PERFORM</td></tr>
<tr><td><kbd>LFO</kbd>, <kbd>SEQ</kbd>, <kbd>GLO</kbd> (тап), <kbd>SAVE</kbd> (тап)</td><td>LFO, PATTERN, глобальные страницы, PROJECT/TOOLS/COPY</td></tr>
<tr><td><kbd class="k">SELECT</kbd></td><td>Страница вперёд/назад; на TRACKS — BPM</td></tr>
<tr><td><kbd class="k">ALGORITHM</kbd></td><td>KEYS вкл: трек; KEYS выкл: NOTE (шагов или трека)</td></tr>
<tr><td><kbd class="k">PRESETS</kbd></td><td>Следующий/предыдущий пресет трека</td></tr>
<tr><td rowspan="5">Треки</td><td><kbd>SEL</kbd> + чёрная 1–6, белая 1–6 на HOME/звуке</td><td>Выбор трека</td></tr>
<tr><td><kbd>SEQ</kbd> + чёрная 1–6</td><td>Mute</td></tr>
<tr><td><kbd>ARP</kbd> + чёрная 1–6</td><td>Solo</td></tr>
<tr><td><kbd>ARP</kbd> + F#5</td><td>Режим solo TOGGLE/MOMENTARY</td></tr>
<tr><td><kbd>ARP</kbd> + белая (KEYS вкл)</td><td>Живой ретриггер ноты</td></tr>
<tr><td rowspan="6">Шаги</td><td>тап шага / удержание 0,3 с</td><td>Вкл/выкл / удержанный шаг</td></tr>
<tr><td>шаг + <kbd class="k">KNOB 1–4</kbd> (PATTERN, TRACKS)</td><td>PROB / RATCH / ACC / NUDGE</td></tr>
<tr><td>шаг(и) + <kbd class="k">ALGORITHM</kbd> (KEYS выкл)</td><td>Нота шагов</td></tr>
<tr><td><kbd>OCT+</kbd> + шаг</td><td>Акцент</td></tr>
<tr><td><kbd>OCT-</kbd> / <kbd>OCT+</kbd> (PATTERN, TRACKS)</td><td>Банк шагов</td></tr>
<tr><td><kbd>REC</kbd> 0,4 с</td><td>FILL, пока удержана</td></tr>
<tr><td rowspan="4">Локи</td><td>KEYS выкл: шаг + ручка</td><td>Parameter lock</td></tr>
<tr><td>KEYS выкл: шаг + MODEL</td><td>Machine lock</td></tr>
<tr><td>шаг + <kbd>OCT-</kbd></td><td>Стереть локи страницы</td></tr>
<tr><td>шаг + <kbd>OCT-</kbd> 0,6 с</td><td>Стереть все локи шага</td></tr>
<tr><td rowspan="5">Копирование</td><td>шаг(и) + <kbd>REC</kbd> / <kbd>PLAY</kbd></td><td>Копировать / вставить шаги</td></tr>
<tr><td><kbd>SAVE</kbd> + <kbd>REC</kbd> / <kbd>PLAY</kbd></td><td>Копировать / вставить трек</td></tr>
<tr><td><kbd>GLO</kbd> + <kbd>REC</kbd> / <kbd>PLAY</kbd></td><td>Копировать / вставить паттерн</td></tr>
<tr><td><kbd>REC</kbd> + <kbd>SEL</kbd> 5 с</td><td>Очистить трек</td></tr>
<tr><td>Всплывающее окно + <kbd>OCT-</kbd></td><td>Отменить правку ручки</td></tr>
<tr><td rowspan="4">Паттерны</td><td><kbd>GLO</kbd> + белая 1–4</td><td>Паттерн A–D в очередь</td></tr>
<tr><td><kbd>GLO</kbd> + чёрная 1–8</td><td>Вариация 1–8 в очередь</td></tr>
<tr><td><kbd>GLO</kbd> + 2+ белых (+ чёрные)</td><td>Цепочка</td></tr>
<tr><td><kbd>SAVE</kbd> 0,4 с + клавиши</td><td>Карта переключения</td></tr>
<tr><td rowspan="4">Транспорт и запись</td><td><kbd>PLAY</kbd></td><td>Старт/стоп</td></tr>
<tr><td><kbd>REC</kbd> на TRACKS</td><td>Взвести выбранный трек</td></tr>
<tr><td><kbd>REC</kbd> на других страницах</td><td>REC ALL вкл/выкл</td></tr>
<tr><td><kbd>SEL</kbd> (тап)</td><td>KEYS; <kbd>OCT-</kbd>/<kbd>OCT+</kbd> — октава</td></tr>
<tr><td rowspan="2">Диалоги и меню</td><td><kbd>OCT+</kbd> / <kbd>OCT-</kbd></td><td>YES / NO (в меню: следующее значение / выход)</td></tr>
<tr><td>LOAD/SAVE/PASTE/TOOLS</td><td>Два щелчка ручки</td></tr>
<tr><td rowspan="4">Включение</td><td>держать <kbd>SEQ</kbd></td><td>SAFE START</td></tr>
<tr><td>держать <kbd>OCT-</kbd> + <kbd>OCT+</kbd></td><td>Калибровка кнопок и ручек</td></tr>
<tr><td><kbd>OCT-</kbd> + <kbd>OCT+</kbd> 5 с во время работы</td><td>Режим загрузчика чипа (UBOOT), см. раздел 8</td></tr>
<tr><td>любая клавиша на заставке</td><td>Пропустить заставку</td></tr>
</tbody></table>

<h2 id="safety">8. Безопасность и восстановление</h2>
<h3 id="safestart">SAFE START</h3>
{{screen:safe_start.png|SAFE START}}
<p>Выключите FM-1, <b>держите <kbd>SEQ</kbd></b> и включите. Появится <code>SAFE START</code> /
<code>NO AUDIO - USB UPDATE READY</code> / <code>POWER OFF TO LEAVE</code>.</p>
<ul>
<li>Не загружается ни один паттерн, нет звука, все светодиоды погашены, панель не реагирует, Bluetooth не стартует.</li>
<li>USB работает: можно обновить прошивку или вернуть заводскую.</li>
<li>Чтобы выйти, выключите питание.</li>
</ul>
<p>Используйте после экрана сбоя, повторяющихся перезагрузок или пустого экрана.</p>
{{/screen}}
<h3 id="stock">Возврат на заводскую прошивку M-VAVE</h3>
<div class="warn"><b>ВАЖНО: используйте V15 с The Firmware Hub, а НЕ V16 с m-vave.com.</b> На сайте M-VAVE теперь есть только V16,
а V16 <b>не ставится</b> поверх FREITAKT через M-UPGRADE: обновление обрывается до записи (таймаут, ошибка 258),
и кажется, что FM-1 «не определяется». Ничего не стирается. Прямой откат на V16 пока не поддерживается.</div>
<ol>
<li>Подключите FM-1 кабелем USB с данными (если не отвечает — включите с зажатой SEQ, SAFE START).</li>
<li>Откройте <span class="mono">thefirmwarehub.com/#official</span> в Chrome или Edge и нажмите <b>Back to official V15</b>.</li>
<li>С V15 можно обновиться до V16 через M-UPGRADE (<span class="mono">www.m-vave.com/download</span>) или снова поставить FREITAKT.</li>
</ol>
<h3 id="never">Что никогда не меняется</h3>
<ul>
<li><b>Загрузчик обновлений</b> (на USB виден как <code>Felucca Update</code>, протокол M-UPGRADE) пишет только область прошивки
(флеш с 0x4000). Загрузочную область чипа он не трогает, поэтому путь обновления остаётся всегда.</li>
<li>Встроенный в чип режим загрузки (UBOOT) стереть невозможно. Вход: держать <kbd>OCT-</kbd> + <kbd>OCT+</kbd> во время работы.
Через 2 с начнётся отсчёт (отпустите — отмена), на 5 с — <code>UBOOT</code>. Нужен только для восстановления с компьютера
(<span class="mono">docs/RECOVERY.md</span> в репозитории: инструмент пишет только область 0x4000–0x93000 и не трогает загрузочную область,
ключ чипа и область данных).</li>
<li>Паттерны, сохранённые 8-трековым Hortator, FREITAKT не читает (другой формат).</li>
</ul>
<div class="warn">Прошивка неофициальная, вы используете её на свой риск. M-VAVE за неё не отвечает.</div>
'''
