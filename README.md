# Nano FM Receiver

Radio FM sederhana pakai Arduino Nano, modul tuner RDA5807, dan display OLED SSD1306.

## Fitur

- Tuning otomatis (seek up/down) via 2 tombol
- Kontrol volume via 2 tombol
- Tampilan frekuensi, status stereo/mono, RSSI, dan volume di OLED

## Struktur Project

```
nano-fm-receiver/
├── README.md
├── platformio.ini
├── src/
│   └── main.cpp
├── docs/
│   ├── wiring-diagram.md
│   └── components.md
├── lib/
└── .gitignore
```

## Hardware

Lihat detail lengkap di [docs/components.md](docs/components.md) dan [docs/wiring-diagram.md](docs/wiring-diagram.md).

Ringkasnya:
- Arduino Nano (ATmega328P)
- Modul RDA5807M (I2C)
- OLED SSD1306 128x64 (I2C)
- 4 push button (seek up/down, volume up/down)
- Modul amplifier + speaker

## Build & Upload (PlatformIO)

```bash
pio run -t upload
pio device monitor
```

Kalau Nano yang dipakai punya bootloader baru (upload gagal/timeout dengan setting default), ubah `platformio.ini`:

```ini
board = nanoatmega328new
upload_speed = 115200
```

## Build & Upload (Arduino IDE)

1. Rename `src/main.cpp` jadi `nano-fm-receiver.ino` dan taruh di folder dengan nama yang sama.
2. Install library lewat Library Manager:
   - `PU2CLR RDA5807`
   - `Adafruit SSD1306`
   - `Adafruit GFX Library`
3. Pilih board **Arduino Nano** dan processor **ATmega328P (Old Bootloader)** kalau upload gagal dengan setting default.
4. Upload seperti biasa.

## Library yang Dipakai

- [PU2CLR RDA5807](https://github.com/pu2clr/RDA5807) — driver tuner FM
- [Adafruit SSD1306](https://github.com/adafruit/Adafruit_SSD1306) — driver OLED
- [Adafruit GFX Library](https://github.com/adafruit/Adafruit-GFX-Library) — dependency rendering teks/grafik

## TODO

- [ ] Simpan frekuensi terakhir ke EEPROM biar tidak reset tiap nyala
- [ ] Tambah rotary encoder sebagai alternatif tuning manual
- [ ] Preset channel favorit
