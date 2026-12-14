#include "ui_theme.h"

LV_FONT_DECLARE(font_ui_12);
LV_FONT_DECLARE(font_ui_14);
LV_FONT_DECLARE(font_ui_18);
LV_FONT_DECLARE(font_kpi_26);

static ui_theme_styles_t styles;
static lv_theme_t *theme;
static bool inited = false;

LV_IMAGE_DECLARE(card_glow_mask);

static const uint32_t accent_hex[CARD_TYPE_COUNT] = {
    0xF59E0B, // LIGHT
    0x10B981, // PLUG
    0x06B6D4, // SHUTTER
    0x3B82F6, // CLIMATE
    0x8B5CF6, // CLOCK
    0xF97316  // WEATHER
};

lv_color_t ui_theme_get_type_color(card_type_t type) {
    if(type >= CARD_TYPE_COUNT) return UI_COLOR_ACCENT_MAIN;
    return lv_color_hex(accent_hex[type]);
}

/* Inizializzazione di tutti gli stili */
static void style_init_all(void) {
    /* 1. Schermo principale */
    lv_style_init(&styles.scr);
    lv_style_set_bg_opa(&styles.scr, LV_OPA_COVER);
    lv_style_set_bg_color(&styles.scr, UI_COLOR_BG_SCREEN);
    lv_style_set_text_color(&styles.scr, UI_COLOR_TEXT_PRIMARY);
    lv_style_set_pad_all(&styles.scr, 0);
    lv_style_set_pad_gap(&styles.scr, 0);

    /* 2. Contenitori base (lv_obj_create) -> Trasparenti e compatti per Flex/Grid */
    lv_style_init(&styles.obj_base);
    lv_style_set_bg_opa(&styles.obj_base, LV_OPA_TRANSP);
    lv_style_set_border_width(&styles.obj_base, 0);
    lv_style_set_radius(&styles.obj_base, 0);
    lv_style_set_pad_all(&styles.obj_base, 0);
    lv_style_set_pad_gap(&styles.obj_base, 4);
    lv_style_set_text_color(&styles.obj_base, UI_COLOR_TEXT_PRIMARY);

    /* 3. Pannelli / Frame (Barra top, box informativi, modali) */
    lv_style_init(&styles.panel);
    lv_style_set_bg_opa(&styles.panel, LV_OPA_COVER);
    lv_style_set_bg_color(&styles.panel, UI_COLOR_BG_SURFACE);
    lv_style_set_border_width(&styles.panel, 1);
    lv_style_set_border_color(&styles.panel, lv_color_white());
    lv_style_set_border_opa(&styles.panel, LV_OPA_10);
    lv_style_set_radius(&styles.panel, 10);
    lv_style_set_pad_all(&styles.panel, 8);
    lv_style_set_pad_gap(&styles.panel, 6);

    /* 4. Pulsanti standard */
    lv_style_init(&styles.btn);
    lv_style_set_bg_opa(&styles.btn, LV_OPA_10);
    lv_style_set_bg_color(&styles.btn, lv_color_white());
    lv_style_set_border_width(&styles.btn, 1);
    lv_style_set_border_color(&styles.btn, lv_color_white());
    lv_style_set_border_opa(&styles.btn, LV_OPA_20);
    lv_style_set_radius(&styles.btn, 8);
    lv_style_set_pad_hor(&styles.btn, 10);
    lv_style_set_pad_ver(&styles.btn, 6);
    lv_style_set_pad_gap(&styles.btn, 6);
    lv_style_set_text_color(&styles.btn, UI_COLOR_TEXT_PRIMARY);

    /* Stato Premuto (feedback tattile immediato) */
    lv_style_init(&styles.btn_pressed);
    lv_style_set_bg_opa(&styles.btn_pressed, LV_OPA_30);
    lv_style_set_border_color(&styles.btn_pressed, UI_COLOR_ACCENT_MAIN);
    lv_style_set_border_opa(&styles.btn_pressed, LV_OPA_80);

    /* Stato Checked / Selezionato (es. tab attiva o bottone toggle) */
    lv_style_init(&styles.btn_checked);
    lv_style_set_bg_color(&styles.btn_checked, UI_COLOR_ACCENT_MAIN);
    lv_style_set_bg_opa(&styles.btn_checked, LV_OPA_20);
    lv_style_set_border_color(&styles.btn_checked, UI_COLOR_ACCENT_MAIN);
    lv_style_set_border_opa(&styles.btn_checked, LV_OPA_COVER);
    lv_style_set_text_color(&styles.btn_checked, UI_COLOR_ACCENT_MAIN);

    /* 5. Barre, Slider, Arc */
    lv_style_init(&styles.bar_bg);
    lv_style_set_bg_opa(&styles.bar_bg, LV_OPA_10);
    lv_style_set_bg_color(&styles.bar_bg, lv_color_white());
    lv_style_set_radius(&styles.bar_bg, LV_RADIUS_CIRCLE);

    lv_style_init(&styles.bar_indic);
    lv_style_set_bg_opa(&styles.bar_indic, LV_OPA_COVER);
    lv_style_set_bg_color(&styles.bar_indic, UI_COLOR_ACCENT_MAIN);
    lv_style_set_radius(&styles.bar_indic, LV_RADIUS_CIRCLE);

    lv_style_init(&styles.knob);
    lv_style_set_bg_opa(&styles.knob, LV_OPA_COVER);
    lv_style_set_bg_color(&styles.knob, UI_COLOR_TEXT_PRIMARY);
    lv_style_set_border_width(&styles.knob, 2);
    lv_style_set_border_color(&styles.knob, UI_COLOR_ACCENT_MAIN);
    lv_style_set_radius(&styles.knob, LV_RADIUS_CIRCLE);
    lv_style_set_pad_all(&styles.knob, 3);

    /* 6. Switch */
    lv_style_init(&styles.switch_bg);
    lv_style_set_bg_opa(&styles.switch_bg, LV_OPA_20);
    lv_style_set_bg_color(&styles.switch_bg, lv_color_white());
    lv_style_set_border_width(&styles.switch_bg, 1);
    lv_style_set_border_color(&styles.switch_bg, lv_color_white());
    lv_style_set_border_opa(&styles.switch_bg, LV_OPA_20);
    lv_style_set_radius(&styles.switch_bg, LV_RADIUS_CIRCLE);

    /* 7. Input, Dropdown, Textarea */
    lv_style_init(&styles.input);
    lv_style_set_bg_opa(&styles.input, LV_OPA_COVER);
    lv_style_set_bg_color(&styles.input, UI_COLOR_BG_ELEVATED);
    lv_style_set_border_width(&styles.input, 1);
    lv_style_set_border_color(&styles.input, lv_color_white());
    lv_style_set_border_opa(&styles.input, LV_OPA_20);
    lv_style_set_radius(&styles.input, 8);
    lv_style_set_pad_hor(&styles.input, 8);
    lv_style_set_pad_ver(&styles.input, 6);
    lv_style_set_text_color(&styles.input, UI_COLOR_TEXT_PRIMARY);

    /* 8. Voci di lista */
    lv_style_init(&styles.list_item);
    lv_style_set_bg_opa(&styles.list_item, LV_OPA_TRANSP);
    lv_style_set_border_width(&styles.list_item, 1);
    lv_style_set_border_side(&styles.list_item, LV_BORDER_SIDE_BOTTOM);
    lv_style_set_border_color(&styles.list_item, lv_color_white());
    lv_style_set_border_opa(&styles.list_item, LV_OPA_10);
    lv_style_set_pad_hor(&styles.list_item, 8);
    lv_style_set_pad_ver(&styles.list_item, 6);
    lv_style_set_pad_gap(&styles.list_item, 6);

    /* 9. Varianti Card Domotica (236x128 px) */
    lv_style_init(&styles.card_base);
    lv_style_set_width(&styles.card_base, 236);
    lv_style_set_height(&styles.card_base, 128);
    lv_style_set_radius(&styles.card_base, 12);
    lv_style_set_pad_all(&styles.card_base, 10);
    lv_style_set_pad_gap(&styles.card_base, 4);
    lv_style_set_border_width(&styles.card_base, 1);

    for(int i = 0; i < CARD_TYPE_COUNT; i++) {
        lv_style_init(&styles.card_active[i]);
        lv_style_set_bg_opa(&styles.card_active[i], LV_OPA_COVER);
        lv_style_set_bg_color(&styles.card_active[i], UI_COLOR_BG_SURFACE);
        lv_style_set_bg_image_src(&styles.card_active[i], &card_glow_mask);
        lv_style_set_bg_image_recolor(&styles.card_active[i], lv_color_hex(accent_hex[i]));
        lv_style_set_bg_image_recolor_opa(&styles.card_active[i], LV_OPA_COVER);
        lv_style_set_border_color(&styles.card_active[i], lv_color_hex(accent_hex[i]));
        lv_style_set_border_opa(&styles.card_active[i], LV_OPA_80);

        /* Stile SPENTO / OFF: nessuna immagine di sfondo */
        lv_style_init(&styles.card_off[i]);
        lv_style_set_bg_opa(&styles.card_off[i], LV_OPA_COVER);
        lv_style_set_bg_color(&styles.card_off[i], UI_COLOR_BG_SURFACE);
        lv_style_set_bg_image_src(&styles.card_off[i], NULL);
        lv_style_set_border_color(&styles.card_off[i], lv_color_hex(accent_hex[i]));
        lv_style_set_border_opa(&styles.card_off[i], LV_OPA_30);
    }
}

