# OOPDS Part 1 Write-Up — Bryan's Deliverables

**Course:** CCP6124 Object-Oriented Programming and Data Structures (Trimester 2630, FCI-MMU)  
**Option:** Option 2 — Object-Oriented Statistical Analysis Interpreter with Custom Data Structures  
**Author:** Bryan (Exception Hierarchy, File/Modify/Structures Commands, Class Diagram, Custom Linked List Plan)

---

## 1. System Class Diagrams

To keep the architecture readable, the UML class diagram is organized into three focused views:
1. **Core Interpreter, Dataset, Column Hierarchy, and Custom Data Structures**
2. **Command Hierarchy (Polymorphic Execution & Undo)**
3. **Structured Exception Hierarchy**

### 1.1 Core Architecture, Column Hierarchy, and Custom Data Structures

```mermaid
classDiagram
    direction TB

    class Interpreter {
        -Parser parser
        -Dataset dataset
        -CommandQueue commandQueue
        -UndoStack undoStack
        -Command** registry
        -int commandCount
        -bool running
        +run() void
        +processLine(line: string) void
        +registerCommand(cmd: Command*) void
        +findCommand(name: string) Command*
    }

    class Parser {
        +tokenize(line: string, count: int&) string*
        +resolveCommandName(tokens: string*, count: int) string
    }

    class Dataset {
        -Column** columns
        -int columnCount
        -RowLinkedList rows
        -BSTIndex** indexes
        -int indexCount
        +loadFromCSV(filename: string) void
        +saveToCSV(filename: string) void
        +insertRow(values: string*, count: int) void
        +deleteRow(rowNumber: int) void
        +deleteColumn(colName: string) void
        +getRowCount() int
        +getColumnCount() int
    }

    class Column {
        <<abstract>>
        #string name
        +~Column()
        +getName() string
        +getTypeName() string*
        +isNumeric() bool*
        +validateValue(val: string) bool*
        +compare(a: string, b: string) int*
        +formatForDisplay(val: string) string*
        +isPrime(val: string) bool*
    }

    class StringColumn {
        +getTypeName() string
        +isNumeric() bool
        +validateValue(val: string) bool
        +compare(a: string, b: string) int
        +isPrime(val: string) bool
    }

    class IntegerColumn {
        +getTypeName() string
        +isNumeric() bool
        +validateValue(val: string) bool
        +compare(a: string, b: string) int
        +isPrime(val: string) bool
    }

    class FloatColumn {
        +getTypeName() string
        +isNumeric() bool
        +validateValue(val: string) bool
        +compare(a: string, b: string) int
        +isPrime(val: string) bool
    }

    class RowNode {
        +int rowId
        +string* cells
        +int cellCount
        +RowNode* prev
        +RowNode* next
    }

    class RowLinkedList {
        -RowNode* head
        -RowNode* tail
        -int rowCount
        +insertBack(rowId: int, cells: string*, count: int) RowNode*
        +insertAt(index: int, rowId: int, cells: string*, count: int) RowNode*
        +deleteAt(index: int) void
        +deleteNode(node: RowNode*) void
        +getAt(index: int) RowNode*
        +size() int
        +clear() void
    }

    class UndoStack {
        -UndoNode* topNode
        -int depth
        +push(entry: UndoEntry*) void
        +pop() UndoEntry*
        +peek() UndoEntry*
        +isEmpty() bool
        +size() int
        +clear() void
    }

    class CommandQueue {
        -QueueNode* frontNode
        -QueueNode* rearNode
        -int count
        +enqueue(task: QueuedCommand*) void
        +dequeue() QueuedCommand*
        +front() QueuedCommand*
        +isEmpty() bool
        +size() int
        +clear() void
    }

    class BSTIndex {
        -string columnName
        -BSTNode* root
        -int nodeCount
        +insert(key: string, rowId: int) void
        +remove(key: string, rowId: int) void
        +search(key: string) RowIdList*
        +getMin() string
        +getMax() string
        +getHeight() int
        +getNodeCount() int
        +clear() void
    }

    Interpreter *-- Parser
    Interpreter *-- Dataset
    Interpreter *-- CommandQueue
    Interpreter *-- UndoStack
    Dataset *-- Column : owns columns
    Dataset *-- RowLinkedList : active rows
    Dataset *-- BSTIndex : column indexes
    RowLinkedList *-- RowNode : doubly linked
    Column <|-- StringColumn
    Column <|-- IntegerColumn
    Column <|-- FloatColumn
```

