# Absorbing random walk: evolve a probability distribution

## Objective

Build a small numerical simulation of diffusion along a finite chain.

Instead of simulating individual random walkers, calculate the probability of finding a walker at each position after a given number of steps. This makes the results deterministic and lets you test them against mathematical predictions.

Practise two C++ ideas:

- `std::span<const double>`: a non-owning, read-only view of contiguous data;
- owning numerical buffers with `std::vector<double>` and updating a simulation without overwriting the previous state.

Python connection: a span resembles a view into an existing array rather than a copied list. It does not own its data or extend that data's lifetime.

No previous exercise or external numerical library is required.

## Mathematical model

There are N sites, indexed from 0 to N−1.

During each time step:

- A walker at an interior site moves one site left or right, each with probability 1/2.
- A walker at site 0 remains at site 0.
- A walker at site N−1 remains at site N−1.

The endpoints are therefore **absorbing**.

All movements happen simultaneously. Probability arriving at a site during one step must not move again until the next step.

For example, starting at the centre of five sites gives:

```text
time 0: [0, 0,   1, 0,   0]
time 1: [0, 0.5, 0, 0.5, 0]
time 2: [0.25, 0, 0.5, 0, 0.25]
```

For two sites, both sites are absorbing: nothing moves.

The library must also support a mixed initial distribution. For example,
`[0.25, 0.5, 0.25]` means the walker starts at those three sites with the stated probabilities.

Useful mathematical checks:

- Total probability is conserved.
- Probabilities remain nonnegative.
- Probability at either absorbing endpoint never decreases.
- The expected position, `sum(i * probability[i])`, is conserved.
- Starting at site s, the eventual probabilities of absorption at the left and right endpoints are respectively:

  ```text
  left  = 1 − s / (N−1)
  right = s / (N−1)
  ```

These last two expressions require real-number division.

## Required files and interface

Implement:

- `04/src/walk.cpp`
- `04/src/main.cpp`

Use the supplied `04/include/walk.hpp`, which declares:

```cpp
std::vector<double> walk::evolve(
    std::span<const double> initial,
    std::size_t steps);
```

The returned vector owns its storage. The function must not modify the caller's data or retain the span after returning.

## Command-line interface

Executable name: `walk_distribution`

```bash
./build/walk_distribution <sites> <start> <steps>
```

There are exactly three arguments:

| Argument | Allowed values |
|---|---|
| `sites` | Integer from 2 through 101 |
| `start` | Integer from 0 through `sites − 1` |
| `steps` | Integer from 0 through 10000 |

Each argument must contain one or more ASCII digits, and nothing else.

Leading zeros are allowed. Signs, spaces, decimal points, suffixes, and empty arguments are invalid. Values outside the allowed ranges, including excessively large integers, must be rejected safely.

There are no input files and no standard-input protocol. This exercise's input consists entirely of command-line arguments.

## Numbered requirements

1. **Argument count:** require exactly three arguments. Otherwise, write this exact line to stderr and return `1`:

   ```text
   Usage: walk_distribution <sites> <start> <steps>
   ```

2. **Argument values:** with the correct argument count, reject any invalid token or out-of-range value. Write this exact line to stderr and return `1`:

   ```text
   Error: invalid arguments
   ```

   Print only one error line even if multiple arguments are invalid. All argument errors must leave stdout empty.

3. **Initial state:** the CLI creates a vector of `sites` probabilities, with probability `1.0` at `start` and `0.0` everywhere else.

4. **Library validation:** `evolve()` must throw `std::invalid_argument` when:
   - the span contains fewer than 2 or more than 101 elements;
   - `steps` exceeds 10000;
   - any element is negative or not finite;
   - the absolute difference between the sum of the elements and `1.0` exceeds `1e-12`.

   Validation applies even when `steps == 0`. The exception message is not specified. The library must not print diagnostics.

