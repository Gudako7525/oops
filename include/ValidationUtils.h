#ifndef VALIDATION_UTILS_H
#define VALIDATION_UTILS_H

#include <string>

class ValidationUtils {
public:

    static std::string toLowerCase(const std::string& text);

    static bool hasExtension(const std::string& filename, const std::string& ext);

    static bool isValidFilename(const std::string& filename);

    static void validateCsvFilename(const std::string& filename, const std::string& label);

    static void validateHtmlFilename(const std::string& filename);

    static bool isValidColumnName(const std::string& name);

    static bool isValidInteger(const std::string& token);

    static bool isValidNumber(const std::string& token);

    static int parsePositiveRowNumber(const std::string& token);

    static void requireExactArgs(int actual, int expected,
                                 const std::string& cmdName, const std::string& usage);

    static void requireArgRange(int actual, int minArgs, int maxArgs,
                                const std::string& cmdName, const std::string& usage);
};

#endif
