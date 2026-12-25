#ifndef COMMAND_H
#define COMMAND_H

#include <string>

class Command {
public:
    virtual ~Command() = default;

    virtual std::string getName() const = 0;

    virtual std::string getUsage() const = 0;

    virtual std::string getManual() const = 0;

    virtual void validate(const std::string* args, int argCount) const = 0;

    virtual void execute(const std::string* args, int argCount) = 0;

    virtual bool isUndoable() const { return false; }

    virtual void undo() {}
};

#endif