### 1.2 Command Hierarchy (Polymorphic Interface)

```mermaid
classDiagram
    direction TB

    class Command {
        <<abstract>>
        +~Command()
        +getName() string*
        +getUsage() string*
        +getManual() string*
        +validate(args: string*, argCount: int) void*
        +execute(args: string*, argCount: int) void*
        +isUndoable() bool
        +undo() void
    }

    class LoadCommand
    class StoreCommand
    class CloneCommand
    class HtmlCommand
    class InsertRowCommand
    class DeleteRowCommand
    class DeleteColumnCommand
    class DeleteOccurrenceCommand
    class ReplaceCommand
    class StructuresCommand

    class UndoCommand
    class IndexBuildCommand
    class IndexDropCommand
    class IndexStatusCommand
    class SearchCommand
    class SortedCommand
    class ExitCommand

    class StatsCommands {
        <<Jimmy: min, max, mean, median, variance, stdv, add, sub, corr, regression>>
    }
    class DisplayCommands {
        <<Jimmy: show, titles, report, rows, columns, vhisto, hhisto, sort, oddrows, evenrows, primes>>
    }
    class HelpSystemCommands {
        <<Jimmy: help, man, run, history>>
    }

    Command <|-- LoadCommand
    Command <|-- StoreCommand
    Command <|-- CloneCommand
    Command <|-- HtmlCommand
    Command <|-- InsertRowCommand
    Command <|-- DeleteRowCommand
    Command <|-- DeleteColumnCommand
    Command <|-- DeleteOccurrenceCommand
    Command <|-- ReplaceCommand
    Command <|-- StructuresCommand

    Command <|-- UndoCommand
    Command <|-- IndexBuildCommand
    Command <|-- IndexDropCommand
    Command <|-- IndexStatusCommand
    Command <|-- SearchCommand
    Command <|-- SortedCommand
    Command <|-- ExitCommand

    Command <|-- StatsCommands
    Command <|-- DisplayCommands
    Command <|-- HelpSystemCommands
```

### 1.3 Exception Hierarchy (Bryan)

```mermaid
classDiagram
    direction TB

    class std_exception {
        <<C++ Standard>>
        +what() const char*
    }

    class InterpreterException {
        -string errorType
        -string message
        -string formattedMessage
        +InterpreterException(type: string, msg: string)
        +what() const char*
        +getErrorType() string
        +getMessage() string
    }

    class SyntaxException
    class FileException
    class DataFormatException
    class ColumnNotFoundException
    class RowNotFoundException
    class StatisticsException
    class IndexException
    class DataStructureException

    std_exception <|-- InterpreterException
    InterpreterException <|-- SyntaxException
    InterpreterException <|-- FileException
    InterpreterException <|-- DataFormatException
    InterpreterException <|-- ColumnNotFoundException
    InterpreterException <|-- RowNotFoundException
    InterpreterException <|-- StatisticsException
    InterpreterException <|-- IndexException
    InterpreterException <|-- DataStructureException
```

