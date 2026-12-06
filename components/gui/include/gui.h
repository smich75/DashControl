#ifndef __GUI_H__
#define __GUI_H__

#include <lvgl.h>
#include <theme.h>

class GUI   {
public:
    ~GUI()  {};
    static GUI *get();
    void initialize();
    lv_display_t    *disp;
    theme_styles_t  styles={};
    theme_palette_t palette={};
    theme_fonts_t   fonts={};

    void initialize_theme();
    void compute_palette(lv_color_t primary);
    void update_styles_colors(void);
    void init_styles_geometry(void);
    void theme_apply_cb(lv_theme_t * th, lv_obj_t * obj);
    lv_theme_t *theme_graphite_init(lv_display_t * disp, lv_color_t primary_color, lv_font_t * font_small, lv_font_t * font_normal, lv_font_t * font_large);
    void theme_graphite_set_primary(lv_color_t primary_color);
    void theme_make_label_muted(lv_obj_t * label);
    void theme_make_label_kpi(lv_obj_t * label);
    void theme_make_container_transparent(lv_obj_t * obj);
    static GUI  *ptr;
    GUI()   {};
};

#endif
