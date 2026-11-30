//
// libsemigroups - C++ library for semigroups and monoids
// Copyright (C) 2020-2026 James D. Mitchell
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>.
//

#include <algorithm>  // for find, is_sorted, sort
#include <cstddef>    // for size_t
#include <iterator>   // for distance
#include <utility>    // for swap
#include <vector>     // for vector

#include "test-main.hpp"  // for LIBSEMIGROUPS_TEST_CASE

#include "libsemigroups/exception.hpp"
#include "libsemigroups/order.hpp"          // for number_of_words
#include "libsemigroups/ranges.hpp"         // for equals
#include "libsemigroups/to-word.hpp"        // for ToWord
#include "libsemigroups/types.hpp"          // for word_type
#include "libsemigroups/word-range.hpp"     // for number_of_words
#include "libsemigroups/words-helpers.hpp"  // for number_of_words

#include "libsemigroups/detail/report.hpp"          // for ReportGuard
#include "libsemigroups/detail/word-iterators.hpp"  // for const_wilo_iterator

// We test the deprecated v3 ToWord rather than v4::ToWord to ensure that the
// tests run as are (i.e. we didn't introduce breaking changes), and so we
// suppress the warnings about using deprecated things.
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"

namespace libsemigroups {
  using std::literals::operator""s;
  using namespace literals;
  using namespace rx;

