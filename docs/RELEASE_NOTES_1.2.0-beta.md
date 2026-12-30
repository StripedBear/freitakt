# FREITAKT 1.2.0 beta: USB audio on Mac, banks that stay put

> **Beta.** I have not yet tested these fixes on my own FM-1 (I'm moving house and will be back after Christmas).
> The Mac audio fix has been confirmed by a tester on an M1 MacBook Pro. If something breaks, go back to 1.1.0
> (see Install below) and please open an issue.

## 🍎 USB audio on macOS

- The FM-1 now shows up on a Mac as a **2-channel 44.1 kHz audio input** (Audio MIDI Setup), not only as MIDI.
- macOS 13-15 ignored the audio part because of the order the interfaces were listed in. The FM-1 now lists
  audio first, then MIDI. Windows, Linux and MIDI work as before.
- Thanks to **syndband-stack** for testing, for finding the cause and for the fix.

## 🎹 The chosen bank stays on every page (issue #4)

- A bank chosen with **OCT− / OCT+** on PATTERN or TRACKS now stays on SOUND and every other page, also
  while the pattern plays. A parameter lock on steps 17-64 now goes on the step you chose.
- Before, the keys followed the playhead on those pages, so a lock could land on the same step of another bank.
- The top bar shows **`BANK n`** while a bank is chosen. **OCT+ on the last bank** switches back to following the
  playhead (the default at power-on).
- Thanks to **ukslim** for the clear report and the test.

## Install

- File: `freitakt-1.2.0-beta.fwsc`
- SHA-256: `89cbe1ed6b47c207d11367dbfecddf29aa897a5bd3f8823c17065d384b9b8f93`
- Easiest way: open `FREITAKT-installer.html` in Chrome or Edge, connect the FM-1 by USB, press Install.
- The ABOUT page shows `1.2-BETA`.
- Projects from 1.0.x and 1.1.0 load as they are.
- To go back to 1.1.0, install `freitakt-1.1.0.fwsc` from the 1.1.0 release the same way.
- To go back to the stock firmware, use V15 from https://thefirmwarehub.com/#official (not V16 from m-vave.com).
- Bluetooth is not part of FREITAKT yet (the manual chapter comes from Hortator).

---

# FREITAKT 1.2.0 beta: USB-аудио на Mac, банк не убегает (RU)

> **Бета.** Сам я эти исправления на своём FM-1 ещё не проверил (переезжаю, вернусь к этому после Рождества).
> Исправление аудио на Mac подтвердил тестер на MacBook Pro M1. Если что-то сломалось, вернитесь на 1.1.0
> (см. «Установка») и, пожалуйста, откройте issue.

## 🍎 USB-аудио на macOS

- На Mac FM-1 теперь виден как **2-канальный аудиовход 44,1 кГц** (Audio MIDI Setup), а не только как MIDI.
- macOS 13-15 не замечала аудиочасть из-за порядка интерфейсов. Теперь FM-1 сообщает сначала аудио, потом MIDI.
  На Windows и Linux и для MIDI всё работает как раньше.
- Спасибо **syndband-stack** за тесты, найденную причину и исправление.

## 🎹 Выбранный банк держится на всех страницах (issue #4)

- Банк, выбранный **OCT− / OCT+** на PATTERN или TRACKS, теперь остаётся и на SOUND, и на остальных страницах,
  в том числе во время воспроизведения. Лок параметра на шагах 17-64 ставится на тот шаг, который вы выбрали.
- Раньше на этих страницах клавиши шли за плейхедом, и лок мог попасть на такой же шаг другого банка.
- Пока банк выбран, в верхней строке видно **`BANK n`**. **OCT+ на последнем банке** возвращает следование за
  плейхедом (так по умолчанию после включения).
- Спасибо **ukslim** за подробный отчёт и тест.

## Установка

- Файл: `freitakt-1.2.0-beta.fwsc`
- SHA-256: `89cbe1ed6b47c207d11367dbfecddf29aa897a5bd3f8823c17065d384b9b8f93`
- Проще всего: открыть `FREITAKT-installer.html` в Chrome или Edge, подключить FM-1 по USB, нажать Install.
- На странице ABOUT видно `1.2-BETA`.
- Проекты из 1.0.x и 1.1.0 загружаются как есть.
- Вернуться на 1.1.0: так же установить `freitakt-1.1.0.fwsc` из релиза 1.1.0.
- Откат на заводскую прошивку только через V15 с https://thefirmwarehub.com/#official (не V16 с m-vave.com).
- Bluetooth в FREITAKT пока нет (глава в мануале унаследована от Hortator).
