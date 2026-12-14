#pragma once

#include "lvgl.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ICON_SHADE_OPEN     "\xEE\xB0\x91"  // 0xec11 : roller_shades (aperta / parziale)
#define ICON_SHADE_CLOSED   "\xEE\xB0\x92"  // 0xec12 : roller_shades_closed (chiusa 0%)
#define ICON_BLINDS         "\xEE\x8A\x86"  // 0xe286 : blinds (persiane / veneziane)
#define ICON_UP             "\xEE\x8C\x96"  // 0xe316 : keyboard_arrow_up (salita)
#define ICON_DOWN           "\xEE\x8C\x93"  // 0xe313 : keyboard_arrow_down (discesa)
#define ICON_STOP           "\xEE\x81\x87"  // 0xe047 : stop (ferma)

/* --- WI-FI & CONNETTIVITA' --- */
#define ICON_WIFI_4         "\xEE\x98\xBE"  // 0xe63e : wifi (segnale pieno 4/4)
#define ICON_WIFI_3         "\xEE\xAF\xA1"  // 0xebe1 : network_wifi_3_bar (3/4)
#define ICON_WIFI_2         "\xEE\xAF\x96"  // 0xebd6 : network_wifi_2_bar (2/4)
#define ICON_WIFI_1         "\xEE\xAF\xA4"  // 0xebe4 : network_wifi_1_bar (1/4)
#define ICON_WIFI_OFF       "\xEE\x87\x9A"  // 0xe1da : wifi_off (disconnesso)
#define ICON_WIFI_ERR       "\xEF\x81\xA4"  // 0xf064 : signal_wifi_bad (errore rete)

/* --- LUCI & INTERRUTTORI --- */
#define ICON_LIGHT          "\xEE\x83\xB0"  // 0xe0f0 : lightbulb (lampadina)
#define ICON_PLUG           "\xEE\x98\xBC"  // 0xe63c : power (presa elettrica)
#define ICON_POWER          "\xEE\xA2\xAC"  // 0xe8ac : power_settings_new (ON/OFF)

/* --- CLIMA, SENSORI & METEO --- */
#define ICON_TEMP           "\xEF\x81\xB6"  // 0xf076 : device_thermostat (temperatura)
#define ICON_HUMIDITY       "\xEE\x9E\x98"  // 0xe798 : water_drop (umidità)
#define ICON_FAN            "\xEF\x85\xA8"  // 0xf168 : mode_fan (ventola)
#define ICON_COOL           "\xEE\xAC\xBB"  // 0xeb3b : ac_unit (raffrescamento)
#define ICON_HEAT           "\xEE\xBD\x95"  // 0xef55 : local_fire_department (riscaldamento)
#define ICON_SUN            "\xEE\xA0\x9A"  // 0xe81a : light_mode (giorno / sole)
#define ICON_MOON           "\xEE\xBD\x84"  // 0xef44 : dark_mode (notte / luna)

/* --- ENERGIA & CONSUMI --- */
#define ICON_ENERGY         "\xEE\xA8\x8B"  // 0xea0b : bolt (potenza / consumo)
#define ICON_SOLAR          "\xEE\xB0\x9A"  // 0xec1a : solar_power (fotovoltaico)
#define ICON_CHART          "\xEE\x9B\xA1"  // 0xe6e1 : show_chart (grafico)

/* --- SICUREZZA & STATI --- */
#define ICON_LOCK           "\xEE\xA2\x97"  // 0xe897 : lock (chiuso / inserito)
#define ICON_UNLOCK         "\xEE\xA2\x98"  // 0xe898 : lock_open (aperto / disinserito)
#define ICON_WARN           "\xEE\x80\x82"  // 0xe002 : warning (allarme / anomalia)

