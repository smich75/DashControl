#include <gui.h>
#include "theme.h"

void GUI::initialize_theme()    {
    theme_graphite_init(NULL, lv_color_hex(0xD49A3A), (lv_font_t *)&lv_font_montserrat_14, (lv_font_t *)&lv_font_montserrat_16, (lv_font_t *)&lv_font_montserrat_16);
}

void GUI::compute_palette(lv_color_t primary)   {
    palette.primary        = primary;
    palette.primary_dark   = lv_color_darken(primary, LV_OPA_30);
    palette.primary_light  = lv_color_lighten(primary, LV_OPA_20);
    palette.primary_subtle = lv_color_mix(primary, lv_color_hex(0x1A1C20), 65);

    palette.bg_screen      = lv_color_mix(primary, lv_color_hex(0x101113), 10);
    palette.bg_card        = lv_color_mix(primary, lv_color_hex(0x191B1F), 18);
    palette.bg_elevated    = lv_color_mix(primary, lv_color_hex(0x24272E), 25);

    palette.border         = lv_color_mix(primary, lv_color_hex(0x343842), 34);
    palette.grid_line      = lv_color_mix(primary, lv_color_hex(0x282C34), 22);

    palette.text_primary   = lv_color_mix(primary, lv_color_hex(0xD8DCE3), 14);
    palette.text_muted     = lv_color_mix(primary, lv_color_hex(0x7E8591), 20); 

    palette.btn_pressed_bg     = lv_color_mix(primary, palette.bg_screen, 175);
    uint8_t pressed_lum = lv_color_brightness(palette.btn_pressed_bg);
    if(pressed_lum > 145) {
    // Se il colore risultante è molto chiaro (es. giallo/verde lime), usa grafite scuro
        palette.btn_pressed_text = palette.bg_screen;
    } else {
        // Altrimenti usa un avorio-titanio morbido e ad alto contrasto (mai bianco puro)
        palette.btn_pressed_text = lv_color_mix(primary, lv_color_hex(0xEAE7E1), 15);
    }

    // Calcolo automatico contrasto testo su pulsante primario (bianco o nero)
    uint8_t lum = lv_color_brightness(primary);
    palette.text_on_primary = (lum > 160) ? lv_color_hex(0x111214) : lv_color_hex(0xFFFFFF);
}

