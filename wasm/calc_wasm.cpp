#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <stdexcept>
#include "calc_core.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#define EXPORT extern "C" EMSCRIPTEN_KEEPALIVE
#else
#define EXPORT extern "C"
#endif

// Экспортируем простой C-интерфейс: evaluate(expr char*) → const char* (SQLITE-подобно — статический буфер).
extern "C" const char* calc_result(const char* expr);

static std::string g_buf;

EXPORT const char* calc_result(const char* expr) {
    std::string s = expr ? expr : "";
    try {
        double v = calc_evaluate(s);
        std::ostringstream os;
        if (std::isfinite(v) && std::fabs(v - std::round(v)) < 1e-12 && std::fabs(v) < 1e15)
            os << (long long)std::llround(v);
        else
            os << std::setprecision(12) << v;
        g_buf = os.str();
    } catch (const std::exception& e) {
        g_buf = std::string("error: ") + e.what();
    }
    return g_buf.c_str();
}
