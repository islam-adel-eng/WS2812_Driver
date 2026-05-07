# Description
A very basic demonstration of using esp32's RMT to control a WS2812 RGB LED. I built it a long time ago to break into "drivers" and get a sense of what it is like to read a [datasheet](https://www.superlightingled.com/PDF/WS2818.pdf) and build a driver from it. I am yet to explore better file structuring and conventions to produce a useable driver that does more than "just work" and is more streamlined.

It is far from a complete driver, but it posesses fundamental functionality :)
- Pin control (has to support RMT, refer to https://docs.espressif.com/projects/esp-idf/en/v6.0.1/esp32-s3/api-reference/peripherals/rmt.html)
- RGB color setting
- Brightness setting

# Useage
If you would like to test it yourself, do the following:

```C
git clone https://github.com/islam-adel-eng/WS2812_Driver.git
```

extract the folder, connect your esp32, and run the following commands in `WS2812_Driver/`
```C
esp-idf

idf.py set-target [target esp32 chip]

idf.py flash 
```
