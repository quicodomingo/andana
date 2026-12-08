#include "i18n.h"
#include <atomic>

namespace i18n {

static std::atomic<Lang> current{Lang::ca};

Lang lang() { return current.load(); }
void set_lang(Lang l) { current.store(l); }
void next_lang() { set_lang(static_cast<Lang>((static_cast<int>(lang()) + 1) % 3)); }

std::string long_date(int wday, int mday, int month) {
  static const char* days[3][7] = {
      {"Diumenge", "Dilluns", "Dimarts", "Dimecres", "Dijous", "Divendres", "Dissabte"},
      {"Domingo", "Lunes", "Martes", "Miércoles", "Jueves", "Viernes", "Sábado"},
      {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"}};
  // Catalan elides "de" before a vowel: "d'abril", "d'agost", "d'octubre".
  static const char* months_ca[12] = {"de gener", "de febrer", "de març", "d’abril", "de maig", "de juny",
                                      "de juliol", "d’agost", "de setembre", "d’octubre", "de novembre", "de desembre"};
  static const char* months_es[12] = {"enero", "febrero", "marzo", "abril", "mayo", "junio",
                                      "julio", "agosto", "septiembre", "octubre", "noviembre", "diciembre"};
  static const char* months_en[12] = {"January", "February", "March", "April", "May", "June",
                                      "July", "August", "September", "October", "November", "December"};
  int l = static_cast<int>(lang());
  std::string d = days[l][wday % 7];
  std::string n = std::to_string(mday);
  switch (lang()) {
    case Lang::es: return d + " " + n + " de " + months_es[month % 12];
    case Lang::en: return d + " " + n + " " + months_en[month % 12];
    default: return d + " " + n + " " + months_ca[month % 12];
  }
}

}  // namespace i18n
