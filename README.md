# M5Tab5 Starter

A starter template for building your own apps on [M5Tab5](https://docs.m5stack.com/en/products/sku/k145).
*This starter template was created by DeepSeek V4 flash from [M5Tab5 User Demo](https://github.com/m5stack/M5Tab5-UserDemo.git) by M5Stack.* 
*This LLM also added screen rotations and correct movement with mouse in other orientations,*

It boots straight into a minimal template app, with full hardware support
(HAL, desktop simulator and ESP-IDF targets) kept intact.

## Layout

```
app/
  apps/
    app_starter/    # Demo app that boots by default (counter + rotation)
    app_template/   # Clean template to copy when creating a new app
    app_installer.h # Register your apps here
    app_generator.py# Script to scaffold a new app
    utils/          # Reusable helpers (audio, math, ui)
  hal/              # Hardware abstraction layer interface
  shared/           # Cross-app shared data
  assets/           # LVGL image assets
platforms/
  desktop/          # SDL2 desktop simulator
  tab5/             # ESP-IDF target for the M5Tab5
```

## Build

### Fetch Dependencies

```bash
python ./fetch_repos.py
```

## Desktop Build

#### Tool Chains

```bash
sudo apt install build-essential cmake libsdl2-dev
```

#### Build

```bash
mkdir build && cd build
```

```bash
cmake .. && make -j8
```

#### Run

```bash
./desktop/app_desktop_build
```

## IDF Build

#### Tool Chains

[ESP-IDF v5.4.2](https://docs.espressif.com/projects/esp-idf/en/v5.4.2/esp32s3/index.html)

#### Build

```bash
cd platforms/tab5
```

```bash
idf.py build
```

> Note: app sources are picked up via CMake globbing at configure time. After
> adding or removing files under `app/`, re-run the configure step:

```bash
idf.py reconfigure
```

#### Flash

```bash
idf.py flash
```

## Creating a New App

```bash
python ./app/apps/app_generator.py
```

This scaffolds an app from `app_template`, then registers it in
`app/apps/app_installer.h`. Tweak `on_install_apps()` to choose which app
starts first (by default `app_starter` is installed).

## Acknowledgments

This project references the following open-source libraries and resources:

- https://github.com/m5stack/M5Tab5-UserDemo
- https://github.com/lvgl/lvgl
- https://www.heroui.com
- https://github.com/Forairaaaaa/smooth_ui_toolkit
- https://github.com/Forairaaaaa/mooncake
- https://github.com/Forairaaaaa/mooncake_log
- https://github.com/alexreinert/piVCCU/blob/master/kernel/rtc-rx8130.c
- https://components.espressif.com/components/espressif/esp_cam_sensor
- https://components.espressif.com/components/espressif/esp_ipa
- https://components.espressif.com/components/espressif/esp_sccb_intf
- https://components.espressif.com/components/espressif/esp_video
- https://components.espressif.com/components/espressif/esp_lvgl_port
- https://github.com/jarzebski/Arduino-INA226
- https://github.com/boschsensortec/BMI270_SensorAPI
