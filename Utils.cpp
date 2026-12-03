#include "Utils.h"
#include "Exceptions.h"
#include <iostream>
#include <stdexcept>
#include <cctype>

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    if (!std::getline(std::cin, s))
        throw InputException("поток ввода закрыт");
    return s;
}

int readInt(const std::string& prompt, int minVal, int maxVal) {
    std::string s = readLine(prompt);
    int v = 0;
    try {
        size_t pos = 0;
        v = std::stoi(s, &pos);
        if (pos != s.size()) throw std::invalid_argument("tail");
    } catch (const std::invalid_argument&) {
        throw InputException("ожидалось целое число, получено \"" + s + "\"");
    } catch (const std::out_of_range&) {
        throw InputException("число слишком велико");
    }
    if (v < minVal || v > maxVal)
        throw InputException("число должно быть в диапазоне [" + std::to_string(minVal) +
                             "; " + std::to_string(maxVal) + "]");
    return v;
}

std::string lowerUtf8(const std::string& s) {
    std::string r;
    r.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (c < 0x80) {
            r += static_cast<char>(std::tolower(c));
        } else if (c == 0xD0 && i + 1 < s.size()) {
            unsigned char n = static_cast<unsigned char>(s[i + 1]);
            if (n >= 0x90 && n <= 0x9F)      { r += static_cast<char>(0xD0); r += static_cast<char>(n + 0x20); }
            else if (n >= 0xA0 && n <= 0xAF) { r += static_cast<char>(0xD1); r += static_cast<char>(n - 0x20); }
            else if (n == 0x81)              { r += static_cast<char>(0xD1); r += static_cast<char>(0x91); }
            else                             { r += static_cast<char>(c); r += static_cast<char>(n); }
            ++i;
        } else {
            r += static_cast<char>(c);
        }
    }
    return r;
}
