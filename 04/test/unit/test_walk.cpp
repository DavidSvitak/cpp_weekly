#include "walk.hpp"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace {

void check_close(std::span<const double> actual,
                 std::span<const double> expected,
                 double tolerance = 1e-12)
{
    REQUIRE(actual.size() == expected.size());

    for (std::size_t i = 0; i < actual.size(); ++i) {
        CAPTURE(i);
        REQUIRE(std::isfinite(actual[i]));
        CHECK(std::abs(actual[i] - expected[i]) <= tolerance);
    }
}

}

TEST_CASE("one step is simultaneous", "[walk]")
{
    const std::array initial{0.0, 0.0, 1.0, 0.0, 0.0};
    const std::array expected{0.0, 0.5, 0.0, 0.5, 0.0};

    check_close(walk::evolve(initial, 1), expected);
}

TEST_CASE("four steps retain absorbed mass", "[walk]")
{
    const std::array initial{0.0, 0.0, 1.0, 0.0, 0.0};
    const std::array expected{0.375, 0.0, 0.25, 0.0, 0.375};

    check_close(walk::evolve(initial, 4), expected);
}

TEST_CASE("asymmetric start reaches unequal boundaries", "[walk]")
{
    const std::array initial{0.0, 1.0, 0.0, 0.0};
    const std::array expected{0.625, 0.0, 0.125, 0.25};

    check_close(walk::evolve(initial, 3), expected);
}

TEST_CASE("mixture combines contributions", "[walk]")
{
    const std::array initial{0.25, 0.5, 0.0, 0.25, 0.0};
    const std::array expected{0.5, 0.0, 0.375, 0.0, 0.125};

    check_close(walk::evolve(initial, 1), expected);
}

TEST_CASE("zero steps returns an independent copy of the selected span",
          "[walk]")
{
    // Sentinels outside the selected span must not be read as probabilities.
    std::array storage{-99.0, 0.25, 0.5, 0.25, -99.0};
    const auto original = storage;

    auto result = walk::evolve(
        std::span<const double>{storage}.subspan(1, 3), 0);

    const std::array expected{0.25, 0.5, 0.25};
    check_close(result, expected);
    REQUIRE(storage == original);

    result[0] = 0.0;
    CHECK(storage == original);
}

TEST_CASE("evolution does not modify caller storage", "[walk]")
{
    std::vector<double> initial{0.0, 1.0, 0.0, 0.0};
    const auto original = initial;

    const auto result = walk::evolve(initial, 5);

    CHECK(initial == original);
    CHECK(result.size() == initial.size());
}

TEST_CASE("absorbing endpoints and two-site domain stay fixed", "[walk]")
{
    const std::array left{1.0, 0.0, 0.0, 0.0};
    const std::array right{0.0, 0.0, 0.0, 1.0};
    const std::array pair{0.25, 0.75};

    check_close(walk::evolve(left, 10000), left);
    check_close(walk::evolve(right, 10000), right);
    check_close(walk::evolve(pair, 10000), pair);
}

TEST_CASE("validation also applies at zero steps", "[walk][validation]")
{
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double inf = std::numeric_limits<double>::infinity();

    const std::vector<std::vector<double>> invalid{
        {},
        {1.0},
        std::vector<double>(102, 0.0),
        {0.0, 0.0},
        {0.4, 0.4},
        {0.6, 0.6},
        {-0.1, 1.1},
        {-1e-15, 1.0},
        {nan, 1.0},
        {inf, 0.0},
        {-inf, 0.0},
        {0.5, 0.5 + 2e-12},
        {0.5, 0.5 - 2e-12}
    };

    for (const auto& input : invalid) {
        CHECK_THROWS_AS(walk::evolve(input, 0), std::invalid_argument);
        CHECK_THROWS_AS(walk::evolve(input, 1), std::invalid_argument);
    }

    const std::array valid{0.5, 0.5};

    CHECK_THROWS_AS(walk::evolve(valid, 10001), std::invalid_argument);
    CHECK_THROWS_AS(
        walk::evolve(valid, std::numeric_limits<std::size_t>::max()),
        std::invalid_argument);
}

TEST_CASE("small normalization error is accepted without renormalizing",
          "[walk][validation]")
{
    for (double delta : {-5e-13, 5e-13}) {
        const std::array input{0.5, 0.5 + delta};

        const auto result = walk::evolve(input, 0);

        REQUIRE(result.size() == input.size());
        CHECK(result[0] == input[0]);
        CHECK(result[1] == input[1]);
    }
}

TEST_CASE("wide domain conserves mass mean and symmetry",
          "[walk][invariants]")
{
    std::vector<double> initial(101, 0.0);
    initial[50] = 1.0;

    const auto result = walk::evolve(initial, 10000);

    REQUIRE(result.size() == 101);

    double mean = 0.0;
    for (std::size_t i = 0; i < result.size(); ++i) {
        REQUIRE(std::isfinite(result[i]));
        CHECK(result[i] >= 0.0);
        CHECK(result[i] <= 1.0 + 1e-10);
        CHECK(std::abs(result[i] - result[100 - i]) <= 1e-10);

        mean += static_cast<double>(i) * result[i];
    }

    CHECK(std::abs(
        std::accumulate(result.begin(), result.end(), 0.0) - 1.0)
        <= 1e-10);
    CHECK(std::abs(mean - 50.0) <= 1e-8);
}

TEST_CASE("successive steps compose and absorption never decreases",
          "[walk][invariants]")
{
    std::vector<double> initial(9, 0.0);
    initial[2] = 1.0;

    const auto middle = walk::evolve(initial, 7);

    check_close(
        walk::evolve(middle, 13),
        walk::evolve(initial, 20));

    auto current = initial;
    for (int step = 0; step < 30; ++step) {
        const auto next = walk::evolve(current, 1);

        REQUIRE(next.size() == current.size());
        CHECK(next.front() >= current.front());
        CHECK(next.back() >= current.back());

        current = next;
    }
}

TEST_CASE("long-run absorption matches analytic hitting probabilities",
          "[walk][invariants]")
{
    const std::array initial{0.0, 1.0, 0.0, 0.0, 0.0};
    const std::array expected{0.75, 0.0, 0.0, 0.0, 0.25};

    check_close(walk::evolve(initial, 10000), expected, 1e-10);
}