#include "Command.h"
#include "Exceptions.h"
#include "FileCommands.h"
#include "ModifyCommands.h"
#include "StructureCommands.h"

#include <iostream>
#include <string>

static int passedTests = 0;
static int failedTests = 0;

static void reportResult(bool condition, const std::string& testName) {
    if (condition) {
        ++passedTests;
        std::cout << "[PASS] " << testName << "\n";
    } else {
        ++failedTests;
        std::cout << "[FAIL] " << testName << "\n";
    }
}

static void expectAccepted(Command* cmd, const std::string* args, int count,
                           const std::string& label) {
    try {
        cmd->execute(args, count);
        reportResult(true, label);
    } catch (const InterpreterException& ex) {
        std::cout << "  Unexpected error: " << ex.what() << "\n";
        reportResult(false, label);
    }
}

template <typename ExType>
static void expectError(Command* cmd, const std::string* args, int count,
                        const std::string& label) {
    try {
        cmd->execute(args, count);
        reportResult(false, label + " (expected exception, none thrown)");
    } catch (const ExType& ex) {
        std::cout << "  Caught expected: " << ex.what() << "\n";
        reportResult(true, label);
    } catch (const InterpreterException& ex) {
        std::cout << "  Wrong exception type: " << ex.what() << "\n";
        reportResult(false, label);
    }
}

static void testExceptions() {
    try {
        throw ColumnNotFoundException("Physics");
    } catch (const InterpreterException& ex) {
        reportResult(ex.getErrorType() == "Column Not Found Error", "ColumnNotFoundException type");
    }
    try {
        throw RowNotFoundException(25, 10);
    } catch (const InterpreterException& ex) {
        reportResult(ex.getErrorType() == "Row Not Found Error", "RowNotFoundException range");
    }
    try {
        throw StatisticsException("Cannot compute mean on string column 'Name'.");
    } catch (const InterpreterException& ex) {
        reportResult(ex.getErrorType() == "Statistics Error", "StatisticsException polymorphic catch");
    }
    try {
        throw IndexException("Index already exists on column 'Math'.");
    } catch (const InterpreterException& ex) {
        reportResult(ex.getErrorType() == "Index Error", "IndexException polymorphic catch");
    }
    try {
        throw DataStructureException("Undo stack is empty.");
    } catch (const InterpreterException& ex) {
        reportResult(ex.getErrorType() == "Data Structure Error", "DataStructureException catch");
    }
}

static void testFileCommands() {
    Command* loadCmd = new LoadCommand();
    Command* storeCmd = new StoreCommand();
    Command* cloneCmd = new CloneCommand();
    Command* htmlCmd = new HtmlCommand();

    std::string a1[] = {"data.csv"};
    std::string badExt[] = {"data.txt"};
    std::string cloneOk[] = {"data.csv", "backup.csv"};
    std::string cloneSame[] = {"data.csv", "data.csv"};
    std::string html1[] = {"report.html"};
    std::string html2[] = {"data.csv", "report.html"};
    std::string htmlBad[] = {"data.csv", "report.txt"};

    expectAccepted(loadCmd, a1, 1, "load data.csv");
    expectError<SyntaxException>(loadCmd, nullptr, 0, "load missing arg");
    expectError<FileException>(loadCmd, badExt, 1, "load invalid ext");
    expectAccepted(storeCmd, a1, 1, "store data.csv");
    expectError<SyntaxException>(storeCmd, cloneOk, 2, "store too many args");
    expectAccepted(cloneCmd, cloneOk, 2, "clone data.csv backup.csv");
    expectError<FileException>(cloneCmd, cloneSame, 2, "clone identical files");
    expectAccepted(htmlCmd, html1, 1, "html report.html");
    expectAccepted(htmlCmd, html2, 2, "html data.csv report.html");
    expectError<FileException>(htmlCmd, htmlBad, 2, "html invalid output ext");

    delete loadCmd;
    delete storeCmd;
    delete cloneCmd;
    delete htmlCmd;
}

static void testModifyCommands() {
    Command* insCmd = new InsertRowCommand();
    Command* delRow = new DeleteRowCommand();
    Command* delCol = new DeleteColumnCommand();
    Command* delOcc = new DeleteOccurrenceCommand();
    Command* repCmd = new ReplaceCommand();

    std::string rowVals[] = {"12939", "90", "80", "87", "92"};
    std::string rowNumOk[] = {"10"};
    std::string rowNumZero[] = {"0"};
    std::string rowNumBad[] = {"abc"};
    std::string colOk[] = {"Math"};
    std::string colBad[] = {"123Math"};
    std::string occOk[] = {"Math", "80"};
    std::string repNum[] = {"80", "90.5"};
    std::string repNumBad[] = {"eighty", "90"};
    std::string repCol[] = {"Name", "Ali", "Ahmad"};

    expectAccepted(insCmd, rowVals, 5, "insert row 5 values");
    expectError<SyntaxException>(insCmd, nullptr, 0, "insert row missing values");
    expectAccepted(delRow, rowNumOk, 1, "delete row 10");
    expectError<RowNotFoundException>(delRow, rowNumZero, 1, "delete row 0");
    expectError<SyntaxException>(delRow, rowNumBad, 1, "delete row abc");
    expectAccepted(delCol, colOk, 1, "delete column Math");
    expectError<SyntaxException>(delCol, colBad, 1, "delete column invalid name");
    expectAccepted(delOcc, occOk, 2, "delete occurrence Math 80");
    expectAccepted(repCmd, repNum, 2, "replace 80 90.5");
    expectError<DataFormatException>(repCmd, repNumBad, 2, "replace non-numeric global");
    expectAccepted(repCmd, repCol, 3, "replace Name Ali Ahmad");

    reportResult(insCmd->isUndoable() && delRow->isUndoable() && delCol->isUndoable() &&
                 delOcc->isUndoable() && repCmd->isUndoable(),
                 "All modify commands report isUndoable() == true");

    delete insCmd;
    delete delRow;
    delete delCol;
    delete delOcc;
    delete repCmd;
}

static void testStructureAndPolymorphicHelp() {
    const int cmdCount = 10;
    Command* registry[cmdCount] = {
        new LoadCommand(), new StoreCommand(), new CloneCommand(), new HtmlCommand(),
        new InsertRowCommand(), new DeleteRowCommand(), new DeleteColumnCommand(),
        new DeleteOccurrenceCommand(), new ReplaceCommand(), new StructuresCommand()
    };

    std::string extra[] = {"arg"};
    expectAccepted(registry[9], nullptr, 0, "structures (no args)");
    expectError<SyntaxException>(registry[9], extra, 1, "structures extra arg");

    bool allHaveMetadata = true;
    for (int i = 0; i < cmdCount; ++i) {
        if (registry[i]->getName().empty() || registry[i]->getUsage().empty() ||
            registry[i]->getManual().empty()) {
            allHaveMetadata = false;
        }
        delete registry[i];
    }
    reportResult(allHaveMetadata, "All 10 commands provide polymorphic name/usage/manual");
}

int main() {
    std::cout << "=== Running Bryan's Part 1 Unit Tests ===\n";
    testExceptions();
    testFileCommands();
    testModifyCommands();
    testStructureAndPolymorphicHelp();
    std::cout << "\nSummary: " << passedTests << " passed, " << failedTests << " failed.\n";
    return (failedTests == 0) ? 0 : 1;
}