/* --- NAVIGAZIONE UI --- */
#define ICON_HOME           "\xEE\xA2\x8A"  // 0xe88a : home (casa / schermata principale)
#define ICON_LEFT           "\xEE\x97\x8B"  // 0xe5cb : chevron_left (indietro)
#define ICON_RIGHT          "\xEE\x97\x8C"  // 0xe5cc : chevron_right (avanti)
#define ICON_SETTINGS       "\xEE\xA2\xB8"  // 0xe8b8 : settings (impostazioni)
#define ICON_CHECK          "\xEE\x97\x8A"  // 0xe5ca : check (conferma)
#define ICON_CLOSE          "\xEE\x97\x8D"  // 0xe5cd : close (chiudi / annulla)
#define ICON_CALENDAR       "\xEE\xA4\xB5"  // 0xe935 : calendar_today (data / orario)

typedef enum {
    CARD_TYPE_LIGHT = 0,   // Ambra (#F59E0B)
    CARD_TYPE_PLUG,        // Smeraldo (#10B981)
    CARD_TYPE_SHUTTER,     // Ciano (#06B6D4)
    CARD_TYPE_CLIMATE,     // Blu Ghiaccio (#3B82F6)
    CARD_TYPE_CLOCK,       // Viola (#8B5CF6)
    CARD_TYPE_WEATHER,     // Azzurro Cielo (#38BDF8)
    CARD_TYPE_COUNT
} card_type_t;

/* Palette globale del tema */
#define UI_COLOR_BG_SCREEN     lv_color_hex(0x0B0F19) // Sfondo schermo profondo
#define UI_COLOR_BG_SURFACE    lv_color_hex(0x161B26) // Sfondo base card/pannelli
#define UI_COLOR_BG_ELEVATED   lv_color_hex(0x1E2636) // Modali, dropdown, popup
#define UI_COLOR_ACCENT_MAIN   lv_color_hex(0x38BDF8) // Accento primario (Ciano/Azzurro)
#define UI_COLOR_TEXT_PRIMARY  lv_color_hex(0xF8FAFC) // Bianco morbido
#define UI_COLOR_TEXT_MUTED    lv_color_hex(0x94A3B8) // Grigio per sottotitoli/IP
#define UI_COLOR_DANGER        lv_color_hex(0xEF4444) // Rosso riservato agli allarmi

typedef struct {
    lv_style_t scr;
    lv_style_t obj_base;       // Contenitori Flex/Grid invisibili (pad 0, gap 4)
    lv_style_t panel;          // Barre, frame, riquadri generici
    lv_style_t btn;            // Pulsanti standard
    lv_style_t btn_pressed;    // Stato premuto
    lv_style_t btn_checked;    // Stato attivo/selezionato
    lv_style_t bar_bg;         // Sfondo barre / slider
    lv_style_t bar_indic;      // Indicatore barre / slider
    lv_style_t knob;           // Cursore slider / switch
    lv_style_t switch_bg;      // Sfondo switch
    lv_style_t input;          // Textarea, Dropdown, Spinbox
    lv_style_t list_item;      // Voci di liste e menu
    lv_style_t label_muted;    // Stile opzionale testi secondari

    /* Varianti Card */
    lv_style_t card_base;
    lv_style_t card_active[CARD_TYPE_COUNT];
    lv_style_t card_off[CARD_TYPE_COUNT];
} ui_theme_styles_t;

/* Inizializza e applica il tema completo al display */
lv_theme_t * ui_theme_init(lv_display_t * disp, const lv_font_t * font);

/* Helper per Card e Contenitori speciali */
lv_obj_t * ui_card_create(lv_obj_t * parent, card_type_t type, bool active);
void ui_card_set_active(lv_obj_t * card, card_type_t type, bool active);
lv_color_t ui_theme_get_type_color(card_type_t type);

/* Helper per trasformare un lv_obj in un pannello/frame generico (es. barra top) */
void ui_theme_apply_panel(lv_obj_t * obj);

#ifdef __cplusplus
}
#endif