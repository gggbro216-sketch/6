#pragma once
#include <string>

// Вычисляет арифметическое выражение и возвращает результат.
// Бросает std::runtime_error при синтаксической ошибке или делении на ноль.
double calc_evaluate(const std::string& expr);
