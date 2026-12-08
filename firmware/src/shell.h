// The shell: holds the widgets, the navigation dots and the network thread.
#pragma once
#include <memory>
#include <vector>
#include "widget.h"

namespace shell {

// Takes the widgets in display order, builds every screen, plays the boot sequence
// and shows the first one.
void start(std::vector<std::unique_ptr<Widget>> widgets, bool with_boot = true);

// Shows widget i (wraps around). The widget and the orange dot change in the same frame.
void show(int index);

// Rebuilds every text after a language change.
void refresh_all();

}  // namespace shell
