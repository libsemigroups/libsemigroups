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

#include <cstdint>  // for uint16_t
#include <string>   // for string, operator""s
#include <utility>  // for move
#include <vector>   // for vector

#include "test-main.hpp"  // for LIBSEMIGROUPS_TEST_CASE

#include "libsemigroups/alphabet-class.hpp"        // for Alphabet
#include "libsemigroups/alphabet-helpers.hpp"      // for is_normalized
#include "libsemigroups/exception.hpp"             // for LibsemigroupsException
#include "libsemigroups/presentation-class.hpp"    // for Presentation, validate
#include "libsemigroups/presentation-helpers.hpp"  // for add_rule_no_checks
#include "libsemigroups/types.hpp"                 // for word_type

#include "libsemigroups/detail/containers.hpp"  // for StaticVector1

namespace libsemigroups {

  using StaticVector = detail::StaticVector1<uint16_t, 64>;
  using std::literals::operator""s;

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "000",
                                   "constructors",
                                   "[quick][presentation-class]",
                                   word_type,
                                   std::string,
                                   StaticVector) {
    using W = TestType;

    Presentation p(W({0, 1, 2}));
    presentation::add_rule_no_checks(p, W({0, 0, 0}), W({0}));
    REQUIRE(p.rules.size() == 2);
    presentation::add_rule(p, W({0, 0, 0}), W({0}));
    validate(p);
    Presentation<W> pp(p);
    validate(pp);
    REQUIRE(pp.alphabet_v4().letters() == p.alphabet_v4().letters());
    REQUIRE(pp.rules == p.rules);

    Presentation<W> q(std::move(p));
    validate(q);
    REQUIRE(q.alphabet_v4().letters() == pp.alphabet_v4().letters());
    REQUIRE(q.rules == pp.rules);

    p = q;
    validate(p);
    REQUIRE(q.alphabet_v4().letters() == p.alphabet_v4().letters());
    REQUIRE(q.rules == p.rules);

    p = std::move(q);
    validate(p);
    REQUIRE(pp.alphabet_v4().letters() == p.alphabet_v4().letters());
    REQUIRE(pp.rules == p.rules);
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "001",
                                   "alphabet + letters",
                                   "[quick][presentation-class]",
                                   word_type,
                                   std::string,
                                   StaticVector) {
    using W = TestType;

    Presentation p(W({0, 1, 2, 3}));  // Intentional!

    presentation::add_rule_no_checks(p, W({0, 1, 2, 1}), W({0, 0}));
    presentation::add_rule_no_checks(p, W({4, 1}), W({0, 5}));
    presentation::add_rule_no_checks(
        p, W({4, 1}), W({0, 1, 1, 1, 1, 1, 1, 1, 1, 1}));
    p.alphabet_from_rules();
    validate(p);
    REQUIRE(p.alphabet_v4().letters() == W({0, 1, 2, 4, 5}));
    REQUIRE(p.alphabet_v4().index(0) == 0);
    REQUIRE(p.alphabet_v4().index(1) == 1);
    REQUIRE(p.alphabet_v4().index(2) == 2);
    REQUIRE(p.alphabet_v4().index(4) == 3);
    REQUIRE(p.alphabet_v4().index(5) == 4);

    REQUIRE(!p.contains_empty_word());
    presentation::add_rule_no_checks(p, W({4, 1}), W({}));
    p.alphabet_from_rules();
    REQUIRE(p.contains_empty_word());
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "002",
                          "alphabet + letters x 2 - std::string",
                          "[quick][presentation-class]") {
    Presentation<std::string> p;

    presentation::add_rule_no_checks(p, "abca"s, "aa"s);
    presentation::add_rule_no_checks(p, "eb"s, "af"s);
    presentation::add_rule_no_checks(p, "eb"s, "abbbbbb"s);
    p.alphabet_from_rules();
    validate(p);
    REQUIRE(p.alphabet_v4().letters() == "abcef");
    REQUIRE(p.alphabet_v4().index('a') == 0);
    REQUIRE(p.alphabet_v4().index('b') == 1);
    REQUIRE(p.alphabet_v4().index('c') == 2);
    REQUIRE(p.alphabet_v4().index('e') == 3);
    REQUIRE(p.alphabet_v4().index('f') == 4);
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "003",
                                   "contains_empty_word",
                                   "[quick][presentation-class]",
                                   word_type,
                                   StaticVector,
                                   std::string) {
    using W = TestType;
    Presentation<W> p;
    W               empty;
    REQUIRE_EXCEPTION_MSG(
        p.throw_if_empty_word_not_allowed(empty.cbegin(), empty.cend()),
        "the presentation does not contain the empty word, did you mean to "
        "call contains_empty_word(true) first?");
    REQUIRE(!p.contains_empty_word());
    p.contains_empty_word(true);
    REQUIRE_NOTHROW(
        p.throw_if_empty_word_not_allowed(empty.cbegin(), empty.cend()));
    REQUIRE(p.contains_empty_word());
    p.contains_empty_word(false);
    REQUIRE(!p.contains_empty_word());
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "004",
                          "clear",
                          "[quick][presentation-class]") {
    Presentation<std::string> p(2);
    p.contains_empty_word(true);
    presentation::add_rule_no_checks(p, "aaa"s, ""s);
    validate(p);
    p.init();
    REQUIRE(p.alphabet_v4().empty());
    REQUIRE(p.rules.empty());
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "005",
                                   "init with an alphabet or a word",
                                   "[quick][presentation-class]",
                                   word_type,
                                   std::string,
                                   StaticVector) {
    using W = TestType;
    Presentation p(W({0, 1}));
    p.contains_empty_word(true);
    presentation::add_rule(p, W({0, 1}), W{});

    SECTION("copy from a const alphabet") {
      Alphabet const alphabet(W({4, 2, 3}));
      REQUIRE(&p.init(alphabet) == &p);
      REQUIRE(alphabet.letters() == W({4, 2, 3}));
    }

    SECTION("move from a temporary alphabet") {
      REQUIRE(&p.init(Alphabet(W({4, 2, 3}))) == &p);
    }

    SECTION("copy from a const word") {
      W const word({4, 2, 3});
      REQUIRE(&p.init(word) == &p);
      REQUIRE(word == W({4, 2, 3}));
    }

    SECTION("move from a temporary word") {
      REQUIRE(&p.init(W({4, 2, 3})) == &p);
    }

    REQUIRE(p.alphabet_v4().letters() == W({4, 2, 3}));
    REQUIRE(p.rules.empty());
    REQUIRE_FALSE(p.contains_empty_word());
    REQUIRE_NOTHROW(validate(p));
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "006",
                          "alphabet_from_letters when there are too many",
                          "[quick][presentation-class]") {
    using Word   = StaticVector;
    using Letter = typename StaticVector::value_type;
    Presentation<StaticVector> p;
    p.contains_empty_word(true);

    for (Letter i = 0; i < 65; ++i) {
      presentation::add_rule_no_checks(
          p, Word({i, static_cast<Letter>(i + 1)}), Word({}));
    }
    REQUIRE_EXCEPTION_MSG(
        p.alphabet_from_rules(),
        "there are currently 64 letters in the alphabet, adding 1 new letter "
        "would exceed the max_size() (== 64) of the alphabet");
    // Strong guarantee
    REQUIRE(p.alphabet_v4().empty());
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "103",
                          "oversized alphabet in constructor and init",
                          "[quick][presentation-class]") {
    using P            = Presentation<StaticVector>;
    auto const message = "the size of the alphabet is too large, expected a "
                         "value in the range [0, 65), but found 65";
    REQUIRE_EXCEPTION_MSG(P(65), message);

    P p(StaticVector({7, 3}));
    p.contains_empty_word(true);
    presentation::add_rule(p, StaticVector({7, 3}), StaticVector{});
    auto const original = p;

    REQUIRE_EXCEPTION_MSG(p.init(65), message);
    REQUIRE(p == original);
    REQUIRE(p.contains_empty_word() == original.contains_empty_word());
    REQUIRE(p.alphabet_v4().index(3) == 1);
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "112",
                                   "validate signed letters",
                                   "[quick][presentation-class]",
                                   std::string,
                                   std::vector<signed char>) {
    using W      = TestType;
    auto const x = static_cast<typename W::value_type>(-1);

    // With signed letters, {-1, 1} is sorted and ends at size() - 1,
    // but 0 does not belong to the alphabet.
    Presentation p(W{x, 1});
    REQUIRE(!alphabet::is_normalized(p.alphabet_v4()));
    REQUIRE_THROWS_AS(alphabet::throw_if_not_normalized(p.alphabet_v4()),
                      LibsemigroupsException);
    presentation::add_rule_no_checks(p, W{x}, W{1});
    REQUIRE_NOTHROW(validate(p));
    presentation::add_rule_no_checks(p, W{0}, W{1});
    REQUIRE_THROWS_AS(validate(p), LibsemigroupsException);

    p.init(W{0, 1});
    presentation::add_rule_no_checks(p, W{x}, W{1});
    REQUIRE_THROWS_AS(validate(p), LibsemigroupsException);
  }

}  // namespace libsemigroups
