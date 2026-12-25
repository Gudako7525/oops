#include "StructureCommands.h"
#include "ValidationUtils.h"

#include <iostream>

std::string StructuresCommand::getName() const {
    return "structures";
}

std::string StructuresCommand::getUsage() const {
    return "structures";
}

std::string StructuresCommand::getManual() const {
    return "NAME\n"
           "    structures - Display diagnostic status of all custom data structures.\n"
           "SYNOPSIS\n"
           "    structures\n"
           "DESCRIPTION\n"
           "    Reports linked list row count, undo stack depth, command queue size,\n"
           "    number of active BST indexes, and node count and height of each BST.\n"
           "EXAMPLE\n"
           "    $ structures";
}

void StructuresCommand::validate(const std::string*, int argCount) const {
    ValidationUtils::requireExactArgs(argCount, 0, getName(), getUsage());
}

void StructuresCommand::execute(const std::string* args, int argCount) {
    validate(args, argCount);
    std::cout << "[Accepted] structures: Will display diagnostic metrics for the "
              << "custom Linked List (rows), Undo Stack (states), Command Queue (pending), "
              << "and active BST Index(es) (count, nodes, height).\n";
}
