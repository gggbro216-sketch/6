#include <jni.h>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>
#include "calc.h"

extern "C" JNIEXPORT jstring JNICALL
Java_com_example_ccalc_MainActivity_evaluate(JNIEnv* env, jobject /*thiz*/, jstring expr) {
    const char* cstr = env->GetStringUTFChars(expr, nullptr);
    std::string s(cstr ? cstr : "");
    if (cstr) env->ReleaseStringUTFChars(expr, cstr);
    std::string out;
    try {
        double v = calc_evaluate(s);
        if (std::isfinite(v) && std::fabs(v - std::round(v)) < 1e-12 && std::fabs(v) < 1e15)
            out = std::to_string(static_cast<long long>(std::llround(v)));
        else {
            std::ostringstream os;
            os << std::setprecision(12) << v;
            out = os.str();
        }
    } catch (const std::exception& e) {
        out = std::string("error: ") + e.what();
    }
    return env->NewStringUTF(out.c_str());
}
