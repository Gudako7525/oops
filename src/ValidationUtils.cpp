#include "ValidationUtils.h"
#include "Exceptions.h"

#include <cctype>
#include <climits>

std::string ValidationUtils::toLowerCase(const std::string& text) {
    std::string result = text;
    for (std::size_t i = 0; i < result.size(); ++i) {
        result[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(result[i])));
    }
    return result;
}

bool ValidationUtils::hasExtension(const std::string& filename, const std::string& ext) {
    if (filename.size() <= ext.size()) {
        return false;
    }
    std::size_t slashPos = filename.find_last_of("/\\");
    std::size_t baseStart = (slashPos == std::string::npos) ? 0 : slashPos + 1;
    if (filename.size() - baseStart <= ext.size()) {
        return false;
    }
    std::string tail = toLowerCase(filename.substr(filename.size() - ext.size()));
    return tail == toLowerCase(ext);
}

bool ValidationUtils::isValidFilename(const std::string& filename) {
    if (filename.empty()) {
        return false;
    }
    const std::string illegalChars = "*?\"<>|\r\n\t";
    for (std::size_t i = 0; i < filename.size(); ++i) {
        if (illegalChars.find(filename[i]) != std::string::npos) {
            return false;
        }
    }
    return filename.back() != '/' && filename.back() != '\\';
}

void ValidationUtils::validateCsvFilename(const std::string& filename, const std::string& label) {
    if (!isValidFilename(filename)) {
        throw FileException("Invalid " + label + " filename: '" + filename + "'.");
    }
    if (!hasExtension(filename, ".csv")) {
        throw FileException("Invalid " + label + " filename '" + filename +
                            "': expected a '.csv' file extension.");
    }
}

void ValidationUtils::validateHtmlFilename(const std::string& filename) {
    if (!isValidFilename(filename)) {
        throw FileException("Invalid HTML filename: '" + filename + "'.");
    }
    if (!hasExtension(filename, ".html") && !hasExtension(filename, ".htm")) {
        throw FileException("Invalid HTML filename '" + filename +
                            "': expected a '.html' or '.htm' file extension.");
    }
}

bool ValidationUtils::isValidColumnName(const std::string& name) {
    if (name.empty()) {
        return false;
    }
    unsigned char first = static_cast<unsigned char>(name[0]);
    if (!std::isalpha(first) && name[0] != '_') {
        return false;
    }
    for (std::size_t i = 1; i < name.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(name[i]);
        if (!std::isalnum(ch) && name[i] != '_' && name[i] != '-') {
            return false;
        }
    }
    return true;
}

bool ValidationUtils::isValidInteger(const std::string& token) {
    if (token.empty()) {
        return false;
    }
    std::size_t start = (token[0] == '+' || token[0] == '-') ? 1 : 0;
    if (start == token.size()) {
        return false;
    }
    for (std::size_t i = start; i < token.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(token[i]))) {
            return false;
        }
    }
    return true;
}

bool ValidationUtils::isValidNumber(const std::string& token) {
    if (token.empty()) {
        return false;
    }
    std::size_t start = (token[0] == '+' || token[0] == '-') ? 1 : 0;
    bool hasDigit = false;
    bool hasDot = false;
    for (std::size_t i = start; i < token.size(); ++i) {
        if (std::isdigit(static_cast<unsigned char>(token[i]))) {
            hasDigit = true;
        } else if (token[i] == '.' && !hasDot) {
            hasDot = true;
        } else {
            return false;
        }
    }
    return hasDigit;
}

int ValidationUtils::parsePositiveRowNumber(const std::string& token) {
    if (!isValidInteger(token)) {
        throw SyntaxException("Invalid row number '" + token +
                              "': expected a positive integer starting from 1.");
    }
    long long parsed = 0;
    try {
        parsed = std::stoll(token);
    } catch (...) {
        throw RowNotFoundException("Row number '" + token + "' is out of valid integer range.");
    }
    if (parsed < 1 || parsed > INT_MAX) {
        throw RowNotFoundException("Row number must be at least 1 (got " + token + ").");
    }
    return static_cast<int>(parsed);
}

void ValidationUtils::requireExactArgs(int actual, int expected,
                                       const std::string& cmdName, const std::string& usage) {
    if (actual < expected) {
        throw SyntaxException("Missing argument(s) for '" + cmdName + "'. Usage: " + usage);
    }
    if (actual > expected) {
        throw SyntaxException("Too many arguments for '" + cmdName + "'. Usage: " + usage);
    }
}

void ValidationUtils::requireArgRange(int actual, int minArgs, int maxArgs,
                                      const std::string& cmdName, const std::string& usage) {
    if (actual < minArgs) {
        throw SyntaxException("Missing argument(s) for '" + cmdName + "'. Usage: " + usage);
    }
    if (actual > maxArgs) {
        throw SyntaxException("Too many arguments for '" + cmdName + "'. Usage: " + usage);
    }
}
