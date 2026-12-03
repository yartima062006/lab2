#include "Sign.h"
#include "Exceptions.h"
#include "Utils.h"
#include <iomanip>

static const char* const ZODIAC[Sign::ZODIAC_COUNT] = {
    "Овен", "Телец", "Близнецы", "Рак", "Лев", "Дева",
    "Весы", "Скорпион", "Стрелец", "Козерог", "Водолей", "Рыбы"
};

Sign::Sign() : surname(""), name(""), zodiac(""), birth{0, 0, 0} {
    std::cout << "[Sign] вызван конструктор без параметров\n";
}

Sign::Sign(const std::string& s, const std::string& n, const std::string& z, int d, int m, int y)
    : surname(""), name(""), zodiac(""), birth{0, 0, 0} {
    setSurname(s);
    setName(n);
    setZodiac(z);
    setBirth(d, m, y);
    std::cout << "[Sign] вызван конструктор с параметрами (" << surname << ")\n";
}

Sign::Sign(const Sign& o)
    : surname(o.surname), name(o.name), zodiac(o.zodiac), birth{o.birth[0], o.birth[1], o.birth[2]} {
    std::cout << "[Sign] вызван конструктор копирования (" << surname << ")\n";
}

Sign::~Sign() {
    std::cout << "[Sign] вызван деструктор (" << surname << ")\n";
}

Sign& Sign::operator=(const Sign& o) {
    if (this != &o) {
        surname = o.surname;
        name = o.name;
        zodiac = o.zodiac;
        for (int i = 0; i < 3; ++i) birth[i] = o.birth[i];
    }
    return *this;
}

const std::string& Sign::getSurname() const { return surname; }
void Sign::setSurname(const std::string& v) {
    if (v.empty()) throw DataException("фамилия не может быть пустой");
    surname = v;
}
const std::string& Sign::getName() const { return name; }
void Sign::setName(const std::string& v) {
    if (v.empty()) throw DataException("имя не может быть пустым");
    name = v;
}
const std::string& Sign::getZodiac() const { return zodiac; }
void Sign::setZodiac(const std::string& v) { zodiac = normalizeZodiac(v); }

int Sign::getBirth(int i) const {
    if (i < 0 || i > 2) throw IndexException("индекс даты рождения должен быть 0, 1 или 2");
    return birth[i];
}
void Sign::setBirth(int d, int m, int y) {
    checkDate(d, m, y);
    birth[0] = d; birth[1] = m; birth[2] = y;
}

const char* Sign::zodiacName(int index) {
    if (index < 0 || index >= ZODIAC_COUNT) throw IndexException("нет знака зодиака с номером " + std::to_string(index));
    return ZODIAC[index];
}

int Sign::zodiacIndex(const std::string& n) {
    std::string key = lowerUtf8(n);
    for (int i = 0; i < ZODIAC_COUNT; ++i)
        if (lowerUtf8(ZODIAC[i]) == key) return i;
    return -1;
}

std::string Sign::normalizeZodiac(const std::string& n) {
    int idx = zodiacIndex(n);
    if (idx < 0) throw DataException("неизвестный знак зодиака \"" + n + "\"");
    return ZODIAC[idx];
}

void Sign::checkDate(int d, int m, int y) {
    if (y < 1900 || y > 2100) throw DataException("год должен быть в диапазоне 1900-2100");
    if (m < 1 || m > 12) throw DataException("месяц должен быть от 1 до 12");
    static const int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = days[m - 1];
    bool leap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    if (m == 2 && leap) maxDay = 29;
    if (d < 1 || d > maxDay) throw DataException("в этом месяце нет дня " + std::to_string(d));
}

std::ostream& operator<<(std::ostream& os, const Sign& s) {
    os << s.getSurname() << " " << s.getName() << " | " << s.getZodiac() << " | ";
    char oldFill = os.fill('0');
    os << std::setw(2) << s.getBirth(0) << "." << std::setw(2) << s.getBirth(1) << "."
       << std::setw(4) << s.getBirth(2);
    os.fill(oldFill);
    return os;
}

std::istream& operator>>(std::istream& is, Sign& s) {
    std::string surname, name, zodiac;
    int d = 0, m = 0, y = 0;
    if (!(is >> surname >> name >> zodiac >> d >> m >> y))
        throw InputException("ожидалось: Фамилия Имя Знак День Месяц Год (через пробел)");
    // сначала проверяем всё, потом меняем объект
    Sign::checkDate(d, m, y);
    std::string z = Sign::normalizeZodiac(zodiac);
    s.setSurname(surname);
    s.setName(name);
    s.setZodiac(z);
    s.setBirth(d, m, y);
    return is;
}
