#pragma once
#include <string>
#include <iostream>

// Часть 2: чтение текста из файла (файловый и строковые потоки)
// и вывод предложений с количеством вхождений заданного слова
class TextProcessor {
public:
    static int countWord(const std::string& sentence, const std::string& keyLower);
    // Возвращает число обработанных предложений
    static int process(const std::string& path, const std::string& word, std::ostream& os);
};
