/*
 * MIT License
 *
 * Copyright (c) 2025 G2Labs Grzegorz Grzęda
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
//----------------------------------------------------------------------------------------------------------------------
#include <lvgl.h>
#include <zephyr/drivers/display.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
//----------------------------------------------------------------------------------------------------------------------
LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);
//----------------------------------------------------------------------------------------------------------------------
static int ui_create(void) {
    const struct device* display_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));
    if (!device_is_ready(display_dev)) {
        LOG_ERR("Display device not ready, aborting");
        return -1;
    }

    static lv_style_t style_dark;
    lv_style_init(&style_dark);

    lv_style_set_bg_color(&style_dark, lv_color_white());
    lv_style_set_bg_opa(&style_dark, LV_OPA_100);

    lv_style_set_text_color(&style_dark, lv_color_black());
    lv_style_set_border_color(&style_dark, lv_color_black());
    lv_style_set_outline_color(&style_dark, lv_color_black());
    lv_obj_add_style(lv_screen_active(), &style_dark, 0);

    lv_obj_t* label = lv_label_create(lv_screen_active());
    lv_label_set_text(label, "G2L Thing OT UI");
    lv_obj_center(label);

    display_blanking_off(display_dev);

    return 0;
}
//----------------------------------------------------------------------------------------------------------------------
int main(void) {
    LOG_INF("Initializing application");
    int err = ui_create();
    if (err) {
        LOG_ERR("Failed to create UI, error: %d", err);
        return err;
    }

    LOG_INF("Starting application");
    while (1) {
        lv_timer_handler();
        k_sleep(K_MSEC(10));
    }

    return 0;
}
//----------------------------------------------------------------------------------------------------------------------
