# FREITAKT 1.0.3

Interim release with PERFORM (FX live) improvements.

## What's new

- **Reset FX knobs in PERFORM**
  - FX + turn SELECT puts the last-turned FX knob back to 0.
  - FX + turn PRESETS resets all four: FILT, CRUSH, THROW, DEPTH.
- **Sound snapshot** (like TEMP SAVE / RELOAD on the Model:Cycles)
  - FX + OCT+ stores every track's sound (machine, SOUND, ENV, FILTER, LFO, FX, ARP, level, pan) and the FX knobs.
  - FX + OCT- goes back to the snapshot.
  - Steps, locks, mutes and lengths are not touched. The snapshot lives in memory only and is lost at power-off.
- **FX knobs saved with the project**: FILT, CRUSH, THROW and DEPTH are stored by SAVE and restored by LOAD.
  Older projects load with them at 0. The web editor keeps them.
- **Bigger PERFORM screen**: no knob pictures, all effects fit large on one page. Turning a knob shows its
  parameter full-screen; holding an effect key shows that effect full-screen.
- **Shorter popups**: knob popups, the preset list and messages close after 1.5 s (was 3 s). OCT- still undoes
  while a popup is up, and turning the same knob again within 5 s continues the same edit.

## Install

- File: `freitakt-1.0.3.fwsc`
- SHA-256: `51371d178a9647f9299d464538b92bb40bb2e7152477547c2d51b3d5dbac765a`
- Easiest way: open `FREITAKT-installer.html` in Chrome or Edge, connect the FM-1 by USB, press Install.
- To go back to the stock firmware, use V15 from https://thefirmwarehub.com/#official (not V16 from m-vave.com).

---

# FREITAKT 1.0.3 (RU)

Промежуточный релиз: улучшения PERFORM (FX live).

## Что нового

- **Сброс ручек FX в PERFORM**
  - FX + поворот SELECT — вернуть в 0 ручку FX, которую крутили последней.
  - FX + поворот PRESETS — сбросить все четыре: FILT, CRUSH, THROW, DEPTH.
- **Снимок звука** (как TEMP SAVE / RELOAD в Model:Cycles)
  - FX + OCT+ — запомнить звук всех треков (машина, SOUND, ENV, FILTER, LFO, FX, ARP, уровень, панорама) и ручки FX.
  - FX + OCT- — вернуться к снимку.
  - Шаги, локи, mute и длины не трогаются. Снимок хранится только в памяти и пропадает при выключении.
- **Ручки FX сохраняются в проект**: FILT, CRUSH, THROW, DEPTH записываются при SAVE и возвращаются при LOAD.
  Старые проекты загружаются с ними в 0. Веб-редактор их сохраняет.
- **Крупный экран PERFORM**: без картинок ручек, все эффекты крупно на одной странице. При повороте ручки — её
  параметр на весь экран, при зажатой клавише эффекта — этот эффект на весь экран.
- **Короче всплывающие окна**: окна ручек, список пресетов и сообщения закрываются через 1,5 с (было 3 с). OCT-
  по-прежнему отменяет правку, пока окно открыто; повторный поворот той же ручки в течение 5 с продолжает ту же правку.

## Установка

- Файл: `freitakt-1.0.3.fwsc`
- SHA-256: `51371d178a9647f9299d464538b92bb40bb2e7152477547c2d51b3d5dbac765a`
- Проще всего: открыть `FREITAKT-installer.html` в Chrome или Edge, подключить FM-1 по USB, нажать Install.
- Откат на заводскую прошивку — только V15 с https://thefirmwarehub.com/#official (не V16 с m-vave.com).
