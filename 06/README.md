# 06 — An owning sample buffer: RAII and moves

**Time:** 90–240 minutes. **Language:** C++20.

## Objective

Build a small owner for a contiguous array of integer measurements. It must release its memory automatically, transfer ownership when moved, and offer an explicit deep-copy operation named `clone()`.

Practise two connected concepts:

- **RAII and unique ownership:** a `std::unique_ptr<int[]>` owns an array and releases it when its owner is destroyed.
- **Move semantics:** transferring an existing allocation to another object without copying its elements.

In Python, `b = a` usually gives two names for the same object. Here ordinary copying is deliberately disabled. `clone()` produces independent storage; moving transfers ownership. `std::move` only permits a move operation—it does not itself transfer anything. Your move constructor or assignment operator defines what happens.

The raw pointer returned by `data()` is a borrowed pointer. It does not own memory, must not be deleted, and is usable only while the allocation remains alive. After a move the allocation belongs to the destination; after destruction or replacement of that allocation, old pointers must not be dereferenced.

No numerical background, randomness, threading, file parsing, or previous exercise completion is needed. The CLI has four fixed demonstration scenarios so you can concentrate on ownership.

## Numbering and repository baseline

Checked main on 21 December 2026 at commit `10499725cd6d31f997738da8e7ee11172cc98818`. Main contains 01–04. Folder 05 is already reserved by the previously delivered tic-tac-toe assignment, so this independent exercise uses **06**. You do not need to implement or add 05 to build 06.

## Public header and production files

Use the supplied `06/include/sample_buffer.hpp`. Its complete contents are:

```cpp
#ifndef SAMPLE_BUFFER_HPP
#define SAMPLE_BUFFER_HPP
#include <cstddef>
#include <memory>
namespace samples {
class SampleBuffer {
public:
    explicit SampleBuffer(std::size_t size = 0);
    ~SampleBuffer();
    SampleBuffer(const SampleBuffer&) = delete;
    SampleBuffer& operator=(const SampleBuffer&) = delete;
    SampleBuffer(SampleBuffer&& other) noexcept;
    SampleBuffer& operator=(SampleBuffer&& other) noexcept;
    std::size_t size() const noexcept;
    int* data() noexcept;
    const int* data() const noexcept;
    int& at(std::size_t index);
    const int& at(std::size_t index) const;
    SampleBuffer clone() const;
private:
    std::size_t size_ = 0;
    std::unique_ptr<int[]> data_;
};
}
#endif
```

Implement `06/src/sample_buffer.cpp` and `06/src/main.cpp`. Those source files are intentionally absent from the ZIP. Keep the public interface unchanged. Private helper functions are allowed. The declarations and default member initializers above are scaffold, not an implementation of the operations.

## Numbered requirements — authoritative contract

1. **Construction:** a size from 0 through 1024 inclusive is allowed. A positive size owns exactly that many contiguous `int` elements, all initialized to zero. A zero-size or default-constructed buffer has `size() == 0` and `data() == nullptr`. Reject sizes greater than 1024 with `std::invalid_argument` before attempting allocation, including `SIZE_MAX`. Ordinary allocation failures are outside the exercise's error-output contract.
2. **Access:** `size()` returns the element count. Non-const `data()` returns `int*`; const `data()` returns `const int*`. For a nonempty buffer, element i is at `data() + i`. Non-const `at(i)` returns `int&`; const `at(i)` returns `const int&`. Both throw `std::out_of_range` if `i >= size()`, including for empty or moved-from buffers. A failed access must preserve size, allocation, and values. Elements may hold any representable `int`, including `INT_MIN` and `INT_MAX`. The accessors do not allocate; `size()` and `data()` are `noexcept`.
3. **Ownership:** use `std::unique_ptr<int[]>` as the owning member. Do not implement ownership with a raw owning pointer, `std::shared_ptr`, `std::vector`, or a global pool. Every allocation is released exactly once when its owner dies or replaces it. No leaks, double deletes, or reads of freed memory. Ordinary copy construction and copy assignment stay deleted.
4. **Clone:** `clone()` returns a separate owner with the same size and values. A nonempty clone has a different allocation. Changes to either buffer do not change the other; either can outlive the other. Cloning an empty or moved-from object returns the canonical empty state. Cloning leaves the source unchanged. Its cost may be O(size).
5. **Move construction:** transfer the exact allocation address, size, and values to the new object. Leave the source in the canonical empty state. Do not allocate or copy elements. The operation must be `noexcept` and O(1).
6. **Move assignment:** for distinct objects, release the destination's previous allocation and transfer the source's exact allocation, size, and values. Empty/nonempty combinations all work. Leave the source canonical-empty. Return a reference to the destination. Do not allocate or copy elements; the operation is `noexcept` and O(1) for this `int` buffer. For **self-move assignment**, preserve the original size, allocation, and values, including the empty case.
7. **Reuse and silence:** moved-from objects can be destroyed, queried, cloned, bounds-checked, or assigned another buffer. Multiple objects and consecutive operations must not interfere. The library prints nothing to stdout or stderr. Exception messages are unrestricted; tests and CLI must not depend on them.
8. **CLI interface:** executable `buffer_demo` takes exactly one case-sensitive argument: `clone`, `move`, `empty`, or `bounds`. No input files or stdin protocol. Do not trim whitespace or normalize case. An empty argument is an unknown scenario. With the wrong argument count, print exactly `Usage: buffer_demo <clone|move|empty|bounds>\n` to stderr and return `1`. With one unrecognized argument, print exactly `Error: unknown scenario\n` to stderr and return `1`. In either error case stdout is empty. Argument count takes precedence.
9. **Demo behavior:** carry out the scenario operations below using your `SampleBuffer` API. Do not print precomputed literal result lines instead of performing the operations. Return `0` with empty stderr for all four valid scenarios. In `bounds`, catch `std::out_of_range` and print the specified success transcript; this is a demonstration of a caught exception, not a CLI failure.
10. **Formatting:** print exactly the transcripts below. Each keyword is followed by one ASCII space and its value(s); separate array elements with one space. No brackets, commas, leading plus signs, padding, trailing spaces, or extra blank lines. Every printed line, including the last and all diagnostics, ends with a newline. Empty streams contain zero bytes. Integers are exact; there are no floating-point tolerances. The fixtures use ASCII/UTF-8 and LF; the repository runner normalizes CRLF to LF but makes no other whitespace changes.

