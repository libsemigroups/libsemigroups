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

#include "libsemigroups/alphabet-class.hpp"    // for Alphabet
#include "libsemigroups/alphabet-helpers.hpp"  // for add_letter
#include "libsemigroups/exception.hpp"         // for LibsemigroupsException
#include "libsemigroups/inverse-presentation-class.hpp"  // for InversePresentation
#include "libsemigroups/inverse-presentation-helpers.hpp"  // for operator==
#include "libsemigroups/presentation-helpers.hpp"          // for add_rule
#include "libsemigroups/types.hpp"                         // for word_type
#include "libsemigroups/words-helpers.hpp"                 // for operator""_w

#include "libsemigroups/detail/containers.hpp"  // for StaticVector1

namespace libsemigroups {

  using literals::operator""_w;
  using StaticVector = detail::StaticVector1<uint16_t, 64>;
  using std::literals::operator""s;

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("InversePresentation",
                                   "000",
                                   "constructors",
                                   "[quick][inverse-presentation-class]",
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

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE(
      "InversePresentation",
      "001",
      "init with an alphabet and inverses",
      "[quick][inverse-presentation][inverse-presentation-class]",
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
                          "002",
                          "constructed from Presentation",
                          "[quick][inverse-presentation-class]") {
    Presentation<word_type> p;
    p.contains_empty_word(true);

    InversePresentation<word_type> ip(p);
    REQUIRE(ip.contains_empty_word());
  }

  LIBSEMIGROUPS_TEST_CASE("InversePresentation",
                          "003",
                          "check inverses copied",
                          "[quick][inverse-presentation-class]") {
    InversePresentation p("abcABC"s, "ABCabc"s);
    REQUIRE(p.inverses_v4().letters() == "ABCabc");

    InversePresentation copy(p);
    REQUIRE(copy.inverses_v4().letters() == "ABCabc");
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("InversePresentation",
                                   "004",
                                   "construct from presentation",
                                   "[quick][inverse-presentation-class]",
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
                                   "005",
                                   "inverses",
                                   "[quick][inverse-presentation-class]",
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
                          "006",
                          "fluent modifiers",
                          "[quick][inverse-presentation-class]") {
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

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE(
      "InversePresentation",
      "007",
      "alphabet_from_rules",
      "[quick][presentation][inverse-presentation-class]",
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
                          "022",
                          "oversized alphabet in constructor and init",
                          "[quick][inverse-presentation-class]") {
    using W            = std::vector<uint8_t>;
    using P            = InversePresentation<W>;
    auto const message = "the size of the alphabet is too large, expected a "
                         "value in the range [0, 257), but found 257";
    REQUIRE_EXCEPTION_MSG(P(257), message);

    P p(W({7, 3}), W({3, 7}));
    p.contains_empty_word(true);
    presentation::add_rule(p, W({7, 3}), W{});
    auto const original = p;

    REQUIRE_EXCEPTION_MSG(p.init(257), message);
    REQUIRE(p == original);
    REQUIRE(p.contains_empty_word() == original.contains_empty_word());
    REQUIRE(p.inverse(3) == 7);
  }

}  // namespace libsemigroups
