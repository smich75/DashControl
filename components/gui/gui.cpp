#include "gui.h"
#include <bsp/esp32_p4_wifi6_touch_lcd_7b.h>

GUI *GUI::ptr = NULL;

GUI * GUI::get()    {
    if (ptr == NULL)  {
        ptr = new GUI;
    }
    return ptr;
}

void GUI::initialize()  {
    bsp_display_cfg_t cfg = {
        .lv_adapter_cfg = ESP_LV_ADAPTER_DEFAULT_CONFIG(),
        .rotation = ESP_LV_ADAPTER_ROTATE_180,
        .tear_avoid_mode = ESP_LV_ADAPTER_TEAR_AVOID_MODE_TRIPLE_PARTIAL,
        .touch_flags = {
            .swap_xy = 0,
            .mirror_x = 0,
            .mirror_y = 0,
        },
    };
    disp=bsp_display_start_with_config(&cfg);
    bsp_display_brightness_set(100);
    initialize_theme();
}