The tests can check allocation addresses and values but cannot fully prove complexity or absence of allocation/leaks. Requirements 3, 5, 6, and 9's use of the API also need source review; use the repository sanitizer CI to help detect memory errors.

## Scenario operations and outputs

### `clone`

Create a size-3 source and set its elements, in index order, to `4, -2, 9`. Obtain a clone. Change only the clone's index 1 to `7`. Print the source followed by the clone:

```text
source 4 -2 9
clone 4 7 9
```

### `move`

Create a size-3 source and set its elements to `5, 0, -8`. Move-construct a second buffer from it. Print the source's size and the destination's elements:

```text
source_size 0
moved 5 0 -8
```

### `empty`

Default-construct a source, move-construct a destination from it, and clone the destination. Print their sizes:

```text
source_size 0
moved_size 0
clone_size 0
```

### `bounds`

Construct a size-2 buffer. Attempt mutable `at(2)`. Catch `std::out_of_range`, print `caught out_of_range`, and then print the still-zero elements:

```text
caught out_of_range
values 0 0
```

Do not print `what()`; its text is not specified.

## Exit codes

| Code | Meaning |
|---:|---|
| 0 | A recognized demonstration completed successfully |
| 1 | Invalid argument count or unknown scenario |

## Extract, integrate, build, and test

Extract the supplied ZIP from the repository root:

```bash
unzip /path/to/exercise06-tests.zip -d .
mkdir -p 06/src
```

The ZIP contains `06/` and `06-ROOT-ADDITIONS.md`. Apply that document's root CMake and README edits. If 05 is not in your checkout, do not add `add_subdirectory(05)` just for this exercise. Existing earlier exercises are unaffected.

