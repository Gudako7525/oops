#include "Exceptions.h"

InterpreterException::InterpreterException(const std::string& type, const std::string& msg)
    : errorType(type), message(msg), formattedMessage("[" + type + "] " + msg) {}

const char* InterpreterException::what() const noexcept {
    return formattedMessage.c_str();
}

std::string InterpreterException::getErrorType() const {
    return errorType;
}

std::string InterpreterException::getMessage() const {
    return message;
}

SyntaxException::SyntaxException(const std::string& msg)
    : InterpreterException("Syntax Error", msg) {}

FileException::FileException(const std::string& msg)
    : InterpreterException("File Error", msg) {}

DataFormatException::DataFormatException(const std::string& msg)
    : InterpreterException("Data Format Error", msg) {}

ColumnNotFoundException::ColumnNotFoundException(const std::string& columnName)
    : InterpreterException("Column Not Found Error",
                           "Column '" + columnName + "' does not exist in the active dataset.") {}

RowNotFoundException::RowNotFoundException(const std::string& msg)
    : InterpreterException("Row Not Found Error", msg) {}

RowNotFoundException::RowNotFoundException(int rowNumber, int totalRows)
    : InterpreterException("Row Not Found Error",
                           "Row " + std::to_string(rowNumber) + " is out of range (valid range: 1 to " +
                           std::to_string(totalRows) + ").") {}

StatisticsException::StatisticsException(const std::string& msg)
    : InterpreterException("Statistics Error", msg) {}

IndexException::IndexException(const std::string& msg)
    : InterpreterException("Index Error", msg) {}

DataStructureException::DataStructureException(const std::string& msg)
    : InterpreterException("Data Structure Error", msg) {}
