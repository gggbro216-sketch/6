#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <cmath>
#include "calc.h"

int main() {
    std::ios::sync_with_stdio(false);
    std::string line;
    while (std::getline(std::cin, line)) {
        // убираем хвостовой \r (windows)
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n'))
            line.pop_back();
        if (line.empty()) continue;
        try {
            double v = calc_evaluate(line);
            // аккуратный вывод: целое без .0, иначе максимум 10 значащих
            if (std::isfinite(v) && std::fabs(v - std::round(v)) < 1e-12 && std::fabs(v) < 1e15)
                std::cout << static_cast<long long>(std::llround(v)) << "\n";
            else {
                std::ostringstream os;
                os << std::setprecision(12) << v;
                std::cout << os.str() << "\n";
            }
        } catch (const std::exception& e) {
            std::cout << "error: " << e.what() << "\n";
        }
    }
    return 0;
}
