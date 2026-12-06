#include "calc.h"
#include <stdexcept>
#include <cctype>
#include <cmath>
#include <string>

namespace {
class Parser {
public:
    explicit Parser(const std::string& s) : src_(s), pos_(0) {}
    double parse() {
        double v = parse_expr();
        skip_ws();
        if (pos_ != src_.size())
            throw std::runtime_error("unexpected character");
        return v;
    }
private:
    const std::string& src_;
    size_t pos_;
    void skip_ws() {
        while (pos_ < src_.size() && std::isspace(static_cast<unsigned char>(src_[pos_]))) ++pos_;
    }
    double parse_expr() {
        double left = parse_term();
        for (;;) {
            skip_ws();
            if (pos_ >= src_.size()) break;
            char op = src_[pos_];
            if (op != '+' && op != '-') break;
            ++pos_;
            double right = parse_term();
            left = (op == '+') ? left + right : left - right;
        }
        return left;
    }
    double parse_term() {
        double left = parse_factor();
        for (;;) {
            skip_ws();
            if (pos_ >= src_.size()) break;
            char op = src_[pos_];
            if (op != '*' && op != '/') break;
            ++pos_;
            double right = parse_factor();
            if (op == '/') {
                if (right == 0.0) throw std::runtime_error("division by zero");
                left /= right;
            } else left *= right;
        }
        return left;
    }
    double parse_factor() {
        skip_ws();
        if (pos_ < src_.size() && (src_[pos_] == '+' || src_[pos_] == '-')) {
            char sign = src_[pos_++];
            double v = parse_factor();
            return sign == '-' ? -v : v;
        }
        return parse_primary();
    }
    double parse_primary() {
        skip_ws();
        if (pos_ >= src_.size()) throw std::runtime_error("unexpected end");
        if (src_[pos_] == '(') {
            ++pos_;
            double v = parse_expr();
            skip_ws();
            if (pos_ >= src_.size() || src_[pos_] != ')') throw std::runtime_error("missing )");
            ++pos_;
            return v;
        }
        if (std::isdigit(static_cast<unsigned char>(src_[pos_])) || src_[pos_] == '.') {
            size_t start = pos_;
            bool dot = false;
            while (pos_ < src_.size()) {
                char c = src_[pos_];
                if (std::isdigit(static_cast<unsigned char>(c))) ++pos_;
                else if (c == '.' && !dot) { dot = true; ++pos_; }
                else break;
            }
            return std::stod(src_.substr(start, pos_ - start));
        }
        throw std::runtime_error("unexpected character");
    }
};
}

double calc_evaluate(const std::string& expr) {
    if (expr.find_first_not_of(" \t\r\n") == std::string::npos)
        throw std::runtime_error("empty");
    Parser p(expr);
    return p.parse();
}
