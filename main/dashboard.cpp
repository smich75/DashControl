#include "dashboard.h"
#include <bsp/esp-bsp.h>
#include <esp_log.h>
#include <ui_theme.h>
#include <ui_cards.h>

static const char *TAG = "DashBoard.cpp";

static bsp_display_cfg_t display_cfg = {
    .lv_adapter_cfg = ESP_LV_ADAPTER_DEFAULT_CONFIG(),
    .rotation = ESP_LV_ADAPTER_ROTATE_180,
    .tear_avoid_mode = ESP_LV_ADAPTER_TEAR_AVOID_MODE_TRIPLE_PARTIAL,
    .touch_flags = {
        .swap_xy = 0,
        .mirror_x = 0,
        .mirror_y = 0,
    },
};

DashBoard   *DashBoard::ptr = nullptr;

DashBoard *DashBoard::get() {
    if (ptr == nullptr) ptr = new DashBoard;
    return ptr;
}

void test_cb(lv_event_t *e) {
    ESP_LOGI(TAG, "Textarea clicked");
}

static lv_obj_t * cont_status_bar;
static lv_obj_t * cont_rooms_bar;
static lv_obj_t * cont_cards_grid;
static lv_obj_t * cont_alarms_bar;

void DashBoard::start() {
    hw_init();
    lv_lock();
    ui_theme_init(nullptr, NULL);

    lv_obj_t * scr = lv_screen_active();

    /* Configura lo schermo principale come colonna verticale */
    lv_obj_set_flex_flow(scr, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(scr, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_all(scr, 8, 0);
    lv_obj_set_style_pad_row(scr, 8, 0);
    lv_obj_remove_flag(scr, LV_OBJ_FLAG_SCROLLABLE);

    /* =====================================================================
     * 1. BARRA SUPERIORE: Stato dei dispositivi (Wi-Fi, Cloud, Ora, ecc.)
     * ===================================================================== */
    cont_status_bar = lv_obj_create(scr);
    lv_obj_set_size(cont_status_bar, LV_PCT(100), 42);
    lv_obj_set_style_pad_hor(cont_status_bar, 12, 0);
    lv_obj_set_style_pad_ver(cont_status_bar, 4, 0);
    lv_obj_set_style_radius(cont_status_bar, 10, 0);
    lv_obj_set_flex_flow(cont_status_bar, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(cont_status_bar, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_remove_flag(cont_status_bar, LV_OBJ_FLAG_SCROLLABLE);

    /* Esempio contenuto barra di stato */
    lv_obj_t * lbl_sys = lv_label_create(cont_status_bar);
    lv_label_set_text(lbl_sys, ICON_WIFI_4 " Online   " ICON_HOME " Sistema Attivo");

    lv_obj_t * lbl_time = lv_label_create(cont_status_bar);
    lv_label_set_text(lbl_time, "18:45");

    /* =====================================================================
     * 2. BARRA NAVIGAZIONE: Piani e Stanze (Scorrimento orizzontale)
     * ===================================================================== */
    cont_rooms_bar = lv_obj_create(scr);
    lv_obj_remove_style_all(cont_rooms_bar); // Trasparente, senza bordo card
    lv_obj_set_size(cont_rooms_bar, LV_PCT(100), 48);
    lv_obj_set_flex_flow(cont_rooms_bar, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(cont_rooms_bar, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(cont_rooms_bar, 8, 0);
    lv_obj_set_scroll_dir(cont_rooms_bar, LV_DIR_HOR);
    lv_obj_set_scrollbar_mode(cont_rooms_bar, LV_SCROLLBAR_MODE_OFF);

    /* Esempio pulsanti stanze/piani (ereditano style_btn e style_btn_checked) */
    const char * rooms[] = {"Piano Terra", "Primo Piano", "Soggiorno", "Cucina", "Camera", "Bagno"};
    for (int i = 0; i < 6; i++) {
        lv_obj_t * btn_room = lv_button_create(cont_rooms_bar);
        lv_obj_set_height(btn_room, LV_PCT(100));
        lv_obj_add_flag(btn_room, LV_OBJ_FLAG_CHECKABLE);
        if (i == 0) lv_obj_add_state(btn_room, LV_STATE_CHECKED); // Prima voce selezionata

        lv_obj_t * lbl = lv_label_create(btn_room);
        lv_label_set_text(lbl, rooms[i]);
        lv_obj_center(lbl);
    }

    /* =====================================================================
     * 3. AREA CENTRALE: Griglia dinamica per le Card (Occupa lo spazio rimanente)
     * ===================================================================== */
    cont_cards_grid = lv_obj_create(scr);
    lv_obj_remove_style_all(cont_cards_grid); // Contenitore trasparente
    lv_obj_set_width(cont_cards_grid, LV_PCT(100));
    lv_obj_set_flex_grow(cont_cards_grid, 1); // Si espande per occupare tutto lo spazio centrale
    lv_obj_set_flex_flow(cont_cards_grid, LV_FLEX_FLOW_ROW_WRAP); // Le card vanno a capo automaticamente
    lv_obj_set_flex_align(cont_cards_grid, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
    lv_obj_set_style_pad_all(cont_cards_grid, 2, 0);
    lv_obj_set_style_pad_row(cont_cards_grid, 10, 0);
    lv_obj_set_style_pad_column(cont_cards_grid, 10, 0);
    lv_obj_set_scroll_dir(cont_cards_grid, LV_DIR_VER);

    /* =====================================================================
     * 4. BARRA INFERIORE: Spazio per gli Allarmi
     * ===================================================================== */
    cont_alarms_bar = lv_obj_create(scr);
    lv_obj_set_size(cont_alarms_bar, LV_PCT(100), 46);
    lv_obj_set_style_pad_hor(cont_alarms_bar, 12, 0);
    lv_obj_set_style_pad_ver(cont_alarms_bar, 6, 0);
    lv_obj_set_style_radius(cont_alarms_bar, 10, 0);
    lv_obj_set_flex_flow(cont_alarms_bar, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(cont_alarms_bar, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_remove_flag(cont_alarms_bar, LV_OBJ_FLAG_SCROLLABLE);

    /* Esempio contenuto barra allarmi */
    lv_obj_t * lbl_alarm = lv_label_create(cont_alarms_bar);
    lv_label_set_text(lbl_alarm, ICON_CHECK " Nessun allarme attivo");
    /* Quando c'è un allarme puoi cambiare il bordo/testo usando palette.semantic_err */

    UiSwitchCard  *c = new UiSwitchCard(cont_cards_grid, CARD_TYPE_LIGHT, "Luce Sala", "192.168.1.45");
    c->onToggle([](UiSwitchCard & card, bool target_state) {
        card.updateState(target_state, target_state ? 42.0f : 0.0f);
    });
    new UiSwitchCard(cont_cards_grid, CARD_TYPE_LIGHT, "Luce Cucina", "192.168.1.46");
    new UiShutterCard(cont_cards_grid, "Tapparella Salone", "192.168.68.1");
    new UiClockCard(cont_cards_grid);
    new UiClimateCard(cont_cards_grid, "Clima Salone Tavernetta");
    new UiWeatherCard(cont_cards_grid);
    new UiSwitchCard(cont_cards_grid, CARD_TYPE_PLUG, "Piantana salone", "192.168.68.4");


    lv_unlock();
    while (1)   {
        vTaskDelay(100);
    }
}

void DashBoard::hw_init()   {
    bsp_i2c_init();
    display = bsp_display_start_with_config(&display_cfg);
    bsp_display_brightness_set(100);
    i2c_bus_handle = bsp_i2c_get_handle();
}

DashBoard::DashBoard()  {
    task_handle = xTaskGetCurrentTaskHandle();
    devices.reserve(MAX_DEVICES);
}