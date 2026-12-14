#pragma once

#include <lvgl.h>
#include <functional>
#include "ui_theme.h"

#pragma once

#include <lvgl.h>
#include <functional>
#include "ui_theme.h"

/* =========================================================================
 * CLASSE BASE: UiCard
 * ========================================================================= */
class UiCard {
public:
    UiCard(lv_obj_t * parent, card_type_t type, bool active = true);
    virtual ~UiCard();

    UiCard(const UiCard &) = delete;
    UiCard & operator=(const UiCard &) = delete;

    lv_obj_t * obj() const { return _card; }
    card_type_t type() const { return _type; }
    bool isActive() const { return _active; }

    virtual void setActive(bool active);

protected:
    lv_obj_t * createDarkPill(lv_obj_t * parent, lv_flex_flow_t flow);
    lv_obj_t * createIconLabel(lv_obj_t * parent, const char * icon_utf8, lv_color_t color);

    lv_obj_t * _card = nullptr;
    card_type_t _type;
    bool _active;

private:
    bool _lvgl_deleting = false;
    static void onLvglDelete(lv_event_t * e);
};

/* =========================================================================
 * 1. SWITCH CARD (Luci e Prese)
 * ========================================================================= */
class UiSwitchCard : public UiCard {
public:
    using ToggleCallback = std::function<void(UiSwitchCard & card, bool target_state)>;

    UiSwitchCard(lv_obj_t * parent, card_type_t type, const char * name, const char * ip);

    void updateState(bool is_on, float watts);
    void onToggle(ToggleCallback cb) { _on_toggle = std::move(cb); }

private:
    lv_obj_t * _lbl_name = nullptr;
    lv_obj_t * _lbl_ip = nullptr;
    lv_obj_t * _dot_state = nullptr;
    lv_obj_t * _lbl_state = nullptr;
    lv_obj_t * _lbl_power = nullptr;
    lv_obj_t * _btn_toggle = nullptr;
    ToggleCallback _on_toggle;
};

/* =========================================================================
 * 2. SHUTTER CARD (Tapparelle)
 * ========================================================================= */
class UiShutterCard : public UiCard {
public:
    enum class Action { Up, Stop, Down };
    using ActionCallback = std::function<void(UiShutterCard & card, Action action)>;

    UiShutterCard(lv_obj_t * parent, const char * name, const char * ip);

    void updatePosition(int percent);
    void onAction(ActionCallback cb) { _on_action = std::move(cb); }

private:
    lv_obj_t * createActionBtn(lv_obj_t * parent, const char * symbol, Action act);

    lv_obj_t * _lbl_name = nullptr;
    lv_obj_t * _lbl_ip = nullptr;
    lv_obj_t * _lbl_shade_ico = nullptr;
    lv_obj_t * _lbl_pct = nullptr;
    lv_obj_t * _bar_pos = nullptr;
    ActionCallback _on_action;
};

/* =========================================================================
 * 3. CLIMATE CARD (Climatizzatori)
 * ========================================================================= */
class UiClimateCard : public UiCard {
public:
    using PowerCallback = std::function<void(UiClimateCard & card, bool target_on)>;
    using TempCallback  = std::function<void(UiClimateCard & card, float new_target)>;

    UiClimateCard(lv_obj_t * parent, const char * name);

    void updateStatus(bool is_on, float current_temp, float target_temp, const char * mode, const char * mode_icon = ICON_COOL);
    void onPower(PowerCallback cb) { _on_power = std::move(cb); }
    void onTargetChange(TempCallback cb) { _on_temp = std::move(cb); }

private:
    float _target_temp = 22.0f;
    lv_obj_t * _lbl_name = nullptr;
    lv_obj_t * _lbl_curr_temp = nullptr;
    lv_obj_t * _lbl_mode_ico = nullptr;
    lv_obj_t * _lbl_mode = nullptr;
    lv_obj_t * _lbl_target_temp = nullptr;
    PowerCallback _on_power;
    TempCallback _on_temp;
};

/* =========================================================================
 * 4. CLOCK & INDOOR SENSOR CARD (Orario e Temperatura Interna)
 * ========================================================================= */
class UiClockCard : public UiCard {
public:
    explicit UiClockCard(lv_obj_t * parent);

    void updateTime(const char * time_str, const char * date_str);
    void updateIndoor(float temp, int humidity);

private:
    lv_obj_t * _lbl_time = nullptr;
    lv_obj_t * _lbl_date = nullptr;
    lv_obj_t * _lbl_in_temp = nullptr;
    lv_obj_t * _lbl_in_hum = nullptr;
};

/* =========================================================================
 * 5. WEATHER CARD (Meteo Esterno)
 * ========================================================================= */
class UiWeatherCard : public UiCard {
public:
    explicit UiWeatherCard(lv_obj_t * parent);

    void updateWeather(float temp, const char * desc, const char * wind, const char * icon_utf8 = ICON_SUN);

private:
    lv_obj_t * _lbl_title = nullptr;
    lv_obj_t * _lbl_desc = nullptr;
    lv_obj_t * _lbl_wind = nullptr;
    lv_obj_t * _lbl_icon = nullptr;
    lv_obj_t * _lbl_out_temp = nullptr;
};