#include "picto.h"
#include "theme.h"

#define PICTO(name) LV_IMAGE_DECLARE(picto_##name##_40); LV_IMAGE_DECLARE(picto_##name##_96);
PICTO(clear) PICTO(clear_night) PICTO(partly_cloudy) PICTO(cloudy) PICTO(fog)
PICTO(drizzle) PICTO(rain) PICTO(storm) PICTO(snow) PICTO(wind)
#undef PICTO

namespace picto {

Kind from_wmo(int code, bool is_day) {
  // WMO weather interpretation codes, as used by Open-Meteo
  if (code == 0) return is_day ? Kind::clear : Kind::clear_night;
  if (code == 1 || code == 2) return is_day ? Kind::partly_cloudy : Kind::clear_night;
  if (code == 3) return Kind::cloudy;
  if (code == 45 || code == 48) return Kind::fog;
  if (code >= 51 && code <= 57) return Kind::drizzle;
  if ((code >= 61 && code <= 67) || (code >= 80 && code <= 82)) return Kind::rain;
  if ((code >= 71 && code <= 77) || code == 85 || code == 86) return Kind::snow;
  if (code >= 95) return Kind::storm;
  return Kind::cloudy;
}

static const lv_image_dsc_t* image(Kind k, int size) {
  bool big = size >= 96;
  switch (k) {
    case Kind::clear: return big ? &picto_clear_96 : &picto_clear_40;
    case Kind::clear_night: return big ? &picto_clear_night_96 : &picto_clear_night_40;
    case Kind::partly_cloudy: return big ? &picto_partly_cloudy_96 : &picto_partly_cloudy_40;
    case Kind::cloudy: return big ? &picto_cloudy_96 : &picto_cloudy_40;
    case Kind::fog: return big ? &picto_fog_96 : &picto_fog_40;
    case Kind::drizzle: return big ? &picto_drizzle_96 : &picto_drizzle_40;
    case Kind::rain: return big ? &picto_rain_96 : &picto_rain_40;
    case Kind::storm: return big ? &picto_storm_96 : &picto_storm_40;
    case Kind::snow: return big ? &picto_snow_96 : &picto_snow_40;
    case Kind::wind: return big ? &picto_wind_96 : &picto_wind_40;
  }
  return &picto_cloudy_40;
}

lv_obj_t* create(lv_obj_t* parent, int size) {
  lv_obj_t* img = lv_image_create(parent);
  lv_obj_set_size(img, size, size);
  // A8 bitmaps carry coverage only; the colour comes from here.
  lv_obj_set_style_image_recolor(img, lv_color_hex(theme::text), 0);
  lv_obj_set_style_image_recolor_opa(img, LV_OPA_COVER, 0);
  return img;
}

void set(lv_obj_t* img, Kind kind, int size) {
  const lv_image_dsc_t* src = image(kind, size);
  if (lv_image_get_src(img) != src) lv_image_set_src(img, src);
}

}  // namespace picto
