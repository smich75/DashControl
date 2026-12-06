#include <stdio.h>
#include <gui.h>
#include <freertos/FreeRTOS.h>

GUI *gui=GUI::get();

extern "C" void app_main(void) {
    GUI::get()->initialize();
    lv_lock();
    lv_obj_t *btn=lv_button_create(lv_screen_active());
    lv_obj_set_size(btn, 256, 128);
    lv_obj_center(btn);
    lv_obj_t *lab=lv_label_create(btn);
    lv_label_set_text(lab, "Test pulsante");
    lv_obj_center(lab);
    lv_unlock();
    while (1)   {
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}
