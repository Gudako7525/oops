#ifndef FILE_COMMANDS_H
#define FILE_COMMANDS_H

#include "Command.h"

class LoadCommand : public Command {
public:

    std::string getName() const override;

    std::string getUsage() const override;

    std::string getManual() const override;

    void validate(const std::string* args, int argCount) const override;

    void execute(const std::string* args, int argCount) override;
};

class StoreCommand : public Command {
public:

    std::string getName() const override;

    std::string getUsage() const override;

    std::string getManual() const override;

    void validate(const std::string* args, int argCount) const override;

    void execute(const std::string* args, int argCount) override;
};

class CloneCommand : public Command {
public:

    std::string getName() const override;

    std::string getUsage() const override;

    std::string getManual() const override;

    void validate(const std::string* args, int argCount) const override;

    void execute(const std::string* args, int argCount) override;
};

class HtmlCommand : public Command {
public:

    std::string getName() const override;

    std::string getUsage() const override;

    std::string getManual() const override;

    void validate(const std::string* args, int argCount) const override;

    void execute(const std::string* args, int argCount) override;
};

#endif
