#pragma once
#include <string>
#include <iostream>

// Запись SIGN: фамилия, имя, знак зодиака, день рождения (массив из трёх чисел)
class Sign {
    std::string surname;
    std::string name;
    std::string zodiac;
    int birth[3];            // [0] - день, [1] - месяц, [2] - год
public:
    static const int ZODIAC_COUNT = 12;

    Sign();
    Sign(const std::string& surname, const std::string& name, const std::string& zodiac,
         int day, int month, int year);
    Sign(const Sign& other);
    ~Sign();
    Sign& operator=(const Sign& other);

    // get / set
    const std::string& getSurname() const;
    void setSurname(const std::string& v);
    const std::string& getName() const;
    void setName(const std::string& v);
    const std::string& getZodiac() const;
    void setZodiac(const std::string& v);
    int getBirth(int index) const;                 // 0 - день, 1 - месяц, 2 - год
    void setBirth(int day, int month, int year);

    // справочник знаков зодиака
    static const char* zodiacName(int index);      // 0..11
    static int zodiacIndex(const std::string& name);   // -1, если такого знака нет
    static std::string normalizeZodiac(const std::string& name);  // каноническое имя или исключение
    static void checkDate(int day, int month, int year);          // исключение при ошибке
};

// Вставка: Фамилия Имя | Знак | дд.мм.гггг
std::ostream& operator<<(std::ostream& os, const Sign& s);
// Извлечение: Фамилия Имя Знак День Месяц Год (через пробел)
std::istream& operator>>(std::istream& is, Sign& s);
