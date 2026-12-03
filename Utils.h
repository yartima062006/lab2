#pragma once
#include <string>

std::string readLine(const std::string& prompt);
int readInt(const std::string& prompt, int minVal, int maxVal);
// Приведение строки UTF-8 к нижнему регистру (латиница и кириллица)
std::string lowerUtf8(const std::string& s);