void GUI::update_styles_colors(void) {
    // Schermo & Scrollbar
    lv_style_set_bg_color(&styles.st_scr, palette.bg_screen);
    lv_style_set_text_color(&styles.st_scr, palette.text_primary);
    lv_style_set_bg_color(&styles.st_scrollbar, palette.border);

    // Card
    lv_style_set_bg_color(&styles.st_card, palette.bg_card);
    lv_style_set_border_color(&styles.st_card, palette.border);
    lv_style_set_text_color(&styles.st_card, palette.text_primary);

    // Pulsanti (Riposo -> Premuto -> Attivo)
    lv_style_set_bg_color(&styles.st_btn, palette.bg_elevated);
    lv_style_set_border_color(&styles.st_btn, palette.border);
    lv_style_set_text_color(&styles.st_btn, palette.text_primary);

    lv_style_set_text_color(&styles.st_btn_label_active, palette.btn_pressed_text);

    // Riempimento PIENO quando premuto
    lv_style_set_bg_color(&styles.st_btn_pressed, palette.btn_pressed_bg);
    lv_style_set_border_color(&styles.st_btn_pressed, palette.primary);
    lv_style_set_text_color(&styles.st_btn_pressed, palette.text_on_primary);

    // Riempimento PIENO quando selezionato (toggle)
    lv_style_set_bg_color(&styles.st_btn_checked, palette.primary_dark);
    lv_style_set_border_color(&styles.st_btn_checked, palette.primary);
    lv_style_set_text_color(&styles.st_btn_checked, palette.text_on_primary);

    lv_style_set_bg_color(&styles.st_btn_disabled, palette.bg_card);
    lv_style_set_border_color(&styles.st_btn_disabled, palette.grid_line);
    lv_style_set_text_color(&styles.st_btn_disabled, palette.text_muted);

    // Input (Textarea, Dropdown, Spinbox)
    lv_style_set_bg_color(&styles.st_input, palette.bg_screen);
    lv_style_set_border_color(&styles.st_input, palette.border);
    lv_style_set_text_color(&styles.st_input, palette.text_primary);
    lv_style_set_border_color(&styles.st_input_focus, palette.primary);

    // Indicatori (Bar, Slider, Switch)
    lv_style_set_bg_color(&styles.st_indic_bg, palette.bg_elevated);
    lv_style_set_border_color(&styles.st_indic_bg, palette.border);
    lv_style_set_bg_color(&styles.st_indic_fg, palette.primary);
    lv_style_set_bg_grad_color(&styles.st_indic_fg, palette.primary_light);

    lv_style_set_bg_color(&styles.st_knob, palette.text_primary);
    lv_style_set_border_color(&styles.st_knob, palette.primary);

    // Arc & Spinner
    lv_style_set_arc_color(&styles.st_arc_bg, palette.bg_elevated);
    lv_style_set_arc_color(&styles.st_arc_indic, palette.primary);

    // Checkbox
    lv_style_set_text_color(&styles.st_cb_main, palette.text_primary);
    lv_style_set_bg_color(&styles.st_cb_box, palette.bg_screen);
    lv_style_set_border_color(&styles.st_cb_box, palette.border);
    lv_style_set_bg_color(&styles.st_cb_box_checked, palette.primary);
    lv_style_set_border_color(&styles.st_cb_box_checked, palette.primary_light);
    lv_style_set_text_color(&styles.st_cb_box_checked, palette.text_on_primary);

    // Liste, Roller, Dropdown popup
    lv_style_set_bg_color(&styles.st_popup_list, palette.bg_elevated);
    lv_style_set_border_color(&styles.st_popup_list, palette.primary);
    lv_style_set_text_color(&styles.st_popup_list, palette.text_primary);

    lv_style_set_bg_color(&styles.st_list_item, palette.bg_elevated);
    lv_style_set_border_color(&styles.st_list_item, palette.border);
    lv_style_set_text_color(&styles.st_list_item, palette.text_primary);

    lv_style_set_bg_color(&styles.st_list_selected, palette.primary);
    lv_style_set_border_color(&styles.st_list_selected, palette.primary_light);
    lv_style_set_text_color(&styles.st_list_selected, palette.text_on_primary);

    // Tabelle
    lv_style_set_bg_color(&styles.st_table_cell, palette.bg_card);
    lv_style_set_border_color(&styles.st_table_cell, palette.grid_line);
    lv_style_set_text_color(&styles.st_table_cell, palette.text_primary);

    // Chart & Scale
    lv_style_set_bg_color(&styles.st_chart, palette.bg_card);
    lv_style_set_border_color(&styles.st_chart, palette.border);
    lv_style_set_line_color(&styles.st_chart, palette.grid_line);

    lv_style_set_line_color(&styles.st_scale, palette.text_muted);
    lv_style_set_text_color(&styles.st_scale, palette.text_muted);

    // LED & Tabview
    lv_style_set_bg_color(&styles.st_led, palette.primary);
    lv_style_set_shadow_color(&styles.st_led, palette.primary);

    lv_style_set_bg_color(&styles.st_tab_bar, palette.bg_card);
    lv_style_set_border_color(&styles.st_tab_bar, palette.border);
    lv_style_set_bg_color(&styles.st_tab_btn, palette.bg_card);
    lv_style_set_text_color(&styles.st_tab_btn, palette.text_muted);
    lv_style_set_bg_color(&styles.st_tab_btn_checked, palette.bg_elevated);
    lv_style_set_border_color(&styles.st_tab_btn_checked, palette.primary);
    lv_style_set_text_color(&styles.st_tab_btn_checked, palette.text_primary);

    // Helper
    lv_style_set_text_color(&styles.st_label_muted, palette.text_muted);
    lv_style_set_text_color(&styles.st_label_kpi, palette.text_primary);
}

