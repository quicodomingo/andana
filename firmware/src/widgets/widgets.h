// The built-in widgets, in the order the shell shows them.
#pragma once
#include <memory>
#include <vector>
#include "widget.h"

std::unique_ptr<Widget> make_clock();
std::unique_ptr<Widget> make_metro();

inline std::vector<std::unique_ptr<Widget>> builtin_widgets() {
  std::vector<std::unique_ptr<Widget>> w;
  w.push_back(make_clock());
  w.push_back(make_metro());
  return w;
}
