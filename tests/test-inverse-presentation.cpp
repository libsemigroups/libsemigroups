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

#include <cstdint>      // for uint16_t
#include <string>       // for string, operator""s
#include <type_traits>  // for is_same_v
#include <utility>      // for move
#include <vector>       // for vector

#include "test-main.hpp"  // for LIBSEMIGROUPS_TEST_CASE

#include "libsemigroups/alphabet-helpers.hpp"      // for add_letter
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
                          "[quick][presentation][inverse-presentation]") {
    InversePresentation<word_type> ip;
    ip.alphabet_v4().init(0123_w);
    presentation::add_rule_no_checks(ip, 000_w, 13_w);
    ip.inverses(0123_w);
    REQUIRE(to_human_readable_repr(ip)
            == "<inverse semigroup presentation with 4 letters, 1 rule, and "
               "length 5>");
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE(
      "InversePresentation",
      "062",
      "constructors (word_type)",
      "[quick][presentation][inverse-presentation]",
      word_type,
      std::string,
      StaticVector) {
    using W = TestType;

    InversePresentation ip(W({0, 1, 2}));
    presentation::add_rule_no_checks(ip, W({0, 0, 0}), W({0}));
    REQUIRE(ip.rules.size() == 2);
    presentation::add_rule(ip, W({0, 0, 0}), W({0}));
    REQUIRE_THROWS_AS(ip.throw_if_bad_alphabet_rules_or_inverses(),
                      LibsemigroupsException);
    REQUIRE_EXCEPTION_MSG(ip.inverse(0), "no inverses have been defined");
    ip.inverses_no_checks(W({2, 1, 0}));
    ip.throw_if_bad_alphabet_rules_or_inverses();
    ip.throw_if_bad_alphabet_rules_or_inverses();
    InversePresentation<W> pp(ip);
    pp.throw_if_bad_alphabet_rules_or_inverses();
    REQUIRE(pp.alphabet_v4().letters() == ip.alphabet_v4().letters());
    REQUIRE(pp.rules == ip.rules);
    REQUIRE(pp.inverses() == ip.inverses());

    InversePresentation<W> q(std::move(ip));
    q.throw_if_bad_alphabet_rules_or_inverses();
    REQUIRE(q.alphabet_v4().letters() == pp.alphabet_v4().letters());
    REQUIRE(q.rules == pp.rules);
    REQUIRE(q.inverses() == pp.inverses());

    ip = q;
    ip.throw_if_bad_alphabet_rules_or_inverses();
    REQUIRE(q.alphabet_v4().letters() == ip.alphabet_v4().letters());
    REQUIRE(q.rules == ip.rules);
    REQUIRE(q.inverses() == ip.inverses());

    ip = std::move(q);
    ip.throw_if_bad_alphabet_rules_or_inverses();
    REQUIRE(pp.alphabet_v4().letters() == ip.alphabet_v4().letters());
    REQUIRE(pp.rules == ip.rules);
    REQUIRE(pp.inverses() == ip.inverses());
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "063",
                          "constructed from Presentation",
                          "[quick][inverse-presentation]") {
    Presentation<word_type> p;
    p.contains_empty_word(true);

    InversePresentation<word_type> ip(p);
    REQUIRE(ip.contains_empty_word());
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "064",
                          "check inverses copied",
                          "[quick][inverse-presentation]") {
    InversePresentation p("abcABC"s);
    p.inverses("ABCabc");
    REQUIRE(p.inverses() == "ABCabc");

    InversePresentation copy(p);
    REQUIRE(copy.inverses() == "ABCabc");
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE(
      "InversePresentation",
      "065",
      "construct from presentation",
      "[quick][presentation][inverse-presentation]",
      word_type,
      std::string,
      StaticVector) {
    using W = TestType;
    Presentation p(W({0, 1, 2}));
    presentation::add_rule_no_checks(p, W({0, 0, 0}), W({0}));
    presentation::add_rule(p, W({0, 0, 0}), W({0}));
    InversePresentation ip(p);
    REQUIRE_THROWS_AS(ip.throw_if_bad_alphabet_rules_or_inverses(),
                      LibsemigroupsException);
    REQUIRE(ip.alphabet_v4().letters() == p.alphabet_v4().letters());
    REQUIRE(ip.rules == ip.rules);
    REQUIRE(ip.inverses() == W({}));

    InversePresentation ip2(std::move(p));
    REQUIRE_THROWS_AS(ip2.throw_if_bad_alphabet_rules_or_inverses(),
                      LibsemigroupsException);
    REQUIRE(ip2.alphabet_v4().letters() == ip.alphabet_v4().letters());
    REQUIRE(ip2.rules == ip.rules);
    REQUIRE(ip2.inverses() == W({}));
    REQUIRE(ip == ip2);

    ip.inverses_no_checks({2, 1, 0});
    REQUIRE(ip != ip2);
    ip.throw_if_bad_alphabet_rules_or_inverses();
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE(
      "InversePresentation",
      "066",
      "inverses",
      "[quick][presentation][inverse-presentation]",
      word_type,
      std::string,
      StaticVector) {
    using W = TestType;
    InversePresentation ip(W({0, 1, 2}));
    presentation::add_rule_no_checks(ip, W({0, 0, 0}), W({0}));
    presentation::add_rule(ip, W({0, 0, 0}), W({0}));
    ip.inverses_no_checks({0, 0, 0});
    REQUIRE_THROWS_AS(ip.throw_if_bad_alphabet_rules_or_inverses(),
                      LibsemigroupsException);
    REQUIRE_THROWS_AS(ip.inverses({1, 2, 0}), LibsemigroupsException);
    REQUIRE_THROWS_AS(ip.inverses({0, 0, 0}), LibsemigroupsException);
    REQUIRE_THROWS_AS(ip.inverses({0, 1, 2, 0}), LibsemigroupsException);
    REQUIRE_THROWS_AS(ip.inverses({0, 1, 3}), LibsemigroupsException);
    ip.inverses({2, 1, 0});
    REQUIRE(ip.inverses() == W({2, 1, 0}));
    REQUIRE(ip.inverse(0) == 2);
    REQUIRE(ip.inverse(1) == 1);
    REQUIRE(ip.inverse(2) == 0);
    ip.throw_if_bad_alphabet_rules_or_inverses();
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "067",
                          "fluent modifiers",
                          "[quick][presentation][inverse-presentation]") {
    InversePresentation p("aA"s);

    static_assert(std::is_same_v<decltype(p.alphabet_v4().letters()),
                                 std::string const&>);
    static_assert(std::is_same_v<decltype(p.contains_empty_word()), bool>);

    auto& result = p.contains_empty_word(true).inverses("Aa");

    REQUIRE(&result == &p);
    REQUIRE(p.alphabet_v4().letters() == "aA");
    REQUIRE(p.inverses() == "Aa");
    REQUIRE(p.contains_empty_word());

    REQUIRE(&p.init() == &p);
    REQUIRE(p.alphabet_v4().empty());
    REQUIRE(p.inverses().empty());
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
        .alphabet_from_rules()
        .inverses(10_w);
    REQUIRE(q.alphabet_v4().letters() == 01_w);
    REQUIRE(q.inverses() == 10_w);
    REQUIRE(q.rules == std::vector<word_type>({lhs, rhs, lhs, rhs}));
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "068",
                          "change_alphabet",
                          "[quick][presentation][inverse-presentation]") {
    InversePresentation p("102345"s);
    p.inverses("013254");
    presentation::add_rule(p, "102"s, "345"s);

    std::string new_alphabet = "012345";
    presentation::change_alphabet(p, new_alphabet);

    REQUIRE(new_alphabet == "012345");
    REQUIRE(p.alphabet_v4().letters() == "012345");
    REQUIRE(p.rules == std::vector({"012"s, "345"s}));
    REQUIRE(p.inverses() == "103254");
    REQUIRE_NOTHROW(p.throw_if_bad_alphabet_rules_or_inverses());

    presentation::change_alphabet(p, "abcdef"s);

    REQUIRE(p.alphabet_v4().letters() == "abcdef");
    REQUIRE(p.rules == std::vector({"abc"s, "def"s}));
    REQUIRE(p.inverses() == "badcfe");
    REQUIRE_NOTHROW(p.throw_if_bad_alphabet_rules_or_inverses());

    presentation::change_alphabet(p, "abcdef"s);
    REQUIRE(p.alphabet_v4().letters() == "abcdef");
    REQUIRE(p.rules == std::vector({"abc"s, "def"s}));
    REQUIRE(p.inverses() == "badcfe");

    REQUIRE_THROWS_AS(presentation::change_alphabet(p, "abc"s),
                      LibsemigroupsException);
    REQUIRE_THROWS_AS(presentation::change_alphabet(p, "abcdea"s),
                      LibsemigroupsException);
    REQUIRE(p.alphabet_v4().letters() == "abcdef");
    REQUIRE(p.rules == std::vector({"abc"s, "def"s}));
    REQUIRE(p.inverses() == "badcfe");

    InversePresentation q("ab"s);
    q.inverses("ba");
    q.rules = {"ba"s, "a"s};
    REQUIRE_EXCEPTION_MSG(
        presentation::change_alphabet(q, std::move(q.rules[0])),
        "the new alphabet \"ba\" cannot be one of the rules of the "
        "presentation, but it is item 0 in the rules");
    REQUIRE(q.alphabet_v4().letters() == "ab");
    REQUIRE(q.rules == std::vector({"ba"s, "a"s}));
    REQUIRE(q.inverses() == "ba");

    q.rules      = {"ab"s, "ba"s};
    new_alphabet = "xy";
    presentation::change_alphabet_no_checks(q, new_alphabet);
    REQUIRE(new_alphabet == "xy");
    REQUIRE(q.alphabet_v4().letters() == "xy");
    REQUIRE(q.rules == std::vector({"xy"s, "yx"s}));
    REQUIRE(q.inverses() == "yx");

    presentation::change_alphabet_no_checks(q, "ab"s);
    REQUIRE(q.alphabet_v4().letters() == "ab");
    REQUIRE(q.rules == std::vector({"ab"s, "ba"s}));
    REQUIRE(q.inverses() == "ba");

    q.inverses_no_checks("aa"s);
    REQUIRE_THROWS_AS(presentation::change_alphabet(q, "xy"s),
                      LibsemigroupsException);
    REQUIRE(q.alphabet_v4().letters() == "ab");
    REQUIRE(q.rules == std::vector({"ab"s, "ba"s}));
    REQUIRE(q.inverses() == "aa");
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "102",
                          "inverse_alphabet_no_checks (word_type)",
                          "[quick][presentation][inverse-presentation]") {
    InversePresentation p(0123_w);
    p.inverses(2301_w);
    REQUIRE(presentation::inverse_alphabet_no_checks(p) == "01"_w);

    p.alphabet_v4().init(0213_w);
    p.inverses(2031_w);
    REQUIRE(presentation::inverse_alphabet_no_checks(p) == "01"_w);

    p.alphabet_v4().init(0213_w);
    p.inverses(2013_w);
    REQUIRE(presentation::inverse_alphabet_no_checks(p) == "013"_w);
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "103",
                          "inverse_alphabet_no_checks (std::string)",
                          "[quick][presentation][inverse-presentation]") {
    InversePresentation p("abAB"s);
    p.inverses("ABab");

    REQUIRE(presentation::inverse_alphabet_no_checks(p) == "ab");

    p.alphabet_v4().init("aAbB");
    p.inverses("AaBb");
    REQUIRE(presentation::inverse_alphabet_no_checks(p) == "ab");

    p.alphabet_v4().init("aAbB");
    p.inverses("AabB");
    REQUIRE(presentation::inverse_alphabet_no_checks(p) == "abB");
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "104",
                          "normalize_alphabet (word_type)",
                          "[quick][presentation][inverse-presentation]") {
    InversePresentation p(word_type({5, 7, 3, 9}));
    p.inverses(word_type({7, 5, 9, 3}));
    presentation::add_rule(p, word_type({5, 3, 7}), word_type({9, 5}));

    presentation::normalize_alphabet(p);

    REQUIRE(p.alphabet_v4().letters() == word_type({0, 1, 2, 3}));
    REQUIRE(p.rules == std::vector<word_type>({{0, 2, 1}, {3, 0}}));
    REQUIRE(p.inverses() == word_type({1, 0, 3, 2}));
    REQUIRE_NOTHROW(p.throw_if_bad_alphabet_rules_or_inverses());
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "105",
                          "normalize_alphabet (std::string)",
                          "[quick][presentation][inverse-presentation]") {
    InversePresentation p("xXyY"s);
    p.inverses("XxYy"s);
    presentation::add_rule(p, "xyX"s, "Yx"s);

    presentation::normalize_alphabet(p);
    REQUIRE(alphabet::is_normalized(p.alphabet_v4()));

    REQUIRE(p.alphabet_v4().letters() == std::string({0, 1, 2, 3}));
    REQUIRE(p.rules
            == std::vector({std::string({0, 2, 1}), std::string({3, 0})}));
    REQUIRE(p.inverses() == std::string({1, 0, 3, 2}));
    REQUIRE_NOTHROW(validate(p));
  }
}  // namespace libsemigroups
