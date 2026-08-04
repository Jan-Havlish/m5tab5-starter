/**
 * @file app_starter.cpp
 * @author Forairaaaaa
 * @brief Starter demo app: counter + runtime display rotation
 * @version 0.1
 * @date <date></date>
 *
 * @copyright Copyright (c) 2024
 *
 */
#include "app_starter.h"
#include <hal/hal.h>
#include <mooncake.h>
#include <mooncake_log.h>
#include <smooth_ui_toolkit.h>
#include <smooth_lvgl.h>

using namespace mooncake;
using namespace smooth_ui_toolkit;
using namespace smooth_ui_toolkit::lvgl_cpp;

AppStarter::AppStarter()
{
    setAppInfo().name = "AppStarter";
}

void AppStarter::onCreate()
{
    mclog::tagInfo(getAppInfo().name, "on create");

    open();
}

void AppStarter::onOpen()
{
    mclog::tagInfo(getAppInfo().name, "on open");

    LvglLockGuard lock;

    // Base screen
    lv_obj_remove_flag(lv_screen_active(), LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(lv_screen_active(), lv_color_hex(0xF2F3F5), LV_PART_MAIN);

    // Title
    _label_title = std::make_unique<Label>(lv_screen_active());
    _label_title->setText("M5Tab5 Starter");
    _label_title->setTextFont(&lv_font_montserrat_28);
    _label_title->setTextColor(lv_color_hex(0x222222));
    _label_title->align(LV_ALIGN_CENTER, 0, -260);

    // Subtitle
    _label_subtitle = std::make_unique<Label>(lv_screen_active());
    _label_subtitle->setText("Tap the button to count");
    _label_subtitle->setTextFont(&lv_font_montserrat_18);
    _label_subtitle->setTextColor(lv_color_hex(0x888888));
    _label_subtitle->align(LV_ALIGN_CENTER, 0, -200);

    // Counter
    _label_counter = std::make_unique<Label>(lv_screen_active());
    _label_counter->setTextFont(&lv_font_montserrat_28);
    _label_counter->setTextColor(lv_color_hex(0x333333));
    _label_counter->align(LV_ALIGN_CENTER, 0, -40);
    update_counter_label();

    // Increment button
    _btn_increment = std::make_unique<Button>(lv_screen_active());
    _btn_increment->setSize(220, 68);
    _btn_increment->setRadius(16);
    _btn_increment->setBgColor(lv_color_hex(0x4C6FFF));
    _btn_increment->setBorderWidth(0);
    _btn_increment->align(LV_ALIGN_CENTER, 0, 60);
    _btn_increment->label().setText("Increment");
    _btn_increment->label().setTextFont(&lv_font_montserrat_24);
    _btn_increment->label().setTextColor(lv_color_hex(0xFFFFFF));
    _btn_increment->onClick().connect([this]() {
        _count++;
        update_counter_label();
    });

    // Reset button
    _btn_reset = std::make_unique<Button>(lv_screen_active());
    _btn_reset->setSize(220, 68);
    _btn_reset->setRadius(16);
    _btn_reset->setBgColor(lv_color_hex(0xFFFFFF));
    _btn_reset->setBorderWidth(2);
    _btn_reset->setBorderColor(lv_color_hex(0xCCCCCC));
    _btn_reset->align(LV_ALIGN_CENTER, 0, 150);
    _btn_reset->label().setText("Reset");
    _btn_reset->label().setTextFont(&lv_font_montserrat_24);
    _btn_reset->label().setTextColor(lv_color_hex(0x444444));
    _btn_reset->onClick().connect([this]() {
        _count = 0;
        update_counter_label();
    });

    // Rotate button: toggle between portrait (0) and landscape (90) at runtime
    _btn_rotate = std::make_unique<Button>(lv_screen_active());
    _btn_rotate->setSize(220, 68);
    _btn_rotate->setRadius(16);
    _btn_rotate->setBgColor(lv_color_hex(0xFFFFFF));
    _btn_rotate->setBorderWidth(2);
    _btn_rotate->setBorderColor(lv_color_hex(0xCCCCCC));
    _btn_rotate->align(LV_ALIGN_CENTER, 0, 240);
    _btn_rotate->label().setTextFont(&lv_font_montserrat_24);
    _btn_rotate->label().setTextColor(lv_color_hex(0x444444));
    _btn_rotate->onClick().connect([this]() {
        _is_landscape = !_is_landscape;
        GetHAL()->setDisplayRotation(_is_landscape ? LV_DISPLAY_ROTATION_90 : LV_DISPLAY_ROTATION_0);
        update_rotate_button();
    });
    update_rotate_button();
}

void AppStarter::onRunning()
{
}

void AppStarter::onClose()
{
    mclog::tagInfo(getAppInfo().name, "on close");

    LvglLockGuard lock;

    _label_title.reset();
    _label_subtitle.reset();
    _label_counter.reset();
    _btn_increment.reset();
    _btn_reset.reset();
    _btn_rotate.reset();
}

void AppStarter::update_counter_label()
{
    if (_label_counter) {
        _label_counter->setText("Count: " + std::to_string(_count));
    }
}

void AppStarter::update_rotate_button()
{
    if (_btn_rotate) {
        _btn_rotate->label().setText(_is_landscape ? "Rotate: Landscape" : "Rotate: Portrait");
    }
}
