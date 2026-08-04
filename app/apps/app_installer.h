/*
 * SPDX-FileCopyrightText: 2025 M5Stack Technology CO LTD
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <mooncake.h>
#include <memory>
#include <hal/hal.h>
#include "app_starter/app_starter.h"
/* Header files locator (Don't remove) */

/**
 * @brief App install callback
 *
 * @param mooncake
 */
inline void on_install_apps()
{
    // Install the starter demo app (default entry point)
    mooncake::GetMooncake().installApp(std::make_unique<AppStarter>());
    // Copy app/apps/app_template to start a new app, then install it here
    /* Install app locator (Don't remove) */
}