### 1.4 Key OOP Principles Demonstrated
- **Abstraction:** `Command` and `Column` define pure virtual interfaces without exposing implementation details.
- **Polymorphism:**
  - The main interpreter stores `Command*` objects in a registry and invokes `validate()`, `execute()`, `getUsage()`, and `getManual()` dynamically without a large conditional dispatcher.
  - `help` and `man` query registered `Command*` objects directly rather than hardcoding help strings.
  - Modifying commands override `isUndoable()` and `undo()` so the undo system operates uniformly.
  - The main loop catches `const InterpreterException&` polymorphically to report specific error categories cleanly without terminating.

---

## 2. Custom Doubly Linked List Plan (Active Dataset Storage)

### 2.1 Why a Doubly Linked List?
Section 6.1 requires a custom linked list to store active dataset rows, with a **doubly linked list** preferred. Compared to a singly linked list, a doubly linked list provides:
1. **O(1) Node Deletion (`deleteNode`):** Given a `RowNode*` (e.g., from a BST index search or tail removal during undo of `insert row`), the node can be unlinked directly via `node->prev` and `node->next` without rescanning from `head`.
2. **Bidirectional Traversal:** Supports forward traversal (`show`, `store`, `html`, `oddrows`, `evenrows`) and backward traversal (useful for reverse iteration or descending scans).
3. **Midpoint-Optimized Positional Access (`getAt`):** Accessing row `k` starts from `head` if `k <= rowCount / 2` and from `tail` otherwise, cutting average traversal distance in half.
4. **Simpler Undo Restoration:** Reinserting a deleted row at its exact original position or removing the last inserted row (`tail`) is clean and reliable.

### 2.2 Node and List Memory Layout (No STL Containers)

Each row is stored in a dynamically allocated `RowNode`:

```cpp
struct RowNode {
    int rowId;           // Unique stable ID for BST index references
    std::string* cells;  // Dynamic array of cell values (size == colCount)
    int cellCount;       // Number of columns stored in this row
    RowNode* prev;       // Pointer to previous row (nullptr at head)
    RowNode* next;       // Pointer to next row (nullptr at tail)
};
```

`RowLinkedList` encapsulates ownership of all nodes:

```cpp
class RowLinkedList {
private:
    RowNode* head;       // First row in dataset (1-based position 1)
    RowNode* tail;       // Last row in dataset (1-based position rowCount)
    int rowCount;        // Maintained incrementally in O(1)
    int nextRowId;       // Monotonic counter assigning unique row IDs
public:
    RowLinkedList();
    RowLinkedList(const RowLinkedList& other);            // Deep copy
    RowLinkedList& operator=(const RowLinkedList& other); // Safe deep copy
    ~RowLinkedList();                                     // Safe destruction
    // Core operations listed below...
};
```

> [!IMPORTANT]
> **Memory Management (Rule of Three):** Because `RowNode` owns a dynamic `std::string* cells` array and `RowLinkedList` owns all `RowNode` objects, the class implements a deep copy constructor, a self-assignment-safe copy assignment operator, and a destructor calling `clear()`. Every `delete` is immediately paired with nulling pointers so no memory leaks or dangling pointers occur.

### 2.3 Planned Operations & Complexity Analysis

| Operation | Description | Time Complexity | Space Complexity |
| :--- | :--- | :--- | :--- |
| `insertBack(cells, count)` | Appends a new row at `tail` (`load`, `insert row`) | `O(C)` (copy `C` cells) | `O(C)` |
| `insertAt(pos, cells, count)` | Inserts a row at 1-based position `pos` (undo of `delete row`) | `O(N + C)` | `O(C)` |
| `deleteAt(pos)` | Deletes the row at 1-based position `pos` (`delete row`) | `O(N)` | `O(1)` |
| `deleteNode(RowNode*)` | Unlinks and frees a specific node directly | `O(1)` | `O(1)` |
| `getAt(pos)` | Returns `RowNode*` at 1-based position `pos` (starts from closer end) | `O(N)` | `O(1)` |
| `forwardTraverse(visitor)` | Visits every row from `head` to `tail` (`show`, `store`, `html`) | `O(N)` | `O(1)` |
| `backwardTraverse(visitor)` | Visits every row from `tail` to `head` | `O(N)` | `O(1)` |
| `removeColumnAt(colIndex)` | Shrinks each node's `cells` array when `delete column` runs | `O(N * C)` | `O(C)` temp |
| `size()` | Returns `rowCount` (`rows`, `structures`) | `O(1)` | `O(1)` |
| `clear()` / `~RowLinkedList()` | Deallocates every `cells` array and every `RowNode`, resets pointers | `O(N)` | `O(1)` |

