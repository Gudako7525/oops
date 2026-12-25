#include "ModifyCommands.h"
#include "Exceptions.h"
#include "ValidationUtils.h"

#include <iostream>

std::string InsertRowCommand::getName() const {
    return "insert row";
}

std::string InsertRowCommand::getUsage() const {
    return "insert row <val1> <val2> ...";
}

std::string InsertRowCommand::getManual() const {
    return "NAME\n"
           "    insert row - Append a new row to the end of the active dataset.\n"
           "SYNOPSIS\n"
           "    insert row <val1> <val2> ...\n"
           "DESCRIPTION\n"
           "    Validates value count and column types, appends the row to the custom\n"
           "    linked list, updates BST indexes, and pushes an undo entry.\n"
           "    String values with spaces may be enclosed in double quotes.\n"
           "EXAMPLE\n"
           "    $ insert row 12939 90 80 87 92";
}

void InsertRowCommand::validate(const std::string* args, int argCount) const {
    if (argCount < 1) {
        throw SyntaxException("Missing row values for 'insert row'. Usage: " + getUsage());
    }
    for (int i = 0; i < argCount; ++i) {
        if (args[i].empty()) {
            throw DataFormatException("Empty value provided at column position " +
                                      std::to_string(i + 1) + ".");
        }
    }
}

void InsertRowCommand::execute(const std::string* args, int argCount) {
    validate(args, argCount);
    std::cout << "[Accepted] insert row: Will validate and append a new row with "
              << argCount << " value(s) to the active dataset.\n";
}

bool InsertRowCommand::isUndoable() const {
    return true;
}

void InsertRowCommand::undo() {
    std::cout << "[Undo Plan] insert row: Will remove the appended row and update BST indexes.\n";
}

std::string DeleteRowCommand::getName() const {
    return "delete row";
}

std::string DeleteRowCommand::getUsage() const {
    return "delete row <row_number>";
}

std::string DeleteRowCommand::getManual() const {
    return "NAME\n"
           "    delete row - Delete a row by its 1-based visible row number.\n"
           "SYNOPSIS\n"
           "    delete row <row_number>\n"
           "DESCRIPTION\n"
           "    Removes the specified row from the custom linked list, decreases the\n"
           "    row count, updates active BST indexes, and records an undo state.\n"
           "EXAMPLE\n"
           "    $ delete row 10";
}

void DeleteRowCommand::validate(const std::string* args, int argCount) const {
    ValidationUtils::requireExactArgs(argCount, 1, getName(), getUsage());
    ValidationUtils::parsePositiveRowNumber(args[0]);
}

void DeleteRowCommand::execute(const std::string* args, int argCount) {
    validate(args, argCount);
    int rowNum = ValidationUtils::parsePositiveRowNumber(args[0]);
    std::cout << "[Accepted] delete row: Will remove row " << rowNum
              << " from the active dataset and update row count and indexes.\n";
}

bool DeleteRowCommand::isUndoable() const {
    return true;
}

void DeleteRowCommand::undo() {
    std::cout << "[Undo Plan] delete row: Will reinsert the deleted row at its original position.\n";
}

std::string DeleteColumnCommand::getName() const {
    return "delete column";
}

std::string DeleteColumnCommand::getUsage() const {
    return "delete column <column_name>";
}

std::string DeleteColumnCommand::getManual() const {
    return "NAME\n"
           "    delete column - Remove an entire column from the active dataset.\n"
           "SYNOPSIS\n"
           "    delete column <column_name>\n"
           "DESCRIPTION\n"
           "    Deletes the named column from all rows, decreases the column count,\n"
           "    drops any index on that column, and saves an undo state.\n"
           "EXAMPLE\n"
           "    $ delete column Math";
}

void DeleteColumnCommand::validate(const std::string* args, int argCount) const {
    ValidationUtils::requireExactArgs(argCount, 1, getName(), getUsage());
    if (!ValidationUtils::isValidColumnName(args[0])) {
        throw SyntaxException("Invalid column name '" + args[0] +
                              "' for 'delete column'. Column names must start with a letter or '_'.");
    }
}

void DeleteColumnCommand::execute(const std::string* args, int argCount) {
    validate(args, argCount);
    std::cout << "[Accepted] delete column: Will remove column '" << args[0]
              << "' from the active dataset and drop any associated index.\n";
}

