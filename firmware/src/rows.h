// A list of settings rows: name on the left, value on the right, 2 px dividers between rows.
// The selected row has an orange bar in the left margin; the value being edited is underlined
// in orange instead (one orange element per view).
#pragma once
#include <string>
#include <vector>
#include "theme.h"

class Rows {
 public:
  // x0..x1: ink edges of the list. first_baseline: baseline of the first row; rows are 64 px apart.
  void create(lv_obj_t* parent, int x0, int x1, int first_baseline, int count);
  void set(int i, const std::string& name, const std::string& value);
  void select(int i);      // -1: no selection
  void edit(bool on);      // underline the selected row's value
  int selected() const { return sel_; }
  bool editing() const { return editing_; }
  int count() const { return static_cast<int>(rows_.size()); }

 private:
  void refresh_marks();
  struct Row {
    theme::Text name, value;
    int baseline = 0;
  };
  std::vector<Row> rows_;
  lv_obj_t* bar_ = nullptr;
  lv_obj_t* underline_ = nullptr;
  int bar_x_ = 0;
  int sel_ = 0;
  bool editing_ = false;
};

// An orange 4 px underline, 8 px under a baseline, from ink edge x0 to x1.
lv_obj_t* underline(lv_obj_t* parent);
void place_underline(lv_obj_t* u, int x0, int x1, int baseline);
