#ifndef MODIFY_COMMANDS_H
#define MODIFY_COMMANDS_H

#include "Command.h"

class InsertRowCommand : public Command {
public:

    std::string getName() const override;

    std::string getUsage() const override;

    std::string getManual() const override;

    void validate(const std::string* args, int argCount) const override;

    void execute(const std::string* args, int argCount) override;

    bool isUndoable() const override;

    void undo() override;
};

class DeleteRowCommand : public Command {
public:

    std::string getName() const override;

    std::string getUsage() const override;

    std::string getManual() const override;

    void validate(const std::string* args, int argCount) const override;

    void execute(const std::string* args, int argCount) override;

    bool isUndoable() const override;

    void undo() override;
};

class DeleteColumnCommand : public Command {
public:

    std::string getName() const override;

    std::string getUsage() const override;

    std::string getManual() const override;

    void validate(const std::string* args, int argCount) const override;

    void execute(const std::string* args, int argCount) override;

    bool isUndoable() const override;

    void undo() override;
};

class DeleteOccurrenceCommand : public Command {
public:

    std::string getName() const override;

    std::string getUsage() const override;

    std::string getManual() const override;

    void validate(const std::string* args, int argCount) const override;

    void execute(const std::string* args, int argCount) override;

    bool isUndoable() const override;

    void undo() override;
};

class ReplaceCommand : public Command {
public:

    std::string getName() const override;

    std::string getUsage() const override;

    std::string getManual() const override;

    void validate(const std::string* args, int argCount) const override;

    void execute(const std::string* args, int argCount) override;

    bool isUndoable() const override;

    void undo() override;
};

#endif
