#ifndef __THEME_H__
#define __THEME_H__

#include <lvgl.h>

typedef struct {
    lv_font_t *font_small;
    lv_font_t *font_normal;
    lv_font_t *font_large;
} theme_fonts_t;


typedef struct {
    lv_style_t st_scr;
    lv_style_t st_card;
    lv_style_t st_scrollbar;
    lv_style_t st_btn;
    lv_style_t st_btn_pressed;
    lv_style_t st_btn_checked;
    lv_style_t st_btn_disabled;
    lv_style_t st_btn_label_active;
    lv_style_t st_input;
    lv_style_t st_input_focus;
    lv_style_t st_indic_bg;
    lv_style_t st_indic_fg;
    lv_style_t st_knob;
    lv_style_t st_arc_bg;
    lv_style_t st_arc_indic;
    lv_style_t st_cb_main;
    lv_style_t st_cb_box;
    lv_style_t st_cb_box_checked;
    lv_style_t st_list_item;
    lv_style_t st_list_selected;
    lv_style_t st_popup_list;
    lv_style_t st_table_cell;
    lv_style_t st_chart;
    lv_style_t st_scale;
    lv_style_t st_led;
    lv_style_t st_tab_bar;
    lv_style_t st_tab_btn;
    lv_style_t st_tab_btn_checked;
    lv_style_t st_label_muted;
    lv_style_t st_label_kpi;
}   theme_styles_t;

typedef struct {
    lv_color_t primary;
    lv_color_t primary_dark;
    lv_color_t primary_light;
    lv_color_t primary_subtle;
    lv_color_t bg_screen;      // Grafite profondo
    lv_color_t bg_card;        // Grafite card
    lv_color_t bg_elevated;    // Grafite controlli / pulsanti
    lv_color_t border;         // Bordo sottile
    lv_color_t text_primary;   // Testo principale
    lv_color_t text_on_primary;// Testo ad alto contrasto sopra il colore primario
    lv_color_t text_muted;     // Testo secondario / unità
    lv_color_t grid_line;      // Linee griglia / separatori
    lv_color_t btn_pressed_bg;
    lv_color_t btn_pressed_text;
}   theme_palette_t;


#endif
