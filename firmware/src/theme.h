// andana screen theme. Every value comes from the design system (project/tokens.json, theme Screen).
// Widgets use these helpers instead of raw pixels, so every screen keeps the same rules:
// ink (not glyph boxes) sits on the margins, and text is placed by its baseline.
#pragma once
#include "lvgl.h"
#include <string>

namespace theme {

// Colour, theme Screen
constexpr uint32_t surface = 0x1C1C1B;
constexpr uint32_t text = 0xEDECE8;
constexpr uint32_t text_muted = 0xA3A39F;
constexpr uint32_t mark = 0x8E8D89;
constexpr uint32_t idle = 0x6B6B67;
constexpr uint32_t line = 0x3A3A38;
constexpr uint32_t signal = 0xF26A2E;

// Layout (px). Text baselines sit on a 32 px grid counted from the top.
constexpr int width = 1024;
constexpr int height = 600;
constexpr int margin = 112;                  // screen-margin, left and right
constexpr int left = margin;                 // left ink edge
constexpr int right = width - margin;        // 912, right ink edge
constexpr int col8 = margin + 476;           // right column of a 7 + 5 split
constexpr int grid = 32;                     // baseline-grid
constexpr int stroke = 2;                    // stroke-min
constexpr int big_tracking = -5;             // device-l letter spacing, -0.03em at 160 px

// Navigation dots
constexpr int nav_dot = 12;
constexpr int nav_step = 32;
constexpr int nav_inset = 56;                // from the right edge to the dot centre
constexpr int nav_max = 15;

// The three device fonts (Hanken Grotesk 500)
const lv_font_t* font_s();  // device-s 24 px: labels, captions
const lv_font_t* font_m();  // device-m 40 px: rows, destinations, times
const lv_font_t* font_l();  // device-l 160 px: the big number, digits only

int cap_height(const lv_font_t* f);  // height of "H", for centring things on capitals

void style_screen(lv_obj_t* obj);    // charcoal ground, no padding, no scroll, no border
void visible(lv_obj_t* obj, bool on);  // show or hide (one place for the LVGL version difference)

// A single line of text placed by its baseline, with its visible ink on the given edge.
class Text {
 public:
  enum class Align { Left, Right };
  Text() = default;
  Text(lv_obj_t* parent, const lv_font_t* font, uint32_t color, int x, int baseline,
       Align align = Align::Left);
  void set(const std::string& s);   // changes text and re-aligns; no redraw if unchanged
  void color(uint32_t c);
  void move(int x, int baseline);
  void max_width(int w);            // long text ends with "..."
  void show(bool on);
  int ink_left() const;             // x of the first visible pixel
  int ink_right() const;            // x of the last visible pixel, for placing things after it
  // Ink edges of the characters first..last (indexes into the text, ASCII), e.g. the hours in "07:00".
  void ink_span(int first, int last, int& x0, int& x1) const;
  lv_obj_t* obj() const { return obj_; }

 private:
  void place();
  lv_obj_t* obj_ = nullptr;
  const lv_font_t* font_ = nullptr;
  int x_ = 0, baseline_ = 0, max_w_ = 0;
  Align align_ = Align::Left;
  std::string text_;
};

// A 2 px divider line.
lv_obj_t* divider(lv_obj_t* parent, int x, int y, int w);

// A metro line badge: official line colour, radius 4, label in device-s.
// Vertically centred on the capitals of a device-m line with the given baseline.
class Badge {
 public:
  Badge() = default;
  Badge(lv_obj_t* parent, int x, int baseline_m);
  void set(const std::string& name, uint32_t bg);
  void move(int x, int baseline_m);
  void show(bool on);
  int width() const;
 private:
  lv_obj_t* box_ = nullptr;
  lv_obj_t* label_ = nullptr;
};

}  // namespace theme
