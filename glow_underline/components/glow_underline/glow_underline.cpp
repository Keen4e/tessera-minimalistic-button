#include "glow_underline.h"

#include <algorithm>
#include <string>

namespace esphome::glow_underline {

using tessera::Font;
using tessera::Text;
using tessera::Wish;
namespace ui = tessera::ui;

// A minimalist button: the entity's name above a thin line, 20 % inset on each side.
// When on, the line glows amber (theme::MARK_AMBER); when off it is a quiet grey (theme::SUBTLE).
class UnderlineTile : public tessera::Tile {
 public:
  explicit UnderlineTile(const tessera::Plugin *plugin) : plugin_(plugin) {}

  void create(const tessera::TileContext &c) override {
    width_ = c.width;
    height_ = c.height;
    entity_ = c.options["entity"] | "";
    if (entity_.empty() && c.entity) entity_ = c.entity;
    fallback_name_ = c.name ? c.name : "";
    override_ = c.options["text"] | "";
    const int inset = c.options["inset"] | 20;
    inset_ = std::max(5, std::min(40, inset));

    core_h_ = std::max(2, ui::px(3));
    near_h_ = std::max(core_h_ + 2, ui::px(7));
    wide_h_ = std::max(near_h_ + 4, ui::px(13));
    gap_ = std::max(6, ui::px(10));
    line_w_ = width_ * (100 - 2 * inset_) / 100;
    line_x_ = (width_ - line_w_) / 2;

    text_ = ui::label(c.parent, Font::TITLE, theme::INK);
    lv_obj_set_width(text_, width_);
    lv_obj_set_style_text_align(text_, LV_TEXT_ALIGN_CENTER, 0);

    // Three stacked bars form the glow: a wide soft halo, a nearer halo, and the crisp core line.
    glow_wide_ = ui::block(c.parent, theme::MARK_AMBER);
    lv_obj_set_style_bg_opa(glow_wide_, 28, 0);
    lv_obj_set_style_radius(glow_wide_, wide_h_ / 2, 0);
    lv_obj_set_size(glow_wide_, line_w_, wide_h_);

    glow_near_ = ui::block(c.parent, theme::MARK_AMBER);
    lv_obj_set_style_bg_opa(glow_near_, 85, 0);
    lv_obj_set_style_radius(glow_near_, near_h_ / 2, 0);
    lv_obj_set_size(glow_near_, line_w_, near_h_);

    line_ = ui::block(c.parent, theme::SUBTLE);
    lv_obj_set_style_radius(line_, core_h_ / 2, 0);
    lv_obj_set_size(line_, line_w_, core_h_);
  }

  void on_state(JsonObjectConst data) override {
    // The entity chosen in the searchable option arrives under entities.<option id>;
    // a tile bound to its own entity (plugin_entity) has state and name at the top level.
    JsonObjectConst chosen = data["entities"]["entity"];
    const bool has_part = !chosen.isNull();
    const char *state_str = has_part ? (chosen["state"] | "") : (data["state"] | "");
    on_ = std::string(state_str) == "on";

    // Prefer a custom label, then Home Assistant's friendly name, then the tile's name in the editor.
    const char *ha_name = has_part ? (chosen["name"] | "") : (data["name"] | "");
    Text name = override_.empty() ? Text(ha_name[0] ? ha_name : fallback_name_) : override_;
    if (name.empty()) name = plugin_->text("choose");

    // Fit the name: one line in the largest font, two lines when it is clipped and there is vertical room,
    // otherwise a rolling line (marquee). No state word is ever drawn.
    const std::string plain = roomy::plain(name);
    font_ = Font::BODY;
    lines_ = 1;
    rolling_ = false;
    std::string shown = plain;
    bool fits = false;
    for (Font f : {Font::TITLE, Font::BODY_LARGE, Font::BODY}) {
      if (ui::text_width(plain, f) <= width_) {
        font_ = f;
        fits = true;
        break;
      }
    }
    if (!fits) {
      for (Font f : {Font::BODY_LARGE, Font::BODY}) {
        const int th = 2 * ui::line_height(f);
        if (th + gap_ + core_h_ > height_) continue;
        std::string wrapped = wrap_two(plain, f, width_);
        if (!wrapped.empty()) {
          font_ = f;
          lines_ = 2;
          shown = wrapped;
          fits = true;
          break;
        }
      }
    }
    if (!fits) {
      font_ = Font::BODY;
      rolling_ = true;
    }
    ui::set_font(text_, font_);
    ui::set_text(text_, shown);
    ui::marquee(text_, rolling_);

    layout();
    paint();
  }