5. **Zero steps and ownership:** for valid input and zero steps, return an independent copy with exactly the original values. Do not renormalize an accepted distribution. Only the elements inside the supplied span belong to the input.

6. **Evolution:** apply the mathematical model for exactly `steps` simultaneous transitions. Use `double` internally. Return one probability per input site, in ascending site-index order.

7. **Resource use:** use O(N) working storage, independent of the number of steps, and no worse than O(N × steps) running time. Do not enumerate paths or sample random walkers in the production implementation.

8. **Numerical behavior:** preserve probability, nonnegativity, absorption, symmetry where applicable, and expected position within floating-point tolerances. Short analytic cases are checked with absolute tolerance `1e-12`; long-run probability checks use `1e-10`, and the 101-site expected-position check uses `1e-8`. These allow floating-point accumulation error while still detecting incorrect transitions. Do not round intermediate states.

9. **Successful output:** print exactly one line per site:

   ```text
   INDEX PROBABILITY
   ```

   Use:
   - the decimal integer index without leading zeros;
   - exactly one ASCII space;
   - fixed-point probability with exactly six digits after the decimal point;
   - `.` as the decimal separator;
   - no header, indentation, extra spaces, or blank lines.

   Format using the classic locale, `std::fixed`, and `std::setprecision(6)`. Zero must appear as `0.000000`.

10. **Streams and exit codes:** a successful run returns `0` and produces empty stderr. Every printed line, including the final one and all error messages, ends with a newline. An empty stream contains zero bytes.

## Example

```bash
./build/walk_distribution 5 2 4
```

Exact stdout:

```text
0 0.375000
1 0.000000
2 0.250000
3 0.000000
4 0.375000
```

There is a newline after the last line. Stderr is empty.

## Exit codes

| Code | Meaning |
|---:|---|
| `0` | Simulation completed successfully |
| `1` | Invalid argument count, syntax, or range |

Allocation failures and other system-resource failures are outside this exercise's contract.

## Setup, build, and run

Copy the supplied header, CMake files, unit tests, and fixture writer into `04/`.
Add the supplied root CMake and README entries.

The fixture writer contains literal expected data, not a solution. It writes the named files under `04/test/data/`, including their exact trailing newlines and zero-byte outputs.

From the repository root:

```bash
cmake -P 04/test/write_fixtures.cmake
```