  LIBSEMIGROUPS_TEST_CASE("number_of_words", "000", "", "[quick]") {
    REQUIRE(39 == number_of_words(3, 1, 4));
    REQUIRE(29'524 == number_of_words(3, 0, 10));
    REQUIRE(32 == number_of_words(2, 5, 6));
    REQUIRE(797'161 == number_of_words(3, 0, 13));
    REQUIRE(number_of_words(2, 4, 1) == 0);
    REQUIRE(number_of_words(2, 4, 4) == 0);
    REQUIRE(number_of_words(2, 4, 2) == 0);
    REQUIRE(3 == number_of_words(1, 1, 4));
  }

  LIBSEMIGROUPS_TEST_CASE("ToWord", "001", "", "[quick]") {
    {
      ToWord toword("BCA");
      REQUIRE(!toword.empty());
      REQUIRE(toword("BCABACB") == 0120210_w);
      REQUIRE(toword("B") == 0_w);
      REQUIRE(toword("C") == 1_w);
      REQUIRE(toword("A") == 2_w);

      REQUIRE_THROWS_AS(toword.init("aa"), LibsemigroupsException);
      REQUIRE_THROWS_AS(toword.init("XX"), LibsemigroupsException);
      REQUIRE_THROWS_AS(toword.init(std::string(256, 'a')),
                        LibsemigroupsException);

      REQUIRE(toword("BCABACB") == 0120210_w);
      REQUIRE(toword("B") == 0_w);
      REQUIRE(toword("C") == 1_w);
      REQUIRE(toword("A") == 2_w);
      REQUIRE_THROWS_AS(toword("z"), LibsemigroupsException);
    }
    {
      ToWord toword("bac");
      REQUIRE(toword("bac") == 012_w);
      REQUIRE(toword("bababbbcbcbaac") == 01010002020112_w);
      ToString tostring("bac");
      REQUIRE(tostring(toword("bababbbcbcbaac")) == "bababbbcbcbaac");
      REQUIRE(toword(tostring(01010002020112_w)) == 01010002020112_w);
    }
    std::string output;
    ToString    tostring("bac");
    tostring(output, 012101_w);
    REQUIRE(output == "bacaba");
  }

  LIBSEMIGROUPS_TEST_CASE("operator\"\" _w",
                          "002",
                          "literal",
                          "[quick][WordRange]") {
    REQUIRE(0120210_w == word_type({0, 1, 2, 0, 2, 1, 0}));
    REQUIRE(0_w == word_type({0}));
    REQUIRE(1_w == word_type({1}));
    REQUIRE(2_w == word_type({2}));
    // Require ""s to avoid interpretation as bad octal.
    REQUIRE("08"_w == word_type({0, 8}));

    // The other mode of behaviour
    REQUIRE("ab"_w == word_type({0, 1}));
    REQUIRE("zz"_w == word_type({25, 25}));
    REQUIRE_THROWS_AS("\n"_w, LibsemigroupsException);
    REQUIRE_THROWS_AS("0a"_w, LibsemigroupsException);
    REQUIRE_THROWS_AS("a0"_w, LibsemigroupsException);
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "003",
                          "n: 2, min; 1, max: 4",
                          "[wislo][quick]") {
    word_type first = 0_w;
    word_type last  = 0000_w;
    auto      w
        = std::vector(cbegin_wislo(2, first, last), cend_wislo(2, first, last));
    REQUIRE(w
            == std::vector({0_w,
                            1_w,
                            00_w,
                            01_w,
                            10_w,
                            11_w,
                            000_w,
                            001_w,
                            010_w,
                            011_w,
                            100_w,
                            101_w,
                            110_w,
                            111_w}));
    REQUIRE(w.size() == 14);
    REQUIRE(std::is_sorted(w.cbegin(), w.cend(), LenLexCmp()));

    v4::WordRange words;
    words.first(first).last(last);
    REQUIRE(words.count() == 0);
    words.order(LenLexCmp(Alphabet<word_type>(2)));
    REQUIRE(words.count() == 14);
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "004",
                          "corner cases",
                          "[wislo][quick]") {
    word_type first = 0000_w;
    word_type last  = 00000_w;
    auto      w1
        = std::vector(cbegin_wislo(2, last, first), cend_wislo(2, last, first));
    REQUIRE(w1.empty());
    auto w2
        = std::vector(cbegin_wislo(2, last, last), cend_wislo(2, last, last));
    REQUIRE(w2.empty());

    auto w3 = std::vector(cbegin_wislo(2, last, word_type(6, 0)),
                          cend_wislo(2, last, word_type(6, 0)));
    REQUIRE(w3.size() == number_of_words(2, 5, 6));
    REQUIRE(w3.size() == 32);
    REQUIRE(
        w3 == std::vector({00000_w, 00001_w, 00010_w, 00011_w, 00100_w, 00101_w,
                           00110_w, 00111_w, 01000_w, 01001_w, 01010_w, 01011_w,
                           01100_w, 01101_w, 01110_w, 01111_w, 10000_w, 10001_w,
                           10010_w, 10011_w, 10100_w, 10101_w, 10110_w, 10111_w,
                           11000_w, 11001_w, 11010_w, 11011_w, 11100_w, 11101_w,
                           11110_w, 11111_w}));
    REQUIRE(std::is_sorted(w3.cbegin(), w3.cend(), LenLexCmp()));
    REQUIRE(std::is_sorted(w3.cbegin(), w3.cend(), LexCmp()));
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "005",
                          "n: 3, min; 0, max: 10",
                          "[wislo][quick]") {
    word_type first = {};
    word_type last(10, 0);
    auto      w
        = std::vector(cbegin_wislo(3, first, last), cend_wislo(3, first, last));
    REQUIRE(w.size() == number_of_words(3, 0, 10));
    REQUIRE(w.size() == 29524);
    REQUIRE(std::is_sorted(w.cbegin(), w.cend(), LenLexCmp()));
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "006",
                          "n: 3, min; 0, max: 13",
                          "[wislo][quick][no-valgrind]") {
    word_type              first = {};
    word_type              last(13, 0);
    std::vector<word_type> w;
    w.reserve(number_of_words(3, 0, 13));
    w.insert(w.end(), cbegin_wislo(3, first, last), cend_wislo(3, first, last));
    REQUIRE(w.size() == number_of_words(3, 0, 13));
    REQUIRE(w.size() == 797161);
    REQUIRE(std::is_sorted(w.cbegin(), w.cend(), LenLexCmp()));
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "007",
                          "lex + sort",
                          "[wislo][standard][no-coverage]") {
    word_type first = {};
    word_type last(13, 2);
    auto      w = std::vector(cbegin_wilo(3, 13, first, last),
                         cend_wilo(3, 13, first, last));
    std::sort(w.begin(), w.end(), LenLexCmp());
    REQUIRE(w.size() == number_of_words(3, 0, 13));
    REQUIRE(w.size() == 797161);
    REQUIRE(std::is_sorted(w.cbegin(), w.cend(), LenLexCmp()));
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "008",
                          "code coverage",
                          "[wislo][quick]") {
    word_type first = 000_w;
    word_type last  = 0000_w;

    detail::const_wislo_iterator it;
    it = cbegin_wislo(2, first, last);
    REQUIRE(*it == 000_w);
    REQUIRE(it->size() == 3);
    REQUIRE(*it++ == 000_w);
    REQUIRE(*it == 001_w);

    auto it2 = it;
    REQUIRE(it == it2);
    it++;
    REQUIRE(it2 != it);
    REQUIRE(*it == 010_w);
    REQUIRE(*it2 == 001_w);

    swap(it, it2);
    REQUIRE(it2 != it);
    REQUIRE(*it2 == word_type(010_w));
    REQUIRE(*it == word_type(001_w));

    std::swap(it, it2);
    REQUIRE(it2 != it);
    REQUIRE(*it == word_type(010_w));
    REQUIRE(*it2 == word_type(001_w));
    it2++;
    REQUIRE(it == it2);
    REQUIRE(it++ == it2++);
    REQUIRE(it == it2);
    REQUIRE(++it == ++it2);

    detail::const_wislo_iterator it3(cbegin_wislo(2, first, last));
    it3 = cbegin_wislo(2, first, last);
    REQUIRE(*it3 == word_type(000_w));
    REQUIRE(it->size() == 3);
    REQUIRE(*it3++ == word_type(000_w));
    REQUIRE(*it3 == word_type(001_w));
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange", "009", "corner cases", "[wilo][quick]") {
    word_type const u = 0000_w;
    word_type const v = 1111_w;
    auto w1 = std::vector(cbegin_wilo(2, 1, v, u), cend_wilo(2, 1, v, u));
    REQUIRE(w1.empty());
    auto w2 = std::vector(cbegin_wilo(2, 1, u, u), cend_wilo(2, 1, u, u));
    REQUIRE(w2.empty());
    auto w3
        = std::vector(cbegin_wilo(2, 2, {}, 11_w), cend_wilo(2, 2, {}, 11_w));
    REQUIRE(w3.size() == 3);
    REQUIRE(w3 == std::vector({{}, 0_w, 1_w}));
    REQUIRE(word_type(0, 0) == word_type());
    auto w4
        = std::vector(cbegin_wilo(2, 1, {}, 11_w), cend_wilo(2, 1, {}, 11_w));
    REQUIRE(w4 == std::vector<word_type>({{}}));
    w4 = std::vector(cbegin_wilo(2, 1, {}, 0_w), cend_wilo(2, 1, {}, 0_w));
    REQUIRE(w4 == std::vector<word_type>({{}}));
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "010",
                          "letters: 2, min: 1, max: 4",
                          "[wilo][quick]") {
    auto w = std::vector(cbegin_wilo(2, 4, 0_w, 1111_w),
                         cend_wilo(2, 4, 0_w, 1111_w));
    REQUIRE(w
            == std::vector({0_w,
                            00_w,
                            000_w,
                            001_w,
                            01_w,
                            010_w,
                            011_w,
                            1_w,
                            10_w,
                            100_w,
                            101_w,
                            11_w,
                            110_w,
                            111_w}));
    REQUIRE(w.size() == 14);
    REQUIRE(std::is_sorted(w.cbegin(), w.cend(), LexCmp()));
    REQUIRE(std::is_sorted(cbegin_wilo(2, 4, 0_w, 1111_w),
                           cend_wilo(2, 4, 0_w, 1111_w),
                           LexCmp()));
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "011",
                          "letters: 2, min: 1, max: 4",
                          "[wilo][quick]") {
    word_type first = 0_w;
    word_type last  = 2222_w;
    auto      w     = std::vector(cbegin_wilo(3, 4, first, last),
                         cend_wilo(3, 4, first, last));
    REQUIRE(w.size() == 39);
    REQUIRE(w.size() == number_of_words(3, 1, 4));
    REQUIRE(w == std::vector({0_w,   00_w,  000_w, 001_w, 002_w, 01_w,  010_w,
                              011_w, 012_w, 02_w,  020_w, 021_w, 022_w, 1_w,
                              10_w,  100_w, 101_w, 102_w, 11_w,  110_w, 111_w,
                              112_w, 12_w,  120_w, 121_w, 122_w, 2_w,   20_w,
                              200_w, 201_w, 202_w, 21_w,  210_w, 211_w, 212_w,
                              22_w,  220_w, 221_w, 222_w}));
    REQUIRE(std::is_sorted(w.cbegin(), w.cend(), LexCmp()));
    REQUIRE(std::is_sorted(cbegin_wilo(3, 4, first, last),
                           cend_wilo(3, 4, first, last),
                           LexCmp()));
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "012",
                          "letters: 3, min: 0, max: 10",
                          "[wilo][quick][no-valgrind]") {
    word_type first = {};
    word_type last(10, 2);
    auto      w = std::vector(cbegin_wilo(3, 10, first, last),
                         cend_wilo(3, 10, first, last));
    REQUIRE(w.size() == number_of_words(3, 0, 10));
    REQUIRE(w.size() == 29524);
    REQUIRE(std::is_sorted(w.cbegin(), w.cend(), LexCmp()));
    REQUIRE(std::is_sorted(cbegin_wilo(3, 10, first, last),
                           cend_wilo(3, 10, first, last),
                           LexCmp()));
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "013",
                          "letters: 3, min: 0, max: 13",
                          "[wilo][quick][no-valgrind]") {
    word_type first = {};
    word_type last(13, 2);

    std::vector w(cbegin_wilo(3, 13, first, last),
                  cend_wilo(3, 13, first, last));
    REQUIRE(w.size() == 797161);
    REQUIRE(w.size() == number_of_words(3, 0, 13));
    REQUIRE(std::is_sorted(w.cbegin(), w.cend(), LexCmp()));
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "014",
                          "forward iterator requirements",
                          "[wilo][quick][no-valgrind]") {
    word_type first = {};
    word_type last(4, 1);
    auto      it = cbegin_wilo(2, 4, first, last);
    REQUIRE(*it == word_type());
    ++it;
    REQUIRE(*it == 0_w);

    first = {0};
    last  = word_type(13, 2);
    std::vector<word_type> w;
    w.reserve(number_of_words(3, 1, 13));
    w.insert(w.end(),
             cbegin_wilo(3, 13, first, last),
             cend_wilo(3, 13, first, last));
    REQUIRE(w.size() == number_of_words(3, 1, 13));
    REQUIRE(std::is_sorted(w.cbegin(), w.cend(), LexCmp()));
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "015",
                          "more corner cases",
                          "[wilo][quick]") {
    word_type first = {};
    word_type last(10, 0);
    auto      w = std::vector(cbegin_wilo(1, 10, first, last),
                         cend_wilo(1, 10, first, last));
    REQUIRE(w.size() == 10);
    REQUIRE(w
            == std::vector({{},
                            0_w,
                            00_w,
                            000_w,
                            0000_w,
                            00000_w,
                            000000_w,
                            0000000_w,
                            00000000_w,
                            000000000_w}));
    REQUIRE_EXCEPTION_MSG(
        std::ignore = cbegin_wilo(0, 0, first, last),
        "invalid letter 0, there are no letters in the alphabet");

    first = 00_w;
    last  = 0000_w;
    w     = std::vector(cbegin_wilo(1, 4, first, last),
                    cend_wilo(1, 4, first, last));
    REQUIRE(w == std::vector({00_w, 000_w}));

    w = std::vector(cbegin_wilo(1, 1, first, last),
                    cend_wilo(1, 1, first, last));
    REQUIRE(w == std::vector<word_type>());

    w = std::vector(cbegin_wilo(1, 5, {0}, {000000_w}),
                    cend_wilo(1, 5, {0}, {000000_w}));
    REQUIRE(w == std::vector({0_w, 00_w, 000_w, 0000_w}));
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "016",
                          "starting at a given word 1",
                          "[wilo][quick]") {
    word_type first = {0, 1, 2, 3};
    word_type last(6, 3);
    auto      result   = std::vector(cbegin_wilo(4, 5, first, last),
                              cend_wilo(4, 5, first, last));
    auto      expected = std::vector(std::find(cbegin_wilo(4, 5, {}, last),
                                          cend_wilo(4, 5, {}, last),
                                          first),
                                cend_wilo(4, 5, {}, last));

    REQUIRE(result.size() == expected.size());
    REQUIRE(result.size() == 303);
    REQUIRE(result == expected);
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "017",
                          "starting at a given word 2",
                          "[wilo][quick]") {
    word_type first  = {0, 1};
    word_type last   = {1, 1, 1};
    auto      result = std::vector(cbegin_wilo(2, 3, first, last),
                              cend_wilo(2, 3, first, last));
    REQUIRE(result == std::vector({01_w, 1_w, 10_w, 11_w}));
    REQUIRE(result.size() == 4);
    result = std::vector(cbegin_wilo(2, 1, first, last),
                         cend_wilo(2, 1, first, last));
    REQUIRE(result.empty());
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "018",
                          "code coverage",
                          "[wilo][quick]") {
    word_type first = 000_w;
    word_type last  = 1111_w;

    detail::const_wilo_iterator it;
    it = cbegin_wilo(2, 5, first, last);
    REQUIRE(*it == word_type(000_w));
    REQUIRE(it->size() == 3);
    REQUIRE(*it++ == word_type(000_w));
    REQUIRE(*it == word_type(0000_w));

    auto it2 = it;
    REQUIRE(it == it2);
    it++;
    REQUIRE(it2 != it);
    REQUIRE(*it == word_type(0001_w));
    REQUIRE(*it2 == word_type(0000_w));

    swap(it, it2);
    REQUIRE(it2 != it);
    REQUIRE(*it2 == word_type(0001_w));
    REQUIRE(*it == word_type(0000_w));

    std::swap(it, it2);
    REQUIRE(it2 != it);
    REQUIRE(*it == word_type(0001_w));
    REQUIRE(*it2 == word_type(0000_w));
    it2++;
    REQUIRE(it == it2);
    REQUIRE(it++ == it2++);
    REQUIRE(it == it2);
    REQUIRE(++it == ++it2);
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange", "019", "check count", "[words][quick]") {
    using words::pow;
    size_t const m = 27;
    size_t const n = 2;

    v4::WordRange words;
    words.order(LexCmp(Alphabet<word_type>(n)))
        .upper_bound(m + 1)
        .first({0})
        .last(word_type(m + 1, 0));
    REQUIRE(words.get() == 0_w);
    words.next();
    REQUIRE(words.get() == 00_w);

    REQUIRE(std::distance(
                cbegin_wilo(n, m + 1, word_type({0}), word_type(m + 1, 0)),
                cend_wilo(n, m + 1, word_type({0}), word_type(m + 1, 0)))
            == 27);
    REQUIRE(words.upper_bound() == 28);
    REQUIRE(words.first() == 0_w);
    REQUIRE(words.last() == pow(0_w, 28));
    REQUIRE(words.count() == 26);

    v4::WordRange copy;
    copy.         operator=(words);
    REQUIRE(copy.get() == 00_w);
    copy.next();
    REQUIRE(copy.get() == 000_w);
    words.next();

    REQUIRE(equal(words, copy));
    REQUIRE(copy.upper_bound() == 28);
    REQUIRE(copy.first() == 0_w);
    REQUIRE(copy.last() == pow(0_w, 28));
    REQUIRE(copy.count() == 25);

    v4::WordRange move;
    move.         operator=(std::move(words));
    REQUIRE(equal(copy, move));
    REQUIRE(move.upper_bound() == 28);
    REQUIRE(move.first() == 0_w);
    REQUIRE(move.last() == pow(0_w, 28));
    REQUIRE(move.count() == 25);

    auto thing = move | rx::skip_n(10);
    REQUIRE(thing.count() == move.count() - 10);

    v4::WordRange more;
    REQUIRE(more.at_end());
    REQUIRE_NOTHROW(more.next());
    REQUIRE(more.get() == ""_w);
    REQUIRE(more.is_finite);
    REQUIRE(more.is_idempotent);
    REQUIRE(more.size_hint() == 0);
    REQUIRE(more.count() == 0);
    REQUIRE(equal(more, move.init()));

    v4::WordRange swap;
    swap.order(LenLexCmp(Alphabet<word_type>(3)))
        .first("abc"_w)
        .last("abcbcbcbcb"_w);
    std::swap(swap, more);
    REQUIRE(equal(move, swap));
    REQUIRE(swap.upper_bound() == move.upper_bound());
    REQUIRE(swap.first() == move.first());
    REQUIRE(swap.last() == move.last());
    REQUIRE(swap.count() == move.count());
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange<std::string>",
                          "020",
                          "lex | alphabet = a | min = 0 | max = 10",
                          "[lex][quick]") {
    v4::WordRange<std::string> strings;

    strings.order(LexCmp(Alphabet("a"s)))
        .first("")
        .last("aaaaaaaaaa")
        .upper_bound(10);
    REQUIRE((strings | count()) == 10);
    REQUIRE((strings | to_vector())
            == std::vector<std::string>({"",
                                         "a",
                                         "aa",
                                         "aaa",
                                         "aaaa",
                                         "aaaaa",
                                         "aaaaaa",
                                         "aaaaaaa",
                                         "aaaaaaaa",
                                         "aaaaaaaaa"}));
    REQUIRE_THROWS_AS(strings.order(LexCmp(Alphabet<std::string>(""))),
                      LibsemigroupsException);

    strings.upper_bound(4).first("aa");
    REQUIRE((strings | to_vector()) == std::vector<std::string>({"aa", "aaa"}));
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange<std::string>",
                          "021",
                          "lex | corner cases",
                          "[lex][quick]") {
    v4::WordRange<std::string> strings;
    strings.order(LexCmp(Alphabet("ab"s)))
        .first("aaaaaaaaaa")
        .last("")
        .upper_bound(4);

    REQUIRE((strings | count()) == 0);

    strings.first("");
    REQUIRE((strings | count()) == 0);

    strings.first("a").last("bb").upper_bound(2);
    REQUIRE((strings | count()) == 2);
    REQUIRE((strings | to_vector()) == std::vector<std::string>({"a", "b"}));

    strings.upper_bound(1).first("").last("aaaaaaaaaaaa");
    REQUIRE((strings | to_vector()) == std::vector<std::string>({""}));
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange<std::string>",
                          "022",
                          "lex | alphabet = ab | min = 1 | max = 4",
                          "[lex][quick]") {
    v4::WordRange<std::string> strings;
    strings.order(LexCmp(Alphabet("ab"s)))
        .upper_bound(4)
        .first("a")
        .last("bbbbb");

    REQUIRE((strings | count()) == 14);
    REQUIRE((strings | to_vector())
            == std::vector<std::string>({"a",
                                         "aa",
                                         "aaa",
                                         "aab",
                                         "ab",
                                         "aba",
                                         "abb",
                                         "b",
                                         "ba",
                                         "baa",
                                         "bab",
                                         "bb",
                                         "bba",
                                         "bbb"}));

    REQUIRE((strings | ToWord("ab") | to_vector())
            == std::vector({0_w,
                            00_w,
                            000_w,
                            001_w,
                            01_w,
                            010_w,
                            011_w,
                            1_w,
                            10_w,
                            100_w,
                            101_w,
                            11_w,
                            110_w,
                            111_w}));
    REQUIRE(is_sorted(strings, LexCmp()));

    strings.order(LexCmp(Alphabet("ba"s))).first("b").last("aaaaa");
    REQUIRE((strings | count()) == 14);
    REQUIRE((strings | to_vector())
            == std::vector<std::string>({"b",
                                         "bb",
                                         "bbb",
                                         "bba",
                                         "ba",
                                         "bab",
                                         "baa",
                                         "a",
                                         "ab",
                                         "abb",
                                         "aba",
                                         "aa",
                                         "aab",
                                         "aaa"}));
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange<std::string>",
                          "023",
                          "lex | alphabet = abc | min = 0 | max = 13",
                          "[lex][quick][no-valgrind]") {
    v4::WordRange<std::string> strings;
    strings.order(LexCmp(Alphabet("abc"s)))
        .upper_bound(13)
        .first("")
        .last(std::string(13, 'c'));
    REQUIRE(number_of_words(3, 0, 13) == 797'161);
    REQUIRE(strings.count() == number_of_words(3, 0, 13));
    REQUIRE(is_sorted(strings, LexCmp()));
    REQUIRE((strings | count()) == 797'161);
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange<std::string>",
                          "024",
                          "lex | code coverage",
                          "[lex][quick]") {
    auto                       first = "aaa";
    auto                       last  = "bbbb";
    v4::WordRange<std::string> strings;

    strings.order(LexCmp(Alphabet("ab"s)))
        .first(first)
        .last(last)
        .upper_bound(5);

    auto it = begin(strings);
    REQUIRE(*it == "aaa");
    REQUIRE(it->size() == 3);
    REQUIRE(*++it == "aaaa");

    auto it2 = it;
    REQUIRE(*it == *it2);
    ++it;
    REQUIRE(*it2 != *it);
    REQUIRE(*it == "aaab");
    REQUIRE(*it2 == "aaaa");

    REQUIRE(*it2 == "aaaa");
    REQUIRE(*it == "aaab");

    REQUIRE(*it == "aaab");
    REQUIRE(*it2 == "aaaa");
    ++it2;
    REQUIRE(*it == *it2);
    REQUIRE(*(++it) == *(++it2));
    REQUIRE(*it == *it2);
    REQUIRE(*(++it) == *(++it2));
  }

  LIBSEMIGROUPS_TEST_CASE("ToString",
                          "025",
                          "lenlex | alphabet = a | min = 0 | max = 10",
                          "[lenlex][quick]") {
    v4::WordRange words;
    words.order(LenLexCmp(Alphabet<word_type>(1)))
        .first({})
        .last(word_type(10, 0));

    auto w = (words | ToString("a"));
    REQUIRE((w | count()) == 10);
    REQUIRE((w | to_vector())
            == std::vector<std::string>({"",
                                         "a",
                                         "aa",
                                         "aaa",
                                         "aaaa",
                                         "aaaaa",
                                         "aaaaaa",
                                         "aaaaaaa",
                                         "aaaaaaaa",
                                         "aaaaaaaaa"}));

    words.first(word_type(2, 0)).last(word_type(4, 0));
    REQUIRE((words | ToString("b") | to_vector())
            == std::vector<std::string>({"bb", "bbb"}));
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange<std::string>",
                          "026",
                          "lenlex | corner cases",
                          "[lenlex][quick]") {
    v4::WordRange<std::string> strings;
    strings.order(LenLexCmp(Alphabet("ab"s))).last("").first("bbaaab");
    REQUIRE((strings | count()) == 0);

    strings.first("c");
    REQUIRE_THROWS_AS(strings.at_end(), LibsemigroupsException);

    strings.first("");
    strings.last("c");
    REQUIRE_THROWS_AS(strings.at_end(), LibsemigroupsException);

    strings.first("").last("");
    REQUIRE((strings | count()) == 0);

    strings.first("a").last("aa");
    REQUIRE((strings | count()) == 2);
    REQUIRE((strings | to_vector()) == std::vector<std::string>({"a", "b"}));

    strings.first("").last("bbaaab");
    REQUIRE((strings | to_vector())
            == std::vector<std::string>(
                {"",       "a",      "b",      "aa",     "ab",     "ba",
                 "bb",     "aaa",    "aab",    "aba",    "abb",    "baa",
                 "bab",    "bba",    "bbb",    "aaaa",   "aaab",   "aaba",
                 "aabb",   "abaa",   "abab",   "abba",   "abbb",   "baaa",
                 "baab",   "baba",   "babb",   "bbaa",   "bbab",   "bbba",
                 "bbbb",   "aaaaa",  "aaaab",  "aaaba",  "aaabb",  "aabaa",
                 "aabab",  "aabba",  "aabbb",  "abaaa",  "abaab",  "ababa",
                 "ababb",  "abbaa",  "abbab",  "abbba",  "abbbb",  "baaaa",
                 "baaab",  "baaba",  "baabb",  "babaa",  "babab",  "babba",
                 "babbb",  "bbaaa",  "bbaab",  "bbaba",  "bbabb",  "bbbaa",
                 "bbbab",  "bbbba",  "bbbbb",  "aaaaaa", "aaaaab", "aaaaba",
                 "aaaabb", "aaabaa", "aaabab", "aaabba", "aaabbb", "aabaaa",
                 "aabaab", "aababa", "aababb", "aabbaa", "aabbab", "aabbba",
                 "aabbbb", "abaaaa", "abaaab", "abaaba", "abaabb", "ababaa",
                 "ababab", "ababba", "ababbb", "abbaaa", "abbaab", "abbaba",
                 "abbabb", "abbbaa", "abbbab", "abbbba", "abbbbb", "baaaaa",
                 "baaaab", "baaaba", "baaabb", "baabaa", "baabab", "baabba",
                 "baabbb", "babaaa", "babaab", "bababa", "bababb", "babbaa",
                 "babbab", "babbba", "babbbb", "bbaaaa"}));
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange<std::string>",
                          "027",
                          "lenlex | alphabet = ab | min = 1 | max = 4",
                          "[lenlex][quick]") {
    v4::WordRange<std::string> strings;

    strings.order(LenLexCmp(Alphabet("ab"s))).first("a").last("aaaa");
    REQUIRE((strings | to_vector())
            == std::vector<std::string>({"a",
                                         "b",
                                         "aa",
                                         "ab",
                                         "ba",
                                         "bb",
                                         "aaa",
                                         "aab",
                                         "aba",
                                         "abb",
                                         "baa",
                                         "bab",
                                         "bba",
                                         "bbb"}));

    REQUIRE((strings | count()) == 14);
    REQUIRE(is_sorted(strings, LenLexCmp()));

    strings.first("a").last("bbbbb");
    REQUIRE(is_sorted(strings, LenLexCmp()));

    strings.order(LenLexCmp(Alphabet("ba"s))).first("b").last("bbbb");
    REQUIRE((strings | to_vector())
            == std::vector<std::string>({"b",
                                         "a",
                                         "bb",
                                         "ba",
                                         "ab",
                                         "aa",
                                         "bbb",
                                         "bba",
                                         "bab",
                                         "baa",
                                         "abb",
                                         "aba",
                                         "aab",
                                         "aaa"}));
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange<std::string>",
                          "028",
                          "lenlex | alphabet = abc | min = 0 | max = 13",
                          "[lenlex][quick][no-valgrind]") {
    v4::WordRange<std::string> strings;
    strings.order(LenLexCmp(Alphabet("abc"s))).last((std::string(13, 'a')));
    REQUIRE((strings | count()) == number_of_words(3, 0, 13));
    REQUIRE((strings.count()) == number_of_words(3, 0, 13));
    REQUIRE(is_sorted(strings, LenLexCmp()));
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange<std::string>",
                          "029",
                          "lenlex | code coverage",
                          "[lenlex][quick]") {
    auto                       first = "aaa";
    auto                       last  = "bbbb";
    v4::WordRange<std::string> strings;

    strings.order(LenLexCmp(Alphabet("ab"s)))
        .first(first)
        .last(last)
        .upper_bound(5);
    auto it = begin(strings);
    REQUIRE(*it == "aaa");
    REQUIRE(it->size() == 3);
    REQUIRE(*++it == "aab");

    auto it2 = it;
    REQUIRE(*it == *it2);
    ++it;
    REQUIRE(*it == "aba");
    REQUIRE(*it2 == "aab");

    REQUIRE(*it == "aba");
    REQUIRE(*it2 == "aab");

    REQUIRE(*it == "aba");
    REQUIRE(*it2 == "aab");
    ++it2;
    REQUIRE(*it == *it2);
    REQUIRE(*(++it) == *(++it2));
    REQUIRE(*it == *it2);
    REQUIRE(*(++it) == *(++it2));
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange<std::string>",
                          "030",
                          "code coverage",
                          "[words][quick]") {
    using words::pow;

    size_t const m = 27;

    v4::WordRange<std::string> strings;
    strings.order(LexCmp(Alphabet("ab"s)))
        .upper_bound(m + 1)
        .first("a")
        .last(std::string(m + 1, 'a'));
    REQUIRE(strings.get() == "a");
    strings.next();
    REQUIRE(strings.get() == "aa");

    REQUIRE(strings.upper_bound() == 28);
    REQUIRE(strings.first() == "a");
    REQUIRE(strings.last() == pow("a", 28));
    REQUIRE(strings.count() == 26);

    v4::WordRange<std::string> copy;
    copy.                      operator=(strings);
    REQUIRE(copy.get() == "aa");
    copy.next();
    REQUIRE(copy.get() == "aaa");
    strings.next();

    REQUIRE(equal(strings, copy));
    REQUIRE(copy.upper_bound() == 28);
    REQUIRE(copy.first() == "a");
    REQUIRE(copy.last() == pow("a", 28));
    REQUIRE(copy.count() == 25);

    v4::WordRange<std::string> move;
    move.                      operator=(std::move(strings));
    REQUIRE(equal(copy, move));
    REQUIRE(move.upper_bound() == 28);
    REQUIRE(move.first() == "a");
    REQUIRE(move.last() == pow("a", 28));
    REQUIRE(move.count() == 25);

    v4::WordRange<std::string> more;
    REQUIRE(more.at_end());
    REQUIRE_NOTHROW(more.next());
    REQUIRE(more.get() == "");
    REQUIRE(more.is_finite);
    REQUIRE(more.is_idempotent);
    REQUIRE(more.size_hint() == 0);
    REQUIRE(more.count() == 0);
    REQUIRE(equal(more, move.init()));

    v4::WordRange<std::string> move2(std::move(copy));
    REQUIRE(equal(move, move2));
    REQUIRE(move2.upper_bound() == 28);
    REQUIRE(move2.first() == "a");
    REQUIRE(move2.last() == pow("a", 28));
    REQUIRE(move2.count() == 25);

    v4::WordRange<std::string> swap;
    swap.order(LenLexCmp(Alphabet("abc"s))).first("abc").last("abcbcbcbcb");
    std::swap(swap, move2);
    REQUIRE(equal(move, swap));
    REQUIRE(swap.upper_bound() == 28);
    REQUIRE(swap.first() == "a");
    REQUIRE(swap.last() == pow("a", 28));
    REQUIRE(swap.count() == 25);

    for (auto const& s : swap) {
      REQUIRE(s.size() > 0);
    }
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange", "031", "parsing", "[lenlex][quick]") {
    REQUIRE(words::parse("cd(ab)^2ef") == "cdababef");
    REQUIRE(literals::operator""_p("cd(ab)^2ef") == "cdababef");
    REQUIRE("cd(ab)^2ef"_p == "cdababef");
    REQUIRE("cd((ab)^2)^4ef"_p == "cdababababababababef");
    REQUIRE("cd((ab)^2)^4(ef)^2"_p == "cdababababababababefef");
    REQUIRE("a^16"_p == "aaaaaaaaaaaaaaaa");
    REQUIRE("a^16cd^10((ab)^2)^4(ef)^2"_p
            == "aaaaaaaaaaaaaaaacddddddddddababababababababefef");
    REQUIRE("X^3(yx^2)"_p == "XXXyxx");
    REQUIRE("b(aX)^3x"_p == "baXaXaXx");
    REQUIRE("((a)b^2y)^10"_p == "abbyabbyabbyabbyabbyabbyabbyabbyabbyabby");
    REQUIRE("((aba)^2(baa)^2b)^2(aba)^2"_p
            == "abaababaabaababaababaabaababaaba");
    REQUIRE("(a,b)"_p == "ABab");
    REQUIRE("(aB,bA)"_p == "bAaBaBbA");
    REQUIRE("(abbab,babaa)"_p == "BABBAAABABabbabbabaa");
    REQUIRE("(a^2,b^3)^2"_p == "AABBBaabbbAABBBaabbb");
    REQUIRE("((a^2,(ab)^2),b^3)"_p == "((aa,abab),bbb)"_p);
    REQUIRE("((a^2,(ab)^2),b^3)"_p == "(AABABAaaabab,bbb)"_p);
    REQUIRE("((a^2,(ab)^2),b^3)"_p == "BABAAAababaaBBBAABABAaaababbbb");

    REQUIRE("()"_p == "");
    REQUIRE("y^0"_p == "");
    REQUIRE(""_p == "");
    REQUIRE("a"_p == "a");

    // These look a bit weird, but we are treating the comma as the
    // commutator operator, so the brackets aren't strictly necessary
    REQUIRE("a,b"_p == "ABab");
    REQUIRE("a^2,b^3"_p == "AABBBaabbb");

    REQUIRE_THROWS_AS("a*a*b*bc"_p, LibsemigroupsException);
    REQUIRE("           "_p == "");

    // TODO(2) the error message for the block of lines aren't very good
    REQUIRE_THROWS_AS("(a*b)^3*b"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("(a*b)^3*bc"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("(2^2)"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("2*2"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("(a,,a)"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("(a,)"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("(a,^)"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("(a,2)"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("(a,,)"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("(,a)"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("(^,a)"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("(2,a)"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("(,,a)"_p, LibsemigroupsException);

    REQUIRE_THROWS_AS("(()()()((((())()())"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("("_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("(^2)"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("(a^)"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("(a^a)"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("(a^^a)"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("^"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("*"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("*2"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("a*"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("*b"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("2*"_p, LibsemigroupsException);
    REQUIRE("22"_p == "22");

    REQUIRE_THROWS_AS("a^"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("^y"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("1^1"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("&^1"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("a^16cd^10((ab)^2)^4(!f)^2"_p, LibsemigroupsException);
    REQUIRE("((ab)^3xx)^2"_p == "abababxxabababxx");
    REQUIRE_THROWS_AS(")"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("xy)"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("(ab)^2xy^7)"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("((ab)()"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("("_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("\n"_p, LibsemigroupsException);
    REQUIRE_THROWS_AS("-"_p, LibsemigroupsException);
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "053",
                          "compress substring repetitions",
                          "[lenlex][quick]") {
    // following from component-wise checks
    REQUIRE(""_c == "");
    REQUIRE("a"_c == "a");
    REQUIRE("bbbbbbbbbb"_c == "b^10");
    REQUIRE("abcabbca"_c == "abcab^2ca");
    REQUIRE("banana"_c == "b(an)^2a");

    // test one parameter char const * overload
    REQUIRE(literals::operator""_c("banana") == "b(an)^2a");

    // invalid character exceptions (nonexhaustive)
    REQUIRE_THROWS_AS("abcd1efg"_c, LibsemigroupsException);
    REQUIRE_THROWS_AS("a*b"_c, LibsemigroupsException);
    REQUIRE_THROWS_AS(","_c, LibsemigroupsException);
    REQUIRE_THROWS_AS("()"_c, LibsemigroupsException);
    REQUIRE_THROWS_AS("^"_c, LibsemigroupsException);

    // verify equivalent call to "compress" function
    REQUIRE("cdababef"_c == "cd(ab)^2ef");
    REQUIRE(words::compress("cdababef") == "cd(ab)^2ef");

    // whitespace stripping
    REQUIRE(" "_c == "");
    REQUIRE(std::string(" aba"_c).size() == 3);
    REQUIRE(" aba"_c == "aba");
    REQUIRE("aaaa aa"_c == "a^6");
    REQUIRE("a\nb"_c == "ab");

    // general
    REQUIRE("abc"_c == "abc");
    REQUIRE("baabababababa"_c == "ba(ab)^5a");
    REQUIRE("xxyxyxyzz"_c == "x(xy)^3z^2");
    REQUIRE("cdababababababababef"_c == "cd(ab)^8ef");
    REQUIRE("cdababababababababefef"_c == "cd(ab)^8(ef)^2");
    REQUIRE("aaaaaaaaaaaaaaaa"_c == "a^16");
    REQUIRE("aaaaaaaaaaaaaaaacddddddddddababababababababefef"_c
            == "a^16cd^10(ab)^8(ef)^2");
    REQUIRE("XXXyxx"_c == "X^3yx^2");
    REQUIRE("baXaXaXx"_c == "b(aX)^3x");

    // nested runs
    REQUIRE("abbyabby"_c == "(ab^2y)^2");
    REQUIRE("abbyabbyabbyabbyabbyabbyabbyabbyabbyabby"_c == "(ab^2y)^10");
    REQUIRE("aaaaabaaaaab"_c == "(a^5b)^2");
    REQUIRE("abababcabababc"_c == "((ab)^3c)^2");
    REQUIRE("cabbaabbaccabbaabbac"_c == "(c(ab^2a)^2c)^2");
    REQUIRE("aababaabab"_c == "(a(ab)^2)^2");

    // fibonacci (represents upperbound for repeat/run occurrence)
    // "(abaababaabaab)^2abaaba": no nested & cf includes exponentiation symbol
    // constants variate
    // "(aba)^2ba(abaab)^3a^2b(aba)^2": no nested & cf without exponentiation
    // symbol constants variate
    // "((aba^2b)^2a^2b)^2(aba)^2": nested & cf without exponentiation symbol
    // constants variate
    // "((aba)^2(baa)^2b)^2(aba)^2": julia's hypothesis (invalid)
    // "a ba aba baaba ababaaba baabaababaaba": original string
    REQUIRE("abaababaabaababaababaabaababaaba"_c
            == "((aba^2b)^2a^2b)^2(aba)^2");

    // difficult to manually trace, so just print and validate output
    // "a bc abc bcabc abcbcabc bcabcabcbcabc"
    std::string f;
    REQUIRE_NOTHROW(f = "abcabcbcabcabcbcabcbcabcabcbcabc"_c);
    // WARN(" \"abcabcbcabcabcbcabcbcabcabcbcabc\" == " << f);
  }

  // need to redefine namespace libsemigroups::detail::string_compress for
  // component testing tests suffix array construction (pos), inverse suffix
  // array (rank), height array, forward lyndon array (implicit lcp/lcs), and
  // forward runs LIBSEMIGROUPS_TEST_CASE("WordRange", "054", "component-wise
  // max runs discovery pipeline", "[lenlex][quick]") {
  //   std::string w; int n; std::vector<int> mapped_w; std::vector<int> pos;
  //   std::vector<int> rank; std::vector<int> height; std::vector<int> st;
  //   std::string rev_w; std::vector<int> mapped_rw; std::vector<int> rev_pos;
  //   std::vector<int> rev_rank; std::vector<int> rev_height; std::vector<int>
  //   rev_st; std::vector<int> ly_arr;
  //   std::vector<detail::string_compress::Run> runs;
  //   std::vector<detail::string_compress::Run> expected_runs; auto run_eq =
  //   [](detail::string_compress::Run const& a, detail::string_compress::Run
  //   const& b) {
  //     return a.i == b.i && a.j == b.j && a.p == b.p;
  //   }; // for run comparison

  //   // "", empty case
  //   w = "";
  //   n = w.size();
  //   mapped_w.clear(); pos.clear(); rank.clear(); height.clear(); st.clear();
  //   rev_w.resize(n + 1); mapped_rw.clear(); rev_pos.clear();
  //   rev_rank.clear(); rev_height.clear(); rev_st.clear(); ly_arr.clear();
  //   runs.clear(); expected_runs.clear(); for (int i = 0; i < n; i++) {
  //     mapped_w.push_back((unsigned char)w[i] + 1);
  //   }
  //   mapped_w.push_back(0);
  //   pos = detail::string_compress::build_sa(w);
  //   rank = detail::string_compress::build_isa(pos);
  //   height = detail::string_compress::get_height(mapped_w, pos, rank);
  //   st = detail::string_compress::build_sparse_table(height);
  //   REQUIRE(pos == std::vector<int>({0}));
  //   REQUIRE(rank == std::vector<int>({0}));
  //   REQUIRE(height == std::vector<int>({0}));

  //   rev_w.assign(w.rbegin(), w.rend());
  //   for (int i = 0; i < n; i++) {
  //     mapped_rw.push_back((unsigned char)rev_w[i] + 1);
  //   }
  //   mapped_rw.push_back(0);
  //   rev_pos = detail::string_compress::build_sa(rev_w);
  //   rev_rank = detail::string_compress::build_isa(rev_pos);
  //   rev_height = detail::string_compress::get_height(mapped_rw, rev_pos,
  //   rev_rank); rev_st =
  //   detail::string_compress::build_sparse_table(rev_height); ly_arr =
  //   detail::string_compress::build_lyndon_arr(mapped_w, rank, st, false);
  //   runs = detail::string_compress::max_runs(rank, st, rev_rank, rev_st,
  //   ly_arr); REQUIRE(ly_arr == std::vector<int>({0})); expected_runs = {};
  //   REQUIRE(runs.size() == expected_runs.size());
  //   REQUIRE(std::equal(runs.begin(), runs.end(), expected_runs.begin(),
  //   run_eq));

  //   // "a", single character case
  //   w = "a";
  //   n = w.size();
  //   mapped_w.clear(); pos.clear(); rank.clear(); height.clear(); st.clear();
  //   rev_w.clear(); mapped_rw.clear(); rev_pos.clear(); rev_rank.clear();
  //   rev_height.clear(); rev_st.clear(); ly_arr.clear(); runs.clear();
  //   expected_runs.clear(); for (int i = 0; i < n; i++) {
  //     mapped_w.push_back((unsigned char)w[i] + 1);
  //   }
  //   mapped_w.push_back(0);
  //   pos = detail::string_compress::build_sa(w);
  //   rank = detail::string_compress::build_isa(pos);
  //   height = detail::string_compress::get_height(mapped_w, pos, rank);
  //   st = detail::string_compress::build_sparse_table(height);
  //   REQUIRE(pos == std::vector<int>({1, 0}));
  //   REQUIRE(rank == std::vector<int>({1, 0}));
  //   REQUIRE(height == std::vector<int>({0, 0}));

  //   rev_w.assign(w.rbegin(), w.rend());
  //   for (int i = 0; i < n; i++) {
  //     mapped_rw.push_back((unsigned char)rev_w[i] + 1);
  //   }
  //   mapped_rw.push_back(0);
  //   rev_pos = detail::string_compress::build_sa(rev_w);
  //   rev_rank = detail::string_compress::build_isa(rev_pos);
  //   rev_height = detail::string_compress::get_height(mapped_rw, rev_pos,
  //   rev_rank); rev_st =
  //   detail::string_compress::build_sparse_table(rev_height); ly_arr =
  //   detail::string_compress::build_lyndon_arr(mapped_w, rank, st, false);
  //   runs = detail::string_compress::max_runs(rank, st, rev_rank, rev_st,
  //   ly_arr); REQUIRE(ly_arr == std::vector<int>({0, 1})); expected_runs = {};
  //   REQUIRE(runs.size() == expected_runs.size());
  //   REQUIRE(std::equal(runs.begin(), runs.end(), expected_runs.begin(),
  //   run_eq));

  //   // "bbbbbbbbbb", testing (h = h - 1) redundancy condition
  //   w = "bbbbbbbbbb";
  //   n = w.size();
  //   mapped_w.clear(); pos.clear(); rank.clear(); height.clear(); st.clear();
  //   rev_w.clear(); mapped_rw.clear(); rev_pos.clear(); rev_rank.clear();
  //   rev_height.clear(); rev_st.clear(); ly_arr.clear(); runs.clear(); for
  //   (int i = 0; i < n; i++) {
  //     mapped_w.push_back((unsigned char)w[i] + 1);
  //   }
  //   mapped_w.push_back(0);
  //   pos = detail::string_compress::build_sa(w);
  //   rank = detail::string_compress::build_isa(pos);
  //   height = detail::string_compress::get_height(mapped_w, pos, rank);
  //   st = detail::string_compress::build_sparse_table(height);
  //   REQUIRE(pos == std::vector<int>({10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0}));
  //   REQUIRE(rank == std::vector<int>({10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0}));
  //   REQUIRE(height == std::vector<int>({0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9}));

  //   rev_w.assign(w.rbegin(), w.rend());
  //   for (int i = 0; i < n; i++) {
  //     mapped_rw.push_back((unsigned char)rev_w[i] + 1);
  //   }
  //   mapped_rw.push_back(0);
  //   rev_pos = detail::string_compress::build_sa(rev_w);
  //   rev_rank = detail::string_compress::build_isa(rev_pos);
  //   rev_height = detail::string_compress::get_height(mapped_rw, rev_pos,
  //   rev_rank); rev_st =
  //   detail::string_compress::build_sparse_table(rev_height); ly_arr =
  //   detail::string_compress::build_lyndon_arr(mapped_w, rank, st, false);
  //   runs = detail::string_compress::max_runs(rank, st, rev_rank, rev_st,
  //   ly_arr); REQUIRE(ly_arr == std::vector<int>({0, 1, 2, 3, 4, 5, 6, 7, 8,
  //   9, 10})); expected_runs = {{0, 9, 1}, {0, 9, 1}}; REQUIRE(runs.size() ==
  //   expected_runs.size());

  //   REQUIRE(std::equal(runs.begin(), runs.end(), expected_runs.begin(),
  //   run_eq));

  //   // example given in kasai lcp paper (altered in that sentinel is
  //   processed as lexicographically smallest symbol) w = "abcabbca"; n =
  //   w.size(); mapped_w.clear(); pos.clear(); rank.clear(); height.clear();
  //   st.clear(); rev_w.clear(); mapped_rw.clear(); rev_pos.clear();
  //   rev_rank.clear(); rev_height.clear(); rev_st.clear(); ly_arr.clear();
  //   runs.clear(); for (int i = 0; i < n; i++) {
  //     mapped_w.push_back((unsigned char)w[i] + 1);
  //   }
  //   mapped_w.push_back(0);
  //   pos = detail::string_compress::build_sa(w);
  //   rank = detail::string_compress::build_isa(pos);
  //   height = detail::string_compress::get_height(mapped_w, pos, rank);
  //   st = detail::string_compress::build_sparse_table(height);
  //   REQUIRE(pos == std::vector<int>({8, 7, 3, 0, 4, 5, 1, 6, 2}));
  //   REQUIRE(rank == std::vector<int>({3, 6, 8, 2, 4, 5, 7, 1, 0}));
  //   REQUIRE(height == std::vector<int>({0, 0, 1, 2, 0, 1, 3, 0, 2}));

  //   rev_w.assign(w.rbegin(), w.rend());
  //   for (int i = 0; i < n; i++) {
  //     mapped_rw.push_back((unsigned char)rev_w[i] + 1);
  //   }
  //   mapped_rw.push_back(0);
  //   rev_pos = detail::string_compress::build_sa(rev_w);
  //   rev_rank = detail::string_compress::build_isa(rev_pos);
  //   rev_height = detail::string_compress::get_height(mapped_rw, rev_pos,
  //   rev_rank); rev_st =
  //   detail::string_compress::build_sparse_table(rev_height); ly_arr =
  //   detail::string_compress::build_lyndon_arr(mapped_w, rank, st, false);
  //   runs = detail::string_compress::max_runs(rank, st, rev_rank, rev_st,
  //   ly_arr); REQUIRE(ly_arr == std::vector<int>({2, 2, 2, 6, 6, 6, 6, 7,
  //   8})); expected_runs = {}; REQUIRE(runs.size() == expected_runs.size());
  //   REQUIRE(std::equal(runs.begin(), runs.end(), expected_runs.begin(),
  //   run_eq));

  //   // "banana", small periodic string
  //   w = "banana";
  //   n = w.size();
  //   mapped_w.clear(); pos.clear(); rank.clear(); height.clear(); st.clear();
  //   rev_w.clear(); mapped_rw.clear(); rev_pos.clear(); rev_rank.clear();
  //   rev_height.clear(); rev_st.clear(); ly_arr.clear(); runs.clear(); for
  //   (int i = 0; i < n; i++) {
  //     mapped_w.push_back((unsigned char)w[i] + 1);
  //   }
  //   mapped_w.push_back(0);
  //   pos = detail::string_compress::build_sa(w);
  //   rank = detail::string_compress::build_isa(pos);
  //   height = detail::string_compress::get_height(mapped_w, pos, rank);
  //   st = detail::string_compress::build_sparse_table(height);
  //   REQUIRE(pos == std::vector<int>({6, 5, 3, 1, 0, 4, 2}));
  //   REQUIRE(rank == std::vector<int>({4, 3, 6, 2, 5, 1, 0}));
  //   REQUIRE(height == std::vector<int>({0, 0, 1, 3, 0, 0, 2}));

  //   rev_w.assign(w.rbegin(), w.rend());
  //   for (int i = 0; i < n; i++) {
  //     mapped_rw.push_back((unsigned char)rev_w[i] + 1);
  //   }
  //   mapped_rw.push_back(0);
  //   rev_pos = detail::string_compress::build_sa(rev_w);
  //   rev_rank = detail::string_compress::build_isa(rev_pos);
  //   rev_height = detail::string_compress::get_height(mapped_rw, rev_pos,
  //   rev_rank); rev_st =
  //   detail::string_compress::build_sparse_table(rev_height); ly_arr =
  //   detail::string_compress::build_lyndon_arr(mapped_w, rank, st, false);
  //   runs = detail::string_compress::max_runs(rank, st, rev_rank, rev_st,
  //   ly_arr); REQUIRE(ly_arr == std::vector<int>({0, 2, 2, 4, 4, 5, 6}));
  //   // expected_runs = {{1, 5, 2}, {1, 5, 2}}; // full runs with partial
  //   cycles expected_runs = {{1, 4, 2}, {1, 4, 2}}; REQUIRE(runs.size() ==
  //   expected_runs.size()); REQUIRE(std::equal(runs.begin(), runs.end(),
  //   expected_runs.begin(), run_eq));

  //   // "a ba aba baaba ababaaba baabaababaaba", fibonacci word
  //   w = "abaababaabaababaababaabaababaaba";
  //   n = w.size();
  //   mapped_w.clear(); pos.clear(); rank.clear(); height.clear(); st.clear();
  //   rev_w.clear(); mapped_rw.clear(); rev_pos.clear(); rev_rank.clear();
  //   rev_height.clear(); rev_st.clear(); ly_arr.clear(); runs.clear(); for
  //   (int i = 0; i < n; i++) {
  //     mapped_w.push_back((unsigned char)w[i] + 1);
  //   }
  //   mapped_w.push_back(0);
  //   pos = detail::string_compress::build_sa(w);
  //   rank = detail::string_compress::build_isa(pos);
  //   height = detail::string_compress::get_height(mapped_w, pos, rank);
  //   st = detail::string_compress::build_sparse_table(height);
  //   REQUIRE(pos == std::vector<int>({32, 31, 28, 20, 7, 23, 15, 2, 10, 29,
  //   26, 18, 5, 21, 13, 0, 8, 24, 16,
  //                                    3, 11, 30, 27, 19, 6, 22, 14, 1, 9, 25,
  //                                    17, 4, 12}));
  //   REQUIRE(rank == std::vector<int>({15, 27, 7, 19, 31, 12, 24, 4, 16, 28,
  //   8, 20, 32, 14, 26, 6, 18, 30,
  //                                     11, 23, 3, 13, 25, 5, 17, 29, 10, 22,
  //                                     2, 9, 21, 1, 0}));
  //   REQUIRE(height == std::vector<int>({0, 0, 1, 4, 12, 4, 9, 17, 9, 1, 3, 6,
  //   14, 6, 11, 19, 11, 3, 8, 16,
  //                                       8, 0, 2, 5, 13, 5, 10, 18, 10, 2, 7,
  //                                       15, 7}));

  //   rev_w.assign(w.rbegin(), w.rend());
  //   for (int i = 0; i < n; i++) {
  //     mapped_rw.push_back((unsigned char)rev_w[i] + 1);
  //   }
  //   mapped_rw.push_back(0);
  //   rev_pos = detail::string_compress::build_sa(rev_w);
  //   rev_rank = detail::string_compress::build_isa(rev_pos);
  //   rev_height = detail::string_compress::get_height(mapped_rw, rev_pos,
  //   rev_rank); rev_st =
  //   detail::string_compress::build_sparse_table(rev_height); ly_arr =
  //   detail::string_compress::build_lyndon_arr(mapped_w, rank, st, false);
  //   runs = detail::string_compress::max_runs(rank, st, rev_rank, rev_st,
  //   ly_arr); REQUIRE(ly_arr == std::vector<int>({1, 1, 6, 4, 4, 6, 6, 19, 9,
  //   9, 14, 12, 12, 14, 14, 19, 17, 17, 19,
  //                                       19, 27, 22, 22, 27, 25, 25, 27, 27,
  //                                       30, 30, 30, 31, 32}));
  //   // full runs with partial cycles
  //   // expected_runs = {
  //   //   {0, 10, 5}, {3, 7, 2}, {3, 7, 2}, {0, 31, 13}, {8, 23, 5}, {11, 15,
  //   2}, {11, 15, 2}, {16, 20, 2},
  //   //   {16, 20, 2}, {13, 31, 8}, {21, 31, 5}, {24, 28, 2}, {24, 28, 2},
  //   {26, 31, 3}
  //   // };
  //   expected_runs = {
  //     {0, 9, 5}, {3, 6, 2}, {3, 6, 2}, {0, 25, 13}, {8, 22, 5}, {11, 14, 2},
  //     {11, 14, 2}, {16, 19, 2}, {16, 19, 2}, {13, 28, 8}, {21, 30, 5}, {24,
  //     27, 2}, {24, 27, 2}, {26, 31, 3}
  //   };
  //   REQUIRE(std::equal(runs.begin(), runs.end(), expected_runs.begin(),
  //   run_eq));
  // }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "032",
                          "operator+",
                          "[quick][word_functions]") {
    using namespace literals;
    using words::operator+;
    word_type    w = 01_w;
    word_type    v = 2_w;
    REQUIRE((w + v) == 012_w);
    REQUIRE((w + v + w) == 01201_w);

    REQUIRE((010_w + 2_w) == 0102_w);
    REQUIRE((0_w + ""_w) == 0_w);
    REQUIRE((""_w + 0_w) == 0_w);

    REQUIRE(w + 7 == 017_w);
    REQUIRE(7 + w == 701_w);
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "033",
                          "operator+=",
                          "[quick][word_functions]") {
    using namespace literals;
    using words::operator+=;
    word_type    w = 123_w;
    word_type    v = 345_w;
    w += v;
    REQUIRE(w == 123345_w);
    word_type t = word_type({});
    w += t;
    REQUIRE(w == 123345_w);

    w = 01_w;
    w += 2_w;
    REQUIRE(w == 012_w);

    w += 7;
    REQUIRE(w == 0127_w);
    7 += w;
    REQUIRE(w == 70127_w);
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "034",
                          "pow",
                          "[quick][word_functions]") {
    using namespace literals;
    using words::pow;
    word_type w = 01_w;
    REQUIRE(pow(w, 0) == ""_w);
    REQUIRE(pow(w, 1) == w);
    REQUIRE(pow(w, 2) == 0101_w);
    REQUIRE(pow(pow(w, 2), 3) == 010101010101_w);
    REQUIRE(pow(0_w, 1'000'000) == word_type(1'000'000, 0));
    REQUIRE(pow({0, 1}, 3) == 010101_w);

    REQUIRE(pow("ab", 2) == "abab");
    REQUIRE(pow("a", 5) == "aaaaa");
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "035",
                          "pow_inplace",
                          "[quick][word_functions][no-coverage][no-valgrind]") {
    using namespace literals;
    using words::pow_inplace;
    word_type w = 01_w;
    pow_inplace(w, 0);
    REQUIRE(w == word_type({}));

    word_type u = 01_w;
    pow_inplace(u, 1);
    REQUIRE(u == 01_w);
    pow_inplace(u, 2);
    REQUIRE(u == 0101_w);
    pow_inplace(u, 3);
    REQUIRE(u == 010101010101_w);

    for (size_t i = 0; i <= 1'000'000; i += 10'000) {
      word_type v = 0_w;
      pow_inplace(v, i);
      REQUIRE(v == word_type(i, 0));
    }

    std::string x = "ab";
    pow_inplace(x, 2);
    REQUIRE(x == "abab");

    std::string a = "a";
    pow_inplace(a, 5);
    REQUIRE(a == "aaaaa");
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "036",
                          "prod",
                          "[quick][word_functions]") {
    using namespace literals;
    using words::pow;
    using words::prod;
    word_type eps = 012345_w;
    REQUIRE(prod(012345_w, 1, 6, 2) == 135_w);
    REQUIRE(prod(012345_w, 0, 6, 1) == 012345_w);
    REQUIRE(prod(012345_w, 5, 0, -1) == 54321_w);
    REQUIRE(prod(012345_w, 5, 3, 1) == ""_w);
    REQUIRE(prod(012345_w, 3, 10, -1) == ""_w);

    REQUIRE(prod(1245_w, 0, 8, 3) == 154_w);
    REQUIRE(prod(01_w, 0, 0, 1) == ""_w);

    REQUIRE(prod("abcdef", 0, 6, 2) == "ace");

    REQUIRE_THROWS_AS(prod(""_w, 0, 1, 1), LibsemigroupsException);

    REQUIRE(prod(""_w, 0, 0, 1) == ""_w);
    REQUIRE(prod(0_w, 1, 1, -1) == ""_w);

    REQUIRE_THROWS_AS(prod({0, 1}, 0, 1, 0), LibsemigroupsException);

    REQUIRE(prod(012345_w, 2, -1, -1) == 210_w);
    REQUIRE(prod(012345_w, -1, -2, -1) == 5_w);
    REQUIRE(prod(0123_w, 0, 16, 3) == 032103_w);

    REQUIRE(prod(0123_w, 16) == pow(0123_w, 4));
    // Test for the function that uses an initializer_list of letters
    REQUIRE(prod({0, 1, 2, 3}, 16) == pow(0123_w, 4));
    REQUIRE(prod(0123_w, -16) == ""_w);
    REQUIRE(prod(012345_w, -1, -2, -1) == 5_w);
    REQUIRE(prod(012345_w, -10, -2, 1) == 23450123_w);

    REQUIRE(prod({010_w, 232_w}, 0, 4, 1) == 010232010232_w);
    REQUIRE(prod({010_w, 232_w}, 4) == 010232010232_w);

    REQUIRE(prod({"aba", "xyz"}, 0, 4, 1) == "abaxyzabaxyz");
    REQUIRE(prod({"aba", "xyz"}, 4) == "abaxyzabaxyz");
    REQUIRE(prod("aba", 4) == "abaa");
  }

  LIBSEMIGROUPS_TEST_CASE("random_word", "037", "", "[quick]") {
    auto w = random_word(10, 3);
    REQUIRE(w.size() == 10);
    auto const letters_less_than_three
        = std::all_of(w.begin(), w.end(), [](auto const& x) { return x < 3; });
    REQUIRE(letters_less_than_three);
    REQUIRE_THROWS_AS(random_word(10, 0), LibsemigroupsException);

    REQUIRE_THROWS_AS(random_string("", 5, 6), LibsemigroupsException);
    REQUIRE_THROWS_AS(random_string("abc", 6, 6), LibsemigroupsException);
    REQUIRE_THROWS_AS(random_strings("", 10, 5, 6), LibsemigroupsException);
    REQUIRE_THROWS_AS(random_strings("abc", 10, 6, 6), LibsemigroupsException);
    auto s = random_strings("abc", 100, 3, 5);
    REQUIRE((s | rx::count()) == 100);
    auto result = s | rx::all_of([](auto const& str) {
                    return str.size() >= 3 && str.size() < 5;
                  });
    REQUIRE(result);
  }

  LIBSEMIGROUPS_TEST_CASE("human_readable_index",
                          "038",
                          "check all chars",
                          "[quick]") {
    using words::human_readable_index;
    using words::human_readable_letter;
    std::array<uint8_t,
               1 + std::numeric_limits<char>::max()
                   - std::numeric_limits<char>::min()>
        result;
    std::iota(result.begin(), result.end(), 0);
    auto expected = result;

    std::for_each(result.begin(), result.end(), [](auto& val) {
      val = words::human_readable_index(val);
    });
    std::for_each(result.begin(), result.end(), [](auto& val) {
      val = human_readable_letter<>(val);
    });
    REQUIRE(result == expected);

    std::for_each(result.begin(), result.end(), [](auto& val) {
      val = human_readable_letter<>(val);
    });
    std::for_each(result.begin(), result.end(), [](auto& val) {
      val = words::human_readable_index(val);
    });
    REQUIRE(result == expected);
  }

  LIBSEMIGROUPS_TEST_CASE("to_word", "039", "", "[quick]") {
    ToWord to_word;
    REQUIRE(to_word("abc") == 012_w);
    REQUIRE(to_word("ABC") == word_type({26, 27, 28}));
    // FIXME(1) this doesn't work REQUIRE(to_word('a') == 0);
  }

  LIBSEMIGROUPS_TEST_CASE("ToWord", "040", "code coverage", "[quick]") {
    v4::WordRange<std::string> strings;
    Alphabet<std::string>      alphabet("ab");
    strings.order(LenLexCmp(Alphabet<std::string>(alphabet)))
        .first("a")
        .last("bbbb");

    REQUIRE((strings | ToWord(alphabet.letters()) | to_vector())
            == std::vector({0_w,    1_w,    00_w,   01_w,   10_w,   11_w,
                            000_w,  001_w,  010_w,  011_w,  100_w,  101_w,
                            110_w,  111_w,  0000_w, 0001_w, 0010_w, 0011_w,
                            0100_w, 0101_w, 0110_w, 0111_w, 1000_w, 1001_w,
                            1010_w, 1011_w, 1100_w, 1101_w, 1110_w}));

    ToWord to_words("ba");
    REQUIRE((strings | to_words | to_vector())
            == std::vector({1_w,    0_w,    11_w,   10_w,   01_w,   00_w,
                            111_w,  110_w,  101_w,  100_w,  011_w,  010_w,
                            001_w,  000_w,  1111_w, 1110_w, 1101_w, 1100_w,
                            1011_w, 1010_w, 1001_w, 1000_w, 0111_w, 0110_w,
                            0101_w, 0100_w, 0011_w, 0010_w, 0001_w}));

    ToWord copy(to_words);
    REQUIRE(equal(strings | to_words, strings | copy));

    ToWord move(std::move(copy));
    REQUIRE(equal(strings | to_words, strings | move));

    move.operator=(to_words);
    REQUIRE(equal(strings | to_words, strings | move));

    copy = move;
    move.operator=(std::move(copy));
    REQUIRE(equal(strings | to_words, strings | move));

    REQUIRE((std::move(strings) | to_words | to_vector())
            == std::vector({1_w,    0_w,    11_w,   10_w,   01_w,   00_w,
                            111_w,  110_w,  101_w,  100_w,  011_w,  010_w,
                            001_w,  000_w,  1111_w, 1110_w, 1101_w, 1100_w,
                            1011_w, 1010_w, 1001_w, 1000_w, 0111_w, 0110_w,
                            0101_w, 0100_w, 0011_w, 0010_w, 0001_w}));
  }

  LIBSEMIGROUPS_TEST_CASE("ToString", "041", "code coverage", "[quick]") {
    using words::pow;

    v4::WordRange words;
    words.order(LenLexCmp(Alphabet<word_type>(2))).first(0_w).last(pow(1_w, 3));

    REQUIRE((words | ToString("ba") | to_vector())
            == std::vector<std::string>({"b",
                                         "a",
                                         "bb",
                                         "ba",
                                         "ab",
                                         "aa",
                                         "bbb",
                                         "bba",
                                         "bab",
                                         "baa",
                                         "abb",
                                         "aba",
                                         "aab"}));

    ToString to_string("xy");
    REQUIRE((words | to_string | to_vector())
            == std::vector<std::string>({"x",
                                         "y",
                                         "xx",
                                         "xy",
                                         "yx",
                                         "yy",
                                         "xxx",
                                         "xxy",
                                         "xyx",
                                         "xyy",
                                         "yxx",
                                         "yxy",
                                         "yyx"}));

    ToString copy(to_string);
    REQUIRE(equal(words | to_string, words | copy));

    ToString move(std::move(copy));
    REQUIRE(equal(words | to_string, words | move));

    move.operator=(to_string);
    REQUIRE(equal(words | to_string, words | move));

    copy = move;
    move.operator=(std::move(copy));
    REQUIRE(equal(words | to_string, words | move));

    REQUIRE((std::move(words) | to_string | to_vector())
            == std::vector<std::string>({"x",
                                         "y",
                                         "xx",
                                         "xy",
                                         "yx",
                                         "yy",
                                         "xxx",
                                         "xxy",
                                         "xyx",
                                         "xyy",
                                         "yxx",
                                         "yxy",
                                         "yyx"}));
    using words::pow;
    words.order(LenLexCmp(Alphabet<word_type>(10)))
        .first(pow(0_w, 100))
        .last(pow(1_w, 1'000));
    for (auto const& s :
         words | ToString("abcdefghij") | skip_n(1'000) | take(1)) {
      REQUIRE(s
              == "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                 "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaabaaa");
    }
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange", "042", "empty iterator", "[quick]") {
    using words::pow;

    v4::WordRange words;
    words.order(LenLexCmp(Alphabet<word_type>(2))).first("11"_w).last("11"_w);
    REQUIRE(words.at_end());
    REQUIRE(words.count() == 0);
    REQUIRE((words | to_vector()) == std::vector<word_type>({}));
  }

  LIBSEMIGROUPS_TEST_CASE("ToWord", "043", "alphabet", "[quick]") {
    ToWord to_word("BAaC1");
    REQUIRE(to_word.alphabet() == "BAaC1");

    ToWord to_word_2(to_word);
    REQUIRE(to_word_2.alphabet() == "BAaC1");

    ToWord to_word_3(std::move(to_word_2));
    REQUIRE(to_word.alphabet() == "BAaC1");
    REQUIRE(to_word_3.alphabet() == "BAaC1");

    std::string big_alphabet(256, '\0');
    std::iota(big_alphabet.begin(), big_alphabet.end(), 0);
    ToWord big_converter(big_alphabet);
    REQUIRE(big_converter.alphabet() == big_alphabet);
    big_converter.init(detail::chars_in_human_readable_order());
    REQUIRE(big_converter.alphabet()
            == detail::chars_in_human_readable_order());
  }

  LIBSEMIGROUPS_TEST_CASE("ToString", "044", "alphabet", "[quick]") {
    ToString to_string("BAaC1");
    REQUIRE(to_string.alphabet() == "BAaC1");

    ToString to_string_2(to_string);
    REQUIRE(to_string_2.alphabet() == "BAaC1");

    ToString to_string_3(std::move(to_string_2));
    REQUIRE(to_string.alphabet() == "BAaC1");
    REQUIRE(to_string_3.alphabet() == "BAaC1");

    std::string big_alphabet(256, '\0');
    std::iota(big_alphabet.begin(), big_alphabet.end(), 0);
    ToString big_converter(big_alphabet);
    REQUIRE(big_converter.alphabet() == big_alphabet);
    big_converter.init(detail::chars_in_human_readable_order());
    REQUIRE(big_converter.alphabet()
            == detail::chars_in_human_readable_order());
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange", "045", "doxygen examples", "[quick]") {
    // cbegin_wilo
    {
      REQUIRE(std::vector(cbegin_wilo(2, 3, {0}, {1, 1, 1}),
                          cend_wilo(2, 3, {0}, {1, 1, 1}))
              == std::vector({0_w, 00_w, 01_w, 1_w, 10_w, 11_w}));
    }
    // cbegin_wislo
    {
      REQUIRE(std::vector(cbegin_wislo(2, {0}, {0, 0, 0}),
                          cend_wislo(2, {0}, {0, 0, 0}))
              == std::vector({0_w, 1_w, 00_w, 01_w, 10_w, 11_w}));
    }
    // ToWord
    {
      ToWord toword("bac");
      REQUIRE(toword("bac") == word_type({0, 1, 2}));
      REQUIRE(toword("bababbbcbc") == word_type(0101000202_w));

      toword.init();
      REQUIRE(toword("bac") == word_type({1, 0, 2}));
    }
    // ToWord combinator
    {
      v4::WordRange<std::string> strings;
      strings.order(LenLexCmp(Alphabet("ab"s))).first("a").last("bbbb");
      auto words = (strings | ToWord("ba"));
      REQUIRE((words | to_vector())
              == std::vector({1_w,    0_w,    11_w,   10_w,   01_w,   00_w,
                              111_w,  110_w,  101_w,  100_w,  011_w,  010_w,
                              001_w,  000_w,  1111_w, 1110_w, 1101_w, 1100_w,
                              1011_w, 1010_w, 1001_w, 1000_w, 0111_w, 0110_w,
                              0101_w, 0100_w, 0011_w, 0010_w, 0001_w}));
    }
    // ToString
    {
      ToString tostring("bac");
      REQUIRE(tostring(word_type({1, 0, 2})) == "abc");
      REQUIRE(tostring(word_type({0, 1, 1, 0, 1, 1, 0, 2})) == "baabaabc");

      tostring.init();
      REQUIRE(tostring(word_type({1, 0, 2})) == "bac");
    }
    // ToString combinator
    {
      v4::WordRange words;
      words.order(LenLexCmp(Alphabet<word_type>(1)))
          .first({})
          .last(word_type(10, 0));

      auto strings = (words | ToString("a"));
      REQUIRE((strings | to_vector())
              == std::vector<std::string>({"",
                                           "a",
                                           "aa",
                                           "aaa",
                                           "aaaa",
                                           "aaaaa",
                                           "aaaaaa",
                                           "aaaaaaa",
                                           "aaaaaaaa",
                                           "aaaaaaaaa"}));
    }
    // Literals
    {
      REQUIRE(012_w == word_type({0, 1, 2}));
      REQUIRE("abc"_w == word_type({0, 1, 2}));
      REQUIRE("(ab)^3"_p == "ababab");
    }
    {
      using namespace words;
      REQUIRE(pow("a", 5) == "aaaaa");
      REQUIRE(01_w + 2 == 012_w);
      REQUIRE(01_w + 01_w == 0101_w);
      REQUIRE(prod(0123_w, 0, 16, 3) == 032103_w);

      word_type w = 012345_w;
      REQUIRE(prod(w, 0, 5, 2) == word_type({0, 2, 4}));
      REQUIRE(prod(w, 1, 9, 2) == word_type({1, 3, 5, 1}));
      REQUIRE(prod("abcde", 4, 1, -1) == "edc");
      REQUIRE(prod({"aba", "xyz"}, 0, 4, 1) == "abaxyzabaxyz");
    }
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "046",
                          "to_human_readable_repr",
                          "[quick]") {
    v4::WordRange wr;
    wr.first({}).last({0}).order(LenLexCmp(Alphabet<word_type>(4)));
    REQUIRE(to_human_readable_repr(wr, 120)
            == "<WordRange of length 1 between [] and [0] over <alphabet [0, "
               "1, 2, 3]>>");
    wr.last(word_type(10, 0));
    REQUIRE(to_human_readable_repr(wr)
            == "<WordRange of length 349,525 over <alphabet [0, 1, 2, 3]>>");
  }

  LIBSEMIGROUPS_TEST_CASE("ToWord",
                          "047",
                          "to_human_readable_repr",
                          "[quick]") {
    ToWord to_word("BAc2w");
    REQUIRE(to_human_readable_repr(to_word)
            == "<ToWord object with alphabet \"BAc2w\">");
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange<std::string>",
                          "048",
                          "to_human_readable_repr",
                          "[quick]") {
    v4::WordRange<std::string> sr;
    sr.first(std::string(3, 'b'))
        .last(std::string(5, 'b'))
        .order(LenLexCmp(Alphabet("bcd"s)));
    REQUIRE(to_human_readable_repr(sr, 120)
            == "<WordRange of length 108 between bbb and bbbbb over <alphabet "
               "\"bcd\">>");
    sr.last(std::string(20, 'b'));
    REQUIRE(to_human_readable_repr(sr)
            == "<WordRange of length 1,743,392,187 over <alphabet \"bcd\">>");
  }

  LIBSEMIGROUPS_TEST_CASE("ToString",
                          "049",
                          "to_human_readable_repr",
                          "[quick]") {
    ToString to_string("BAc2w");
    REQUIRE(to_human_readable_repr(to_string)
            == "<ToString object with alphabet \"BAc2w\">");
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "050",
                          "wilo arbitrary alphabet",
                          "[wilo][quick]") {
    auto first  = word_type({10});
    auto last   = word_type({20, 20});
    auto result = std::vector(
        detail::const_wilo_iterator(Alphabet<word_type>(word_type({10, 20})),
                                    3,
                                    word_type(first),
                                    word_type(last)),
        detail::const_wilo_iterator(Alphabet<word_type>(word_type({10, 20})),
                                    3,
                                    word_type(last),
                                    word_type(last)));

    REQUIRE(result
            == std::vector({word_type({10}),
                            word_type({10, 10}),
                            word_type({10, 20}),
                            word_type({20}),
                            word_type({20, 10})}));
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange",
                          "051",
                          "lex | corner cases",
                          "[lex][quick]") {
    v4::WordRange words;
    words.order(LexCmp(Alphabet<word_type>(2)))
        .first("0000000"_w)
        .last(""_w)
        .upper_bound(4);

    REQUIRE((words | count()) == 0);

    words.first({});
    REQUIRE((words | count()) == 0);

    words.first("0"_w).last("11"_w).upper_bound(2);
    REQUIRE((words | count()) == 2);
    REQUIRE((words | to_vector()) == std::vector<word_type>({"0"_w, "1"_w}));

    words.upper_bound(1).first(""_w).last("0000000000000"_w);
    REQUIRE((words | to_vector()) == std::vector<word_type>({""_w}));
  }

  LIBSEMIGROUPS_TEST_CASE("WordRange", "052", "different orders", "[quick]") {
    Alphabet<word_type> alphabet({1, 0, 2});
    v4::WordRange       words;
    words.first("2"_w).last("200"_w).upper_bound(3);

    SECTION("LenLex") {
      words.order(LenLexCmp(alphabet));
      REQUIRE(is_sorted(words, LenLexCmp(alphabet)));
      REQUIRE((words | to_vector())
              == std::vector<word_type>{
                  {2},       {1, 1},    {1, 0},    {1, 2},    {0, 1},
                  {0, 0},    {0, 2},    {2, 1},    {2, 0},    {2, 2},
                  {1, 1, 1}, {1, 1, 0}, {1, 1, 2}, {1, 0, 1}, {1, 0, 0},
                  {1, 0, 2}, {1, 2, 1}, {1, 2, 0}, {1, 2, 2}, {0, 1, 1},
                  {0, 1, 0}, {0, 1, 2}, {0, 0, 1}, {0, 0, 0}, {0, 0, 2},
                  {0, 2, 1}, {0, 2, 0}, {0, 2, 2}, {2, 1, 1}, {2, 1, 0},
                  {2, 1, 2}, {2, 0, 1}});
    }

    SECTION("Lex") {
      words.order(LexCmp(alphabet));
      REQUIRE(is_sorted(words, LexCmp(alphabet)));
      REQUIRE((words | to_vector())
              == std::vector<word_type>{{2}, {2, 1}, {2, 0}});
    }

    SECTION("RPO") {
      words.order(RPOCmp(alphabet));
      REQUIRE(is_sorted(words, RPOCmp(alphabet)));
      REQUIRE((words | to_vector())
              == std::vector<word_type>{{2}, {1, 2}, {0, 2}, {2, 1}, {2, 0}});
    }

    SECTION("RevRPO") {
      words.order(RevRPOCmp(alphabet));
      REQUIRE(is_sorted(words, RevRPOCmp(alphabet)));
      REQUIRE((words | to_vector())
              == std::vector<word_type>{{2}, {2, 1}, {2, 0}});
    }

    SECTION("WtLenLex") {
      words.order(WtLenLexCmp(alphabet, {1, 6, 3}));
      REQUIRE(is_sorted(words, WtLenLexCmp(alphabet, {1, 6, 3})));
      REQUIRE((words | to_vector())
              == std::vector<word_type>{{2},
                                        {1, 2},
                                        {2, 1},
                                        {0},
                                        {2, 2},
                                        {1, 0},
                                        {0, 1},
                                        {0, 2},
                                        {2, 0},
                                        {0, 0}});
    }

    SECTION("Wreath") {
      words.order(WrCmp(alphabet, {0, 1, 0}));
      REQUIRE(is_sorted(words, WrCmp(alphabet, {0, 1, 0})));
      REQUIRE((words | to_vector())
              == std::vector<word_type>{{2},
                                        {1, 1},
                                        {1, 2},
                                        {2, 1},
                                        {2, 2},
                                        {0},
                                        {0, 1},
                                        {0, 2},
                                        {1, 0},
                                        {2, 0},
                                        {0, 0}});
    }
  }

}  // namespace libsemigroups

#pragma GCC diagnostic pop
