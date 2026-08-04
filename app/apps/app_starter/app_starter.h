/**
 * @file app_starter.h
 * @author Forairaaaaa
 * @brief Starter demo app: counter + runtime display rotation
 * @version 0.1
 * @date <date></date>
 *
 * @copyright Copyright (c) 2024
 *
 */
#pragma once
#include <mooncake.h>
#include <smooth_ui_toolkit.h>
#include <smooth_lvgl.h>
#include <memory>
#include <cstdint>

class AppStarter : public mooncake::AppAbility {
public:
    AppStarter();

    void onCreate() override;
    void onOpen() override;
    void onRunning() override;
    void onClose() override;

private:
    void update_counter_label();
    void update_rotate_button();

    uint32_t _count       = 0;
    bool _is_landscape    = false;

    std::unique_ptr<smooth_ui_toolkit::lvgl_cpp::Label> _label_title;
    std::unique_ptr<smooth_ui_toolkit::lvgl_cpp::Label> _label_subtitle;
    std::unique_ptr<smooth_ui_toolkit::lvgl_cpp::Label> _label_counter;
    std::unique_ptr<smooth_ui_toolkit::lvgl_cpp::Button> _btn_increment;
    std::unique_ptr<smooth_ui_toolkit::lvgl_cpp::Button> _btn_reset;
    std::unique_ptr<smooth_ui_toolkit::lvgl_cpp::Button> _btn_rotate;
};
