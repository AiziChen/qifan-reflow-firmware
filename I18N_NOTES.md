# Multi-language UI (I18N) notes

## Supported languages
Default: **English**.

| Language   | Code (`lang_t`) | Text column | Glyphs           |
|------------|-----------------|-------------|------------------|
| English    | `LANG_EN` (0)   | 0           | ASCII 8x16       |
| 中文       | `LANG_ZH` (1)   | 1 (简体) / 2 (繁體, 找羊风格, selected by "UI style") | 16x16 |
| Deutsch    | `LANG_DE` (2)   | 3           | 8x16 (accents)   |
| Français   | `LANG_FR` (3)   | 4           | 8x16 (accents)   |
| 日本語     | `LANG_JA` (4)   | 5           | 16x16 (kana/kanji) |
| Italiano   | `LANG_IT` (5)   | 6           | 8x16 (accents)   |
| Русский    | `LANG_RU` (6)   | 7           | 8x16 (Cyrillic)  |

The language is chosen in the settings menu: **Language** (between "UI style" and "PID tune").
Rotate to browse (the name is shown in its own language), press to confirm. The choice is saved to EEPROM.

## Text rendering (`include/i18n.h`, `src/i18n.cpp`)
* All UI strings are UTF-8 and go through `i18n_text()`, `i18n_text_center()` or `i18n_printf()`.
* Glyphs: ASCII from `F8X16`, Latin/Cyrillic from `F8X16_EXT` (`include/i18n_font8.h`),
  CJK/kana from `cfont16` (`include/oledfont.h`).
* **Marquee:** a string wider than the free screen width scrolls left continuously
  (1 px every 40 ms, 16 px gap between repeats). Short strings are drawn in place.
  The settings screens are already redrawn every 25 ms by `Ticker`, so no extra scheduling is needed.

## Storage
* `user_datas_t` has a new field `uint8_t language` at the **end** of the struct.
* Defaults to `LANG_EN` (`user_datas_init()`).
* On load, an out-of-range value (e.g. data written by an older firmware) falls back to English.
* Note: devices upgraded from firmware without this field start in English. To keep the old Chinese UI
  after upgrading, set `user_datas.language = LANG_ZH` in the upgrade path.

## Editing translations
Translations live in `tools/i18n/tr.py` (one row per string, 8 columns: EN, ZH-SC, ZH-TC, DE, FR, JA, IT, RU).
The C string tables in `src/ui.cpp` (`back_option`, `menu0_option0`, `page2_str_ptr`, ...) and
`src/set_wifi.cpp` (`conect_wifi`, `wifi_ok`, `wifi_fail`) were generated from it, so after changing
`tr.py` update those tables in the same way (the `[8]` column layout must be kept).

After adding characters that are not yet in the font:

    python3 tools/i18n/glyphs.py

This adds any missing CJK glyphs to `cfont16` (idempotent) and regenerates the Latin/Cyrillic table.
It needs Pillow and the Noto CJK and DejaVu fonts. The bit layout matches the existing `F8X16`/`cfont16`
data (verified against existing glyphs).

## Verification done
* Glyph bitmaps checked against the existing font data, then rendered through the real `i18n.cpp`
  on the host and inspected visually for every string in every language.
* Marquee tested with fixed timestamps (scroll offset advances as expected).
* `ui.cpp`, `set_wifi.cpp`, `i18n.cpp`, `eeprom_flash.cpp`, `user_datas.cpp` pass a syntax check
  against the project headers (ESP8266/Arduino platform headers stubbed).
* Chinese strings were checked against the original firmware: all identical to before.

## Not verified (needs the device)
* Full PlatformIO build with the ESP8266 toolchain (sketch size).
* Free RAM: the new glyph tables (`F8X16_EXT` ~2 KB, new `cfont16` entries ~2.7 KB) are `const` without
  `PROGMEM`, like the existing font data, so they live in RAM on ESP8266. Check `ESP.getFreeHeap()`.
* On-screen look of each language, marquee speed, and the Wi-Fi connect animation.
* Japanese/Cyrillic glyph style (Latin/Cyrillic glyphs are a DejaVu Sans Mono cut; ASCII keeps the
  original bitmap font).

## Hardware test checklist
1. Fresh flash: boots in English; all menus show English text and fit or scroll.
2. Settings > Language: each of the 7 languages shows the correct name; selecting one changes all text
   immediately; power-cycle keeps the choice.
3. Chinese (简体 and 繁體 via "UI style") looks the same as before the change.
4. Long texts (usage tip, "Set network key", PID labels) scroll smoothly and loop.
5. Wi-Fi connect screen shows the connecting animation and result in each language.
6. Factory reset returns to English.
7. Free heap after boot is comparable to the previous firmware.
