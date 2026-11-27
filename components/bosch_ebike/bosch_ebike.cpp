#include "bosch_ebike.h"
#include <cstdlib>
#include <cstdio>
#include <string>

namespace esphome::bosch_ebike {
using tessera::Font;
namespace ui = tessera::ui;

static std::string read_state(JsonObjectConst entities, const char *key) {
  JsonObjectConst entity = entities[key].as<JsonObjectConst>();
  if (entity.isNull()) return "";
  return std::string(entity["state"] | "");
}
static std::string read_unit(JsonObjectConst entities, const char *key) {
  JsonObjectConst entity = entities[key].as<JsonObjectConst>();
  if (entity.isNull()) return "";
  JsonObjectConst attrs = entity["attributes"].as<JsonObjectConst>();
  return std::string(attrs["unit_of_measurement"] | "");
}

class BikeStatusTile : public tessera::Tile {
 public:
  explicit BikeStatusTile(const tessera::Plugin *p) : plugin_(p) {}
  void create(const tessera::TileContext &c) override {
    width_ = c.width; height_ = c.height;
    title_ = ui::label(c.parent, Font::TITLE, theme::INK);
    battery_ = ui::label(c.parent, Font::VALUE, theme::INK);
    odo_ = ui::label(c.parent, Font::BODY, theme::INK);
    status_ = ui::label(c.parent, Font::BODY, theme::MUTED);
    seen_ = ui::label(c.parent, Font::CAPTION, theme::MUTED);
    for (lv_obj_t *o : {title_, battery_, odo_, status_, seen_}) lv_obj_set_width(o, width_);
    lv_obj_set_style_text_align(title_, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_align(battery_, LV_TEXT_ALIGN_CENTER, 0);
  }
  void on_state(JsonObjectConst data) override {
    JsonObjectConst e = data["entities"].as<JsonObjectConst>();
    soc_ = read_state(e, "soc");
    odometer_ = read_state(e, "odometer");
    odo_unit_ = read_unit(e, "odometer");
    connected_ = read_state(e, "connected");
    charging_ = read_state(e, "charging");
    last_seen_ = read_state(e, "last_seen");
  }
  void on_tick(uint32_t) override {
    ui::set_text(title_, plugin_->text("bike_title"));
    std::string battery;
    if (soc_.empty() || soc_ == "unknown" || soc_ == "unavailable") {
      battery = plugin_->text("not_available");
    } else {
      char *end = nullptr;
      float n = std::strtof(soc_.c_str(), &end);
      if (end != soc_.c_str()) {
        char buf[20]; std::snprintf(buf, sizeof(buf), "%.0f%%", n); battery = buf;
      } else battery = soc_;
    }
    std::string distance = plugin_->text("odometer_label") + ": ";
    distance += (odometer_.empty() || odometer_ == "unknown" || odometer_ == "unavailable")
                    ? plugin_->text("not_available") : odometer_ + (odo_unit_.empty() ? "" : " " + odo_unit_);
    bool online = connected_ == "on" || connected_ == "true";
    bool charging = charging_ == "on" || charging_ == "true";
    std::string state = online ? plugin_->text("connected") : plugin_->text("disconnected");
    state += "  ·  ";
    state += charging ? plugin_->text("charging") : plugin_->text("not_charging");
    std::string seen = plugin_->text("last_seen_label") + ": ";
    seen += (last_seen_.empty() || last_seen_ == "unknown" || last_seen_ == "unavailable")
                ? plugin_->text("not_available") : last_seen_;

    int hs[] = {ui::line_height(Font::TITLE), ui::line_height(Font::VALUE),
                ui::line_height(Font::BODY), ui::line_height(Font::BODY),
                ui::line_height(Font::CAPTION)};
    int y = (height_ - hs[0] - hs[1] - hs[2] - hs[3] - hs[4]) / 2;
    if (y < 0) y = 0;
    lv_obj_t *objs[] = {title_, battery_, odo_, status_, seen_};
    for (int i = 0; i < 5; ++i) {
      lv_obj_set_pos(objs[i], 0, y); lv_obj_set_height(objs[i], hs[i]); y += hs[i];
    }
    ui::set_text(battery_, battery);
    ui::set_text(odo_, distance);
    ui::set_text(status_, state);
    ui::set_text(seen_, seen);
  }
  void on_theme() override {
    ui::set_color(title_, theme::INK); ui::set_color(battery_, theme::INK);
    ui::set_color(odo_, theme::INK); ui::set_color(status_, theme::MUTED);
    ui::set_color(seen_, theme::MUTED);
  }
 private:
  const tessera::Plugin *plugin_;
  int width_ = 0, height_ = 0;
  std::string soc_, odometer_, odo_unit_, connected_, charging_, last_seen_;
  lv_obj_t *title_{}, *battery_{}, *odo_{}, *status_{}, *seen_{};
};
void BoschEBike::setup() {
  add_tile("bike_status", [this]() { return new BikeStatusTile(this); });
}
}
