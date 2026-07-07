# Komponen

| Komponen                     | Jumlah | Keterangan                                   |
|-------------------------------|:------:|-----------------------------------------------|
| Arduino Nano (ATmega328P)     | 1      | Old bootloader atau new, cek sebelum upload   |
| Modul FM RDA5807M              | 1      | Komunikasi via I2C                            |
| OLED SSD1306 128x64 I2C        | 1      | Alamat default 0x3C                           |
| Push button                    | 4      | Seek Up, Seek Down, Vol Up, Vol Down          |
| Modul amplifier audio (PAM8403 atau sejenis) | 1 | Menguatkan output audio RDA5807 ke speaker |
| Speaker 4-8 ohm                | 1-2    | Sesuai output amplifier                       |
| Resistor pull-up 10k (opsional) | 4     | Kalau tidak pakai INPUT_PULLUP internal       |
| Kabel jumper + breadboard      | -      |                                                |

## Catatan

- RDA5807 dan OLED berbagi bus I2C yang sama (SDA/SCL), jadi cukup satu jalur untuk keduanya.
- Cek dulu apakah Nano yang dipakai pakai bootloader lama atau baru:
  - Bootloader lama → `board = nanoatmega328`, `upload_speed = 57600`
  - Bootloader baru (Nano Every / clone terbaru) → `board = nanoatmega328new`, `upload_speed = 115200`
- Nama fungsi di library PU2CLR RDA5807 bisa sedikit berbeda antar versi. Kalau ada error compile soal `seek()`, `getRssi()`, atau `isStereo()`, cek contoh (examples) yang ikut ter-install bareng library-nya di PlatformIO Home / `.pio/libdeps`.
