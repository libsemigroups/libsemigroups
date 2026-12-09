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

#include <cstddef>  // for size_t
#include <cstdint>  // for int8_t, uint16_t
#include <limits>   // for numeric_limits
#include <string>   // for string, operator""s
#include <tuple>    // for ignore
#include <utility>  // for move
#include <vector>   // for vector

#include "test-main.hpp"  // for LIBSEMIGROUPS_TEST_CASE

#include "libsemigroups/alphabet-class.hpp"    // for Alphabet
#include "libsemigroups/alphabet-helpers.hpp"  // for is_normalized
#include "libsemigroups/constants.hpp"         // for UNDEFINED
#include "libsemigroups/exception.hpp"         // for LibsemigroupsException
#include "libsemigroups/inverse-presentation-class.hpp"  // for InversePresentation
#include "libsemigroups/inverse-presentation-helpers.hpp"  // for invert, normalize_alphabet
#include "libsemigroups/presentation-helpers.hpp"  // for add_rule
#include "libsemigroups/types.hpp"                 // for word_type
#include "libsemigroups/words-helpers.hpp"         // for operator""_w

#include "libsemigroups/detail/containers.hpp"  // for StaticVector1

namespace libsemigroups {

  using literals::operator""_w;
  using StaticVector = detail::StaticVector1<uint16_t, 64>;
  using std::literals::operator""s;

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "008",
                          "to_human_readable_repr",
                          "[quick][inverse-presentation-helpers]") {
    InversePresentation<word_type> ip(0123_w, 0123_w);
    presentation::add_rule_no_checks(ip, 000_w, 13_w);
    REQUIRE(to_human_readable_repr(ip)
            == "<inverse semigroup presentation with 4 letters, 1 rule, and "
               "length 5>");
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "009",
                          "change_alphabet",
                          "[quick][inverse-presentation-helpers]") {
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
                          "010",
                          "inverse_alphabet_no_checks (word_type)",
                          "[quick][inverse-presentation-helpers]") {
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
                          "011",
                          "inverse_alphabet_no_checks (std::string)",
                          "[quick][inverse-presentation-helpers]") {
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
                          "012",
                          "normalize_alphabet (word_type)",
                          "[quick][inverse-presentation-helpers]") {
    InversePresentation p(word_type({5, 7, 3, 9}), word_type({7, 5, 9, 3}));
    presentation::add_rule(p, word_type({5, 3, 7}), word_type({9, 5}));

    presentation::normalize_alphabet(p);

    REQUIRE(p.alphabet_v4().letters() == word_type({0, 1, 2, 3}));
    REQUIRE(p.rules == std::vector<word_type>({{0, 2, 1}, {3, 0}}));
    REQUIRE(p.inverses_v4().letters() == word_type({1, 0, 3, 2}));
    REQUIRE_NOTHROW(validate(p));
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "013",
                          "normalize_alphabet (std::string)",
                          "[quick][inverse-presentation-helpers]") {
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
                          "014",
                          "make_semigroup",
                          "[quick][inverse-presentation-helpers]") {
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
                          "015",
                          "remove_redundant_generators",
                          "[quick][inverse-presentation-helpers]") {
    InversePresentation<std::string> p("abAB"s, "ABab"s);
    SECTION("generator equals a nonempty word") {
      presentation::add_rule(p, "b"s, "aa"s);
      presentation::add_rule(p, "Ba"s, "aB"s);

      presentation::remove_redundant_generators(p);

      REQUIRE(p.alphabet_v4().letters() == "aA");
      REQUIRE(p.rules == std::vector<std::string>({"AAa", "aAA"}));
      REQUIRE(p.inverses_v4().letters() == "Aa");
    }
    SECTION("empty word on the left") {
      p.contains_empty_word(true);
      presentation::add_rule(p, ""s, "a"s);
      presentation::add_rule(p, "abAb"s, "BBB"s);

      presentation::remove_redundant_generators(p);

      REQUIRE(p.alphabet_v4().letters() == "bB");
      REQUIRE(p.inverses_v4().letters() == "Bb");
      REQUIRE(p.rules == std::vector<std::string>({"bb", "BBB"}));
    }
    REQUIRE_NOTHROW(validate(p));
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "016",
                          "invert",
                          "[quick][inverse-presentation-helpers]") {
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
                                   "017",
                                   "replace_word_with_new_generator x1",
                                   "[quick][inverse-presentation-helpers]",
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

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE(
      "InversePresentation",
      "018",
      "Tietze x2",
      "[quick][presentation][inverse-presentation-helpers]",
      std::vector<uint8_t>,
      std::string) {
    using Letter = typename TestType::value_type;

    size_t max_alphabet = std::numeric_limits<Letter>::max()
                          - std::numeric_limits<Letter>::min() + 1;

    InversePresentation<TestType> p(max_alphabet - 2);
    p.rules = {{0, 1}, {0}};

    REQUIRE_NOTHROW(
        presentation::replace_word_with_new_generator(p, TestType({0})));
    REQUIRE(p.alphabet_v4().size() == max_alphabet);
    p.init(max_alphabet - 1);
    REQUIRE_EXCEPTION_MSG(
        presentation::replace_word_with_new_generator(p, {1}),
        "there are currently 255 letters in the alphabet, adding 2 new letters "
        "would exceed the max_size() (== 256) of the alphabet");
    REQUIRE(p.alphabet_v4().size() == max_alphabet - 1);

    p.init(max_alphabet - 2);
    REQUIRE_EXCEPTION_MSG(
        presentation::replace_word_with_new_generator(p, TestType({})),
        "the arguments must not describe the empty word");
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE(
      "InversePresentation",
      "019",
      "greedy_reduce_length",
      "[quick][presentation][inverse-presentation-helpers]",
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

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE(
      "InversePresentation",
      "020",
      "reduce_length_and_number_of_gens",
      "[quick][presentation][inverse-presentation-helpers]",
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

  LIBSEMIGROUPS_TEST_CASE(
      "InversePresentation",
      "021",
      "to-func when narrowing and too many letters",
      "[quick][presentation][inverse-presentation-helpers]") {
    {
      Presentation<std::vector<uint8_t>> p(130);

      REQUIRE_EXCEPTION_MSG(
          std::ignore = v4::to<InversePresentation>(p),
          "the alphabet of the argument (a presentation) is too large to "
          "permit the returned presentation to have a normalized alphabet, "
          "expected size at most 128, but found 130");
    }
    {
      Presentation<StaticVector> p(33);

      REQUIRE_EXCEPTION_MSG(
          std::ignore = v4::to<InversePresentation>(p),
          "the size of the alphabet of the argument is too large for the "
          "Result type, expected a value in the range [0, 33), but found 33");
    }
  }

}  // namespace libsemigroups