void GUI::init_styles_geometry(void) {
    // Schermo
    lv_style_init(&styles.st_scr);
    lv_style_set_bg_opa(&styles.st_scr, LV_OPA_COVER);
    lv_style_set_text_font(&styles.st_scr, fonts.font_normal);

    // Scrollbar
    lv_style_init(&styles.st_scrollbar);
    lv_style_set_bg_opa(&styles.st_scrollbar, LV_OPA_70);
    lv_style_set_radius(&styles.st_scrollbar, LV_RADIUS_CIRCLE);
    lv_style_set_width(&styles.st_scrollbar, 4);
    lv_style_set_pad_right(&styles.st_scrollbar, 2);

    // Card
    lv_style_init(&styles.st_card);
    lv_style_set_bg_opa(&styles.st_card, LV_OPA_COVER);
    lv_style_set_border_width(&styles.st_card, 1);
    lv_style_set_radius(&styles.st_card, 10);
    lv_style_set_pad_all(&styles.st_card, 12);
    lv_style_set_text_font(&styles.st_card, fonts.font_normal);

    // Pulsante base
    lv_style_init(&styles.st_btn);
    lv_style_set_bg_opa(&styles.st_btn, LV_OPA_COVER);
    lv_style_set_border_width(&styles.st_btn, 1);
    lv_style_set_radius(&styles.st_btn, 8);
    lv_style_set_pad_hor(&styles.st_btn, 16);
    lv_style_set_pad_ver(&styles.st_btn, 10);
    lv_style_set_text_font(&styles.st_btn, fonts.font_normal);

    lv_style_init(&styles.st_btn_label_active);

    // Pulsante premuto / checked / disabilitato
    lv_style_init(&styles.st_btn_pressed);
    lv_style_set_bg_opa(&styles.st_btn_pressed, LV_OPA_COVER);

    lv_style_init(&styles.st_btn_checked);
    lv_style_set_bg_opa(&styles.st_btn_checked, LV_OPA_COVER);

    lv_style_init(&styles.st_btn_disabled);
    lv_style_set_bg_opa(&styles.st_btn_disabled, LV_OPA_60);

    // Input (Textarea, Dropdown, Spinbox)
    lv_style_init(&styles.st_input);
    lv_style_set_bg_opa(&styles.st_input, LV_OPA_COVER);
    lv_style_set_border_width(&styles.st_input, 1);
    lv_style_set_radius(&styles.st_input, 6);
    lv_style_set_pad_hor(&styles.st_input, 10);
    lv_style_set_pad_ver(&styles.st_input, 8);
    lv_style_set_text_font(&styles.st_input, fonts.font_normal);

    lv_style_init(&styles.st_input_focus);
    lv_style_set_border_width(&styles.st_input_focus, 2);

    // Indicatori (Bar, Slider, Switch)
    lv_style_init(&styles.st_indic_bg);
    lv_style_set_bg_opa(&styles.st_indic_bg, LV_OPA_COVER);
    lv_style_set_border_width(&styles.st_indic_bg, 1);
    lv_style_set_radius(&styles.st_indic_bg, LV_RADIUS_CIRCLE);
    lv_style_set_pad_all(&styles.st_indic_bg, 2); // Spazio interno per il knob dello switch

    lv_style_init(&styles.st_indic_fg);
    lv_style_set_bg_opa(&styles.st_indic_fg, LV_OPA_COVER);
    lv_style_set_bg_grad_dir(&styles.st_indic_fg, LV_GRAD_DIR_HOR);
    lv_style_set_radius(&styles.st_indic_fg, LV_RADIUS_CIRCLE);

    lv_style_init(&styles.st_knob);
    lv_style_set_bg_opa(&styles.st_knob, LV_OPA_COVER);
    lv_style_set_border_width(&styles.st_knob, 2);
    lv_style_set_radius(&styles.st_knob, LV_RADIUS_CIRCLE);
    lv_style_set_pad_all(&styles.st_knob, 4);

    // Arc
    lv_style_init(&styles.st_arc_bg);
    lv_style_set_arc_width(&styles.st_arc_bg, 8);
    lv_style_set_arc_rounded(&styles.st_arc_bg, true);

    lv_style_init(&styles.st_arc_indic);
    lv_style_set_arc_width(&styles.st_arc_indic, 8);
    lv_style_set_arc_rounded(&styles.st_arc_indic, true);

    // Checkbox (essenziali senza tema base!)
    lv_style_init(&styles.st_cb_main);
    lv_style_set_pad_column(&styles.st_cb_main, 8);
    lv_style_set_text_font(&styles.st_cb_main, fonts.font_normal);

    lv_style_init(&styles.st_cb_box);
    lv_style_set_bg_opa(&styles.st_cb_box, LV_OPA_COVER);
    lv_style_set_border_width(&styles.st_cb_box, 1);
    lv_style_set_radius(&styles.st_cb_box, 4);
    lv_style_set_pad_all(&styles.st_cb_box, 3);
    lv_style_init(&styles.st_cb_box_checked);
    lv_style_set_bg_opa(&styles.st_cb_box_checked, LV_OPA_COVER);
    lv_style_set_bg_image_src(&styles.st_cb_box_checked, LV_SYMBOL_OK);
    lv_style_set_text_font(&styles.st_cb_box_checked, fonts.font_small);
    // Liste, Roller & Popup
    lv_style_init(&styles.st_popup_list);
    lv_style_set_bg_opa(&styles.st_popup_list, LV_OPA_COVER);
    lv_style_set_border_width(&styles.st_popup_list, 1);
    lv_style_set_radius(&styles.st_popup_list, 8);
    lv_style_set_pad_all(&styles.st_popup_list, 6);
    lv_style_set_text_line_space(&styles.st_popup_list, 6);
    lv_style_set_text_font(&styles.st_popup_list, fonts.font_normal);
    lv_style_init(&styles.st_list_item);
    lv_style_set_bg_opa(&styles.st_list_item, LV_OPA_COVER);
    lv_style_set_border_width(&styles.st_list_item, 1);
    lv_style_set_radius(&styles.st_list_item, 6);
    lv_style_set_pad_all(&styles.st_list_item, 6);
    lv_style_set_text_font(&styles.st_list_item, fonts.font_normal);
    lv_style_init(&styles.st_list_selected);
    lv_style_set_bg_opa(&styles.st_list_selected, LV_OPA_COVER);
    lv_style_set_border_width(&styles.st_list_selected, 1);
    lv_style_set_radius(&styles.st_list_selected, 4);
    // Tabelle
    lv_style_init(&styles.st_table_cell);
    lv_style_set_bg_opa(&styles.st_table_cell, LV_OPA_COVER);
    lv_style_set_border_width(&styles.st_table_cell, 1);
    lv_style_set_border_side(&styles.st_table_cell, LV_BORDER_SIDE_BOTTOM);
    lv_style_set_pad_ver(&styles.st_table_cell, 8);
    lv_style_set_pad_hor(&styles.st_table_cell, 10);
    lv_style_set_text_font(&styles.st_table_cell, fonts.font_normal);
    // Chart & Scale
    lv_style_init(&styles.st_chart);
    lv_style_set_bg_opa(&styles.st_chart, LV_OPA_COVER);
    lv_style_set_border_width(&styles.st_chart, 1);
    lv_style_set_radius(&styles.st_chart, 8);
    lv_style_set_line_width(&styles.st_chart, 1);
    lv_style_set_pad_all(&styles.st_chart, 8);
    lv_style_init(&styles.st_scale);
    lv_style_set_line_width(&styles.st_scale, 2);
    lv_style_set_length(&styles.st_scale, 6);
    lv_style_set_text_font(&styles.st_scale, fonts.font_small);
    // LED
    lv_style_init(&styles.st_led);
    lv_style_set_bg_opa(&styles.st_led, LV_OPA_COVER);
    lv_style_set_radius(&styles.st_led, LV_RADIUS_CIRCLE);
    lv_style_set_shadow_width(&styles.st_led, 12);
    lv_style_set_shadow_spread(&styles.st_led, 2);
    // Tabview
    lv_style_init(&styles.st_tab_bar);
    lv_style_set_bg_opa(&styles.st_tab_bar, LV_OPA_COVER);
    lv_style_set_border_width(&styles.st_tab_bar, 1);
    lv_style_set_border_side(&styles.st_tab_bar, LV_BORDER_SIDE_BOTTOM);
    lv_style_init(&styles.st_tab_btn);
    lv_style_set_bg_opa(&styles.st_tab_btn, LV_OPA_COVER);
    lv_style_set_border_width(&styles.st_tab_btn, 0);
    lv_style_set_radius(&styles.st_tab_btn, 0);
    lv_style_set_pad_ver(&styles.st_tab_btn, 10);
    lv_style_set_text_font(&styles.st_tab_btn, fonts.font_normal);
    lv_style_init(&styles.st_tab_btn_checked);
    lv_style_set_bg_opa(&styles.st_tab_btn_checked, LV_OPA_COVER);
    lv_style_set_border_width(&styles.st_tab_btn_checked, 3);
    lv_style_set_border_side(&styles.st_tab_btn_checked, LV_BORDER_SIDE_BOTTOM);
    // Helper
    lv_style_init(&styles.st_label_muted);
    lv_style_set_text_font(&styles.st_label_muted, fonts.font_small);
    lv_style_init(&styles.st_label_kpi);
    lv_style_set_text_font(&styles.st_label_kpi, fonts.font_large);
    update_styles_colors();
}

