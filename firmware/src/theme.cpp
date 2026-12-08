#include "theme.h"

LV_FONT_DECLARE(andana_s)
LV_FONT_DECLARE(andana_m)
LV_FONT_DECLARE(andana_l)

namespace theme {

const lv_font_t* font_s() { return &andana_s; }
const lv_font_t* font_m() { return &andana_m; }
const lv_font_t* font_l() { return &andana_l; }

namespace {

// First and last code point of a UTF-8 string.
uint32_t decode(const char*& p) {
  auto c = static_cast<unsigned char>(*p);
  int n = c < 0x80 ? 0 : c < 0xE0 ? 1 : c < 0xF0 ? 2 : 3;
  uint32_t cp = n == 0 ? c : c & (0x3F >> n);
  ++p;
  for (int i = 0; i < n && *p; ++i, ++p) cp = (cp << 6) | (static_cast<unsigned char>(*p) & 0x3F);
  return cp;
}

void ends(const std::string& s, uint32_t& first, uint32_t& last) {
  first = last = 0;
  const char* p = s.c_str();
  while (*p) {
    uint32_t cp = decode(p);
    if (!first) first = cp;
    last = cp;
  }
}

lv_font_glyph_dsc_t glyph(const lv_font_t* f, uint32_t cp) {
  lv_font_glyph_dsc_t g{};
  lv_font_get_glyph_dsc(f, &g, cp, 0);
  return g;
}

}  // namespace

void no_scroll(lv_obj_t* obj) {
#if LVGL_VERSION_MAJOR > 9 || (LVGL_VERSION_MAJOR == 9 && LVGL_VERSION_MINOR >= 6)
  lv_obj_set_scrollable(obj, false);
#else
  lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
#endif
}

int cap_height(const lv_font_t* f) {
  auto g = glyph(f, 'H');
  return g.box_h + g.ofs_y;
}

void style_screen(lv_obj_t* obj) {
  lv_obj_remove_style_all(obj);
  lv_obj_set_size(obj, width, height);
  lv_obj_set_style_bg_color(obj, lv_color_hex(surface), 0);
  lv_obj_set_style_bg_opa(obj, LV_OPA_COVER, 0);
  no_scroll(obj);
}

Text::Text(lv_obj_t* parent, const lv_font_t* font, uint32_t c, int x, int baseline, Align align)
    : font_(font), x_(x), baseline_(baseline), align_(align) {
  obj_ = lv_label_create(parent);
  lv_obj_set_style_text_font(obj_, font, 0);
  lv_obj_set_style_text_line_space(obj_, 0, 0);
  if (font == font_l()) lv_obj_set_style_text_letter_space(obj_, big_tracking, 0);
  color(c);
  lv_label_set_text(obj_, "");
}

void Text::set(const std::string& s) {
  if (s == text_) return;
  text_ = s;
  lv_label_set_text(obj_, s.c_str());
  place();
}

void Text::color(uint32_t c) { lv_obj_set_style_text_color(obj_, lv_color_hex(c), 0); }

void Text::move(int x, int baseline) {
  x_ = x;
  baseline_ = baseline;
  place();
}

void Text::max_width(int w) {
  max_w_ = w;
  place();
}

void visible(lv_obj_t* obj, bool on) {
#if LVGL_VERSION_MAJOR > 9 || (LVGL_VERSION_MAJOR == 9 && LVGL_VERSION_MINOR >= 6)
  lv_obj_set_hidden(obj, !on);
#else
  if (on) lv_obj_remove_flag(obj, LV_OBJ_FLAG_HIDDEN);
  else lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
#endif
}

void Text::show(bool on) {
  theme::visible(obj_, on);
}

// Places the label so its baseline sits on baseline_ and its ink touches x_.
void Text::place() {
  if (!obj_) return;
  uint32_t first, last;
  ends(text_, first, last);
  lv_obj_set_size(obj_, LV_SIZE_CONTENT, font_->line_height);  // always one line
  lv_label_set_long_mode(obj_, LV_LABEL_LONG_MODE_CLIP);
  lv_obj_update_layout(obj_);
  int w = lv_obj_get_width(obj_);
  if (max_w_ > 0 && w > max_w_) {
    lv_label_set_long_mode(obj_, LV_LABEL_LONG_MODE_DOTS);  // too long: ends with "..."
    lv_obj_set_width(obj_, max_w_);
    w = max_w_;
  }
  int y = baseline_ - (font_->line_height - font_->base_line);
  int x = x_;
  if (align_ == Align::Left) {
    if (first) x -= glyph(font_, first).ofs_x;
  } else if (last) {
    auto g = glyph(font_, last);
    int right_bearing = g.adv_w - (g.ofs_x + g.box_w);
    x = x_ - w + right_bearing;
  }
  lv_obj_set_pos(obj_, x, y);
}

int Text::ink_left() const {
  uint32_t first, last;
  ends(text_, first, last);
  return lv_obj_get_x(obj_) + (first ? glyph(font_, first).ofs_x : 0);
}

void Text::ink_span(int first, int last, int& x0, int& x1) const {
  int letter_space = lv_obj_get_style_text_letter_space(obj_, LV_PART_MAIN);
  int pen = lv_obj_get_x(obj_);
  x0 = x1 = pen;
  for (int i = 0; i <= last && i < static_cast<int>(text_.size()); ++i) {
    auto g = glyph(font_, static_cast<unsigned char>(text_[i]));
    if (i == first) x0 = pen + g.ofs_x;
    if (i == last) x1 = pen + g.ofs_x + g.box_w;
    pen += g.adv_w + letter_space;
  }
}

int Text::ink_right() const {
  uint32_t first, last;
  ends(text_, first, last);
  if (!last) return lv_obj_get_x(obj_);
  auto g = glyph(font_, last);
  return lv_obj_get_x(obj_) + lv_obj_get_width(obj_) - (g.adv_w - (g.ofs_x + g.box_w));
}

lv_obj_t* divider(lv_obj_t* parent, int x, int y, int w) {
  lv_obj_t* l = lv_obj_create(parent);
  lv_obj_remove_style_all(l);
  lv_obj_set_pos(l, x, y);
  lv_obj_set_size(l, w, stroke);
  lv_obj_set_style_bg_color(l, lv_color_hex(line), 0);
  lv_obj_set_style_bg_opa(l, LV_OPA_COVER, 0);
  return l;
}

constexpr int badge_h = 40;
constexpr int badge_min_w = 56;
constexpr int badge_pad = 10;

Badge::Badge(lv_obj_t* parent, int x, int baseline_m) {
  box_ = lv_obj_create(parent);
  lv_obj_remove_style_all(box_);
  lv_obj_set_style_radius(box_, 4, 0);
  lv_obj_set_style_bg_opa(box_, LV_OPA_COVER, 0);
  lv_obj_set_height(box_, badge_h);
  lv_obj_set_style_min_width(box_, badge_min_w, 0);
  lv_obj_set_width(box_, LV_SIZE_CONTENT);
  lv_obj_set_style_pad_hor(box_, badge_pad, 0);
  no_scroll(box_);
  label_ = lv_label_create(box_);
  lv_obj_set_style_text_font(label_, font_s(), 0);
  // Centre the label's capitals in the badge (not its line box).
  const lv_font_t* f = font_s();
  int baseline = badge_h / 2 + cap_height(f) / 2;
  lv_obj_set_y(label_, baseline - (f->line_height - f->base_line));
  lv_obj_set_style_text_align(label_, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_set_align(label_, LV_ALIGN_TOP_MID);
  move(x, baseline_m);
}

void Badge::set(const std::string& name, uint32_t bg) {
  lv_obj_set_style_bg_color(box_, lv_color_hex(bg), 0);
  // Dark text on light line colours (L4 yellow), white on the rest.
  uint32_t r = (bg >> 16) & 0xFF, g = (bg >> 8) & 0xFF, b = bg & 0xFF;
  bool light = (r * 299 + g * 587 + b * 114) / 1000 > 160;
  lv_obj_set_style_text_color(label_, lv_color_hex(light ? 0x111111 : 0xFFFFFF), 0);
  lv_label_set_text(label_, name.c_str());
}

void Badge::move(int x, int baseline_m) {
  int centre = baseline_m - cap_height(font_m()) / 2;
  lv_obj_set_pos(box_, x, centre - badge_h / 2);
}

void Badge::show(bool on) {
  theme::visible(box_, on);
}

int Badge::width() const {
  lv_obj_update_layout(box_);
  return lv_obj_get_width(box_);
}

}  // namespace theme
