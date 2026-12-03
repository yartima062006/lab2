#pragma once
#include <exception>
#include <string>

// Базовое исключение лабораторной работы
class LabException : public std::exception {
protected:
    std::string message;
public:
    explicit LabException(const std::string& msg);
    const char* what() const noexcept override;
};

// Неверный индекс / позиция
class IndexException : public LabException {
public:
    explicit IndexException(const std::string& msg);
};

// Некорректные данные (дата, знак зодиака, пустая строка)
class DataException : public LabException {
public:
    explicit DataException(const std::string& msg);
};

// Ошибка работы с файлом
class FileException : public LabException {
public:
    explicit FileException(const std::string& msg);
};

// Ошибка пользовательского ввода
class InputException : public LabException {
public:
    explicit InputException(const std::string& msg);
};