bool DeleteColumnCommand::isUndoable() const {
    return true;
}

void DeleteColumnCommand::undo() {
    std::cout << "[Undo Plan] delete column: Will restore the removed column and its values.\n";
}

std::string DeleteOccurrenceCommand::getName() const {
    return "delete occurrence";
}

std::string DeleteOccurrenceCommand::getUsage() const {
    return "delete occurrence <column_name> <value>";
}

std::string DeleteOccurrenceCommand::getManual() const {
    return "NAME\n"
           "    delete occurrence - Delete all rows matching a column value.\n"
           "SYNOPSIS\n"
           "    delete occurrence <column_name> <value>\n"
           "DESCRIPTION\n"
           "    Removes every row where <column_name> equals <value>, displays the\n"
           "    number of deleted rows, updates indexes, and records an undo state.\n"
           "EXAMPLE\n"
           "    $ delete occurrence Math 80";
}

void DeleteOccurrenceCommand::validate(const std::string* args, int argCount) const {
    ValidationUtils::requireExactArgs(argCount, 2, getName(), getUsage());
    if (!ValidationUtils::isValidColumnName(args[0])) {
        throw SyntaxException("Invalid column name '" + args[0] +
                              "' for 'delete occurrence'.");
    }
    if (args[1].empty()) {
        throw DataFormatException("Target value for 'delete occurrence' cannot be empty.");
    }
}

void DeleteOccurrenceCommand::execute(const std::string* args, int argCount) {
    validate(args, argCount);
    std::cout << "[Accepted] delete occurrence: Will delete all rows where column '"
              << args[0] << "' equals '" << args[1] << "' and report the count deleted.\n";
}

bool DeleteOccurrenceCommand::isUndoable() const {
    return true;
}

void DeleteOccurrenceCommand::undo() {
    std::cout << "[Undo Plan] delete occurrence: Will restore all removed rows in original order.\n";
}

std::string ReplaceCommand::getName() const {
    return "replace";
}

std::string ReplaceCommand::getUsage() const {
    return "replace <old_num> <new_num> | replace <column_name> <old_val> <new_val>";
}

std::string ReplaceCommand::getManual() const {
    return "NAME\n"
           "    replace - Replace matching values across numeric columns or one column.\n"
           "SYNOPSIS\n"
           "    replace <old_num> <new_num>\n"
           "    replace <column_name> <old_val> <new_val>\n"
           "DESCRIPTION\n"
           "    With two numeric arguments, replaces <old_num> with <new_num> across\n"
           "    all numeric columns. With three arguments, replaces <old_val> with\n"
           "    <new_val> only in <column_name>. Updates affected BST indexes.\n"
           "EXAMPLES\n"
           "    $ replace 80 90\n"
           "    $ replace Math 80 90";
}

void ReplaceCommand::validate(const std::string* args, int argCount) const {
    ValidationUtils::requireArgRange(argCount, 2, 3, getName(), getUsage());
    if (argCount == 2) {
        if (!ValidationUtils::isValidNumber(args[0]) || !ValidationUtils::isValidNumber(args[1])) {
            throw DataFormatException("Global 'replace <old> <new>' requires numeric values. "
                                      "For a specific column, use: replace <column> <old> <new>");
        }
        return;
    }
    if (!ValidationUtils::isValidColumnName(args[0])) {
        throw SyntaxException("Invalid column name '" + args[0] + "' for 'replace'.");
    }
    if (args[1].empty() || args[2].empty()) {
        throw DataFormatException("Old and new replacement values cannot be empty.");
    }
}

void ReplaceCommand::execute(const std::string* args, int argCount) {
    validate(args, argCount);
    if (argCount == 2) {
        std::cout << "[Accepted] replace: Will replace numeric value '" << args[0]
                  << "' with '" << args[1] << "' across all numeric columns.\n";
    } else {
        std::cout << "[Accepted] replace: Will replace '" << args[1] << "' with '"
                  << args[2] << "' in column '" << args[0] << "'.\n";
    }
}

bool ReplaceCommand::isUndoable() const {
    return true;
}

void ReplaceCommand::undo() {
    std::cout << "[Undo Plan] replace: Will revert all replaced cells and sync BST indexes.\n";
}
