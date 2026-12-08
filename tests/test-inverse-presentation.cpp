//
// libsemigroups - C++ library for semigroups and monoids
// Copyright (C) 2022-2026 James D. Mitchell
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

#include <cstdint>      // for int8_t, uint16_t
#include <limits>       // for numeric_limits
#include <string>       // for string, operator""s
#include <type_traits>  // for is_same_v
#include <utility>      // for move
#include <vector>       // for vector

#include "test-main.hpp"  // for LIBSEMIGROUPS_TEST_CASE

#include "libsemigroups/alphabet-class.hpp"        // for Alphabet
#include "libsemigroups/alphabet-helpers.hpp"      // for add_letter
#include "libsemigroups/constants.hpp"             // for UNDEFINED
#include "libsemigroups/exception.hpp"             // for LibsemigroupsException
#include "libsemigroups/inverse-presentation.hpp"  // for InversePresentation
#include "libsemigroups/presentation-helpers.hpp"  // for add_rule
#include "libsemigroups/types.hpp"                 // for word_type
#include "libsemigroups/words-helpers.hpp"         // for operator""_w

#include "libsemigroups/detail/containers.hpp"  // for StaticVector1

namespace libsemigroups {

  using literals::operator""_w;
  using StaticVector = detail::StaticVector1<uint16_t, 64>;
  using std::literals::operator""s;

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "058",
                          "to_human_readable_repr",
                          "[quick]") {
    InversePresentation<word_type> ip(0123_w, 0123_w);
    presentation::add_rule_no_checks(ip, 000_w, 13_w);
    REQUIRE(to_human_readable_repr(ip)
            == "<inverse semigroup presentation with 4 letters, 1 rule, and "
               "length 5>");
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("InversePresentation",
                                   "062",
                                   "constructors",
                                   "[quick]",
                                   word_type,
                                   std::string,
                                   StaticVector) {
    using W = TestType;

    InversePresentation ip(W({0, 1, 2}), W({0, 1, 2}));
    // intentionally invalidate the object
    ip.inverses_v4().init();
    presentation::add_rule_no_checks(ip, W({0, 0, 0}), W({0}));
    REQUIRE(ip.rules.size() == 2);
    presentation::add_rule(ip, W({0, 0, 0}), W({0}));
    REQUIRE_THROWS_AS(validate(ip), LibsemigroupsException);
    REQUIRE_EXCEPTION_MSG(ip.inverse(0), "no inverses have been defined");
    ip.inverses_v4().init(W({2, 1, 0}));
    validate(ip);
    validate(ip);
    InversePresentation<W> pp(ip);
    validate(pp);
    REQUIRE(pp.alphabet_v4().letters() == ip.alphabet_v4().letters());
    REQUIRE(pp.rules == ip.rules);
    REQUIRE(pp.inverses_v4().letters() == ip.inverses_v4().letters());

    InversePresentation<W> q(std::move(ip));
    validate(q);
    REQUIRE(q.alphabet_v4().letters() == pp.alphabet_v4().letters());
    REQUIRE(q.rules == pp.rules);
    REQUIRE(q.inverses_v4().letters() == pp.inverses_v4().letters());

    ip = q;
    validate(ip);
    REQUIRE(q.alphabet_v4().letters() == ip.alphabet_v4().letters());
    REQUIRE(q.rules == ip.rules);
    REQUIRE(q.inverses_v4().letters() == ip.inverses_v4().letters());

    ip = std::move(q);
    validate(ip);
    REQUIRE(pp.alphabet_v4().letters() == ip.alphabet_v4().letters());
    REQUIRE(pp.rules == ip.rules);
    REQUIRE(pp.inverses_v4().letters() == ip.inverses_v4().letters());
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("InversePresentation",
                                   "007",
                                   "init with an alphabet and inverses",
                                   "[quick][inverse-presentation]",
                                   word_type,
                                   std::string,
                                   StaticVector) {
    using W = TestType;

    InversePresentation p(W({'a', 'A'}), W({'A', 'a'}));
    p.contains_empty_word(true);
    presentation::add_rule(p, W({'a', 'A'}), W{});

    W const letters({'x', 'y', 'Y'});
    W const inverse_letters({'x', 'Y', 'y'});

    SECTION("copy from const alphabets") {
      Alphabet const alphabet(letters);
      Alphabet const inverses(inverse_letters);
      REQUIRE(&p.init(alphabet, inverses) == &p);
      REQUIRE(alphabet.letters() == letters);
      REQUIRE(inverses.letters() == inverse_letters);
    }

    SECTION("move from temporary alphabets") {
      REQUIRE(&p.init(Alphabet(letters), Alphabet(inverse_letters)) == &p);
    }

    SECTION("copy from const words") {
      REQUIRE(&p.init(letters, inverse_letters) == &p);
    }

    SECTION("move from temporary words") {
      REQUIRE(&p.init(W(letters), W(inverse_letters)) == &p);
    }

    REQUIRE(p.alphabet_v4().letters() == letters);
    REQUIRE(p.inverses_v4().letters() == inverse_letters);
    REQUIRE(p.inverse('y') == 'Y');
    REQUIRE(p.rules.empty());
    REQUIRE_FALSE(p.contains_empty_word());
    REQUIRE_NOTHROW(validate(p));
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "063",
                          "constructed from Presentation",
                          "[quick]") {
    Presentation<word_type> p;
    p.contains_empty_word(true);

    InversePresentation<word_type> ip(p);
    REQUIRE(ip.contains_empty_word());
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "064",
                          "check inverses copied",
                          "[quick]") {
    InversePresentation p("abcABC"s, "ABCabc"s);
    REQUIRE(p.inverses_v4().letters() == "ABCabc");

    InversePresentation copy(p);
    REQUIRE(copy.inverses_v4().letters() == "ABCabc");
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("InversePresentation",
                                   "065",
                                   "construct from presentation",
                                   "[quick]",
                                   word_type,
                                   std::string,
                                   StaticVector) {
    using W = TestType;
    Presentation p(W({0, 1, 2}));
    presentation::add_rule_no_checks(p, W({0, 0, 0}), W({0}));
    presentation::add_rule(p, W({0, 0, 0}), W({0}));
    InversePresentation ip(p);
    REQUIRE_THROWS_AS(validate(ip), LibsemigroupsException);
    REQUIRE(ip.alphabet_v4().letters() == p.alphabet_v4().letters());
    REQUIRE(ip.rules == ip.rules);
    REQUIRE(ip.inverses_v4().letters() == W({}));

    InversePresentation ip2(std::move(p));
    REQUIRE_THROWS_AS(validate(ip2), LibsemigroupsException);
    REQUIRE(ip2.alphabet_v4().letters() == ip.alphabet_v4().letters());
    REQUIRE(ip2.rules == ip.rules);
    REQUIRE(ip2.inverses_v4().letters() == W({}));
    REQUIRE(ip == ip2);

    ip.inverses_v4().init({2, 1, 0});
    REQUIRE(ip != ip2);
    validate(ip);
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("InversePresentation",
                                   "066",
                                   "inverses",
                                   "[quick]",
                                   word_type,
                                   std::string,
                                   StaticVector) {
    using W = TestType;
    InversePresentation ip(W({0, 1, 2}), W());
    presentation::add_rule_no_checks(ip, W({0, 0, 0}), W({0}));
    presentation::add_rule(ip, W({0, 0, 0}), W({0}));
    REQUIRE_THROWS_AS(ip.inverses_v4().init({0, 0, 0}), LibsemigroupsException);
    ip.inverses_v4().init({1, 2, 0});
    REQUIRE_THROWS_AS(validate(ip), LibsemigroupsException);
    REQUIRE_THROWS_AS(ip.inverses_v4().init({0, 0, 0}), LibsemigroupsException);
    REQUIRE_THROWS_AS(ip.inverses_v4().init({0, 1, 2, 0}),
                      LibsemigroupsException);
    ip.inverses_v4().init({0, 1, 3});
    REQUIRE_THROWS_AS(validate(ip), LibsemigroupsException);
    ip.inverses_v4().init({2, 1, 0});
    REQUIRE(ip.inverses_v4().letters() == W({2, 1, 0}));
    REQUIRE(ip.inverse(0) == 2);
    REQUIRE(ip.inverse(1) == 1);
    REQUIRE(ip.inverse(2) == 0);
    validate(ip);
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "067",
                          "fluent modifiers",
                          "[quick]") {
    InversePresentation p("aA"s, "Aa"s);

    static_assert(std::is_same_v<decltype(p.alphabet_v4().letters()),
                                 std::string const&>);
    static_assert(std::is_same_v<decltype(p.contains_empty_word()), bool>);

    p.contains_empty_word(true);

    REQUIRE(p.alphabet_v4().letters() == "aA");
    REQUIRE(p.inverses_v4().letters() == "Aa");
    REQUIRE(p.contains_empty_word());

    REQUIRE(&p.init() == &p);
    REQUIRE(p.alphabet_v4().empty());
    REQUIRE(p.inverses_v4().letters().empty());
    REQUIRE_FALSE(p.contains_empty_word());

    InversePresentation<word_type> q;
    static_assert(
        std::is_same_v<decltype(alphabet::add_letter(q.alphabet_v4())),
                       InversePresentation<word_type>::native_letter_type>);
    word_type lhs = {0, 0};
    word_type rhs = {1};

    q.alphabet_v4().init(word_type({0, 1}));
    q.alphabet_v4().add_letter(2).remove_letter(2);
    q.alphabet_v4().add_letter_no_checks(2).remove_letter_no_checks(2);

    q.add_rule_no_checks(lhs.cbegin(), lhs.cend(), rhs.cbegin(), rhs.cend())
        .add_rule(lhs.cbegin(), lhs.cend(), rhs.cbegin(), rhs.cend())
        .alphabet_from_rules();
    q.inverses_v4().init(10_w);
    REQUIRE(q.alphabet_v4().letters() == 01_w);
    REQUIRE(q.inverses_v4().letters() == 10_w);
    REQUIRE(q.rules == std::vector<word_type>({lhs, rhs, lhs, rhs}));
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "068",
                          "change_alphabet",
                          "[quick]") {
    InversePresentation p("102345"s, "013254"s);
    presentation::add_rule(p, "102"s, "345"s);

    std::string new_alphabet = "012345";
    presentation::change_alphabet(p, new_alphabet);

    REQUIRE(new_alphabet == "012345");
    REQUIRE(p.alphabet_v4().letters() == "012345");
    REQUIRE(p.rules == std::vector({"012"s, "345"s}));
    REQUIRE(p.inverses_v4().letters() == "103254");
    REQUIRE_NOTHROW(validate(p));

    presentation::change_alphabet(p, "abcdef"s);

    REQUIRE(p.alphabet_v4().letters() == "abcdef");
    REQUIRE(p.rules == std::vector({"abc"s, "def"s}));
    REQUIRE(p.inverses_v4().letters() == "badcfe");
    REQUIRE_NOTHROW(validate(p));

    presentation::change_alphabet(p, "abcdef"s);
    REQUIRE(p.alphabet_v4().letters() == "abcdef");
    REQUIRE(p.rules == std::vector({"abc"s, "def"s}));
    REQUIRE(p.inverses_v4().letters() == "badcfe");

    REQUIRE_THROWS_AS(presentation::change_alphabet(p, "abc"s),
                      LibsemigroupsException);
    REQUIRE_THROWS_AS(presentation::change_alphabet(p, "abcdea"s),
                      LibsemigroupsException);
    REQUIRE(p.alphabet_v4().letters() == "abcdef");
    REQUIRE(p.rules == std::vector({"abc"s, "def"s}));
    REQUIRE(p.inverses_v4().letters() == "badcfe");

    InversePresentation q("ab"s, "ba"s);
    q.rules = {"ba"s, "a"s};
    REQUIRE_EXCEPTION_MSG(
        presentation::change_alphabet(q, std::move(q.rules[0])),
        "the new alphabet \"ba\" cannot be one of the rules of the "
        "presentation, but it is item 0 in the rules");
    REQUIRE(q.alphabet_v4().letters() == "ab");
    REQUIRE(q.rules == std::vector({"ba"s, "a"s}));
    REQUIRE(q.inverses_v4().letters() == "ba");

    q.rules      = {"ab"s, "ba"s};
    new_alphabet = "xy";
    presentation::change_alphabet_no_checks(q, new_alphabet);
    REQUIRE(new_alphabet == "xy");
    REQUIRE(q.alphabet_v4().letters() == "xy");
    REQUIRE(q.rules == std::vector({"xy"s, "yx"s}));
    REQUIRE(q.inverses_v4().letters() == "yx");

    presentation::change_alphabet_no_checks(q, "ab"s);
    REQUIRE(q.alphabet_v4().letters() == "ab");
    REQUIRE(q.rules == std::vector({"ab"s, "ba"s}));
    REQUIRE(q.inverses_v4().letters() == "ba");

    REQUIRE_THROWS_AS(presentation::change_alphabet(q, "xyz"s),
                      LibsemigroupsException);
    REQUIRE(q.alphabet_v4().letters() == "ab");
    REQUIRE(q.rules == std::vector({"ab"s, "ba"s}));
    REQUIRE(q.inverses_v4().letters() == "ba");
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "102",
                          "inverse_alphabet_no_checks (word_type)",
                          "[quick]") {
    InversePresentation p(0123_w, 2301_w);
    REQUIRE(presentation::inverse_alphabet_no_checks(p) == "01"_w);

    p.alphabet_v4().init(0213_w);
    p.inverses_v4().init(2031_w);
    REQUIRE(presentation::inverse_alphabet_no_checks(p) == "01"_w);

    p.alphabet_v4().init(0213_w);
    p.inverses_v4().init(2013_w);
    REQUIRE(presentation::inverse_alphabet_no_checks(p) == "013"_w);
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "103",
                          "inverse_alphabet_no_checks (std::string)",
                          "[quick]") {
    InversePresentation p("abAB"s, "ABab"s);

    REQUIRE(presentation::inverse_alphabet_no_checks(p) == "ab");

    p.alphabet_v4().init("aAbB");
    p.inverses_v4().init("AaBb");
    REQUIRE(presentation::inverse_alphabet_no_checks(p) == "ab");

    p.alphabet_v4().init("aAbB");
    p.inverses_v4().init("AabB");
    REQUIRE(presentation::inverse_alphabet_no_checks(p) == "abB");
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "104",
                          "normalize_alphabet (word_type)",
                          "[quick]") {
    InversePresentation p(word_type({5, 7, 3, 9}), word_type({7, 5, 9, 3}));
    presentation::add_rule(p, word_type({5, 3, 7}), word_type({9, 5}));

    presentation::normalize_alphabet(p);

    REQUIRE(p.alphabet_v4().letters() == word_type({0, 1, 2, 3}));
    REQUIRE(p.rules == std::vector<word_type>({{0, 2, 1}, {3, 0}}));
    REQUIRE(p.inverses_v4().letters() == word_type({1, 0, 3, 2}));
    REQUIRE_NOTHROW(validate(p));
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "105",
                          "normalize_alphabet (std::string)",
                          "[quick]") {
    InversePresentation p("xXyY"s, "XxYy"s);
    presentation::add_rule(p, "xyX"s, "Yx"s);

    presentation::normalize_alphabet(p);
    REQUIRE(alphabet::is_normalized(p.alphabet_v4()));

    REQUIRE(p.alphabet_v4().letters() == std::string({0, 1, 2, 3}));
    REQUIRE(p.rules
            == std::vector({std::string({0, 2, 1}), std::string({3, 0})}));
    REQUIRE(p.inverses_v4().letters() == std::string({1, 0, 3, 2}));
    REQUIRE_NOTHROW(validate(p));
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "106",
                          "make_semigroup",
                          "[quick]") {
    SECTION("the new identity is self-inverse") {
      InversePresentation p("aA"s, "Aa"s);
      p.contains_empty_word(true);
      presentation::add_rule(p, "aA"s, ""s);

      auto const id = presentation::make_semigroup(p);
      REQUIRE_FALSE(p.contains_empty_word());
      REQUIRE(p.rules.at(1) == std::string(1, id));
      REQUIRE(p.inverse('a') == 'A');
      REQUIRE(p.inverse('A') == 'a');
      REQUIRE(p.inverse(id) == id);
      REQUIRE_NOTHROW(validate(p));

      auto const converted = p;
      REQUIRE(presentation::make_semigroup(p) == UNDEFINED);
      REQUIRE(p == converted);
      REQUIRE_FALSE(p.contains_empty_word());
    }

    SECTION("the largest signed letter can be the new identity") {
      auto constexpr max_letter = std::numeric_limits<int8_t>::max();
      auto constexpr min_letter = std::numeric_limits<int8_t>::min();
      Alphabet<std::vector<int8_t>> const alphabet(max_letter);
      InversePresentation                 p(alphabet, alphabet);
      p.contains_empty_word(true);

      auto const id = presentation::make_semigroup(p);
      REQUIRE(static_cast<int>(id) == min_letter);
      REQUIRE(p.alphabet_v4().letters().back() == id);
      REQUIRE(p.inverses_v4().size() == p.alphabet_v4().size());
      REQUIRE(p.inverse(id) == id);
      REQUIRE_NOTHROW(validate(p));
    }
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "069",
                          "remove_redundant_generators",
                          "[quick]") {
    InversePresentation<std::string> p("abAB"s, "ABab"s);
    presentation::add_rule(p, "b"s, "aa"s);
    presentation::add_rule(p, "Ba"s, "aB"s);

    presentation::remove_redundant_generators(p);

    REQUIRE(p.alphabet_v4().letters() == "aA");
    REQUIRE(p.rules == std::vector<std::string>({"AAa", "aAA"}));
    REQUIRE(p.inverses_v4().letters() == "Aa");
    REQUIRE_NOTHROW(validate(p));
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation", "108", "invert", "[quick]") {
    InversePresentation p("abAB"s, "ABab"s);
    p.contains_empty_word(true);

    std::string const input    = "BBaaBaAABA";
    std::string const expected = "abaaAbAAbb";
    std::string       word     = input;

    presentation::invert_inplace_no_checks(p, word);
    REQUIRE(word == expected);

    word = input;
    presentation::invert_inplace(p, word);
    REQUIRE(word == expected);

    REQUIRE(presentation::invert_no_checks(p, input) == expected);
    REQUIRE(input == "BBaaBaAABA");
    REQUIRE(presentation::invert(p, input) == expected);
    REQUIRE(presentation::invert(p, expected) == input);
    REQUIRE(presentation::invert(p, ""s).empty());

    InversePresentation q(0123_w, 2301_w);
    word_type const     input_w    = 3300302232_w;
    word_type const     expected_w = 0100212211_w;
    word_type           word_w     = input_w;

    presentation::invert_inplace_no_checks(q, word_w);
    REQUIRE(word_w == expected_w);
    REQUIRE(presentation::invert_no_checks(q, input_w) == expected_w);

    word_w = input_w;
    presentation::invert_inplace(q, word_w);
    REQUIRE(word_w == expected_w);
    REQUIRE(presentation::invert(q, input_w) == expected_w);

    word = "aBx";
    REQUIRE_THROWS_AS(presentation::invert_inplace(p, word),
                      LibsemigroupsException);
    REQUIRE(word == "aBx");
    REQUIRE_THROWS_AS(presentation::invert(p, word), LibsemigroupsException);

    InversePresentation invalid("abAB"s, "ABax"s);
    word = input;
    REQUIRE_THROWS_AS(presentation::invert_inplace(invalid, word),
                      LibsemigroupsException);
    REQUIRE(word == input);
    REQUIRE_THROWS_AS(presentation::invert(invalid, word),
                      LibsemigroupsException);
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("InversePresentation",
                                   "001",
                                   "replace_word_with_new_generator x1",
                                   "[quick]",
                                   std::string,
                                   word_type,
                                   StaticVector) {
    InversePresentation p(TestType({0, 1}), TestType({1, 0}));
    p.contains_empty_word(true);

    p.rules = {{0, 1, 0, 1, 0, 1, 0, 1, 0, 1}, {}};

    auto [x, X]
        = presentation::replace_word_with_new_generator(p, TestType({0, 1}));

    REQUIRE_NOTHROW(validate(p));

    REQUIRE(p.inverse(x) == X);
    REQUIRE(p.inverse(X) == x);

    TestType w({1, 0});
    REQUIRE(presentation::invert(p, TestType({1, 0})) == TestType({1, 0}));

    REQUIRE(p.alphabet_v4().size() == 4);
    REQUIRE(p.inverses_v4().size() == 4);

    REQUIRE(p.rules
            == std::vector({TestType({x, x, x, x, x}),
                            TestType({}),
                            TestType({x}),
                            TestType({0, 1})}));
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("InversePresentation",
                                   "002",
                                   "Tietze x2",
                                   "[quick][presentation]",
                                   std::vector<uint8_t>,
                                   std::string) {
    using Letter = typename TestType::value_type;

    size_t max_alphabet = std::numeric_limits<Letter>::max()
                          - std::numeric_limits<Letter>::min() + 1;

    InversePresentation<TestType> p;
    p.alphabet_v4().init(max_alphabet - 2);
    p.rules = {{0, 1}, {0}};

    REQUIRE_NOTHROW(
        presentation::replace_word_with_new_generator(p, TestType({0})));
    REQUIRE(p.alphabet_v4().size() == max_alphabet);
    p.alphabet_v4().init(max_alphabet - 1);
    REQUIRE_EXCEPTION_MSG(
        presentation::replace_word_with_new_generator(p, {1}),
        "there are currently 255 letters in the alphabet, adding a new letter "
        "and its inverse would exceed the capacity of "
        "Presentation<Word>::native_letter_type, which is 256");
    REQUIRE(p.alphabet_v4().size() == max_alphabet - 1);

    p.alphabet_v4().init(max_alphabet - 2);
    REQUIRE_EXCEPTION_MSG(
        presentation::replace_word_with_new_generator(p, TestType({})),
        "the arguments must not describe the empty word");
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("InversePresentation",
                                   "003",
                                   "greedy_reduce_length",
                                   "[quick][presentation]",
                                   std::vector<uint8_t>,
                                   std::string) {
    InversePresentation p(TestType({0, 1}), TestType({1, 0}));
    p.contains_empty_word(true);

    p.rules = {{0, 1, 0, 1, 0, 1, 0, 1, 0, 1}, {}};

    presentation::greedy_reduce_length(p);
    // REQUIRE(p.rules
    //         == std::vector<TestType>({{2, 2, 2, 2, 2}, {}, {2}, {0, 1}}));
    REQUIRE_NOTHROW(validate(p));

    REQUIRE(p.alphabet_v4().size() == 4);
    REQUIRE(p.inverses_v4().size() == 4);
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("InversePresentation",
                                   "004",
                                   "reduce_length_and_number_of_gens",
                                   "[quick][presentation]",
                                   word_type,
                                   std::string) {
    InversePresentation p(TestType({0, 1}), TestType({1, 0}));
    p.contains_empty_word(true);

    p.rules = {{0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1}, {}};

    presentation::greedy_reduce_length_and_number_of_gens(p);
    REQUIRE_NOTHROW(validate(p));

    REQUIRE(p.alphabet_v4().size() == 4);
    REQUIRE(p.inverses_v4().size() == 4);
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("InversePresentation",
                                   "005",
                                   "alphabet_from_rules",
                                   "[quick][presentation]",
                                   word_type,
                                   std::string) {
    InversePresentation p("abc"s, "bac"s);
    p.rules = {"bac", "cab"};
    REQUIRE_NOTHROW(validate(p));
    REQUIRE_EXCEPTION_MSG(
        p.alphabet_from_rules(),
        "some inverses have been specified explicitly, please "
        "explicitly set the alphabet too");
    REQUIRE(p.alphabet_v4().letters() == "abc");
    REQUIRE(p.inverses_v4().letters() == "bac");
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "006",
                          "to-func when narrowing and too many letters",
                          "[quick][presentation]") {
    {
      Presentation<std::vector<uint8_t>> p;
      p.alphabet_v4().init(130);

      REQUIRE_EXCEPTION_MSG(
          std::ignore = v4::to<InversePresentation>(p),
          "the alphabet of the argument (a presentation) is too large to "
          "permit the returned presentation to have a normalized alphabet, "
          "expected size at most 128, but found 130");
    }
    {
      Presentation<StaticVector> p;
      p.alphabet_v4().init(33);

      REQUIRE_EXCEPTION_MSG(
          std::ignore = v4::to<InversePresentation>(p),
          "the size of the alphabet of the argument is too large for the "
          "Result type, expected a value in the range [0, 33), but found 33");
    }
  }
}  // namespace libsemigroups
