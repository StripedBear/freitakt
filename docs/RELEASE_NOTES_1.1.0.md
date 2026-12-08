# FREITAKT 1.1.0: Scenes & Slides

Your FM-1 is now something you can **play**, not just program. This release adds the two moves that make
Elektron boxes so much fun live: **scene crossfading** and **parameter slides**.

## 🎚 Scenes A/B + crossfader

Store two complete sounds of your whole groove and morph between them with one knob, Octatrack-style.

| Combo | Does |
|---|---|
| **FX + OCT+** | store **scene A** |
| **FX + REC** | store **scene B** |
| **FX + turn ALGORITHM** | **crossfade A ↔ B** |
| **FX + OCT−** | jump back to **A** |

- Every smooth knob on every track blends: SOUND, ENV, FILTER, LFO, FX, level, pan.
- Switches (machine, filter type, ARP mode) stay where they are, so nothing clicks or jumps.
- A big full-screen orange/black fader shows where you are between A and B.
- Build a filtered intro as A and a wide-open drop as B, then ride the fader.
- Scenes live in memory and are lost at power-off.

## 〰 Parameter slide

Elektron's parameter slide: a step's locks **glide** into the next step instead of jumping.

- Hold a step and turn **KNOB 3** right for **SLIDE ON** (left turns it off).
- Over that step every locked parameter glides to the next step's value: filter sweeps, decay swells, pan moves.
- **Notes and PITCH glide too, on every machine**: 303-style bass slides on ACID, chord glides on CHORD,
  pitch-bent kicks, toms and samples.
- Slides are saved with the project, and the web editor keeps them.
- KNOB 3 on a held step used to set the accent; accent is now only on **OCT+ + step** (as before).

## ✨ Also

- SCENE A / SCENE B / RELOAD A messages are big and full-screen.
- Fixed: big popups (scenes, PERFORM knobs) flickered while a knob was turned quickly.

## Install

- File: `freitakt-1.1.0.fwsc`
- SHA-256: `4b917b889131abe7d05d6a25580ea7fe21bae9d1c6c1d3e0c7e3f58f06bd9dc0`
- Easiest way: open `FREITAKT-installer.html` in Chrome or Edge, connect the FM-1 by USB, press Install.
- Projects from 1.0.x load as they are.
- To go back to the stock firmware, use V15 from https://thefirmwarehub.com/#official (not V16 from m-vave.com).

---

# FREITAKT 1.1.0: Сцены и скольжение (RU)

Теперь на FM-1 можно **играть**, а не только программировать. В релизе два приёма, за которые любят Elektron:
**кроссфейд сцен** и **скольжение параметров**.

## 🎚 Сцены A/B + кроссфейдер

Запомните два полных звучания всего грува и плавно переходите между ними одной ручкой, как на Octatrack.

| Комбинация | Действие |
|---|---|
| **FX + OCT+** | запомнить **сцену A** |
| **FX + REC** | запомнить **сцену B** |
| **FX + поворот ALGORITHM** | **кроссфейдер A ↔ B** |
| **FX + OCT−** | вернуться к **A** |

- Плавно смешиваются все непрерывные ручки всех треков: SOUND, ENV, FILTER, LFO, FX, громкость, панорама.
- Переключатели (машина, тип фильтра, режим ARP) не меняются, поэтому ничего не щёлкает и не прыгает.
- Крупный оранжево-чёрный фейдер на весь экран показывает положение между A и B.
- Сделайте приглушённое интро сценой A, а открытый дроп сценой B, и ведите фейдер.
- Сцены хранятся в памяти и пропадают при выключении.

## 〰 Скольжение параметров

Как parameter slide у Elektron: локи шага **плавно перетекают** в следующий шаг, а не прыгают.

- Зажмите шаг и поверните **KNOB 3** вправо: **SLIDE ON** (влево выключает).
- На этом шаге каждый залоченный параметр плавно идёт к значению следующего шага: проходы фильтра, нарастание
  затухания, движение панорамы.
- **Ноты и PITCH тоже скользят, на всех машинах**: глайды баса в духе 303 на ACID, скольжение аккордов на CHORD,
  питч-бенды бочки, томов и сэмплов.
- Скольжение сохраняется в проект, веб-редактор его не теряет.
- KNOB 3 на зажатом шаге раньше ставил акцент; теперь акцент только через **OCT+ + шаг** (как и раньше).

## ✨ Ещё

- Сообщения SCENE A / SCENE B / RELOAD A крупные, на весь экран.
- Исправлено: большие окна (сцены, ручки PERFORM) мерцали при быстром повороте ручки.

## Установка

- Файл: `freitakt-1.1.0.fwsc`
- SHA-256: `4b917b889131abe7d05d6a25580ea7fe21bae9d1c6c1d3e0c7e3f58f06bd9dc0`
- Проще всего: открыть `FREITAKT-installer.html` в Chrome или Edge, подключить FM-1 по USB, нажать Install.
- Проекты из 1.0.x загружаются как есть.
- Откат на заводскую прошивку только через V15 с https://thefirmwarehub.com/#official (не V16 с m-vave.com).
