#include "TextProcessor.h"
#include "Exceptions.h"
#include "Utils.h"
#include <fstream>
#include <sstream>
#include <cctype>

// Слово = последовательность латинских букв/цифр и кириллических букв (UTF-8)
int TextProcessor::countWord(const std::string& s, const std::string& keyLower) {
    int cnt = 0;
    std::string cur;
    for (size_t i = 0; i <= s.size();) {
        unsigned char c = (i < s.size()) ? static_cast<unsigned char>(s[i]) : 0;
        bool endOfText = (i >= s.size());
        if (!endOfText && c < 0x80 && std::isalnum(c)) {
            cur += static_cast<char>(c);
            ++i;
        } else if (!endOfText && (c == 0xD0 || c == 0xD1) && i + 1 < s.size()) {
            cur += s[i];
            cur += s[i + 1];
            i += 2;
        } else {
            if (!cur.empty()) {
                if (lowerUtf8(cur) == keyLower) ++cnt;
                cur.clear();
            }
            ++i;
        }
    }
    return cnt;
}

static bool isEnd(int ch) { return ch == '.' || ch == '!' || ch == '?'; }

static bool emit(std::string sentence, const std::string& word, const std::string& key, std::ostream& os) {
    for (size_t i = 0; i < sentence.size(); ++i)
        if (sentence[i] == '\n' || sentence[i] == '\r' || sentence[i] == '\t') sentence[i] = ' ';
    size_t b = sentence.find_first_not_of(' ');
    if (b == std::string::npos) return false;
    size_t e = sentence.find_last_not_of(' ');
    sentence = sentence.substr(b, e - b + 1);
    os << sentence << " [«" << word << "»: " << TextProcessor::countWord(sentence, key) << "]\n";
    return true;
}

int TextProcessor::process(const std::string& path, const std::string& word, std::ostream& os) {
    if (word.empty() || word.find(' ') != std::string::npos)
        throw InputException("нужно ввести одно слово без пробелов");
    std::ifstream file(path);                       // файловый поток
    if (!file) throw FileException("не удалось открыть \"" + path + "\" для чтения");
    std::ostringstream buffer;                      // строковые потоки
    buffer << file.rdbuf();
    std::istringstream text(buffer.str());

    std::string key = lowerUtf8(word);
    std::string sentence;
    int sentences = 0;
    char ch;
    while (text.get(ch)) {
        sentence += ch;
        if (isEnd(static_cast<unsigned char>(ch))) {
            while (isEnd(text.peek())) { text.get(ch); sentence += ch; }   // "?!", "..."
            if (emit(sentence, word, key, os)) ++sentences;
            sentence.clear();
        }
    }
    if (emit(sentence, word, key, os)) ++sentences;  // последнее предложение без знака в конце
    return sentences;
}
