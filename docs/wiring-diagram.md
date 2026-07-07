# Wiring Diagram

## I2C Bus (RDA5807 + OLED, sharing SDA/SCL)

| Arduino Nano | RDA5807 | OLED SSD1306 |
|--------------|---------|--------------|
| 5V           | VCC     | VCC          |
| GND          | GND     | GND          |
| A4 (SDA)     | SDA     | SDA          |
| A5 (SCL)     | SCL     | SCL          |

## Tombol (Buttons)

Semua tombol pakai `INPUT_PULLUP`, jadi satu kaki ke pin digital, kaki lainnya ke GND. Tidak perlu resistor eksternal.

| Arduino Nano Pin | Fungsi      |
|-------------------|-------------|
| D2                | Seek Up     |
| D3                | Seek Down   |
| D4                | Volume Up   |
| D5                | Volume Down |

## Audio Output

RDA5807 punya output audio analog (L/R) yang levelnya kecil, jadi butuh amplifier (mis. PAM8403) sebelum ke speaker.

| RDA5807 | Amplifier |
|---------|-----------|
| L OUT   | IN L      |
| R OUT   | IN R      |
| GND     | GND       |

Amplifier lalu disambung ke speaker dan sumber daya 5V terpisah (atau share dengan 5V Nano kalau arusnya cukup).

## Diagram Sederhana (ASCII)

```
                +------------------+
                |   Arduino Nano   |
                |                  |
   5V  --------->| 5V            A4|<--- SDA ---+---> RDA5807 SDA
   GND --------->| GND           A5|<--- SCL ---+---> RDA5807 SCL
                |                  |            |
                |               D2|<--- Seek Up (button to GND)
                |               D3|<--- Seek Down (button to GND)
                |               D4|<--- Vol Up (button to GND)
                |               D5|<--- Vol Down (button to GND)
                +------------------+            |
                                                 +---> OLED SDA
                                                 +---> OLED SCL

   RDA5807 L/R OUT ---> Amplifier IN ---> Speaker
```

> Catatan: gambar skematik visual (Fritzing/KiCad) belum dibuat. Kalau perlu, tambahkan file `.fzz`/`.kicad_sch` di folder `docs/` ini.