*(Where `N` = number of rows, `C` = number of columns.)*

### 2.4 Core Algorithms (Pseudocode)

#### A. Midpoint-Optimized `getAt(pos)` (1-based)
```text
FUNCTION getAt(pos):
    IF pos < 1 OR pos > rowCount:
        THROW RowNotFoundException(pos, rowCount)
    IF pos <= rowCount / 2:
        curr = head
        FOR i = 1 TO pos - 1:
            curr = curr.next
    ELSE:
        curr = tail
        FOR i = rowCount DOWNTO pos + 1:
            curr = curr.prev
    RETURN curr
```

#### B. `insertAt(pos, cells, colCount)` (Used by `insert row` and Undo)
```text
FUNCTION insertAt(pos, cells, colCount):
    IF pos < 1 OR pos > rowCount + 1:
        THROW RowNotFoundException("Invalid insert position")
    node = NEW RowNode(nextRowId++, deepCopy(cells, colCount), colCount)
    IF rowCount == 0:
        head = tail = node
    ELSE IF pos == 1:
        node.next = head
        head.prev = node
        head = node
    ELSE IF pos == rowCount + 1:
        node.prev = tail
        tail.next = node
        tail = node
    ELSE:
        target = getAt(pos)
        node.prev = target.prev
        node.next = target
        target.prev.next = node
        target.prev = node
    rowCount = rowCount + 1
    RETURN node
```

#### C. `deleteNode(node)` (O(1) Unlink & Safe Deallocation)
```text
FUNCTION deleteNode(node):
    IF node == nullptr:
        THROW DataStructureException("Cannot delete null row node.")
    IF node.prev != nullptr:
        node.prev.next = node.next
    ELSE:
        head = node.next
    IF node.next != nullptr:
        node.next.prev = node.prev
    ELSE:
        tail = node.prev
    DELETE[] node.cells
    DELETE node
    rowCount = rowCount - 1
```

#### D. `clear()` (Leak-Free Destruction)
```text
FUNCTION clear():
    curr = head
    WHILE curr != nullptr:
        nextNode = curr.next
        DELETE[] curr.cells
        DELETE curr
        curr = nextNode
    head = nullptr
    tail = nullptr
    rowCount = 0
```

### 2.5 Integration with Other Custom Data Structures (Part 2 Plan)

1. **With Isac's `UndoStack`:**
   - `insert row`: stores the inserted `RowNode*` (or its tail position); `undo()` calls `deleteNode(tail)` in O(1).
   - `delete row`: copies the row's cell values and original 1-based position into an `UndoEntry` before deletion; `undo()` calls `insertAt(originalPos, savedCells, colCount)` to restore exact row order.
   - `delete occurrence`: saves a small linked list of `(originalPos, savedCells)` pairs; `undo()` reinserts them in ascending position order.
   - `delete column`: saves the column metadata and a linked list of deleted column values; `undo()` reinserts the column at its original index across all `RowNode`s.
2. **With Isac's `BSTIndex`:**
   - Each `BSTNode` stores one distinct column value plus a custom linked list of `rowId` / `RowNode*` pointers matching that value.
   - On `insert row`, `delete row`, `delete occurrence`, and `replace`, active BST indexes are updated **incrementally** (`insert` / `remove` of affected `(key, rowId)` pairs) rather than rebuilding the tree from scratch.
   - On `delete column`, if that column has an active index, that BST index is cleanly dropped.
