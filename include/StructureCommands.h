#ifndef STRUCTURE_COMMANDS_H
#define STRUCTURE_COMMANDS_H

#include "Command.h"

class StructuresCommand : public Command {
public:

    std::string getName() const override;

    std::string getUsage() const override;

    std::string getManual() const override;

    void validate(const std::string* args, int argCount) const override;

    void execute(const std::string* args, int argCount) override;
};

#endif
