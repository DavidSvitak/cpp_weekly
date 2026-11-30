# Priority task ranker

## Objective

Create a command-line utility that reads prioritized tasks from a text file and prints them from highest to lowest priority.

The exercise practises two C++ concepts:

- `std::optional` for parsing operations that may fail;
- `std::stable_sort` for sorting while preserving the original order of equal-priority tasks.

No previous exercise is required.

## Program interface

The executable must be named `task_rank`:

```bash
./build/task_rank <input.tasks>
```

Exactly one argument is required.

## Input format

Each physical input line is one of:

- an empty or whitespace-only line;
- a comment whose first non-whitespace character is `#`;
- a task in this format:

```text
PRIORITY|DESCRIPTION
```

Example:

```text
2 | Write unit tests
```

### Priority

The priority must be one ASCII digit from `1` through `5`:

- `1` is the highest priority;
- `5` is the lowest priority.

Signs, decimal points, additional digits, and surrounding non-whitespace characters are invalid.

### Description

The description must be nonempty after trimming.

Trim spaces, tabs, and carriage returns from both sides of the priority and description. Preserve whitespace inside the description.

A valid task contains exactly one `|` character. Quoting and escaping are not supported.

## Requirements

1. Require exactly one command-line argument.

2. If the argument count is invalid, print exactly:

   ```text
   Usage: task_rank <input.tasks>
   ```

   to standard error and return exit code `1`.

3. If the input file cannot be opened, print exactly:

   ```text
   Error: cannot open '<path>'
   ```

   to standard error and return exit code `1`. Replace `<path>` with the argument exactly as supplied.

4. Number physical input lines starting from `1`. Empty lines and comments are included in the line numbering.

5. Ignore empty lines and comments without producing warnings.

6. For every malformed task line, print:

   ```text
   Warning: skipping malformed line N
   ```

   to standard error, in input order.

7. Continue processing after malformed lines and return exit code `0` if the file itself was opened successfully.

8. Sort valid tasks by numeric priority in ascending order.

9. Preserve the original input order of tasks with the same priority.

10. Print each valid task to standard output in this exact format:

    ```text
    PRIORITY | DESCRIPTION
    ```

11. Do not print a header.

12. If the file contains no valid tasks, standard output must be empty.

13. Every nonempty standard-output or standard-error stream must end with exactly one newline character. Empty streams must contain zero bytes.

## Exit codes

| Exit code | Meaning |
|---:|---|
| `0` | The file was processed, including files containing malformed lines or no valid tasks. |
| `1` | The command-line arguments were invalid or the file could not be opened. |

For exit code `1`, standard output must be empty.

## Required public interface

Create `03/include/tasks.hpp` with the following public interface:

```cpp
namespace task_rank {

struct Task {
    int priority;
    std::string description;
};

std::optional<Task> parse_task(std::string_view line);

struct LoadResult {
    std::vector<Task> tasks;
    std::vector<std::string> warnings;
};

LoadResult load_tasks(std::istream& input);

void rank_tasks(std::vector<Task>& tasks);

}
```

`parse_task()` returns an engaged `std::optional` only for a valid task line.

`load_tasks()` must:

- ignore empty lines and comments;
- retain valid tasks in input order;
- store warnings without trailing newline characters.

`rank_tasks()` must reorder the supplied vector according to requirements 8 and 9.

## Output examples

Given:

```text
3 | Update documentation
1|Fix build
2 | Write tests
1 | Review pull request
```

standard output is:

```text
1 | Fix build
1 | Review pull request
2 | Write tests
3 | Update documentation
```

Standard error is empty.

## Build

From the repository root:

```bash
cmake -S . -B build
cmake --build build
```

Run the program:

```bash
./build/task_rank 03/test/data/normal.tasks
```

## Tests

Run all exercise `03` tests:

```bash
ctest --test-dir build -R "^03\\." --output-on-failure
```

Run only its unit tests:

```bash
ctest --test-dir build -L unit -R "^03\\." --output-on-failure
```

Run only its end-to-end tests:

```bash
ctest --test-dir build -L e2e -R "^03\\." --output-on-failure
```

Run only the task parsing Catch2 tests:

```bash
./build/03/test/task_unit_tests "[parse_task]"
```

## End-to-end test matrix

The CTest cases run with `03/test/data` as their working directory.

| Case | Arguments | Stdout | Stderr | Exit |
|---|---|---|---|---:|
| Normal tasks | `normal.tasks` | `normal.expected` | empty | `0` |
| Equal priorities and whitespace | `edge.tasks` | `edge.expected` | empty | `0` |
| Malformed lines | `malformed.tasks` | `malformed.expected` | `malformed.expected_err` | `0` |
| Comments and empty lines only | `comments_only.tasks` | empty | empty | `0` |
| No argument | none | empty | `usage.expected_err` | `1` |
| Too many arguments | `normal.tasks extra.tasks` | empty | `usage.expected_err` | `1` |
| Missing file | `does_not_exist.tasks` | empty | `missing_file.expected_err` | `1` |

When stderr must be empty, the matching `.expected_err` file is intentionally omitted.

## Hints

- `std::optional<Task>` can represent either a successfully parsed task or a failed parse.
- `std::stable_sort` preserves the relative order of elements that compare as equivalent.
- `std::getline()` makes it straightforward to track physical line numbers.
- Keep file handling and command-line handling outside `parse_task()`.

## Common pitfalls

- Using `std::sort`, which does not guarantee the order of equal-priority tasks.
- Accepting priorities such as `+1`, `01`, or `2.0`.
- Removing whitespace from inside descriptions.
- Forgetting that comments and empty lines affect physical line numbers.
- Printing warnings to standard output.
- Omitting the final newline from a nonempty output stream.