void GUI::theme_apply_cb(lv_theme_t * th, lv_obj_t * obj) {
    LV_UNUSED(th);
    // 1. Schermata principale
    if(lv_obj_get_parent(obj) == NULL) {
        lv_obj_add_style(obj, &styles.st_scr, 0);
        lv_obj_add_style(obj, &styles.st_scrollbar, LV_PART_SCROLLBAR);
        return;
    }
    lv_obj_add_style(obj, &styles.st_scrollbar, LV_PART_SCROLLBAR);
    // 2. Container base (Card)
    if(lv_obj_check_type(obj, &lv_obj_class)) {
        lv_obj_add_style(obj, &styles.st_card, 0);
    }
    // 3. Pulsanti (inclusi i tab button della tabview)
    else if(lv_obj_check_type(obj, &lv_button_class) || lv_obj_check_type(obj, &lv_imagebutton_class)) {
        lv_obj_add_flag(obj, LV_OBJ_FLAG_STATE_TRICKLE);
        lv_obj_t * parent = lv_obj_get_parent(obj);
        if(parent && lv_obj_get_parent(parent) && lv_obj_check_type(lv_obj_get_parent(parent), &lv_tabview_class)) {
            lv_obj_add_style(obj, &styles.st_tab_btn, 0);
            lv_obj_add_style(obj, &styles.st_tab_btn_checked, LV_STATE_CHECKED);
        } else {
            lv_obj_add_style(obj, &styles.st_btn, 0);
            lv_obj_add_style(obj, &styles.st_btn_pressed, LV_STATE_PRESSED);
            lv_obj_add_style(obj, &styles.st_btn_checked, LV_STATE_CHECKED);
            lv_obj_add_style(obj, &styles.st_btn_disabled, LV_STATE_DISABLED);
        }
    }
    else if(lv_obj_check_type(obj, &lv_label_class)) {
        lv_obj_t * parent = lv_obj_get_parent(obj);
        if(parent && lv_obj_check_type(parent, &lv_button_class)) {
            lv_obj_add_style(obj, &styles.st_btn_label_active, LV_STATE_PRESSED);
            lv_obj_add_style(obj, &styles.st_btn_label_active, LV_STATE_CHECKED);
        }
    }
    // 4. ButtonMatrix & Keyboard
    else if(lv_obj_check_type(obj, &lv_buttonmatrix_class) || lv_obj_check_type(obj, &lv_keyboard_class)) {
        lv_obj_add_style(obj, &styles.st_card, LV_PART_MAIN);
        lv_obj_add_style(obj, &styles.st_list_item, LV_PART_ITEMS);
        lv_obj_add_style(obj, &styles.st_btn_pressed, LV_PART_ITEMS | LV_STATE_PRESSED);
        lv_obj_add_style(obj, &styles.st_btn_checked, LV_PART_ITEMS | LV_STATE_CHECKED);
    }
    // 5. Bar & Slider
    else if(lv_obj_check_type(obj, &lv_bar_class)) {
        lv_obj_add_style(obj, &styles.st_indic_bg, LV_PART_MAIN);
        lv_obj_add_style(obj, &styles.st_indic_fg, LV_PART_INDICATOR);
    }
    else if(lv_obj_check_type(obj, &lv_slider_class)) {
        lv_obj_add_style(obj, &styles.st_indic_bg, LV_PART_MAIN);
        lv_obj_add_style(obj, &styles.st_indic_fg, LV_PART_INDICATOR);
        lv_obj_add_style(obj, &styles.st_knob, LV_PART_KNOB);
    }
    // 6. Switch
    else if(lv_obj_check_type(obj, &lv_switch_class)) {
        lv_obj_add_style(obj, &styles.st_indic_bg, LV_PART_MAIN);
        lv_obj_add_style(obj, &styles.st_indic_fg, LV_PART_INDICATOR | LV_STATE_CHECKED);
        lv_obj_add_style(obj, &styles.st_knob, LV_PART_KNOB);
    }
    // 7. Arc & Spinner
    else if(lv_obj_check_type(obj, &lv_arc_class) || lv_obj_check_type(obj, &lv_spinner_class)) {
        lv_obj_add_style(obj, &styles.st_arc_bg, LV_PART_MAIN);
        lv_obj_add_style(obj, &styles.st_arc_indic, LV_PART_INDICATOR);
        if(lv_obj_check_type(obj, &lv_arc_class)) {
            lv_obj_add_style(obj, &styles.st_knob, LV_PART_KNOB);
        }
    }
    // 8. Checkbox
    else if(lv_obj_check_type(obj, &lv_checkbox_class)) {
        lv_obj_add_style(obj, &styles.st_cb_main, LV_PART_MAIN);
        lv_obj_add_style(obj, &styles.st_cb_box, LV_PART_INDICATOR);
        lv_obj_add_style(obj, &styles.st_cb_box_checked, LV_PART_INDICATOR | LV_STATE_CHECKED);
    }
    // 9. Textarea & Spinbox
    else if(lv_obj_check_type(obj, &lv_textarea_class) || lv_obj_check_type(obj, &lv_spinbox_class)) {
        lv_obj_add_style(obj, &styles.st_input, LV_PART_MAIN);
        lv_obj_add_style(obj, &styles.st_input_focus, LV_PART_MAIN | LV_STATE_FOCUSED);
        lv_obj_add_style(obj, &styles.st_btn_pressed, LV_PART_CURSOR);
    }
    // 10. Dropdown & Roller
    else if(lv_obj_check_type(obj, &lv_dropdown_class)) {
        lv_obj_add_style(obj, &styles.st_input, LV_PART_MAIN);
        lv_obj_add_style(obj, &styles.st_input_focus, LV_PART_MAIN | LV_STATE_FOCUSED);
    }
    else if(lv_obj_check_type(obj, &lv_dropdownlist_class) || lv_obj_check_type(obj, &lv_roller_class)) {
        lv_obj_add_style(obj, &styles.st_popup_list, LV_PART_MAIN);
        lv_obj_add_style(obj, &styles.st_list_selected, LV_PART_SELECTED);
    }
    // 11. List & Menu
    else if(lv_obj_check_type(obj, &lv_list_class) || lv_obj_check_type(obj, &lv_menu_class)) {
        lv_obj_add_style(obj, &styles.st_card, LV_PART_MAIN);
    }
    // 12. Table
    else if(lv_obj_check_type(obj, &lv_table_class)) {
        lv_obj_add_style(obj, &styles.st_card, LV_PART_MAIN);
        lv_obj_add_style(obj, &styles.st_table_cell, LV_PART_ITEMS);
        lv_obj_add_style(obj, &styles.st_list_selected, LV_PART_ITEMS | LV_STATE_PRESSED);
    }
    // 13. Chart
    else if(lv_obj_check_type(obj, &lv_chart_class)) {
        lv_obj_add_style(obj, &styles.st_chart, LV_PART_MAIN);
        lv_obj_add_style(obj, &styles.st_indic_fg, LV_PART_ITEMS);
        lv_obj_add_style(obj, &styles.st_knob, LV_PART_INDICATOR);
    }
    // 14. Scale
    else if(lv_obj_check_type(obj, &lv_scale_class)) {
        lv_obj_add_style(obj, &styles.st_scale, LV_PART_MAIN);
        lv_obj_add_style(obj, &styles.st_scale, LV_PART_ITEMS);
        lv_obj_add_style(obj, &styles.st_scale, LV_PART_INDICATOR);
    }
    // 15. LED
    else if(lv_obj_check_type(obj, &lv_led_class)) {
        lv_obj_add_style(obj, &styles.st_led, LV_PART_MAIN);
    }
    // 16. Tabview
    else if(lv_obj_check_type(obj, &lv_tabview_class)) {
        lv_obj_add_style(obj, &styles.st_scr, LV_PART_MAIN);
        lv_obj_t * tab_bar = lv_tabview_get_tab_bar(obj);
        if(tab_bar) lv_obj_add_style(tab_bar, &styles.st_tab_bar, 0);
    }
    // 17. Msgbox & Calendar
    else if(lv_obj_check_type(obj, &lv_msgbox_class) || lv_obj_check_type(obj, &lv_calendar_class)) {
        lv_obj_add_style(obj, &styles.st_card, LV_PART_MAIN);
        lv_obj_add_style(obj, &styles.st_list_item, LV_PART_ITEMS);
        lv_obj_add_style(obj, &styles.st_btn_pressed, LV_PART_ITEMS | LV_STATE_PRESSED);
        lv_obj_add_style(obj, &styles.st_btn_checked, LV_PART_ITEMS | LV_STATE_CHECKED);
    }
}

