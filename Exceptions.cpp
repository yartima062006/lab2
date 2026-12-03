#include "Exceptions.h"

LabException::LabException(const std::string& msg) : message(msg) {}
const char* LabException::what() const noexcept { return message.c_str(); }

IndexException::IndexException(const std::string& msg) : LabException("Ошибка индекса: " + msg) {}
DataException::DataException(const std::string& msg) : LabException("Некорректные данные: " + msg) {}
FileException::FileException(const std::string& msg) : LabException("Ошибка файла: " + msg) {}
InputException::InputException(const std::string& msg) : LabException("Ошибка ввода: " + msg) {}
