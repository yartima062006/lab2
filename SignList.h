#pragma once
#include "Sign.h"
#include <iostream>

// Динамический массив указателей на Sign (без STL-контейнеров)
class SignList {
    Sign** items;
    int count;
    int capacity;

    void grow();
    void copyFrom(const SignList& other);
    void clear();
public:
    SignList();
    SignList(const SignList& other);
    ~SignList();
    SignList& operator=(const SignList& other);

    int size() const;
    void insert(int pos, const Sign& s);   // pos: 0..size(), вставка на любую позицию
    void remove(int index);
    Sign& operator[](int index);
    const Sign& operator[](int index) const;

    void sortByZodiac();                                   // по порядку знаков зодиака
    int printByMonth(int month, std::ostream& os) const;   // возвращает число найденных
};

std::ostream& operator<<(std::ostream& os, const SignList& list);
