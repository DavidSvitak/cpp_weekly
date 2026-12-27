#include "sample_buffer.hpp"
#include <catch2/catch_test_macros.hpp>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>
#include <iostream>
#include <sstream>
using samples::SampleBuffer;
static_assert(!std::is_copy_constructible_v<SampleBuffer>);
static_assert(!std::is_copy_assignable_v<SampleBuffer>);
static_assert(std::is_nothrow_move_constructible_v<SampleBuffer>);
static_assert(std::is_nothrow_move_assignable_v<SampleBuffer>);
static_assert(std::is_same_v<decltype(std::declval<SampleBuffer&>().at(0)), int&>);
static_assert(std::is_same_v<decltype(std::declval<const SampleBuffer&>().at(0)), const int&>);
static_assert(std::is_same_v<decltype(std::declval<const SampleBuffer&>().data()), const int*>);
static_assert(noexcept(std::declval<const SampleBuffer&>().size()));
static_assert(noexcept(std::declval<SampleBuffer&>().data()));
static_assert(noexcept(std::declval<const SampleBuffer&>().data()));
TEST_CASE("empty buffers have a canonical state", "[buffer]") {
    SampleBuffer a;
    SampleBuffer b(0);
    for (const auto* x : {&a, &b}) {
        CHECK(x->size() == 0);
        CHECK(x->data() == nullptr);
        CHECK_THROWS_AS(x->at(0), std::out_of_range);
    }
    CHECK_THROWS_AS(a.at(0), std::out_of_range);
    auto c = a.clone();
    CHECK(c.size() == 0);
    CHECK(c.data() == nullptr);
}
TEST_CASE("all permitted sizes are zero initialized and contiguous", "[buffer]") {
    for (std::size_t n = 1; n <= 1024; ++n) {
        SampleBuffer b(n);
        REQUIRE(b.size() == n);
        REQUIRE(b.data() != nullptr);
        for (std::size_t i = 0; i < n; ++i) {
            REQUIRE(b.at(i) == 0);
            REQUIRE(&b.at(i) == b.data() + i);
        }
    }
}
TEST_CASE("mutable and const access refer to the same storage", "[buffer]") {
    SampleBuffer b(3);
    b.at(0) = std::numeric_limits<int>::min();
    b.data()[1] = -7;
    b.at(2) = std::numeric_limits<int>::max();
    const auto& c = b;
    CHECK(c.at(0) == std::numeric_limits<int>::min());
    CHECK(c.at(1) == -7);
    CHECK(c.at(2) == std::numeric_limits<int>::max());
    CHECK(c.data() == b.data());
    CHECK(&c.at(2) == b.data() + 2);
}
TEST_CASE("oversized allocations are rejected", "[buffer][validation]") {
    CHECK_THROWS_AS(SampleBuffer(1025), std::invalid_argument);
    CHECK_THROWS_AS(SampleBuffer(std::numeric_limits<std::size_t>::max()), std::invalid_argument);
}
TEST_CASE("bounds checks preserve buffer state", "[buffer][validation]") {
    for (std::size_t n : {std::size_t{1}, std::size_t{1024}}) {
        SampleBuffer b(n); b.at(n-1) = 42;
        auto* address = b.data(); const auto& c = b;
        for (auto i : {n, n+1, std::numeric_limits<std::size_t>::max()}) {
            CHECK_THROWS_AS(b.at(i), std::out_of_range);
            CHECK_THROWS_AS(c.at(i), std::out_of_range);
        }
        CHECK(b.data() == address); CHECK(b.size() == n); CHECK(b.at(n-1) == 42);
    }
}
TEST_CASE("clone is independent and survives its source", "[buffer]") {
    SampleBuffer copy;
    {
        SampleBuffer source(1024);
        for (std::size_t i=0; i<source.size(); ++i) source.at(i)=static_cast<int>(i%7)-3;
        copy = source.clone();
        REQUIRE(copy.data() != source.data());
        REQUIRE(copy.size() == source.size());
        copy.at(0)=99; CHECK(source.at(0)==-3);
        source.at(1023)=99; CHECK(copy.at(1023)==-2);
    }
    CHECK(copy.at(0)==99);
    for (std::size_t i=1; i<copy.size(); ++i) CHECK(copy.at(i)==static_cast<int>(i%7)-3);
}
TEST_CASE("move construction transfers the allocation", "[buffer][move]") {
    SampleBuffer source(3); source.at(1)=17; auto* ptr=source.data();
    SampleBuffer target(std::move(source));
    CHECK(target.data()==ptr); CHECK(target.size()==3); CHECK(target.at(1)==17);
    CHECK(source.data()==nullptr); CHECK(source.size()==0);
    CHECK_THROWS_AS(source.at(0), std::out_of_range);
    auto empty=source.clone(); CHECK(empty.data()==nullptr);
    source=SampleBuffer(1); source.at(0)=8;
    CHECK(target.at(1)==17); CHECK(source.at(0)==8);
}
TEST_CASE("move assignment replaces owned storage and returns this", "[buffer][move]") {
    SampleBuffer target(9);
    {
        SampleBuffer source(2); source.at(0)=4; source.at(1)=5;
        auto* ptr=source.data();
        CHECK(&(target=std::move(source))==&target);
        CHECK(target.data()==ptr); CHECK(target.size()==2);
        CHECK(source.size()==0); CHECK(source.data()==nullptr);
    }
    CHECK(target.at(0)==4); CHECK(target.at(1)==5);
}
TEST_CASE("empty and nonempty move combinations", "[buffer][move]") {
    SampleBuffer a(2), b;
    a=std::move(b);
    CHECK(a.size()==0); CHECK(a.data()==nullptr); CHECK(b.data()==nullptr);
    SampleBuffer c(std::move(a)); CHECK(c.data()==nullptr); CHECK(a.size()==0);
    b=std::move(c); CHECK(b.size()==0); CHECK(c.size()==0);
    c=SampleBuffer(1); c.at(0)=6;
    a=std::move(c); CHECK(a.at(0)==6); CHECK(c.size()==0); CHECK(c.data()==nullptr);
}
TEST_CASE("self move leaves both empty and nonempty buffers unchanged", "[buffer][move]") {
    for (std::size_t n : {std::size_t{0},std::size_t{4}}) {
        SampleBuffer b(n); if(n) b.at(3)=19;
        auto* ptr=b.data(); auto* alias=&b;
        CHECK(&(b=std::move(*alias))==&b);
        CHECK(b.size()==n); CHECK(b.data()==ptr);
        if(n) CHECK(b.at(3)==19);
    }
}
TEST_CASE("container relocation preserves ownership and values", "[buffer][move]") {
    std::vector<SampleBuffer> items;
    std::vector<int*> addresses;
    for (int i=0; i<128; ++i) {
        SampleBuffer b(1); b.at(0)=i-64; addresses.push_back(b.data());
        items.push_back(std::move(b));
        REQUIRE(b.size()==0); REQUIRE(b.data()==nullptr);
    }
    for(std::size_t i=0; i<items.size(); ++i) {
        CHECK(items[i].data()==addresses[i]); CHECK(items[i].at(0)==static_cast<int>(i)-64);
    }
}
TEST_CASE("singleton clone preserves its sole value", "[buffer]") {
    SampleBuffer b(1); b.at(0)=-99;
    auto c=b.clone(); REQUIRE(c.size()==1); REQUIRE(c.data()!=b.data());
    CHECK(c.at(0)==-99); c.at(0)=0; CHECK(b.at(0)==-99);
}

TEST_CASE("library operations and exceptions produce no diagnostics", "[buffer]") {
    std::ostringstream out, err;
    struct Redirect {
        std::streambuf* previous_out;
        std::streambuf* previous_err;
        Redirect(std::ostream& a, std::ostream& b)
            : previous_out(std::cout.rdbuf(a.rdbuf())), previous_err(std::cerr.rdbuf(b.rdbuf())) {}
        ~Redirect() { std::cout.rdbuf(previous_out); std::cerr.rdbuf(previous_err); }
    };
    {
        Redirect capture(out, err);
        SampleBuffer a(2);
        a.at(0)=3;
        auto b=a.clone();
        SampleBuffer c(std::move(b));
        a=std::move(c);
        try { (void)a.at(2); } catch (const std::out_of_range&) {}
        try { SampleBuffer invalid(1025); } catch (const std::invalid_argument&) {}
    }
    CHECK(out.str().empty());
    CHECK(err.str().empty());
}