/* Callback automatica chiamata da LVGL alla creazione di OGNI oggetto */
static void theme_apply_cb(lv_theme_t * th, lv_obj_t * obj) {
    LV_UNUSED(th);

    /* Schermo root */
    if(lv_obj_get_parent(obj) == NULL) {
        lv_obj_add_style(obj, &styles.scr, 0);
        return;
    }

    /* Base lv_obj_t (contenitori flex/grid invisibili e compatti) */
    if(lv_obj_check_type(obj, &lv_obj_class)) {
        lv_obj_add_style(obj, &styles.obj_base, 0);
        return;
    }

    /* Bottoni */
    if(lv_obj_check_type(obj, &lv_button_class)) {
        lv_obj_add_style(obj, &styles.btn, 0);
        lv_obj_add_style(obj, &styles.btn_pressed, LV_STATE_PRESSED);
        lv_obj_add_style(obj, &styles.btn_checked, LV_STATE_CHECKED);
        return;
    }

    /* Barre di progresso */
    if(lv_obj_check_type(obj, &lv_bar_class)) {
        lv_obj_add_style(obj, &styles.bar_bg, LV_PART_MAIN);
        lv_obj_add_style(obj, &styles.bar_indic, LV_PART_INDICATOR);
        return;
    }

    /* Slider */
    if(lv_obj_check_type(obj, &lv_slider_class)) {
        lv_obj_add_style(obj, &styles.bar_bg, LV_PART_MAIN);
        lv_obj_add_style(obj, &styles.bar_indic, LV_PART_INDICATOR);
        lv_obj_add_style(obj, &styles.knob, LV_PART_KNOB);
        return;
    }

    /* Switch */
    if(lv_obj_check_type(obj, &lv_switch_class)) {
        lv_obj_add_style(obj, &styles.switch_bg, LV_PART_MAIN);
        lv_obj_add_style(obj, &styles.bar_indic, LV_PART_INDICATOR | LV_STATE_CHECKED);
        lv_obj_add_style(obj, &styles.knob, LV_PART_KNOB);
        return;
    }

    /* Checkbox */
    if(lv_obj_check_type(obj, &lv_checkbox_class)) {
        lv_obj_set_style_pad_column(obj, 6, 0);
        lv_obj_add_style(obj, &styles.input, LV_PART_INDICATOR);
        lv_obj_add_style(obj, &styles.btn_checked, LV_PART_INDICATOR | LV_STATE_CHECKED);
        return;
    }
/* Dropdown & Textarea */
    if(lv_obj_check_type(obj, &lv_dropdown_class) || lv_obj_check_type(obj, &lv_textarea_class)) {
        lv_obj_add_style(obj, &styles.input, 0);
        lv_obj_add_style(obj, &styles.btn_pressed, LV_STATE_FOCUSED);
        return;
    }

    /* Liste (Contenitore + Bottoni interni) */
    if(lv_obj_check_type(obj, &lv_list_class)) {
        lv_obj_add_style(obj, &styles.panel, 0);
        lv_obj_set_style_pad_all(obj, 4, 0);
        lv_obj_set_style_pad_row(obj, 2, 0);
        return;
    }
    if(lv_obj_check_type(obj, &lv_list_button_class)) {
        lv_obj_add_style(obj, &styles.list_item, 0);
        lv_obj_add_style(obj, &styles.btn_pressed, LV_STATE_PRESSED);
        return;
    }

    /* MsgBox / Finestre popup */
    if(lv_obj_check_type(obj, &lv_msgbox_class)) {
        lv_obj_add_style(obj, &styles.panel, 0);
        lv_obj_set_style_bg_color(obj, UI_COLOR_BG_ELEVATED, 0);
        return;
    }
}

