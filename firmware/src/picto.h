// Weather pictograms from the design (design/mockups/pictograms.js), pre-drawn as bitmaps
// at the two sizes used on screen: 40 px (rows) and 96 px (current weather).
// Regenerate with firmware/tools/make_pictos.py after changing the drawings.
#pragma once
#include "lvgl.h"

namespace picto {

enum class Kind { clear, clear_night, partly_cloudy, cloudy, fog, drizzle, rain, storm, snow, wind };

// WMO weather code (Open-Meteo) to pictogram.
Kind from_wmo(int code, bool is_day);

// An image object showing a pictogram in the text colour. size: 40 or 96.
lv_obj_t* create(lv_obj_t* parent, int size);
void set(lv_obj_t* img, Kind kind, int size);

}  // namespace picto
