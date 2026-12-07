//
// libsemigroups - C++ library for semigroups and monoids
// Copyright (C) 2026 James D. Mitchell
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

#include <cstdint>        // for uint8_t
#include <limits>         // for numeric_limits
#include <string>         // for basic_string, operator==
#include <type_traits>    // for is_unsigned_v
#include <unordered_set>  // for unordered_set
#include <utility>        // for move
#include <vector>         // for vector

#include "test-main.hpp"  // for LIBSEMIGROUPS_TEST_CASE

#include "libsemigroups/alphabet.hpp"       // for Alphabet
#include "libsemigroups/exception.hpp"      // for LibsemigroupsException
#include "libsemigroups/types.hpp"          // for word_type
#include "libsemigroups/words-helpers.hpp"  // for human_readable_letter

#include "libsemigroups/detail/containers.hpp"  // for StaticVector1
#include "libsemigroups/detail/report.hpp"      // for ReportGuard

namespace libsemigroups {
  using StaticVector = detail::StaticVector1<uint16_t, 64>;
  using literals::     operator""_w;
  using std::literals::operator""s;

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Alphabet",
                                   "000",
                                   "constructors",
                                   "[quick]",
                                   word_type,
                                   std::string,
                                   StaticVector) {
    using W = TestType;

    Alphabet<W> a;
    REQUIRE(a.empty());
    REQUIRE(a.size() == 0);
    REQUIRE(a.letters() == W());

    a.init(W({0, 1, 2}));
    REQUIRE(a.letters() == W({0, 1, 2}));
    REQUIRE(a.size() == 3);
    REQUIRE(!a.empty());

    Alphabet<W> aa(a);
    REQUIRE(aa.letters() == a.letters());

    Alphabet<W> b(std::move(a));
    REQUIRE(b.letters() == aa.letters());

    a = aa;
    REQUIRE(a.letters() == aa.letters());

    Alphabet<W> c;
    c = std::move(b);
    REQUIRE(c.letters() == aa.letters());

    c.init();
    REQUIRE(c.empty());
    REQUIRE(c.letters() == W());

    W           const_ref = {0, 2};
    Alphabet<W> d(const_ref);
    REQUIRE(d.letters() == const_ref);
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Alphabet",
                                   "001",
                                   "letters",
                                   "[quick]",
                                   word_type,
                                   std::string,
                                   StaticVector) {
    using W = TestType;

    Alphabet<W> a(W({0, 1, 2}));
    REQUIRE(a.letters() == W({0, 1, 2}));
    REQUIRE(a.letter_no_checks(0) == 0);
    REQUIRE(a.letter_no_checks(1) == 1);
    REQUIRE(a.letter_no_checks(2) == 2);
    REQUIRE(a.letter(0) == 0);
    REQUIRE(a.letter(1) == 1);
    REQUIRE(a.letter(2) == 2);
    REQUIRE_THROWS_AS(a.letter(3), LibsemigroupsException);

    REQUIRE(a.index_no_checks(0) == 0);
    REQUIRE(a.index_no_checks(1) == 1);
    REQUIRE(a.index_no_checks(2) == 2);
    REQUIRE(a.index(0) == 0);
    REQUIRE(a.index(1) == 1);
    REQUIRE(a.index(2) == 2);
    REQUIRE(a.contains(0));
    REQUIRE(a.contains(1));
    REQUIRE(a.contains(2));
    REQUIRE(!a.contains(3));
    REQUIRE_THROWS_AS(a.index(3), LibsemigroupsException);
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Alphabet",
                                   "002",
                                   "init by size",
                                   "[quick]",
                                   word_type,
                                   std::string,
                                   StaticVector) {
    using W = TestType;

    Alphabet<W> a(4);
    if constexpr (std::is_same_v<W, std::string>) {
      REQUIRE(a.letters() == "abcd");
    } else {
      REQUIRE(a.letters() == W({0, 1, 2, 3}));
    }

    a.init(1);
    if constexpr (std::is_same_v<W, std::string>) {
      REQUIRE(a.letters() == "a");
    } else {
      REQUIRE(a.letters() == W({0}));
    }
  }

  LIBSEMIGROUPS_TEST_CASE("Alphabet", "003", "init by size limits", "[quick]") {
    using words::human_readable_letter;

    std::string const letters = "abcdefghijklmnopqrstuvwxyzABCDEFGHI"
                                "JKLMNOPQRSTUVWXYZ0123456789";
    for (size_t i = 0; i < letters.size(); ++i) {
      REQUIRE(letters[i] == human_readable_letter<std::string>(i));
    }
    REQUIRE_THROWS_AS(human_readable_letter<std::string>(256),
                      LibsemigroupsException);

    Alphabet<std::string> a(256);
    REQUIRE(a.size() == 256);
    REQUIRE_EXCEPTION_MSG(a.init(257),
                          "the size of the alphabet is too large, expected a "
                          "value in the range [0, 257), but found 257");
    REQUIRE(a.size() == 256);
  }

  LIBSEMIGROUPS_TEST_CASE("Alphabet", "004", "duplicate letters", "[quick]") {
    Alphabet a(word_type({0, 1, 2}));
    REQUIRE_EXCEPTION_MSG(
        a.init(word_type({0, 1, 0})),
        "invalid alphabet [0, 1, 0], duplicate letter 0 found in position 2, "
        "first occurrence in position 0");
    REQUIRE(a.letters() == word_type({0, 1, 2}));

    Alphabet b("abc"s);
    REQUIRE_EXCEPTION_MSG(
        b.init("aba"),
        "invalid alphabet \"aba\", duplicate letter 'a' found in position 2, "
        "first occurrence in position 0");
    REQUIRE(b.letters() == "abc");

    Alphabet c(StaticVector({0, 1, 2}));
    REQUIRE_EXCEPTION_MSG(
        c.init(StaticVector({0, 1, 0})),
        "invalid alphabet [0, 1, 0], duplicate letter 0 found in position 2, "
        "first occurrence in position 0");
    REQUIRE(c.letters() == StaticVector({0, 1, 2}));
  }

  LIBSEMIGROUPS_TEST_CASE("Alphabet", "005", "letter validation", "[quick]") {
    Alphabet<std::string> empty;
    REQUIRE_EXCEPTION_MSG(
        empty.throw_if_letter_not_in_alphabet(0),
        "invalid letter (char with value) 0, there are no letters in the "
        "alphabet");

    Alphabet<std::string> a("ab");
    REQUIRE_NOTHROW(a.throw_if_letter_not_in_alphabet('a'));
    REQUIRE_NOTHROW(a.throw_if_letter_not_in_alphabet('b'));
    REQUIRE_EXCEPTION_MSG(a.throw_if_letter_not_in_alphabet('c'),
                          "invalid letter 'c', valid letters are \"ab\"");

    REQUIRE_EXCEPTION_MSG(a.throw_if_letter_not_in_alphabet(0),
                          "invalid letter (char with value) 0, valid letters "
                          "are \"ab\" == [97, 98]");
    if constexpr (std::is_unsigned_v<char>) {
      REQUIRE_EXCEPTION_MSG(a.throw_if_letter_not_in_alphabet(-109),
                            "invalid letter (char with value) 147, valid "
                            "letters are \"ab\" == [97, 98]");
    } else {
      REQUIRE_EXCEPTION_MSG(a.throw_if_letter_not_in_alphabet(-109),
                            "invalid letter (char with value) -109, valid "
                            "letters are \"ab\" == [97, 98]");
    }

    a.init(std::string({0, 1}));
    REQUIRE_EXCEPTION_MSG(
        a.throw_if_letter_not_in_alphabet('c'),
        "invalid letter 'c', valid letters are (char values) [0, 1]");
    if constexpr (std::is_unsigned_v<char>) {
      REQUIRE_EXCEPTION_MSG(a.throw_if_letter_not_in_alphabet(-109),
                            "invalid letter (char with value) 147, valid "
                            "letters are (char values) [0, 1]");
    } else {
      REQUIRE_EXCEPTION_MSG(a.throw_if_letter_not_in_alphabet(-109),
                            "invalid letter (char with value) -109, valid "
                            "letters are (char values) [0, 1]");
    }

    Alphabet b(word_type({0, 1}));
    REQUIRE_NOTHROW(b.throw_if_letter_not_in_alphabet(0));
    REQUIRE_NOTHROW(b.throw_if_letter_not_in_alphabet(1));
    REQUIRE_EXCEPTION_MSG(b.throw_if_letter_not_in_alphabet(2),
                          "invalid letter 2, valid letters are [0, 1]");
    REQUIRE_EXCEPTION_MSG(b.throw_if_letter_in_alphabet(1),
                          "the argument 1 already belongs to the alphabet "
                          "[0, 1], expected an unused letter");
    REQUIRE_NOTHROW(b.throw_if_letter_in_alphabet(2));

    a.init("ab");
    REQUIRE_EXCEPTION_MSG(a.throw_if_letter_in_alphabet('a'),
                          "the argument 'a' already belongs to the alphabet "
                          "\"ab\", expected an unused letter");
    REQUIRE_NOTHROW(a.throw_if_letter_in_alphabet('c'));

    word_type w = {0, 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 0, 1, 0, 1, 0, 1, 1};
    REQUIRE_NOTHROW(b.throw_if_letter_not_in_alphabet(w.begin(), w.end()));

    Alphabet<std::vector<uint8_t>> c(2);
    REQUIRE_EXCEPTION_MSG(c.throw_if_letter_not_in_alphabet(99),
                          "invalid letter 99, valid letters are [0, 1]");
    REQUIRE_EXCEPTION_MSG(c.throw_if_letter_not_in_alphabet(109),
                          "invalid letter 109, valid letters are [0, 1]");
  }

  LIBSEMIGROUPS_TEST_CASE("Alphabet",
                          "026",
                          "meaningful exception messages (std::string)",
                          "[quick]") {
    Alphabet alphabet(std::string({0, 1}));
    REQUIRE_EXCEPTION_MSG(alphabet.init(257),
                          "the size of the alphabet is too large, expected a "
                          "value in the range [0, 257), but found 257");
    REQUIRE_EXCEPTION_MSG(
        alphabet.init("aba"s),
        "invalid alphabet \"aba\", duplicate letter 'a' found in position "
        "2, first occurrence in position 0");
    REQUIRE_EXCEPTION_MSG(
        alphabet.init(std::string({0, 1, 0})),
        "invalid alphabet (char values) [0, 1, 0], duplicate letter (char "
        "with value) 0 found in position 2, first occurrence in position 0");
  }

  LIBSEMIGROUPS_TEST_CASE(
      "Alphabet",
      "027",
      "meaningful exception messages (std::vector<uint8_t>)",
      "[quick]") {
    Alphabet<std::vector<uint8_t>> alphabet;
    alphabet.init(2);
    REQUIRE_EXCEPTION_MSG(alphabet.init(257),
                          "the size of the alphabet is too large, expected a "
                          "value in the range [0, 257), but found 257");
    REQUIRE(alphabet.size() == 2);
    REQUIRE_EXCEPTION_MSG(std::ignore = alphabet.letter(3),
                          "expected a value in [0, 2), found 3");
    REQUIRE_EXCEPTION_MSG(
        alphabet.init(std::vector<uint8_t>({0, 1, 0})),
        "invalid alphabet [0, 1, 0], duplicate letter 0 found in position 2, "
        "first occurrence in position 0");
  }

  LIBSEMIGROUPS_TEST_CASE("Alphabet",
                          "006",
                          "add and remove letters",
                          "[quick]") {
    Alphabet<std::string> a("ab");
    a.add_letter('c');
    REQUIRE(a.letters() == "abc");
    REQUIRE(a.index('c') == 2);
    REQUIRE_EXCEPTION_MSG(a.add_letter('a'),
                          "the argument 'a' already belongs to the alphabet "
                          "\"abc\", expected an unused letter");

    a.remove_letter('b');
    REQUIRE(a.letters() == "ac");
    REQUIRE(a.index('c') == 1);
    REQUIRE(!a.contains('b'));
    REQUIRE_EXCEPTION_MSG(a.remove_letter('b'),
                          "the argument 'b' does not belong to the alphabet "
                          "\"ac\", expected an existing letter");
  }

  LIBSEMIGROUPS_TEST_CASE("Alphabet", "007", "first_unused_letter", "[quick]") {
    using words::human_readable_letter;
    Alphabet<std::string> alphabet("ab");

    REQUIRE(alphabet::first_unused_letter(alphabet) == 'c');
    alphabet.init("abcdefghijklmnopq");
    REQUIRE(alphabet::first_unused_letter(alphabet) == 'r');
    alphabet.init("abcdefghijklmnopqrstuvwxyz");
    REQUIRE(alphabet::first_unused_letter(alphabet) == 'A');
    alphabet.init("abcdefgijklmnopqrstuvwxyz");
    REQUIRE(alphabet::first_unused_letter(alphabet) == 'h');
    alphabet.init("abcdefghijklmnopqrstuvwxyzABCD"
                  "EFGHIJKLMNOPQRSTUVWXYZ");
    REQUIRE(alphabet::first_unused_letter(alphabet) == '0');
    alphabet.init("abcdefghijklmnopqrstuvwxyzABCD"
                  "EFGHIJKLMNOPQRSTUVWXYZ02");
    REQUIRE(alphabet::first_unused_letter(alphabet) == '1');
    std::string const letters = "abcdefghijklmnopqrstuvwxyzABCDEFGHI"
                                "JKLMNOPQRSTUVWXYZ0123456789";
    std::unordered_set<letter_type> set;
    for (size_t i = 0; i < letters.size(); ++i) {
      REQUIRE(letters[i] == human_readable_letter(i));
      REQUIRE(set.insert(letters[i]).second);
    }
    for (size_t i = letters.size(); i < 256; ++i) {
      REQUIRE(set.insert(human_readable_letter(i)).second);
    }
    REQUIRE_THROWS_AS(human_readable_letter(256), LibsemigroupsException);
    alphabet.init(256);
    REQUIRE_THROWS_AS(alphabet::first_unused_letter(alphabet),
                      LibsemigroupsException);
    REQUIRE_THROWS_AS(alphabet.init(257), LibsemigroupsException);
  }

  LIBSEMIGROUPS_TEST_CASE("Alphabet",
                          "008",
                          "add_letter (std::string)",
                          "[quick]") {
    using literals::operator""_w;

    {
      // TODO rm <std::string>
      Alphabet<std::string> alphabet("ab");
      alphabet::add_letter(alphabet);
      REQUIRE(alphabet.letters() == "abc");
    }
    {
      Alphabet<std::string> alphabet("ac");
      alphabet::add_letter(alphabet);
      REQUIRE(alphabet.letters() == "acb");
    }
    {
      Alphabet<std::string> alphabet("ac");
      alphabet.add_letter('b');
      REQUIRE(alphabet.letters() == "acb");
    }
    {
      Alphabet<std::string> alphabet("ac");
      REQUIRE_EXCEPTION_MSG(alphabet.add_letter('c'),
                            "the argument 'c' already belongs to the alphabet "
                            "\"ac\", expected an unused letter");
    }
  }

  LIBSEMIGROUPS_TEST_CASE("Alphabet",
                          "009",
                          "add_letter (word_type)",
                          "[quick]") {
    {
      Alphabet<word_type> alphabet({0, 1});
      alphabet::add_letter(alphabet);
      REQUIRE(alphabet.letters() == word_type({0, 1, 2}));
    }
    {
      Alphabet<word_type> alphabet({0, 2});
      alphabet::add_letter(alphabet);
      REQUIRE(alphabet.letters() == word_type({0, 2, 1}));
    }
    {
      Alphabet<word_type> alphabet({0, 2});
      alphabet.add_letter(1);
      REQUIRE(alphabet.letters() == word_type({0, 2, 1}));
    }
    {
      Alphabet<word_type> alphabet({0, 2});
      REQUIRE_EXCEPTION_MSG(alphabet.add_letter(2),
                            "the argument 2 already belongs to the alphabet "
                            "[0, 2], expected an unused letter");
    }
  }

  LIBSEMIGROUPS_TEST_CASE("Alphabet",
                          "029",
                          "add_letter (StaticVector)",
                          "[quick]") {
    Alphabet<StaticVector> alphabet(64);
    REQUIRE_EXCEPTION_MSG(
        alphabet.add_letter(65),
        "there are currently 64 letters in the alphabet, adding 1 new letter "
        "would exceed the max_size() (== 64) of the alphabet");

    REQUIRE(alphabet::first_unused_letter(alphabet) == 64);
    REQUIRE_EXCEPTION_MSG(
        alphabet::add_letter(alphabet),
        "there are currently 64 letters in the alphabet, adding 1 new letter "
        "would exceed the max_size() (== 64) of the alphabet");
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Alphabet",
                                   "010",
                                   "remove_letter",
                                   "[quick]",
                                   std::string,
                                   word_type,
                                   StaticVector) {
    using W = TestType;
    using words::human_readable_letter;

    Alphabet<W> alphabet(10);
    alphabet.remove_letter_no_checks(human_readable_letter<W>(4));
    alphabet.remove_letter(human_readable_letter<W>(7));
    alphabet.remove_letter_no_checks(human_readable_letter<W>(9));
    if constexpr (std::is_same_v<W, std::string>) {
      REQUIRE(alphabet.letters() == "abcdfgi");
    } else {
      REQUIRE(alphabet.letters() == W({0, 1, 2, 3, 5, 6, 8}));
    }
    REQUIRE(alphabet.index(human_readable_letter<W>(0)) == 0);
    REQUIRE(alphabet.index(human_readable_letter<W>(1)) == 1);
    REQUIRE(alphabet.index(human_readable_letter<W>(2)) == 2);
    REQUIRE(alphabet.index(human_readable_letter<W>(3)) == 3);
    REQUIRE_THROWS_AS(alphabet.index(human_readable_letter<W>(4)),
                      LibsemigroupsException);
    REQUIRE(alphabet.index(human_readable_letter<W>(5)) == 4);
    REQUIRE(alphabet.index(human_readable_letter<W>(6)) == 5);
    REQUIRE_THROWS_AS(alphabet.index(human_readable_letter<W>(7)),
                      LibsemigroupsException);
    REQUIRE(alphabet.index(human_readable_letter<W>(8)) == 6);
    REQUIRE_THROWS_AS(alphabet.index(human_readable_letter<W>(9)),
                      LibsemigroupsException);
    REQUIRE(alphabet.letter(0) == human_readable_letter<W>(0));
    REQUIRE(alphabet.letter(1) == human_readable_letter<W>(1));
    REQUIRE(alphabet.letter(2) == human_readable_letter<W>(2));
    REQUIRE(alphabet.letter(3) == human_readable_letter<W>(3));
    REQUIRE(alphabet.letter(4) == human_readable_letter<W>(5));
    REQUIRE(alphabet.letter(5) == human_readable_letter<W>(6));
    REQUIRE(alphabet.letter(6) == human_readable_letter<W>(8));

    REQUIRE_THROWS_AS(alphabet.remove_letter(human_readable_letter<W>(11)),
                      LibsemigroupsException);
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Alphabet",
                                   "011",
                                   "operator==/!=",
                                   "[quick]",
                                   word_type,
                                   StaticVector) {
    using W = TestType;
    Alphabet<W> alphabet1(5);
    Alphabet<W> alphabet2({0, 1, 2, 3, 4});
    REQUIRE(alphabet1 == alphabet2);
    alphabet2.init({1, 0, 2, 3, 4});
    REQUIRE(alphabet1 != alphabet2);
  }

  LIBSEMIGROUPS_TEST_CASE("Alphabet",
                          "012",
                          "operator==/!= - std::string",
                          "[quick]") {
    Alphabet<std::string> alphabet1(5);
    Alphabet<std::string> alphabet2("abcde");
    REQUIRE(alphabet1 == alphabet2);
    alphabet2.init("bacde");
    REQUIRE(alphabet1 != alphabet2);
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Alphabet",
                                   "013",
                                   "to_input_string",
                                   "[quick]",
                                   word_type,
                                   StaticVector) {
    using W = TestType;
    Alphabet<W> alphabet(5);
    REQUIRE(to_input_string(alphabet) == "Alphabet({0, 1, 2, 3, 4})");
    REQUIRE(to_input_string(alphabet, "[]") == "Alphabet([0, 1, 2, 3, 4])");
    REQUIRE_EXCEPTION_MSG(std::ignore = to_input_string(alphabet, ""),
                          "the 2nd argument (braces) must have length 2, but "
                          "found  of length 0");
    std::ostringstream ss;
    ss << alphabet;
    REQUIRE(ss.str() == to_input_string(alphabet));
  }

  LIBSEMIGROUPS_TEST_CASE("Alphabet", "014", "to_input_string", "[quick]") {
    Alphabet<std::string> alphabet(5);
    REQUIRE(to_input_string(alphabet) == "Alphabet(\"abcde\")");
    alphabet.init({0, 1, 2, 3, 4});
    REQUIRE(to_input_string(alphabet) == "Alphabet({0, 1, 2, 3, 4})");
    std::ostringstream ss;
    ss << alphabet;
    REQUIRE(ss.str() == to_input_string(alphabet));
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Alphabet",
                                   "015",
                                   "to_human_readable_repr",
                                   "[quick]",
                                   word_type,
                                   StaticVector) {
    using W = TestType;
    Alphabet<W> alphabet(5);
    REQUIRE(to_human_readable_repr(alphabet) == "<alphabet [0, 1, 2, 3, 4]>");
    alphabet.init(32);
    REQUIRE(to_human_readable_repr(alphabet) == "<alphabet with 32 letters>");
    alphabet.init(0);
    REQUIRE(to_human_readable_repr(alphabet) == "<alphabet with 0 letters>");
  }

  LIBSEMIGROUPS_TEST_CASE("Alphabet",
                          "016",
                          "to_human_readable_repr",
                          "[quick]") {
    Alphabet<std::string> alphabet(5);
    REQUIRE(to_human_readable_repr(alphabet) == "<alphabet \"abcde\">");
    alphabet.init({0, 1, 2, 3, 4});
    REQUIRE(to_human_readable_repr(alphabet)
            == "<alphabet (char values) [0, ..., 4]>");
    alphabet.init({4, 3, 0, 10, 13});
    REQUIRE(to_human_readable_repr(alphabet)
            == "<alphabet (char values) [4, 3, 0, 10, 13]>");
    alphabet.init(200);
    REQUIRE(to_human_readable_repr(alphabet) == "<alphabet with 200 letters>");
  }

  LIBSEMIGROUPS_TEST_CASE("Alphabet", "017", "to<Alphabet>", "[quick]") {
    Alphabet<std::string> alphabet(5);

    REQUIRE(to<Alphabet<word_type>>(alphabet).letters()
            == word_type({0, 1, 2, 3, 4}));
    REQUIRE(to<Alphabet<std::string>>(to<Alphabet<word_type>>(alphabet))
            == alphabet);
    REQUIRE(to<Alphabet<std::string>>(alphabet) == alphabet);
    REQUIRE(to<Alphabet<word_type>>(to<Alphabet<word_type>>(alphabet))
            == to<Alphabet<word_type>>(alphabet));
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Alphabet",
                                   "018",
                                   "in_alphabet",
                                   "[quick]",
                                   word_type,
                                   std::string,
                                   StaticVector) {
    using W = TestType;

    Alphabet<W> alphabet;

    // Alphabet not set, so everything false
    REQUIRE(!alphabet.contains(0));
    REQUIRE(!alphabet.contains(1));
    REQUIRE(!alphabet.contains(2));
    REQUIRE(!alphabet.contains(3));
    REQUIRE(!alphabet.contains(42));

    alphabet.init({0, 1, 2});
    REQUIRE(alphabet.contains(0));
    REQUIRE(alphabet.contains(1));
    REQUIRE(alphabet.contains(2));
    REQUIRE(!alphabet.contains(3));
    REQUIRE(!alphabet.contains(42));
  }

  LIBSEMIGROUPS_TEST_CASE("Alphabet",
                          "019",
                          "first_unused_letter/letter",
                          "[quick]") {
    using words::human_readable_letter;
    Alphabet alphabet("ab"s);

    REQUIRE(alphabet::first_unused_letter(alphabet) == 'c');
    alphabet.init("abcdefghijklmnopq"s);
    REQUIRE(alphabet::first_unused_letter(alphabet) == 'r');
    alphabet.init("abcdefghijklmnopqrstuvwxyz"s);
    REQUIRE(alphabet::first_unused_letter(alphabet) == 'A');
    alphabet.init("abcdefgijklmnopqrstuvwxyz"s);
    REQUIRE(alphabet::first_unused_letter(alphabet) == 'h');
    alphabet.init("abcdefghijklmnopqrstuvwxyzABCD"
                  "EFGHIJKLMNOPQRSTUVWXYZ"s);
    REQUIRE(alphabet::first_unused_letter(alphabet) == '0');
    alphabet.init("abcdefghijklmnopqrstuvwxyzABCD"
                  "EFGHIJKLMNOPQRSTUVWXYZ02"s);
    REQUIRE(alphabet::first_unused_letter(alphabet) == '1');
    std::string const letters = "abcdefghijklmnopqrstuvwxyzABCDEFGHI"
                                "JKLMNOPQRSTUVWXYZ0123456789";
    std::unordered_set<letter_type> set;
    for (size_t i = 0; i < letters.size(); ++i) {
      REQUIRE(letters[i] == human_readable_letter(i));
      REQUIRE(set.insert(letters[i]).second);
    }
    for (size_t i = letters.size(); i < 256; ++i) {
      REQUIRE(set.insert(human_readable_letter(i)).second);
    }
    REQUIRE_THROWS_AS(human_readable_letter(256), LibsemigroupsException);
    alphabet.init(256);
    REQUIRE_THROWS_AS(alphabet::first_unused_letter(alphabet),
                      LibsemigroupsException);
    REQUIRE_THROWS_AS(alphabet.init(257), LibsemigroupsException);
  }

  LIBSEMIGROUPS_TEST_CASE("Alphabet",
                          "020",
                          "add_letter(std::string)",
                          "[quick]") {
    using literals::operator""_w;

    {
      Alphabet alphabet("ab"s);
      alphabet::add_letter(alphabet);
      REQUIRE(alphabet.letters() == "abc");
    }
    {
      Alphabet alphabet("ac"s);
      alphabet::add_letter(alphabet);
      REQUIRE(alphabet.letters() == "acb");
    }
    {
      Alphabet alphabet("ac"s);
      alphabet.add_letter('b');
      REQUIRE(alphabet.letters() == "acb");
    }
    {
      Alphabet alphabet("ac"s);
      REQUIRE_EXCEPTION_MSG(alphabet.add_letter('c'),
                            "the argument 'c' already belongs to the alphabet "
                            "\"ac\", expected an unused letter");
    }
  }

  LIBSEMIGROUPS_TEST_CASE("Alphabet",
                          "021",
                          "add_letter (word_type)",
                          "[quick]") {
    {
      Alphabet alphabet(01_w);
      alphabet::add_letter(alphabet);
      REQUIRE(alphabet.letters() == 012_w);
    }
    {
      Alphabet alphabet(02_w);
      alphabet::add_letter(alphabet);
      REQUIRE(alphabet.letters() == 021_w);
    }
    {
      Alphabet alphabet(02_w);
      alphabet.add_letter(1);
      REQUIRE(alphabet.letters() == 021_w);
    }
    {
      Alphabet alphabet(02_w);
      REQUIRE_EXCEPTION_MSG(alphabet.add_letter(2),
                            "the argument 2 already belongs to the alphabet "
                            "[0, 2], expected an unused letter");
    }
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Alphabet",
                                   "022",
                                   "remove_letter",
                                   "[quick]",
                                   std::string,
                                   word_type,
                                   StaticVector) {
    using W = TestType;
    using words::human_readable_letter;

    Alphabet<W> alphabet;
    alphabet.init(10)
        .remove_letter_no_checks(human_readable_letter<W>(4))
        .remove_letter(human_readable_letter<W>(7))
        .remove_letter_no_checks(human_readable_letter<W>(9));
    if constexpr (std::is_same_v<W, std::string>) {
      REQUIRE(alphabet.letters() == "abcdfgi");
    } else {
      REQUIRE(alphabet.letters() == W({0, 1, 2, 3, 5, 6, 8}));
    }
    REQUIRE(alphabet.index(human_readable_letter<W>(0)) == 0);
    REQUIRE(alphabet.index(human_readable_letter<W>(1)) == 1);
    REQUIRE(alphabet.index(human_readable_letter<W>(2)) == 2);
    REQUIRE(alphabet.index(human_readable_letter<W>(3)) == 3);
    REQUIRE_THROWS_AS(alphabet.index(human_readable_letter<W>(4)),
                      LibsemigroupsException);
    REQUIRE(alphabet.index(human_readable_letter<W>(5)) == 4);
    REQUIRE(alphabet.index(human_readable_letter<W>(6)) == 5);
    REQUIRE_THROWS_AS(alphabet.index(human_readable_letter<W>(7)),
                      LibsemigroupsException);
    REQUIRE(alphabet.index(human_readable_letter<W>(8)) == 6);
    REQUIRE_THROWS_AS(alphabet.index(human_readable_letter<W>(9)),
                      LibsemigroupsException);
    REQUIRE(alphabet.letter(0) == human_readable_letter<W>(0));
    REQUIRE(alphabet.letter(1) == human_readable_letter<W>(1));
    REQUIRE(alphabet.letter(2) == human_readable_letter<W>(2));
    REQUIRE(alphabet.letter(3) == human_readable_letter<W>(3));
    REQUIRE(alphabet.letter(4) == human_readable_letter<W>(5));
    REQUIRE(alphabet.letter(5) == human_readable_letter<W>(6));
    REQUIRE(alphabet.letter(6) == human_readable_letter<W>(8));

    REQUIRE_THROWS_AS(alphabet.remove_letter(human_readable_letter<W>(11)),
                      LibsemigroupsException);
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Alphabet",
                                   "023",
                                   "throw_if_not_normalized",
                                   "[quick]",
                                   std::string,
                                   word_type,
                                   StaticVector) {
    Alphabet alphabet(TestType({0, 1, 2}));
    REQUIRE_NOTHROW(alphabet::throw_if_not_normalized(alphabet));
    alphabet.init(TestType({0, 2, 1}));
    REQUIRE_THROWS_AS(alphabet::throw_if_not_normalized(alphabet),
                      LibsemigroupsException);
    alphabet.init(TestType({10, 11, 12}));
    REQUIRE_THROWS_AS(alphabet::throw_if_not_normalized(alphabet),
                      LibsemigroupsException);
  }

  LIBSEMIGROUPS_TEST_CASE("Alphabet", "024", "is_normalized", "[quick]") {
    Alphabet<std::string> alphabet;
    REQUIRE(alphabet::is_normalized(alphabet));
    REQUIRE_NOTHROW(alphabet::throw_if_not_normalized(alphabet));

    alphabet.init(std::string{2, 1, 0});
    REQUIRE(!alphabet::is_normalized(alphabet));
    REQUIRE_EXCEPTION_MSG(alphabet::throw_if_not_normalized(alphabet),
                          "the 1st argument (presentation) must have sorted "
                          "alphabet, found (char values) [2, 1, 0]");

    alphabet.init(std::string{0, 1, 4});
    REQUIRE(!alphabet::is_normalized(alphabet));
    REQUIRE_EXCEPTION_MSG(
        alphabet::throw_if_not_normalized(alphabet),
        "the 1st argument (presentation) has invalid "
        "alphabet, expected [0, ..., 2] found (char values) [0, 1, 4]");

    alphabet.init(std::string{0, 1, 2});
    REQUIRE(alphabet::is_normalized(alphabet));
    REQUIRE_NOTHROW(alphabet::throw_if_not_normalized(alphabet));
  }

  LIBSEMIGROUPS_TEST_CASE("Alphabet",
                          "025",
                          "set alphabet from Alphabet",
                          "[quick]") {
    Alphabet<std::string> alphabet;

    Alphabet const copy_alphabet("ab"s);

    alphabet = copy_alphabet;

    REQUIRE(alphabet.letters() == "ab");
    REQUIRE(copy_alphabet.letters() == "ab");

    Alphabet move_alphabet("xyz"s);
    alphabet = std::move(move_alphabet);

    REQUIRE(alphabet.letters() == "xyz");

    Alphabet invalid_alphabet("ab"s);
#ifndef LIBSEMIGROUPS_DEBUG
    // If debug mode is enabled, then the next line triggers an assertion,
    // which means we can't really run this in debug mode.
    invalid_alphabet.add_letter_no_checks('a');
    REQUIRE_THROWS_AS(validate(invalid_alphabet), LibsemigroupsException);
    REQUIRE(alphabet.letters() == "xyz");
#endif
  }

  LIBSEMIGROUPS_TEST_CASE("Alphabet", "028", "max_size", "[quick]") {
    REQUIRE(Alphabet<std::string>().max_size() == 256);
    REQUIRE(Alphabet<std::vector<uint8_t>>().max_size() == 256);
    REQUIRE(Alphabet<detail::StaticVector1<uint8_t, 64>>().max_size() == 64);
    REQUIRE(Alphabet<detail::StaticVector1<uint8_t, 300>>().max_size() == 256);
    REQUIRE(Alphabet<std::vector<uint16_t>>().max_size() == 65536);
    REQUIRE(Alphabet<std::vector<int16_t>>().max_size() == 65536);
  }

  LIBSEMIGROUPS_TEST_CASE("Alphabet", "030", "letter value limits", "[quick]") {
    using words::human_readable_letter;

    SECTION("all 256 byte values are usable") {
      using Word = std::vector<uint8_t>;
      REQUIRE(human_readable_letter<Word>(255) == 255);
      REQUIRE_EXCEPTION_MSG(human_readable_letter<Word>(256),
                            "expected the argument to be in the range "
                            "[0, 256), found 256");
      Alphabet<Word> alphabet(256);
      REQUIRE_EXCEPTION_MSG(alphabet::first_unused_letter(alphabet),
                            "the argument (Alphabet) already has the maximum "
                            "size of 256, there are no unused letters");
    }

    SECTION("counting signed 32-bit letters does not overflow") {
      using Word = std::vector<int32_t>;
      REQUIRE(alphabet::first_unused_letter(Alphabet<Word>{}) == 0);
      if constexpr (std::numeric_limits<size_t>::digits > 32) {
        constexpr auto count = Alphabet<Word>::number_of_letter_values();
        REQUIRE(count == (uint64_t{1} << 32));
        REQUIRE_EXCEPTION_MSG(human_readable_letter<Word>(count),
                              "expected the argument to be in the range "
                              "[0, 4294967296), found 4294967296");
      }
    }

    SECTION("the largest size_t is a valid letter index") {
      constexpr auto max = std::numeric_limits<size_t>::max();
      REQUIRE(human_readable_letter<std::vector<size_t>>(max) == max);
    }
  }
}  // namespace libsemigroups
