#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>
#include <string>

class InterpreterException : public std::exception {
private:
    std::string errorType;
    std::string message;
    std::string formattedMessage;

public:

    InterpreterException(const std::string& type, const std::string& msg);

    virtual ~InterpreterException() noexcept = default;

    const char* what() const noexcept override;

    std::string getErrorType() const;

    std::string getMessage() const;
};

class SyntaxException : public InterpreterException {
public:

    explicit SyntaxException(const std::string& msg);
};

class FileException : public InterpreterException {
public:

    explicit FileException(const std::string& msg);
};

class DataFormatException : public InterpreterException {
public:

    explicit DataFormatException(const std::string& msg);
};

class ColumnNotFoundException : public InterpreterException {
public:

    explicit ColumnNotFoundException(const std::string& columnName);
};

class RowNotFoundException : public InterpreterException {
public:

    explicit RowNotFoundException(const std::string& msg);

    RowNotFoundException(int rowNumber, int totalRows);
};

class StatisticsException : public InterpreterException {
public:

    explicit StatisticsException(const std::string& msg);
};

class IndexException : public InterpreterException {
public:

    explicit IndexException(const std::string& msg);
};

class DataStructureException : public InterpreterException {
public:

    explicit DataStructureException(const std::string& msg);
};

#endif