Implement the two production source files, then run:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DCPP_WEEKLY_WARNINGS_AS_ERRORS=ON
cmake --build build
./build/buffer_demo clone
ctest --test-dir build -R '^06[.]' --output-on-failure
ctest --test-dir build -R '^06[.]' -L unit --output-on-failure
ctest --test-dir build -R '^06[.]' -L e2e --output-on-failure
./build/06/test/sample_buffer_unit_tests '[move]'
```

These are single-configuration paths. For a multi-configuration generator, build with `--config Debug`, test with `-C Debug`, and use the appropriate `Debug/` executable directories. `BUILD_TESTING=OFF` builds only the library and CLI. Catch2 v3.7.1 is already pinned in the root build; no new dependencies are required.

Commit the extracted files along with your implementation. **There is no fixture-generation step.** CMake consumes the committed fixtures directly, so a fresh clone needs no archive or preparation script.

## Test suite and coverage matrix

There are **13 Catch2 test cases and 10 end-to-end cases**. Compile-time assertions also check deleted copying, reference/pointer types, and `noexcept` move/access contracts.

| Requirement | Tests / additional verification |
|---|---|
| 1: empty/default and allowed range | empty buffers; all sizes 1–1024 checked for zero initialization and contiguity |
| 1: upper boundary/oversized values | 1025 and maximum `size_t` rejected |
| 2: mutable/const references and extreme values | mutable and const access; `INT_MIN`, negative values, `INT_MAX` |
| 2: bounds and state preservation | size-1 and size-1024 buffers; index size, size+1, maximum `size_t`; empty and moved-from access |
| 3: unique ownership/deleted copying | static assertions; clone/source lifetimes; relocation; source review and sanitizer CI |
| 4: cloning | empty, singleton, patterned 1024-element buffer; edits in both directions; source destroyed before clone |
| 5: move construction | exact allocation identity, values, canonical-empty source; empty moves |
| 6: assignment and self-move | replacing nonempty destination, all empty/nonempty combinations, return reference, self-move |
| 7: reuse and independent objects | moved-from reuse; 128 buffers relocated by a vector; stream capture checks successful operations, exceptions, and destruction |
| 8: CLI validation | none, extra, unknown, case, space, empty_token |
| 9–10: operations and exact transcripts | clone, move, empty, bounds; exact stream/exit comparison; source review prevents hard-coded demos |

Repeated/equal values and deliberately asymmetric values are used to detect partial copies, aliasing and index errors. This task does not sort or rank data, so ordering means preserving element indices; there is no tie-breaking rule. No stochastic or timing-based tests are used. A finite suite does not cover every operation sequence or prove memory safety.

## Exact end-to-end inputs and fixtures

There are **no input files**: input is entirely argv. Every case has a matching `06/test/data/NAME.expected`, including zero-byte files for errors. `.expected_err` is present only for nonempty stderr and must be omitted for successful cases.

The table below gives complete fixture contents using JSON escaping: `\n` denotes one LF byte and `""` denotes a zero-byte file. The ZIP preserves these bytes directly. All commands are from the repository root.

| Case | Exact invocation | Exit | `.expected` bytes | `.expected_err` bytes |
|---|---|---:|---|---|
| clone | `./build/buffer_demo clone` | 0 | `"source 4 -2 9\nclone 4 7 9\n"` | omitted; stderr empty |
| move | `./build/buffer_demo move` | 0 | `"source_size 0\nmoved 5 0 -8\n"` | omitted; stderr empty |
| empty | `./build/buffer_demo empty` | 0 | `"source_size 0\nmoved_size 0\nclone_size 0\n"` | omitted; stderr empty |
| bounds | `./build/buffer_demo bounds` | 0 | `"caught out_of_range\nvalues 0 0\n"` | omitted; stderr empty |
| unknown | `./build/buffer_demo unknown` | 1 | `""` | `"Error: unknown scenario\n"` |
| case | `./build/buffer_demo Clone` | 1 | `""` | `"Error: unknown scenario\n"` |
| space | `./build/buffer_demo ' clone'` | 1 | `""` | `"Error: unknown scenario\n"` |
| none | `./build/buffer_demo` | 1 | `""` | `"Usage: buffer_demo <clone|move|empty|bounds>\n"` |
| extra | `./build/buffer_demo clone extra` | 1 | `""` | `"Usage: buffer_demo <clone|move|empty|bounds>\n"` |
| empty_token | `./build/buffer_demo ''` | 1 | `""` | `"Error: unknown scenario\n"` |

The shared `add_cli_test()` handles nine cases. A small runner handles the empty-token case because the shared helper drops empty list entries. That runner only invokes the CLI and compares existing fixtures; it does not generate data.

## File tree

```text
06/
  CMakeLists.txt
  README.md
  include/sample_buffer.hpp
  test/CMakeLists.txt
  test/data/bounds.expected
  test/data/case.expected
  test/data/case.expected_err
  test/data/clone.expected
  test/data/empty.expected
  test/data/empty_token.expected
  test/data/empty_token.expected_err
  test/data/extra.expected
  test/data/extra.expected_err
  test/data/move.expected
  test/data/none.expected
  test/data/none.expected_err
  test/data/space.expected
  test/data/space.expected_err
  test/data/unknown.expected
  test/data/unknown.expected_err
  test/empty_token.cmake
  test/unit/test_sample_buffer.cpp
  src/sample_buffer.cpp  (you implement)
  src/main.cpp           (you implement)
06-ROOT-ADDITIONS.md
```

## Hints

- Look up `std::make_unique<int[]>`, `std::unique_ptr::get`, and `std::move` in your C++ reference. Check how array elements are initialized.
- A moved `unique_ptr` and an integer size are separate members. Reason about the whole object's invariant after every operation.
- Returning a reference from `at()` allows assignments such as `buffer.at(0) = 7`.
- A raw pointer from `data()` is useful for interoperability, but carries neither a size nor ownership.
- `clone()` is explicit because allocating/copying and transferring ownership have different costs.
- Do not use a raw pointer after its allocation has been destroyed. Tests compare only addresses of allocations still alive.
- Start with construction/access, then cloning, then moves and self-move, then the small CLI.

## Validation notes

The repository's latest main, root exercise table, root CMake, CLI helper/runner, and exercise 04's CMake/test conventions were inspected. The exercise reuses those conventions and adds no dependency.

Validation performed: the header and all Catch2 tests compiled with GCC 14.2, C++20 and warnings treated as errors, using temporary non-solution link stubs. CMake configuration succeeded and CTest registered 13 unit and 10 e2e tests with the correct labels and arguments. Demonstration transcripts were checked against their stated operations, and all fixture bytes and ZIP members were verified. The test data has no generated numeric estimates or tolerances.

A complete behavioral test pass and sanitizer run have **not** been performed: they require your production implementation. The temporary link stubs and preparation scripts are not included. Test construction and registration checks do not imply that an implementation has passed these tests.
