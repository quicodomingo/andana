// Quick settings: long press anywhere. Brightness, night mode, language, about,
// and a QR code to the settings site on the right.
// Turn moves between rows; press to change a row (turn changes it, press again to finish);
// long press closes.
#include <algorithm>
#include <cstdio>
#include <cstring>
#include "i18n.h"
#include "overlay.h"
#include "platform.h"
#include "rows.h"
#include "settings.h"
#include "shell.h"
#include "version.h"

using i18n::tr;
using theme::Text;

namespace {

enum Row { brightness, night, language, about, row_count };

// Night mode presets: off, or from this hour to 07:00
const int night_presets[] = {-1, 21, 22, 23, 0};

std::string two(int h) {
  char b[4];
  snprintf(b, sizeof b, "%02d", h);
  return b;
}

class QuickSettings : public Overlay {
 public:
  void create(lv_obj_t* s) override {
    using namespace theme;
    label_ = Text(s, font_s(), text_muted, left, 96);
    rows_.create(s, left, left + 460, 160, row_count);

    // QR code to the settings site, on a light square (dark modules on off-white scan best)
    const char* url = "http://andana.local";
    lv_obj_t* qr = lv_qrcode_create(s);
    lv_qrcode_update(qr, url, static_cast<uint32_t>(strlen(url)));
    lv_qrcode_set_size(qr, 208);
    lv_qrcode_set_dark_color(qr, lv_color_hex(0x111111));
    lv_qrcode_set_light_color(qr, lv_color_hex(text));
    lv_obj_set_style_border_width(qr, 16, 0);
    lv_obj_set_style_border_color(qr, lv_color_hex(text), 0);
    lv_obj_set_pos(qr, col8, 128);
    host_ = Text(s, font_s(), text, col8, 416);
    ip_ = Text(s, font_s(), text_muted, col8, 448);
    update();
  }

  void update() override {
    const Settings& cfg = settings();
    label_.set(tr("Ajustos ràpids", "Ajustes rápidos", "Quick settings"));
    rows_.set(brightness, tr("Brillantor", "Brillo", "Brightness"), std::to_string(cfg.brightness) + " %");
    rows_.set(night, tr("Mode nit", "Modo noche", "Night mode"),
              cfg.night_from < 0 ? tr("No", "No", "Off") : two(cfg.night_from) + "–" + two(cfg.night_to) + " h");
    rows_.set(language, tr("Idioma", "Idioma", "Language"), tr("Català", "Español", "English"));
    rows_.set(about, tr("Quant a", "Acerca de", "About"), std::string("v") + ANDANA_VERSION);
    host_.set("andana.local");
    std::string ip = platform::local_ip();
    ip_.set(ip.empty() ? tr("Sense connexió", "Sin conexión", "No connection") : ip);
  }

  bool on_turn(int d) override {
    if (!rows_.editing()) {
      int next = rows_.selected() + d;
      if (next >= 0 && next < row_count) rows_.select(next);
      return true;
    }
    Settings& cfg = settings();
    switch (rows_.selected()) {
      case brightness:
        cfg.brightness = std::min(100, std::max(10, cfg.brightness + d * 10));
        platform::set_brightness(cfg.brightness);
        break;
      case night: {
        int n = sizeof night_presets / sizeof night_presets[0], i = 0;
        while (i < n && night_presets[i] != cfg.night_from) ++i;
        cfg.night_from = night_presets[((i + d) % n + n) % n];
        break;
      }
      case language:
        if (d > 0) i18n::next_lang();
        else for (int k = 0; k < 2; ++k) i18n::next_lang();
        shell::refresh_all();
        break;
    }
    update();
    rows_.edit(true);  // re-place the underline under the new value
    return true;
  }

  bool on_press() override {
    if (rows_.selected() == about) return true;  // nothing to change
    rows_.edit(!rows_.editing());
    return true;
  }

  bool on_long_press() override { return false; }  // close

 private:
  Text label_, host_, ip_;
  Rows rows_;
};

}  // namespace

std::unique_ptr<Overlay> make_quick_settings() { return std::make_unique<QuickSettings>(); }
