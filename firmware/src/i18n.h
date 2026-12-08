// Three languages, always: Catalan, Spanish, English.
// Write strings in place, in that order: tr("Andana", "Andén", "Platform").
#pragma once
#include <string>

namespace i18n {

enum class Lang { ca, es, en };

Lang lang();
void set_lang(Lang l);
void next_lang();  // ca -> es -> en -> ca

inline const char* tr(const char* ca, const char* es, const char* en) {
  switch (lang()) {
    case Lang::es: return es;
    case Lang::en: return en;
    default: return ca;
  }
}

// "Dimarts 8 de desembre", "Martes 8 de diciembre", "Tuesday 8 December"
std::string long_date(int wday, int mday, int month);  // wday 0 = Sunday, month 0 = January

}  // namespace i18n