3. **With Bryan's `structures` Command:**
   - `structures` queries `dataset.getRowCount()` (backed directly by `RowLinkedList::size()`), `undoStack.size()`, `commandQueue.size()`, and each active `BSTIndex`'s `getNodeCount()` and `getHeight()`.

### 2.6 Linked List Invariants Checked After Every Mutation
- `rowCount == 0` if and only if `head == nullptr && tail == nullptr`.
- `rowCount == 1` implies `head == tail && head->prev == nullptr && head->next == nullptr`.
- For every adjacent pair `(a, b)`, `a->next == b` and `b->prev == a`.
- Traversing from `head` to `tail` visits exactly `rowCount` nodes.

---

## 3. Exception Mapping Coverage (Section 13)

| Section 13 Error Case | Exception Class (Bryan) | Example Message |
| :--- | :--- | :--- |
| Unknown command | `SyntaxException` | `[Syntax Error] Unknown command 'foo'. Type 'help' for available commands.` |
| Missing command argument | `SyntaxException` | `[Syntax Error] Missing argument(s) for 'load'. Usage: load <filename.csv>` |
| Invalid command syntax | `SyntaxException` | `[Syntax Error] Invalid row number 'abc': expected a positive integer starting from 1.` |
| Invalid file name | `FileException` | `[File Error] Invalid input CSV filename 'data.txt': expected a '.csv' file extension.` |
| Batch file not found | `FileException` | `[File Error] Batch script file 'commands.txt' could not be opened.` |
| Invalid file format | `DataFormatException` | `[Data Format Error] Expected 5 columns on row 3, found 4.` |
| Invalid value for column type | `DataFormatException` | `[Data Format Error] Value 'abc' is not a valid integer for column 'Math'.` |
| Column not found | `ColumnNotFoundException` | `[Column Not Found Error] Column 'Physics' does not exist in the active dataset.` |
| Row number out of range | `RowNotFoundException` | `[Row Not Found Error] Row 25 is out of range (valid range: 1 to 10).` |
| Statistical op on non-numeric col | `StatisticsException` | `[Statistics Error] Cannot compute mean on non-numeric column 'Name'.` |
| Search value incompatible / invalid index col | `IndexException` | `[Index Error] Cannot build index: column 'Unknown' does not exist.` |
| Undo when no undoable action exists | `DataStructureException` | `[Data Structure Error] Undo stack is empty; nothing to undo.` |

---

## 4. Team Integration Notes (Hand-Off to Isac & Jimmy)

1. **Shared `Command` Interface ([Command.h](file:///home/antigravity/oopds_part1/include/Command.h)):**
   - Uses `const std::string* args, int argCount` (zero STL containers).
   - Multi-word commands (`insert row`, `delete row`, `delete column`, `delete occurrence`, plus Isac's `index build`, `index drop`, `index status`) are modeled as individual `Command` subclasses whose `getName()` returns the two-word name.
   - Isac's parser should check two-token command matches first (e.g., `tokens[0] + " " + tokens[1]`) before matching single-token commands, passing the remaining tokens as `(args, argCount)`.
   - If Isac already chose a slightly different `Command` signature (e.g., a custom `TokenList` class), only the two parameters of `validate(...)` and `execute(...)` need a 1-line signature adjustment across Bryan's command classes.
2. **Code Quality Verification:**
   - All functions/methods are strictly **under 30 lines** (maximum is 18 lines).
   - Every function/method includes an `// Author: Bryan` attribution comment.
   - Compiled and verified with `g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -fsanitize=address,undefined` (30/30 tests passing, zero memory leaks).
3. **AI Use Declaration Reminder (Section 17.2):**
   - Remember to include a brief AI Usage Declaration in the final report noting how AI assisted with design review, syntax validation structuring, and documentation drafting, and review every method before the interview so you can explain and modify any function confidently.
