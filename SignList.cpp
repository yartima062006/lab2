#include "SignList.h"
#include "Exceptions.h"

SignList::SignList() : items(nullptr), count(0), capacity(0) {
    std::cout << "[SignList] вызван конструктор без параметров\n";
}

SignList::SignList(const SignList& o) : items(nullptr), count(0), capacity(0) {
    copyFrom(o);
    std::cout << "[SignList] вызван конструктор копирования\n";
}

SignList::~SignList() {
    clear();
    delete[] items;
    std::cout << "[SignList] вызван деструктор\n";
}

SignList& SignList::operator=(const SignList& o) {
    if (this != &o) { clear(); copyFrom(o); }
    return *this;
}

void SignList::clear() {
    for (int i = 0; i < count; ++i) delete items[i];
    count = 0;
}

void SignList::copyFrom(const SignList& o) {
    delete[] items;
    capacity = o.count > 4 ? o.count : 4;
    items = new Sign*[capacity];
    count = 0;
    for (int i = 0; i < o.count; ++i) items[count++] = new Sign(*o.items[i]);
}

void SignList::grow() {
    int newCap = capacity == 0 ? 4 : capacity * 2;
    Sign** tmp = new Sign*[newCap];
    for (int i = 0; i < count; ++i) tmp[i] = items[i];
    delete[] items;
    items = tmp;
    capacity = newCap;
}

int SignList::size() const { return count; }

void SignList::insert(int pos, const Sign& s) {
    if (pos < 0 || pos > count)
        throw IndexException("позиция " + std::to_string(pos + 1) + " недопустима (можно 1.." +
                             std::to_string(count + 1) + ")");
    if (count == capacity) grow();
    for (int i = count; i > pos; --i) items[i] = items[i - 1];
    items[pos] = new Sign(s);
    ++count;
}

void SignList::remove(int index) {
    if (index < 0 || index >= count)
        throw IndexException("записи №" + std::to_string(index + 1) + " нет в списке");
    delete items[index];
    for (int i = index; i < count - 1; ++i) items[i] = items[i + 1];
    --count;
}

Sign& SignList::operator[](int i) {
    if (i < 0 || i >= count) throw IndexException("записи №" + std::to_string(i + 1) + " нет в списке");
    return *items[i];
}
const Sign& SignList::operator[](int i) const {
    if (i < 0 || i >= count) throw IndexException("записи №" + std::to_string(i + 1) + " нет в списке");
    return *items[i];
}

void SignList::sortByZodiac() {
    // устойчивая сортировка вставками по номеру знака в календарном порядке
    for (int i = 1; i < count; ++i) {
        Sign* cur = items[i];
        int key = Sign::zodiacIndex(cur->getZodiac());
        int j = i - 1;
        while (j >= 0 && Sign::zodiacIndex(items[j]->getZodiac()) > key) {
            items[j + 1] = items[j];
            --j;
        }
        items[j + 1] = cur;
    }
}

int SignList::printByMonth(int month, std::ostream& os) const {
    int found = 0;
    for (int i = 0; i < count; ++i)
        if (items[i]->getBirth(1) == month) {
            os << *items[i] << "\n";
            ++found;
        }
    return found;
}

std::ostream& operator<<(std::ostream& os, const SignList& list) {
    if (list.size() == 0) { os << "Список пуст\n"; return os; }
    for (int i = 0; i < list.size(); ++i) os << i + 1 << ". " << list[i] << "\n";
    return os;
}
