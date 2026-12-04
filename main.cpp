#include <iostream>
#include <sstream>
#include "SignList.h"
#include "TextProcessor.h"
#include "Exceptions.h"
#include "Utils.h"
#ifdef _WIN32
#include <windows.h>
#endif

static void printZodiacs() {
    std::cout << "Знаки: ";
    for (int i = 0; i < Sign::ZODIAC_COUNT; ++i)
        std::cout << Sign::zodiacName(i) << (i + 1 < Sign::ZODIAC_COUNT ? ", " : "\n");
}

// ввод одной записи через оператор >> из строкового потока
static void inputSign(Sign& s) {
    printZodiacs();
    std::string line = readLine("Фамилия Имя Знак День Месяц Год (через пробел): ");
    std::istringstream iss(line);
    iss >> s;
}

static void editSign(Sign& s) {
    while (true) {
        std::cout << "\n--- Редактирование: " << s << " ---\n"
                     "1. Фамилия\n2. Имя\n3. Знак зодиака\n4. Дата рождения\n0. Назад\n";
        try {
            int c = readInt("Выбор: ", 0, 4);
            if (c == 0) return;
            if (c == 1) s.setSurname(readLine("Новая фамилия: "));
            else if (c == 2) s.setName(readLine("Новое имя: "));
            else if (c == 3) { printZodiacs(); s.setZodiac(readLine("Новый знак: ")); }
            else {
                std::istringstream iss(readLine("День Месяц Год (через пробел): "));
                int d = 0, m = 0, y = 0;
                if (!(iss >> d >> m >> y)) throw InputException("ожидались три числа");
                s.setBirth(d, m, y);
            }
        } catch (const LabException& e) {
            std::cout << "! " << e.what() << "\n";
        }
    }
}

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif
    SignList list;
    bool run = true;
    while (run) {
        std::cout << "\n===== SIGN (вариант 17) =====\n"
                     "1. Добавить запись (на любую позицию)\n"
                     "2. Удалить запись\n"
                     "3. Редактировать запись\n"
                     "4. Показать все записи\n"
                     "5. Упорядочить по знакам зодиака\n"
                     "6. Показать людей, родившихся в заданном месяце\n"
                     "7. Часть 2: текст из файла + число вхождений слова\n"
                     "0. Выход\n";
        try {
            int c = readInt("Выбор: ", 0, 7);
            switch (c) {
            case 1: {
                Sign tmp;
                inputSign(tmp);
                int pos = readInt("Позиция (1.." + std::to_string(list.size() + 1) + "): ", 1, list.size() + 1);
                list.insert(pos - 1, tmp);
                std::cout << "Добавлено.\n";
                break;
            }
            case 2:
                list.remove(readInt("Номер записи: ", 1, 1000000) - 1);
                std::cout << "Удалено.\n";
                break;
            case 3: editSign(list[readInt("Номер записи: ", 1, 1000000) - 1]); break;
            case 4: std::cout << list; break;
            case 5: list.sortByZodiac(); std::cout << "Упорядочено.\n"; break;
            case 6: {
                int month = readInt("Месяц (1-12): ", 1, 12);
                if (list.printByMonth(month, std::cout) == 0)
                    std::cout << "Людей, родившихся в этом месяце, нет.\n";
                break;
            }
            case 7: {
                std::string path = readLine("Имя файла: ");
                std::string word = readLine("Слово: ");
                if (TextProcessor::process(path, word, std::cout) == 0)
                    std::cout << "Файл не содержит предложений.\n";
                break;
            }
            case 0: run = false; break;
            }
        } catch (const LabException& e) {
            std::cout << "! " << e.what() << "\n";
            if (std::cin.eof()) run = false;
        }
    }
    return 0;
}
