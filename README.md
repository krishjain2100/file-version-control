# File Version Control

A command-line version control system for text files, written in C++17. Files live in memory, and each one keeps all of its versions in a tree:

- A **snapshot** freezes the active version with a message. The next edit starts a new version below it.
- A **rollback** makes the parent version active again, or any version by its ID. Editing from there starts a new branch, so nothing is lost.
- Files can be **ranked** by their last change or by their number of versions.

The version tree, the hash map and the heap are implemented from scratch.

## Run

```bash
make        # builds build/file_version_control
make run
make test
```

This needs `make` and a C++17 compiler. It is tested with Clang and GCC on macOS.

To run commands from a file, use `build/file_version_control < commands.txt`.

## Commands

One command per line, until `END` or the end of the input. Commands are case-sensitive, and file names cannot contain spaces. Extra words after the listed arguments are ignored.

| Command | What it does |
|---|---|
| `CREATE name` | Creates an empty file, whose first version is a snapshot |
| `READ name` | Prints the active version |
| `INSERT name text` | Adds text to the end of the file |
| `UPDATE name text` | Replaces the whole content |
| `SNAPSHOT name message` | Freezes the active version |
| `ROLLBACK name` | Makes the parent of the active version active |
| `ROLLBACK name id` | Makes the given version active |
| `HISTORY name` | Lists the snapshots from the active version back to the first one |
| `RECENT_FILES n` | Lists the `n` files that were changed last |
| `BIGGEST_TREES n` | Lists the `n` files with the most versions, and older files first among equals |

Text and messages start after one space and run to the end of the line, so they can contain spaces.

### Example

Two ideas that both start from version 1:

```
> CREATE plan.txt
Success: File 'plan.txt' was created.
> UPDATE plan.txt first idea
Success: File 'plan.txt' was updated.
> SNAPSHOT plan.txt Idea 1
Success: Snapshot created for file 'plan.txt' with message: 'Idea 1'.
> UPDATE plan.txt second idea
Success: File 'plan.txt' was updated.
> SNAPSHOT plan.txt Idea 2
Success: Snapshot created for file 'plan.txt' with message: 'Idea 2'.
> ROLLBACK plan.txt
Success: Rolled back to previous version for file 'plan.txt'.
> UPDATE plan.txt third idea
Success: File 'plan.txt' was updated.
> SNAPSHOT plan.txt Idea 3
Success: Snapshot created for file 'plan.txt' with message: 'Idea 3'.
> HISTORY plan.txt
--- History for file: plan.txt ---
ID: 3, Snapshot Timestamp: 2026-12-26 14:48:51, Message: Idea 3
ID: 1, Snapshot Timestamp: 2026-12-26 14:48:40, Message: Idea 1
ID: 0, Snapshot Timestamp: 2026-12-26 14:48:32, Message: Initial Snapshot
```

`ROLLBACK plan.txt 2` returns to the second idea.

## How it works

- **Version tree**: each version stores its content and the ID of its parent. A file's versions are in a list indexed by ID, so going to any of them takes O(1).
- **Hash map**: finds a file by name in O(1) on average. It uses FNV-1a hashes and separate chaining, and doubles its table when it is full.
- **Rankings**: two max-heaps, one by last change and one by number of versions. Each also knows the position of every file, so a change moves the file up in O(log n). Listing the top k takes O(k log k) and leaves the heap as it was.

## Code

| Class | Job |
|---|---|
| `CommandLine` | Reads commands and prints the results |
| `Arguments` | Splits a command into its parts |
| `Repository` | Carries out the commands on all files |
| `File` | One file and its version tree |
| `HashMap` | Finds files by name |
| `Ranking` | Keeps files in order of a number |

Headers are in `include/`, sources in `src/`. Each test is a pair of files in `tests/cases/`: the commands (`.in`) and the output they should give (`.out`).
