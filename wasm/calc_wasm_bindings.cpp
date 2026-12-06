// Отдельный файл только для Emscripten: JS-обёртка над calc_result.
// Обычным g++ не собирается (нет emscripten/bind.h).
#include <emscripten/bind.h>
#include <string>

extern "C" const char* calc_result(const char* expr);

static std::string evaluate(const std::string& expr) {
    return std::string(calc_result(expr.c_str()));
}

EMSCRIPTEN_BINDINGS(calc_mod) {
    emscripten::function("evaluate", &evaluate);
}