static void on_display_delete(lv_event_t * e) {
    lv_display_t * disp = static_cast<lv_display_t *>(lv_event_get_target(e));
    lv_theme_t * th = lv_display_get_theme(disp);
    if(th) lv_theme_delete(th);
}

/* Funzione pubblica di inizializzazione */
lv_theme_t * ui_theme_init(lv_display_t * disp, const lv_font_t * font) {
    if(!inited) {
        style_init_all();
        inited = true;
    }

    if (disp == NULL)   {
        disp = lv_display_get_default();
    }

    if (font == NULL)   {
        font = &font_ui_14;
    }
    /* Inizializza prima il tema default come base per ereditare i font */
    lv_theme_t * th_base = lv_theme_default_init(disp, UI_COLOR_ACCENT_MAIN, lv_color_hex(0x8B5CF6),
                                                 true, font);

    /* Crea il tema custom opaco e collegalo al tema base */
    lv_theme_t * th_new = lv_theme_create();
    lv_theme_copy(th_new, th_base);
    lv_theme_set_parent(th_new, th_base);
    lv_theme_set_apply_cb(th_new, theme_apply_cb);

    lv_display_set_theme(disp, th_new);
    lv_display_add_event_cb(disp, on_display_delete, LV_EVENT_DELETE, NULL);

    return th_new;
}

void ui_theme_apply_panel(lv_obj_t * obj) {
    lv_obj_add_style(obj, &styles.panel, 0);
}

lv_obj_t * ui_card_create(lv_obj_t * parent, card_type_t type, bool active) {
    lv_obj_t * card = lv_obj_create(parent);
    lv_obj_remove_flag(card, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_clip_corner(card, true, 0);
    lv_obj_add_style(card, &styles.card_base, 0);
    lv_obj_add_style(card, active ? &styles.card_active[type] : &styles.card_off[type], 0);
    return card;
}

void ui_card_set_active(lv_obj_t * card, card_type_t type, bool active) {
    if(type >= CARD_TYPE_COUNT) return;
    lv_obj_remove_style(card, &styles.card_active[type], 0);
    lv_obj_remove_style(card, &styles.card_off[type], 0);
    lv_obj_add_style(card, active ? &styles.card_active[type] : &styles.card_off[type], 0);
}