  void on_theme() override {
    ui::set_color(text_, theme::INK);
    paint();
  }

  bool tap_repeats() override { return true; }

  void on_tap() override {
    if (entity_.empty()) return;
    tessera::wish(roomy::plain(entity_), Wish::ON_OFF, on_ ? "off" : "on");
  }

 private:
  // Two lines split at a word boundary so both halves fit; "" when no such split exists.
  static std::string wrap_two(const std::string &s, Font font, int max_w) {
    int best_at = -1, best_diff = 1 << 30;
    for (size_t i = 1; i < s.size(); ++i) {
      if (s[i] != ' ') continue;
      const std::string a = s.substr(0, i), b = s.substr(i + 1);
      if (b.empty()) continue;
      const int wa = ui::text_width(a, font), wb = ui::text_width(b, font);
      if (wa <= max_w && wb <= max_w && std::abs(wa - wb) < best_diff) {
        best_diff = std::abs(wa - wb);
        best_at = static_cast<int>(i);
      }
    }
    if (best_at >= 0) return s.substr(0, best_at) + "\n" + s.substr(best_at + 1);
    // One long word: split by characters without cutting a UTF-8 codepoint.
    size_t cut = 1;
    while (cut < s.size() && ui::text_width(s.substr(0, cut + 1), font) <= max_w) ++cut;
    while (cut < s.size() && (static_cast<unsigned char>(s[cut]) & 0xC0) == 0x80) ++cut;
    if (cut < s.size() && ui::text_width(s.substr(cut), font) <= max_w)
      return s.substr(0, cut) + "\n" + s.substr(cut);
    return "";
  }

  void layout() {
    const int th = lines_ * ui::line_height(font_);
    const int top = std::max(0, (height_ - th - gap_ - core_h_) / 2);
    const int ly = top + th + gap_;
    lv_obj_set_pos(text_, 0, top);
    lv_obj_set_height(text_, th);
    lv_obj_set_pos(line_, line_x_, ly);
    lv_obj_set_pos(glow_near_, line_x_, ly - (near_h_ - core_h_) / 2);
    lv_obj_set_pos(glow_wide_, line_x_, ly - (wide_h_ - core_h_) / 2);
  }

  void paint() {
    lv_obj_set_style_bg_color(line_, ui::color(on_ ? theme::MARK_AMBER : theme::SUBTLE), 0);
    lv_obj_set_style_bg_opa(line_, on_ ? LV_OPA_COVER : 150, 0);
    if (on_) {
      lv_obj_set_hidden(glow_near_, false);
      lv_obj_set_hidden(glow_wide_, false);
    } else {
      lv_obj_set_hidden(glow_near_, true);
      lv_obj_set_hidden(glow_wide_, true);
    }
  }

  const tessera::Plugin *plugin_;
  Text entity_, fallback_name_, override_;
  int width_ = 0, height_ = 0, inset_ = 20;
  int core_h_ = 3, near_h_ = 7, wide_h_ = 13, gap_ = 10;
  int line_w_ = 0, line_x_ = 0;
  Font font_ = Font::TITLE;
  int lines_ = 1;
  bool on_ = false, rolling_ = false;
  lv_obj_t *text_{}, *line_{}, *glow_near_{}, *glow_wide_{};
};

void GlowUnderline::setup() {
  add_tile("button", [this]() { return new UnderlineTile(this); });
}

}  // namespace esphome::glow_underline