Implement the two production source files, then build:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DCPP_WEEKLY_WARNINGS_AS_ERRORS=ON
cmake --build build
./build/walk_distribution 5 2 4
```

Run the fixture writer before configuring tests. Commit the generated fixtures with the exercise. Running it again overwrites those named expected-output files, so do not rerun it over intentional fixture edits.

Catch2 is already provided by the repository's root CMake configuration.

## Testing

```bash
ctest --test-dir build -R "^04[.]" --output-on-failure
ctest --test-dir build -R "^04[.]" -L unit --output-on-failure
ctest --test-dir build -R "^04[.]" -L e2e --output-on-failure
./build/04/test/walk_unit_tests "[invariants]"
```

These commands follow the repository's single-configuration build layout.
For a multi-configuration generator, build with `--config Debug`, test with
`-C Debug`, and use the executables in the corresponding `Debug` directories.

Expected discovery: 12 unit tests and 24 end-to-end tests.

## End-to-end cases

Every invocation below is run from the repository root using this prefix:

```text
./build/walk_distribution
```

Append the exact arguments in the table. Quotation marks shown for `" 5"` are shell syntax: that argument begins with one space.

For each case named `NAME`:
- stdout is exactly `test/data/NAME.expected`;
- if stderr is nonempty, it is exactly `test/data/NAME.expected_err`;
- for successful cases, stderr must be empty and `NAME.expected_err` must be omitted.

The fixture writer provides the complete bytes for every expected file.

| Case | Arguments | Exit | Stderr |
|---|---|---:|---|
| normal | `5 2 4` | 0 | empty |
| one_step | `5 2 1` | 0 | empty |
| zero_steps | `5 3 0` | 0 | empty |
| left | `5 0 10` | 0 | empty |
| right | `5 4 10` | 0 | empty |
| two_sites | `2 1 10000` | 0 | empty |
| asymmetric | `4 1 3` | 0 | empty |
| long_run | `3 1 10000` | 0 | empty |
| leading_zero | `005 002 004` | 0 | empty |
| no_args | none | 1 | usage line |
| too_few | `5 2` | 1 | usage line |
| extra | `5 2 4 extra` | 1 | usage line |
| text | `five 2 4` | 1 | invalid-arguments line |
| suffix | `5 2x 4` | 1 | invalid-arguments line |
| decimal | `5 2 4.0` | 1 | invalid-arguments line |
| negative | `5 -1 4` | 1 | invalid-arguments line |
| plus | `+5 2 4` | 1 | invalid-arguments line |
| whitespace | `" 5" 2 4` | 1 | invalid-arguments line |
| overflow | `5 2 9999999999999999999999999999999999999999` | 1 | invalid-arguments line |
| zero_sites | `0 0 0` | 1 | invalid-arguments line |
| one_site | `1 0 0` | 1 | invalid-arguments line |
| too_wide | `102 0 0` | 1 | invalid-arguments line |
| bad_start | `5 5 4` | 1 | invalid-arguments line |
| too_long | `5 2 10001` | 1 | invalid-arguments line |

All error cases have zero-byte stdout files. No `.csv`, `.tasks`, or other input files are needed.

## Requirement-to-test coverage

| Requirement | Tests or verification |
|---|---|
| 1: argument count | no_args, too_few, extra |
| 2: token syntax and ranges | text through too_long; leading_zero confirms accepted syntax |
| 3: CLI initial state | zero_steps, left, right, one_step |
| 4: library validation | validation also applies at zero steps; small normalization error is accepted without renormalizing |
| 5: zero steps, span boundaries, ownership | zero steps returns an independent copy of the selected span; evolution does not modify caller storage |
| 6: simultaneous transitions | one step is simultaneous; mixture combines contributions; asymmetric start reaches unequal boundaries |
| 6: absorbing endpoints | four steps retain absorbed mass; absorbing endpoints and two-site domain stay fixed |
| 7: resource use | wide-domain test exercises maximum sizes; complexity also requires source review |
| 8: mathematical properties | wide domain conserves mass mean and symmetry; successive steps compose and absorption never decreases; long-run absorption matches analytic hitting probabilities |
| 9–10: formatting, streams, exit codes | all 24 end-to-end cases, with exact comparisons |

The tests cover specified behaviors and important boundary classes, not every conceivable input.

## Hints

- A span does not allocate storage. Keep the returned vector independent of the caller.
- Think about which time level each probability belongs to before updating it.
- Absorbed probability remains part of the distribution.
- A symmetric start is useful, but asymmetric cases catch errors symmetry can conceal.
- Integer argument conversion must check that the entire token was consumed.

## Common pitfalls

- Updating a state in place and accidentally moving probability multiple times in one step.
- Losing, reflecting, or moving probability already at an endpoint.
- Forgetting to clear temporary numerical storage between steps.
- Treating two sites as though they contain an interior site.
- Returning a reference or view into temporary storage.
- Silently normalizing invalid inputs instead of rejecting them.
- Rounding before the simulation finishes.
- Adding or omitting output newlines relative to the expected files.

## Validation of the supplied materials

Prepared against main commit
`5905d8751d6b401a1c67430b76d7754b0776437b`.

The CMake configuration and Catch2 test source were compiled with warnings
treated as errors using temporary non-solution link stubs. CTest discovery
confirmed 12 unit and 24 end-to-end tests with the correct labels.

Numeric CLI fixtures were independently checked by enumerating short paths
or using absorbing-state analytic results. Generated fixture bytes were
checked for exact newlines and empty outputs.

The tests have not been run against your future implementation. The temporary
stubs are not included in these materials.