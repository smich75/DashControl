#include "ui_cards.h"

LV_FONT_DECLARE(font_ui_26);

UiCard::UiCard(lv_obj_t * parent, card_type_t type, bool active)
    : _type(type), _active(active) {
    _card = ui_card_create(parent, type, active);
    lv_obj_set_user_data(_card, this);
    lv_obj_add_event_cb(_card, onLvglDelete, LV_EVENT_DELETE, this);
}

UiCard::~UiCard() {
    if(_card && !_lvgl_deleting) {
        lv_obj_t * tmp = _card;
        _card = nullptr;
        lv_obj_delete(tmp);
    }
}

void UiCard::onLvglDelete(lv_event_t * e) {
    auto * self = static_cast<UiCard *>(lv_event_get_user_data(e));
    if(self && self->_card) {
        self->_lvgl_deleting = true;
        self->_card = nullptr;
        delete self;
    }
}

void UiCard::setActive(bool active) {
    _active = active;
    if(_card) {
        ui_card_set_active(_card, _type, active);
    }
}

lv_obj_t * UiCard::createDarkPill(lv_obj_t * parent, lv_flex_flow_t flow) {
    lv_obj_t * pill = lv_obj_create(parent);
    lv_obj_remove_flag(pill, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(pill, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(pill, flow);
    lv_obj_set_flex_align(pill, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_hor(pill, 8, 0);
    lv_obj_set_style_pad_ver(pill, 4, 0);
    lv_obj_set_style_pad_gap(pill, 4, 0);
    lv_obj_set_style_radius(pill, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(pill, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(pill, LV_OPA_30, 0);
    return pill;
}

lv_obj_t * UiCard::createIconLabel(lv_obj_t * parent, const char * icon_utf8, lv_color_t color) {
    lv_obj_t * lbl = lv_label_create(parent);
    lv_label_set_text(lbl, icon_utf8);
    lv_obj_set_style_text_color(lbl, color, 0);
    lv_obj_set_style_text_font(lbl, &font_ui_26, 0);
    return lbl;
}

/* =========================================================================
 * 1. UiSwitchCard (Luci / Prese)
 * ========================================================================= */
UiSwitchCard::UiSwitchCard(lv_obj_t * parent, card_type_t type, const char * name, const char * ip)
    : UiCard(parent, type, true) {
    lv_color_t accent = ui_theme_get_type_color(type);

    lv_obj_set_flex_flow(_card, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(_card, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t * col_left = lv_obj_create(_card);
    lv_obj_remove_flag(col_left, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_height(col_left, LV_PCT(100));
    lv_obj_set_flex_grow(col_left, 1);
    lv_obj_set_flex_flow(col_left, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(col_left, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);

    lv_obj_t * header = lv_obj_create(col_left);
    lv_obj_remove_flag(header, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(header, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(header, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(header, 2, 0);

    lv_obj_t * title_row = lv_obj_create(header);
    lv_obj_remove_flag(title_row, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(title_row, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(title_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(title_row, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(title_row, 5, 0);

    createIconLabel(title_row, (type == CARD_TYPE_LIGHT) ? ICON_LIGHT : ICON_PLUG, accent);

    _lbl_name = lv_label_create(title_row);
    lv_label_set_text(_lbl_name, name);
    lv_obj_set_flex_grow(_lbl_name, 1);
    lv_label_set_long_mode(_lbl_name, LV_LABEL_LONG_DOT);

    _lbl_ip = lv_label_create(header);
    lv_label_set_text(_lbl_ip, ip);
    lv_obj_set_style_text_color(_lbl_ip, UI_COLOR_TEXT_MUTED, 0);

    lv_obj_t * pill = createDarkPill(col_left, LV_FLEX_FLOW_ROW);

    _dot_state = lv_obj_create(pill);
    lv_obj_set_size(_dot_state, 6, 6);
    lv_obj_set_style_radius(_dot_state, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(_dot_state, accent, 0);
    lv_obj_set_style_bg_opa(_dot_state, LV_OPA_COVER, 0);

    _lbl_state = lv_label_create(pill);
    lv_label_set_text(_lbl_state, "ON");

    createIconLabel(pill, ICON_ENERGY, accent);

    _lbl_power = lv_label_create(pill);
    lv_label_set_text(_lbl_power, "0W");

    _btn_toggle = lv_button_create(_card);
    lv_obj_set_size(_btn_toggle, 52, 52);
    lv_obj_set_style_radius(_btn_toggle, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(_btn_toggle, accent, 0);
    lv_obj_set_style_bg_opa(_btn_toggle, LV_OPA_20, 0);
    lv_obj_set_style_border_width(_btn_toggle, 2, 0);
    lv_obj_set_style_border_color(_btn_toggle, accent, 0);

    lv_obj_t * icon = createIconLabel(_btn_toggle, ICON_POWER, accent);
    lv_obj_center(icon);

    lv_obj_add_event_cb(_btn_toggle, [](lv_event_t * e) {
        auto * self = static_cast<UiSwitchCard *>(lv_event_get_user_data(e));
        if(self && self->_on_toggle) {
            self->_on_toggle(*self, !self->isActive());
        }
    }, LV_EVENT_CLICKED, this);
}

void UiSwitchCard::updateState(bool is_on, float watts) {
    setActive(is_on);
    lv_label_set_text(_lbl_state, is_on ? "ON" : "OFF");
    lv_label_set_text_fmt(_lbl_power, "%.0fW", static_cast<double>(watts));
    lv_obj_set_style_bg_opa(_dot_state, is_on ? LV_OPA_COVER : LV_OPA_30, 0);
}

/* =========================================================================
 * 2. UiShutterCard (Tapparelle)
 * ========================================================================= */
UiShutterCard::UiShutterCard(lv_obj_t * parent, const char * name, const char * ip)
    : UiCard(parent, CARD_TYPE_SHUTTER, true) {
    lv_color_t accent = ui_theme_get_type_color(CARD_TYPE_SHUTTER);

    lv_obj_set_flex_flow(_card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(_card, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);

    lv_obj_t * header = lv_obj_create(_card);
    lv_obj_remove_flag(header, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(header, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(header, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(header, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t * title_box = lv_obj_create(header);
    lv_obj_remove_flag(title_box, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_height(title_box, LV_SIZE_CONTENT);
    lv_obj_set_flex_grow(title_box, 1);
    lv_obj_set_flex_flow(title_box, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(title_box, 1, 0);

    _lbl_name = lv_label_create(title_box);
    lv_label_set_text(_lbl_name, name);
    lv_obj_set_width(_lbl_name, LV_PCT(100));
    lv_label_set_long_mode(_lbl_name, LV_LABEL_LONG_DOT);

    _lbl_ip = lv_label_create(title_box);
    lv_label_set_text(_lbl_ip, ip);
    lv_obj_set_style_text_color(_lbl_ip, UI_COLOR_TEXT_MUTED, 0);

    lv_obj_t * badge = createDarkPill(header, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_bg_color(badge, accent, 0);
    lv_obj_set_style_bg_opa(badge, LV_OPA_20, 0);

    _lbl_shade_ico = createIconLabel(badge, ICON_SHADE_CLOSED, accent);

    _lbl_pct = lv_label_create(badge);
    lv_label_set_text(_lbl_pct, "0%");
    lv_obj_set_style_text_color(_lbl_pct, accent, 0);

    _bar_pos = lv_bar_create(_card);
    lv_obj_set_size(_bar_pos, LV_PCT(100), 6);
    lv_bar_set_range(_bar_pos, 0, 100);
    lv_obj_set_style_bg_color(_bar_pos, accent, LV_PART_INDICATOR);

    lv_obj_t * btn_row = lv_obj_create(_card);
    lv_obj_remove_flag(btn_row, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(btn_row, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(btn_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(btn_row, 8, 0);

    createActionBtn(btn_row, ICON_UP, Action::Up);
    createActionBtn(btn_row, ICON_STOP, Action::Stop);
    createActionBtn(btn_row, ICON_DOWN, Action::Down);
}

lv_obj_t * UiShutterCard::createActionBtn(lv_obj_t * parent, const char * symbol, Action act) {
    lv_color_t accent = ui_theme_get_type_color(CARD_TYPE_SHUTTER);
    lv_obj_t * btn = lv_button_create(parent);
    lv_obj_set_height(btn, 34);
    lv_obj_set_flex_grow(btn, 1);
    lv_obj_set_style_border_color(btn, accent, 0);
    lv_obj_set_style_border_opa(btn, LV_OPA_40, 0);

    lv_obj_t * lbl = createIconLabel(btn, symbol, accent);
    lv_obj_center(lbl);

    lv_obj_set_user_data(btn, reinterpret_cast<void *>(static_cast<uintptr_t>(act)));
    lv_obj_add_event_cb(btn, [](lv_event_t * e) {
        auto * self = static_cast<UiShutterCard *>(lv_event_get_user_data(e));
        auto * target = static_cast<lv_obj_t *>(lv_event_get_target(e));
        auto action = static_cast<Action>(reinterpret_cast<uintptr_t>(lv_obj_get_user_data(target)));
        if(self && self->_on_action) {
            self->_on_action(*self, action);
        }
    }, LV_EVENT_CLICKED, this);

    return btn;
}

void UiShutterCard::updatePosition(int percent) {
    setActive(percent > 0);
    lv_label_set_text(_lbl_shade_ico, percent == 0 ? ICON_SHADE_CLOSED : ICON_SHADE_OPEN);
    lv_label_set_text_fmt(_lbl_pct, "%d%%", percent);
    lv_bar_set_value(_bar_pos, percent, LV_ANIM_ON);
}

/* =========================================================================
 * 3. UiClimateCard (Climatizzatore)
 * ========================================================================= */
UiClimateCard::UiClimateCard(lv_obj_t * parent, const char * name)
    : UiCard(parent, CARD_TYPE_CLIMATE, true) {
    lv_color_t accent = ui_theme_get_type_color(CARD_TYPE_CLIMATE);

    lv_obj_set_flex_flow(_card, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(_card, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t * col_left = lv_obj_create(_card);
    lv_obj_remove_flag(col_left, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_height(col_left, LV_PCT(100));
    lv_obj_set_flex_grow(col_left, 1);
    lv_obj_set_flex_flow(col_left, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(col_left, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);

    lv_obj_t * info_box = lv_obj_create(col_left);
    lv_obj_remove_flag(info_box, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(info_box, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(info_box, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(info_box, 2, 0);

    _lbl_name = lv_label_create(info_box);
    lv_label_set_text(_lbl_name, name);
    lv_obj_set_width(_lbl_name, LV_PCT(100));
    lv_label_set_long_mode(_lbl_name, LV_LABEL_LONG_DOT);

    lv_obj_t * sub_row = lv_obj_create(info_box);
    lv_obj_remove_flag(sub_row, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(sub_row, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(sub_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(sub_row, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(sub_row, 4, 0);

    createIconLabel(sub_row, ICON_TEMP, UI_COLOR_TEXT_MUTED);

    _lbl_curr_temp = lv_label_create(sub_row);
    lv_label_set_text(_lbl_curr_temp, "21.5°C");
    lv_obj_set_style_text_color(_lbl_curr_temp, UI_COLOR_TEXT_MUTED, 0);

    _lbl_mode_ico = createIconLabel(sub_row, ICON_COOL, accent);

    _lbl_mode = lv_label_create(sub_row);
    lv_label_set_text(_lbl_mode, "Cool");
    lv_obj_set_style_text_color(_lbl_mode, accent, 0);

    lv_obj_t * btn_power = lv_button_create(col_left);
    lv_obj_set_size(btn_power, 36, 36);
    lv_obj_set_style_radius(btn_power, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_border_color(btn_power, accent, 0);

    lv_obj_t * pwr_ico = createIconLabel(btn_power, ICON_POWER, accent);
    lv_obj_center(pwr_ico);

    lv_obj_add_event_cb(btn_power, [](lv_event_t * e) {
        auto * self = static_cast<UiClimateCard *>(lv_event_get_user_data(e));
        if(self && self->_on_power) self->_on_power(*self, !self->isActive());
    }, LV_EVENT_CLICKED, this);

    lv_obj_t * col_right = lv_obj_create(_card);
    lv_obj_remove_flag(col_right, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(col_right, 58, LV_PCT(100));
    lv_obj_set_flex_flow(col_right, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(col_right, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t * btn_plus = lv_button_create(col_right);
    lv_obj_set_size(btn_plus, 46, 32);
    lv_obj_t * lbl_p = createIconLabel(btn_plus, ICON_UP, UI_COLOR_TEXT_PRIMARY);
    lv_obj_center(lbl_p);

    _lbl_target_temp = lv_label_create(col_right);
    lv_label_set_text(_lbl_target_temp, "22.0°C");
    lv_obj_set_style_text_color(_lbl_target_temp, accent, 0);

    lv_obj_t * btn_minus = lv_button_create(col_right);
    lv_obj_set_size(btn_minus, 46, 32);
    lv_obj_t * lbl_m = createIconLabel(btn_minus, ICON_DOWN, UI_COLOR_TEXT_PRIMARY);
    lv_obj_center(lbl_m);

    lv_obj_add_event_cb(btn_plus, [](lv_event_t * e) {
        auto * self = static_cast<UiClimateCard *>(lv_event_get_user_data(e));
        if(!self) return;
        self->_target_temp += 0.5f;
        lv_label_set_text_fmt(self->_lbl_target_temp, "%.1f°C", static_cast<double>(self->_target_temp));
        if(self->_on_temp) self->_on_temp(*self, self->_target_temp);
    }, LV_EVENT_CLICKED, this);

    lv_obj_add_event_cb(btn_minus, [](lv_event_t * e) {
        auto * self = static_cast<UiClimateCard *>(lv_event_get_user_data(e));
        if(!self) return;
        self->_target_temp -= 0.5f;
        lv_label_set_text_fmt(self->_lbl_target_temp, "%.1f°C", static_cast<double>(self->_target_temp));
        if(self->_on_temp) self->_on_temp(*self, self->_target_temp);
    }, LV_EVENT_CLICKED, this);
}

void UiClimateCard::updateStatus(bool is_on, float current_temp, float target_temp, const char * mode, const char * mode_icon) {
    setActive(is_on);
    _target_temp = target_temp;
    lv_label_set_text_fmt(_lbl_curr_temp, "%.1f°C", static_cast<double>(current_temp));
    lv_label_set_text_fmt(_lbl_target_temp, "%.1f°C", static_cast<double>(target_temp));
    lv_label_set_text(_lbl_mode, mode);
    if(mode_icon) lv_label_set_text(_lbl_mode_ico, mode_icon);
}

/* =========================================================================
 * 4. UiClockCard (Orario & Sensore Interno)
 * ========================================================================= */
UiClockCard::UiClockCard(lv_obj_t * parent)
    : UiCard(parent, CARD_TYPE_CLOCK, true) {
    lv_color_t accent = ui_theme_get_type_color(CARD_TYPE_CLOCK);

    lv_obj_set_flex_flow(_card, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(_card, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t * col_time = lv_obj_create(_card);
    lv_obj_remove_flag(col_time, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_height(col_time, LV_SIZE_CONTENT);
    lv_obj_set_flex_grow(col_time, 1);
    lv_obj_set_flex_flow(col_time, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(col_time, 4, 0);

    _lbl_time = lv_label_create(col_time);
    lv_label_set_text(_lbl_time, "08:15");
    lv_obj_set_style_text_font(_lbl_time, lv_theme_get_font_large(_card), 0);

    lv_obj_t * date_row = lv_obj_create(col_time);
    lv_obj_remove_flag(date_row, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(date_row, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(date_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(date_row, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(date_row, 4, 0);

    createIconLabel(date_row, ICON_CALENDAR, UI_COLOR_TEXT_MUTED);

    _lbl_date = lv_label_create(date_row);
    lv_label_set_text(_lbl_date, "Lun 14 Dic");
    lv_obj_set_style_text_color(_lbl_date, UI_COLOR_TEXT_MUTED, 0);

    lv_obj_t * sensor_pill = createDarkPill(_card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_radius(sensor_pill, 12, 0);
    lv_obj_set_style_pad_hor(sensor_pill, 10, 0);
    lv_obj_set_style_pad_ver(sensor_pill, 8, 0);
    lv_obj_set_style_border_width(sensor_pill, 1, 0);
    lv_obj_set_style_border_color(sensor_pill, accent, 0);
    lv_obj_set_style_border_opa(sensor_pill, LV_OPA_40, 0);

    lv_obj_t * temp_row = lv_obj_create(sensor_pill);
    lv_obj_remove_flag(temp_row, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(temp_row, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(temp_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(temp_row, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(temp_row, 3, 0);

    createIconLabel(temp_row, ICON_TEMP, accent);
    _lbl_in_temp = lv_label_create(temp_row);
    lv_label_set_text(_lbl_in_temp, "20.8°C");

    lv_obj_t * hum_row = lv_obj_create(sensor_pill);
    lv_obj_remove_flag(hum_row, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(hum_row, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(hum_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(hum_row, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(hum_row, 3, 0);

    createIconLabel(hum_row, ICON_HUMIDITY, UI_COLOR_TEXT_MUTED);
    _lbl_in_hum = lv_label_create(hum_row);
    lv_label_set_text(_lbl_in_hum, "48%");
    lv_obj_set_style_text_color(_lbl_in_hum, UI_COLOR_TEXT_MUTED, 0);
}

void UiClockCard::updateTime(const char * time_str, const char * date_str) {
    lv_label_set_text(_lbl_time, time_str);
    lv_label_set_text(_lbl_date, date_str);
}

void UiClockCard::updateIndoor(float temp, int humidity) {
    lv_label_set_text_fmt(_lbl_in_temp, "%.1f°C", static_cast<double>(temp));
    lv_label_set_text_fmt(_lbl_in_hum, "%d%%", humidity);
}

/* =========================================================================
 * 5. UiWeatherCard (Meteo Esterno)
 * ========================================================================= */
UiWeatherCard::UiWeatherCard(lv_obj_t * parent)
    : UiCard(parent, CARD_TYPE_WEATHER, true) {
    lv_color_t accent = ui_theme_get_type_color(CARD_TYPE_WEATHER);

    lv_obj_set_flex_flow(_card, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(_card, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t * col_info = lv_obj_create(_card);
    lv_obj_remove_flag(col_info, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_height(col_info, LV_SIZE_CONTENT);
    lv_obj_set_flex_grow(col_info, 1);
    lv_obj_set_flex_flow(col_info, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(col_info, 3, 0);

    _lbl_title = lv_label_create(col_info);
    lv_label_set_text(_lbl_title, "Meteo Esterno");

    _lbl_desc = lv_label_create(col_info);
    lv_label_set_text(_lbl_desc, "Sereno");
    lv_obj_set_style_text_color(_lbl_desc, accent, 0);

    _lbl_wind = lv_label_create(col_info);
    lv_label_set_text(_lbl_wind, "12 km/h");
    lv_obj_set_style_text_color(_lbl_wind, UI_COLOR_TEXT_MUTED, 0);

    lv_obj_t * col_wx = lv_obj_create(_card);
    lv_obj_remove_flag(col_wx, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(col_wx, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(col_wx, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(col_wx, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_row(col_wx, 4, 0);

    _lbl_icon = createIconLabel(col_wx, ICON_SUN, accent);
    lv_obj_set_style_text_font(_lbl_icon, lv_theme_get_font_large(_card), 0);

    _lbl_out_temp = lv_label_create(col_wx);
    lv_label_set_text(_lbl_out_temp, "15°C");
    lv_obj_set_style_text_font(_lbl_out_temp, lv_theme_get_font_large(_card), 0);
}

void UiWeatherCard::updateWeather(float temp, const char * desc, const char * wind, const char * icon_utf8) {
    lv_label_set_text_fmt(_lbl_out_temp, "%.0f°C", static_cast<double>(temp));
    lv_label_set_text(_lbl_desc, desc);
    lv_label_set_text(_lbl_wind, wind);
    if(icon_utf8) lv_label_set_text(_lbl_icon, icon_utf8);
}
