#include "rows.h"

namespace {
constexpr int row_step = 64;
constexpr int mark_w = 4;        // width of the bar, height of the underline
constexpr int bar_gap = 32;     // bar sits this far left of the list's ink edge
constexpr int bar_h = 48;

lv_obj_t* block(lv_obj_t* parent) {
  lv_obj_t* o = lv_obj_create(parent);
  lv_obj_remove_style_all(o);
  lv_obj_set_style_bg_color(o, lv_color_hex(theme::signal), 0);
  lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
  return o;
}
}  // namespace

lv_obj_t* underline(lv_obj_t* parent) { return block(parent); }

void place_underline(lv_obj_t* u, int x0, int x1, int baseline) {
  lv_obj_set_pos(u, x0, baseline + 8);
  lv_obj_set_size(u, x1 - x0, mark_w);
}

void Rows::create(lv_obj_t* parent, int x0, int x1, int first_baseline, int count) {
  using namespace theme;
  rows_.resize(count);
  for (int i = 0; i < count; ++i) {
    int b = first_baseline + i * row_step;
    if (i > 0) divider(parent, x0, b - 46, x1 - x0);
    rows_[i].baseline = b;
    rows_[i].name = Text(parent, font_m(), text, x0, b);
    rows_[i].value = Text(parent, font_m(), text_muted, x1, b, Text::Align::Right);
  }
  bar_ = block(parent);
  lv_obj_set_size(bar_, mark_w, bar_h);
  underline_ = block(parent);
  bar_x_ = x0 - bar_gap;
  refresh_marks();
}

void Rows::set(int i, const std::string& name, const std::string& value) {
  rows_[i].name.set(name);
  rows_[i].value.set(value);
  if (i == sel_) refresh_marks();
}

void Rows::select(int i) {
  sel_ = i;
  refresh_marks();
}

void Rows::edit(bool on) {
  editing_ = on;
  refresh_marks();
}

void Rows::refresh_marks() {
  if (!bar_) return;
  bool has = sel_ >= 0 && sel_ < count();
  theme::visible(bar_, has && !editing_);
  theme::visible(underline_, has && editing_);
  if (!has) return;
  Row& r = rows_[sel_];
  for (auto& row : rows_) row.value.color(theme::text_muted);
  int centre = r.baseline - theme::cap_height(theme::font_m()) / 2;
  lv_obj_set_pos(bar_, bar_x_, centre - bar_h / 2);
  if (editing_) {
    r.value.color(theme::text);  // the value you are changing reads at full strength
    place_underline(underline_, r.value.ink_left(), r.value.ink_right(), r.baseline);
  }
}