lv_theme_t * GUI::theme_graphite_init(lv_display_t * disp, lv_color_t primary_color, lv_font_t * font_small, lv_font_t * font_normal,
                                    lv_font_t * font_large) {
    lv_lock();
    if(disp == NULL) disp = lv_display_get_default();
    fonts.font_small  = font_small;
    fonts.font_normal = font_normal;
    fonts.font_large  = font_large;
    compute_palette(primary_color);
    init_styles_geometry();
    lv_theme_t *custom_theme = lv_theme_create();
    lv_theme_set_parent(custom_theme, NULL);
    lv_theme_set_apply_cb(custom_theme, [](lv_theme_t * th, lv_obj_t * obj) {
        GUI::get()->theme_apply_cb(th, obj);
    });
    lv_display_set_theme(disp, custom_theme);
    lv_obj_t * act_scr = lv_display_get_screen_active(disp);
    if(act_scr) {
        lv_obj_remove_style_all(act_scr);
        theme_apply_cb(custom_theme, act_scr);
        lv_obj_invalidate(act_scr);
    }
    lv_unlock();
    return custom_theme;
}

void GUI::theme_graphite_set_primary(lv_color_t primary_color) {
    lv_lock();
    compute_palette(primary_color);
    update_styles_colors();
    lv_obj_report_style_change(NULL);
    lv_unlock();
}

void GUI::theme_make_label_muted(lv_obj_t * label) {
    lv_lock();
    lv_obj_add_style(label, &styles.st_label_muted, 0);
    lv_unlock();
}

void GUI::theme_make_label_kpi(lv_obj_t * label) {
    lv_lock();
    lv_obj_add_style(label, &styles.st_label_kpi, 0);
    lv_unlock();
}

void GUI::theme_make_container_transparent(lv_obj_t * obj) {
    lv_lock();
    lv_obj_remove_style_all(obj);
    lv_unlock();
}