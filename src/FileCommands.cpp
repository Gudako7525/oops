#include "FileCommands.h"
#include "Exceptions.h"
#include "ValidationUtils.h"

#include <iostream>

std::string LoadCommand::getName() const {
    return "load";
}

std::string LoadCommand::getUsage() const {
    return "load <filename.csv>";
}

std::string LoadCommand::getManual() const {
    return "NAME\n"
           "    load - Load a CSV dataset file into memory.\n"
           "SYNOPSIS\n"
           "    load <filename.csv>\n"
           "DESCRIPTION\n"
           "    Reads the specified CSV file, validates its header and column types,\n"
           "    and stores its rows in the custom linked list as the active dataset.\n"
           "EXAMPLE\n"
           "    $ load data.csv";
}

void LoadCommand::validate(const std::string* args, int argCount) const {
    ValidationUtils::requireExactArgs(argCount, 1, getName(), getUsage());
    ValidationUtils::validateCsvFilename(args[0], "input CSV");
}

void LoadCommand::execute(const std::string* args, int argCount) {
    validate(args, argCount);
    std::cout << "[Accepted] load: Will read '" << args[0]
              << "', parse its columns and rows, and set it as the active dataset.\n";
}

std::string StoreCommand::getName() const {
    return "store";
}

std::string StoreCommand::getUsage() const {
    return "store <filename.csv>";
}

std::string StoreCommand::getManual() const {
    return "NAME\n"
           "    store - Save the active dataset to a CSV file.\n"
           "SYNOPSIS\n"
           "    store <filename.csv>\n"
           "DESCRIPTION\n"
           "    Writes column counts, row counts, column titles, column types, and\n"
           "    all active dataset rows into the specified CSV file.\n"
           "EXAMPLE\n"
           "    $ store data.csv";
}

void StoreCommand::validate(const std::string* args, int argCount) const {
    ValidationUtils::requireExactArgs(argCount, 1, getName(), getUsage());
    ValidationUtils::validateCsvFilename(args[0], "output CSV");
}

void StoreCommand::execute(const std::string* args, int argCount) {
    validate(args, argCount);
    std::cout << "[Accepted] store: Will save the active dataset in CSV format to '"
              << args[0] << "'.\n";
}

std::string CloneCommand::getName() const {
    return "clone";
}

std::string CloneCommand::getUsage() const {
    return "clone <source.csv> <destination.csv>";
}

std::string CloneCommand::getManual() const {
    return "NAME\n"
           "    clone - Copy an existing CSV file to a new CSV file.\n"
           "SYNOPSIS\n"
           "    clone <source.csv> <destination.csv>\n"
           "DESCRIPTION\n"
           "    Creates a copy of <source.csv> under the name <destination.csv>\n"
           "    without modifying the active dataset.\n"
           "EXAMPLE\n"
           "    $ clone data.csv backup.csv";
}

void CloneCommand::validate(const std::string* args, int argCount) const {
    ValidationUtils::requireExactArgs(argCount, 2, getName(), getUsage());
    ValidationUtils::validateCsvFilename(args[0], "source CSV");
    ValidationUtils::validateCsvFilename(args[1], "destination CSV");
    if (args[0] == args[1]) {
        throw FileException("Source and destination filenames cannot be identical ('" +
                            args[0] + "').");
    }
}

void CloneCommand::execute(const std::string* args, int argCount) {
    validate(args, argCount);
    std::cout << "[Accepted] clone: Will copy '" << args[0] << "' to '"
              << args[1] << "'.\n";
}

std::string HtmlCommand::getName() const {
    return "html";
}

std::string HtmlCommand::getUsage() const {
    return "html <output.html> | html <input.csv> <output.html>";
}

std::string HtmlCommand::getManual() const {
    return "NAME\n"
           "    html - Export dataset to a formatted HTML table document.\n"
           "SYNOPSIS\n"
           "    html <output.html>\n"
           "    html <input.csv> <output.html>\n"
           "DESCRIPTION\n"
           "    With one argument, exports the active dataset to <output.html>.\n"
           "    With two arguments, converts <input.csv> directly to <output.html>\n"
           "    without changing the active dataset.\n"
           "EXAMPLES\n"
           "    $ html report.html\n"
           "    $ html data.csv report.html";
}

void HtmlCommand::validate(const std::string* args, int argCount) const {
    ValidationUtils::requireArgRange(argCount, 1, 2, getName(), getUsage());
    if (argCount == 1) {
        ValidationUtils::validateHtmlFilename(args[0]);
    } else {
        ValidationUtils::validateCsvFilename(args[0], "input CSV");
        ValidationUtils::validateHtmlFilename(args[1]);
    }
}

void HtmlCommand::execute(const std::string* args, int argCount) {
    validate(args, argCount);
    if (argCount == 1) {
        std::cout << "[Accepted] html: Will generate an HTML table for the active dataset in '"
                  << args[0] << "'.\n";
    } else {
        std::cout << "[Accepted] html: Will convert '" << args[0] << "' directly to '"
                  << args[1] << "' without changing the active dataset.\n";
    }
}
