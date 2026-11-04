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

#define CATCH_CONFIG_ENABLE_PAIR_STRINGMAKER

#include <algorithm>         // for all_of, equal, fill, is_sorted, rotate, sort
#include <chrono>            // for milliseconds
#include <cmath>             // for pow
#include <cstddef>           // for size_t
#include <cstdint>           // for int8_t, uint16_t, uint8_t
#include <initializer_list>  // for initializer_list
#include <iterator>          // for distance
#include <numeric>           // for iota
#include <string>            // for basic_string, operator==
#include <tuple>             // for ignore
#include <type_traits>       // for is_same, is_unsigned_v
#include <unordered_map>     // for operator==, operator!=
#include <unordered_set>     // for unordered_set
#include <utility>           // for move, make_pair, swap
#include <vector>            // for vector, operator==, swap

#include "test-main.hpp"  // for LIBSEMIGROUPS_TEST_CASE

#include "libsemigroups/alphabet-class.hpp"    // for Alphabet
#include "libsemigroups/alphabet-helpers.hpp"  // for can_be_normalized
#include "libsemigroups/bipart.hpp"            // for Bipartition
#include "libsemigroups/config.hpp"        // for LIBSEMIGROUPS_ALGLIB_ENABLED
#include "libsemigroups/constants.hpp"     // for operator==, operator!=
#include "libsemigroups/exception.hpp"     // for LibsemigroupsException
#include "libsemigroups/froidure-pin.hpp"  // for FroidurePin
#include "libsemigroups/knuth-bendix-helpers.hpp"  // for redundant_rule
#include "libsemigroups/order.hpp"                 // for LexCmp, etc.
#include "libsemigroups/presentation-class.hpp"    // for Presentation
#include "libsemigroups/presentation-helpers.hpp"  // for presentation helpers
#include "libsemigroups/ranges.hpp"                // for rx::append, chain
#include "libsemigroups/to-presentation.hpp"       // for to<Presentation>
#include "libsemigroups/to-word.hpp"               // for ToWord
#include "libsemigroups/types.hpp"                 // for word_type, letter_type
#include "libsemigroups/words-helpers.hpp"  // for operator+=, operator""_w

#include "libsemigroups/detail/containers.hpp"  // for StaticVector, operat...
#include "libsemigroups/detail/report.hpp"      // for ReportGuard
#include "libsemigroups/detail/string.hpp"      // for operator<<

// TODO(1) Add tests for add_cyclic_conjugates

namespace libsemigroups {

  using literals::operator""_w;
  using StaticVector = detail::StaticVector1<uint16_t, 64>;
  using std::literals::operator""s;

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "007",
                          "vectors of ints",
                          "[quick][presentation-helpers]") {
    Presentation p(012_w);
    presentation::add_rule_no_checks(p, 000_w, 0_w);
    REQUIRE(std::distance(p.rules.cbegin(), p.rules.cend()) == 2);
    REQUIRE(std::vector(p.rules.cbegin(), p.rules.cend())
            == std::vector({000_w, 0_w}));
    presentation::add_rule(p, 000_w, 0_w);
    REQUIRE_THROWS_AS(presentation::add_rule(p, 050_w, 0_w),
                      LibsemigroupsException);
    REQUIRE_THROWS_AS(presentation::add_rule(p, {}, 0_w),
                      LibsemigroupsException);
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "008",
                          "strings",
                          "[quick][presentation-helpers]") {
    Presentation p("abc"s);
    presentation::add_rule_no_checks(p, "aaa"s, "a"s);
    REQUIRE(std::distance(p.rules.cbegin(), p.rules.cend()) == 2);
    REQUIRE(std::vector(p.rules.cbegin(), p.rules.cend())
            == std::vector({"aaa"s, "a"s}));
    REQUIRE_THROWS_AS(presentation::add_rule(p, "abz"s, "a"s),
                      LibsemigroupsException);
    REQUIRE_THROWS_AS(presentation::add_rule(p, ""s, "a"s),
                      LibsemigroupsException);
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "009",
                                   "contains_rule",
                                   "[quick][presentation-helpers]",
                                   word_type,
                                   StaticVector,
                                   std::string) {
    using W = TestType;
    Presentation<W> p;
    presentation::add_rule_no_checks(p, W({0, 5}), W({0, 4}));
    presentation::add_rule_no_checks(
        p, W({4, 1}), W({0, 1, 1, 1, 1, 1, 1, 1, 1, 1}));
    REQUIRE(presentation::contains_rule(p, W({0, 5}), W({0, 4})));
    REQUIRE(presentation::contains_rule(p, W({0, 4}), W({0, 5})));
    REQUIRE(presentation::contains_rule(
        p, W({4, 1}), W({0, 1, 1, 1, 1, 1, 1, 1, 1, 1})));
    REQUIRE(!presentation::contains_rule(p, W({0, 4}), W({4, 1})));
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "010",
                                   "helpers add_rule(s)",
                                   "[quick][presentation-helpers]",
                                   word_type,
                                   StaticVector,
                                   std::string) {
    using W = TestType;
    Presentation<W> p;
    presentation::add_rule_no_checks(p, W({0, 1, 2, 1}), W({0, 0}));
    Presentation<W> q;
    presentation::add_rule_no_checks(q, W({4, 1}), W({0, 5}));
    presentation::add_rule_no_checks(
        q, W({4, 1}), W({0, 1, 1, 1, 1, 1, 1, 1, 1, 1}));
    REQUIRE_THROWS_AS(presentation::add_rules(p, q), LibsemigroupsException);
    presentation::add_rules_no_checks(p, q);
    REQUIRE(p.rules
            == std::vector<W>({{0, 1, 2, 1},
                               {0, 0},
                               {4, 1},
                               {0, 5},
                               {4, 1},
                               {0, 1, 1, 1, 1, 1, 1, 1, 1, 1}}));
    REQUIRE(q.rules
            == std::vector<W>(
                {{4, 1}, {0, 5}, {4, 1}, {0, 1, 1, 1, 1, 1, 1, 1, 1, 1}}));
    REQUIRE_THROWS_AS(validate(p), LibsemigroupsException);
    REQUIRE_THROWS_AS(validate(q), LibsemigroupsException);
    p.alphabet_from_rules();
    q.alphabet_from_rules();
    presentation::add_rule_no_checks(q, W({0}), W({1}));
    presentation::add_rules(p, q);
    REQUIRE(p.rules
            == std::vector<W>({{0, 1, 2, 1},
                               {0, 0},
                               {4, 1},
                               {0, 5},
                               {4, 1},
                               {0, 1, 1, 1, 1, 1, 1, 1, 1, 1},
                               {4, 1},
                               {0, 5},
                               {4, 1},
                               {0, 1, 1, 1, 1, 1, 1, 1, 1, 1},
                               {0},
                               {1}}));
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "011",
                          "helpers add_rule(s) (std::string)",
                          "[quick][presentation-helpers]") {
    Presentation<std::string> p;
    presentation::add_rule_no_checks(p, "abcb"s, "aa"s);
    Presentation<std::string> q;
    presentation::add_rule_no_checks(q, "eb"s, "af"s);
    presentation::add_rule_no_checks(q, "eb"s, "abbbbbbbbb"s);
    presentation::add_rules_no_checks(p, q);
    presentation::add_rule_no_checks(p, "ab"s, "ba"s);
    presentation::add_rule_no_checks(p, "ac"s, "ab"s);
    REQUIRE(p.rules
            == std::vector({"abcb"s,
                            "aa"s,
                            "eb"s,
                            "af"s,
                            "eb"s,
                            "abbbbbbbbb"s,
                            "ab"s,
                            "ba"s,
                            "ac"s,
                            "ab"s}));
    REQUIRE(q.rules == std::vector({"eb"s, "af"s, "eb"s, "abbbbbbbbb"s}));
    REQUIRE_THROWS_AS(validate(p), LibsemigroupsException);
    REQUIRE_THROWS_AS(validate(q), LibsemigroupsException);
    p.alphabet_from_rules();
    validate(p);
    presentation::add_rule(p, "bbb"s, "baa"s);
    presentation::add_rule(p, "b"s, "bb"s);
    REQUIRE(p.rules
            == std::vector({"abcb"s,
                            "aa"s,
                            "eb"s,
                            "af"s,
                            "eb"s,
                            "abbbbbbbbb"s,
                            "ab"s,
                            "ba"s,
                            "ac"s,
                            "ab"s,
                            "bbb"s,
                            "baa"s,
                            "b"s,
                            "bb"s}));
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "012",
                                   "helpers add_identity_rules",
                                   "[quick][presentation-helpers]",
                                   word_type,
                                   StaticVector) {
    using W = TestType;
    Presentation<W> p;
    presentation::add_rule_no_checks(p, W({0, 1, 2, 1}), W({0, 0}));
    REQUIRE_THROWS_AS(presentation::add_identity_rules(p, 0),
                      LibsemigroupsException);
    p.alphabet_from_rules();
    presentation::add_identity_rules(p, 0);
    REQUIRE(p.rules
            == std::vector<W>({{0, 1, 2, 1},
                               {0, 0},
                               {0, 0},
                               {0},
                               {1, 0},
                               {1},
                               {0, 1},
                               {1},
                               {2, 0},
                               {2},
                               {0, 2},
                               {2}}));
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "013",
                                   "helpers add_zero_rules",
                                   "[quick][presentation-helpers]",
                                   word_type,
                                   StaticVector) {
    using W = TestType;
    Presentation<W> p;
    presentation::add_rule_no_checks(p, W({0, 1, 2, 1}), W({0, 0}));
    REQUIRE_THROWS_AS(presentation::add_zero_rules(p, 0),
                      LibsemigroupsException);
    p.alphabet_from_rules();
    presentation::add_zero_rules(p, 0);
    REQUIRE(p.rules
            == std::vector<W>({{0, 1, 2, 1},
                               {0, 0},
                               {0, 0},
                               {0},
                               {1, 0},
                               {0},
                               {0, 1},
                               {0},
                               {2, 0},
                               {0},
                               {0, 2},
                               {0}}));
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "014",
                          "helpers add_identity_rules (std::string)",
                          "[quick][presentation-helpers]") {
    Presentation<std::string> p;
    presentation::add_rule_no_checks(p, "abcb"s, "aa"s);
    REQUIRE_THROWS_AS(presentation::add_identity_rules(p, 'a'),
                      LibsemigroupsException);
    p.alphabet_from_rules();
    presentation::add_identity_rules(p, 'a');
    REQUIRE(p.rules
            == std::vector({"abcb"s,
                            "aa"s,
                            "aa"s,
                            "a"s,
                            "ba"s,
                            "b"s,
                            "ab"s,
                            "b"s,
                            "ca"s,
                            "c"s,
                            "ac"s,
                            "c"s}));
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "015",
                          "helpers add_zero_rules (std::string)",
                          "[quick][presentation-helpers]") {
    Presentation<std::string> p;
    presentation::add_rule_no_checks(p, "abcb"s, "aa"s);
    REQUIRE_THROWS_AS(presentation::add_zero_rules(p, '0'),
                      LibsemigroupsException);
    p.alphabet_v4().init("abc0"s);
    presentation::add_zero_rules(p, '0');
    REQUIRE(p.rules
            == std::vector({"abcb"s,
                            "aa"s,
                            "a0"s,
                            "0"s,
                            "0a"s,
                            "0"s,
                            "b0"s,
                            "0"s,
                            "0b"s,
                            "0"s,
                            "c0"s,
                            "0"s,
                            "0c"s,
                            "0"s,
                            "00"s,
                            "0"s}));
  }

  // TODO(1) Can't do this until operator+ works with StaticVector
  // check_add_commutes_rules<StaticVector>();
  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "016",
                                   "helpers add_commutes_rules",
                                   "[quick][presentation-helpers]",
                                   std::string,
                                   word_type) {
    using W = TestType;
    Presentation<W> p;
    REQUIRE_THROWS_AS(presentation::add_commutes_rules(p, W{0}, W{1}),
                      LibsemigroupsException);
    p.init(W({0}));
    REQUIRE_THROWS_AS(presentation::add_commutes_rules(p, W{0}, W{1}),
                      LibsemigroupsException);
    p.init(W({0, 1, 2}));
    presentation::add_rule(p, W({0, 1, 2, 1}), W({0, 0}));
    REQUIRE_NOTHROW(presentation::add_commutes_rules(p, W{0}, W{1}));

    REQUIRE(p.rules == std::vector<W>({{0, 1, 2, 1}, {0, 0}, {0, 1}, {1, 0}}));

    presentation::add_commutes_rules(p, W{1, 1}, W{2});
    REQUIRE(p.rules
            == std::vector<W>(
                {{0, 1, 2, 1}, {0, 0}, {0, 1}, {1, 0}, {2, 1}, {1, 2}}));

    presentation::add_commutes_rules(p, W({2}));
    REQUIRE(p.rules
            == std::vector<W>(
                {{0, 1, 2, 1}, {0, 0}, {0, 1}, {1, 0}, {2, 1}, {1, 2}}));

    presentation::add_commutes_rules(p, W({2, 0}));
    REQUIRE(p.rules
            == std::vector<W>({{0, 1, 2, 1},
                               {0, 0},
                               {0, 1},
                               {1, 0},
                               {2, 1},
                               {1, 2},
                               {2, 0},
                               {0, 2}}));

    presentation::add_commutes_rules(
        p, W({1, 2}), std::vector<W>({W({0, 0, 1}), W({1, 0})}));
    REQUIRE(p.rules
            == std::vector<W>({
                {0, 1, 2, 1},
                {0, 0},
                {0, 1},
                {1, 0},
                {2, 1},
                {1, 2},
                {2, 0},
                {0, 2},
                {1, 0, 0, 1},
                {0, 0, 1, 1},
                {1, 1, 0},
                {1, 0, 1},
                {2, 0, 0, 1},
                {0, 0, 1, 2},
                {2, 1, 0},
                {1, 0, 2},
            }));
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "017",
                                   "helpers add_idempotent_rules",
                                   "[quick][presentation-helpers]",
                                   std::string,
                                   word_type,
                                   StaticVector) {
    using W = TestType;
    Presentation<W> p;
    REQUIRE_THROWS_AS(presentation::add_idempotent_rules(p, W({0, 1})),
                      LibsemigroupsException);
    p.init(W({0, 1, 2}));
    presentation::add_rule(p, W({0, 1, 2, 1}), W({0, 0}));
    REQUIRE_NOTHROW(presentation::add_idempotent_rules(p, W({0, 1})));
    REQUIRE(
        p.rules
        == std::vector<W>({{0, 1, 2, 1}, {0, 0}, {0, 0}, {0}, {1, 1}, {1}}));
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "018",
                                   "helpers add_involution_rules",
                                   "[quick][presentation-helpers]",
                                   std::string,
                                   word_type,
                                   StaticVector) {
    using W = TestType;
    Presentation<W> p;
    REQUIRE_THROWS_AS(presentation::add_involution_rules(p, W({0, 1})),
                      LibsemigroupsException);
    p.init(W({0, 1, 2}));
    REQUIRE_THROWS_AS(presentation::add_involution_rules(p, W({0, 1})),
                      LibsemigroupsException);
    p.contains_empty_word(true);
    presentation::add_rule(p, W({0, 1, 2, 1}), W({0, 0}));
    REQUIRE_NOTHROW(presentation::add_involution_rules(p, W({0, 1})));
    REQUIRE(p.rules
            == std::vector<W>({{0, 1, 2, 1}, {0, 0}, {0, 0}, {}, {1, 1}, {}}));
    REQUIRE_NOTHROW(validate(p));
    validate(p);
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "019",
                                   "helpers add_inverse_rules",
                                   "[quick][presentation-helpers]",
                                   std::string,
                                   word_type,
                                   StaticVector) {
    using W = TestType;
    Presentation<W> p;
    presentation::add_rule_no_checks(p, W({0, 1, 2, 1}), W({0, 0}));
    p.alphabet_from_rules();

    REQUIRE_THROWS_AS(presentation::add_inverse_rules(p, W({0, 1, 1}), 0),
                      LibsemigroupsException);
    REQUIRE_THROWS_AS(presentation::add_inverse_rules(p, W({1, 2, 0}), 0),
                      LibsemigroupsException);
    p.alphabet_v4().init(W({0, 1, 2, 3}));
    REQUIRE_THROWS_AS(presentation::add_inverse_rules(p, W({0, 2, 3, 1}), 0),
                      LibsemigroupsException);
    REQUIRE_THROWS_AS(presentation::add_inverse_rules(p, W({0, 2, 1}), 0),
                      LibsemigroupsException);
    p.alphabet_v4().init(W({0, 1, 2}));
    presentation::add_inverse_rules(p, W({0, 2, 1}), 0);

    REQUIRE(
        p.rules
        == std::vector<W>({{0, 1, 2, 1}, {0, 0}, {1, 2}, {0}, {2, 1}, {0}}));
    // When id is UNDEFINED
    p.contains_empty_word(true);
    presentation::add_inverse_rules(p, W({0, 2, 1}));
    REQUIRE(p.rules
            == std::vector<W>({{0, 1, 2, 1},
                               {0, 0},
                               {1, 2},
                               {0},
                               {2, 1},
                               {0},
                               {0, 0},
                               {},
                               {1, 2},
                               {},
                               {2, 1},
                               {}}));
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "020",
                          "helpers add_inverse_rules (std::string)",
                          "[quick][presentation-helpers]") {
    Presentation p("aAbBcCe"s);
    p.contains_empty_word(false);

    presentation::add_identity_rules(p, 'e');

    presentation::add_inverse_rules(p, "AaBbCce"s, 'e');
    presentation::add_rule(p, "aaCac"s, "e"s);
    presentation::add_rule(p, "acbbACb"s, "e"s);
    presentation::add_rule(p, "ABabccc"s, "e"s);

    REQUIRE(p.rules
            == std::vector({"ae"s,      "a"s, "ea"s,    "a"s, "Ae"s,      "A"s,
                            "eA"s,      "A"s, "be"s,    "b"s, "eb"s,      "b"s,
                            "Be"s,      "B"s, "eB"s,    "B"s, "ce"s,      "c"s,
                            "ec"s,      "c"s, "Ce"s,    "C"s, "eC"s,      "C"s,
                            "ee"s,      "e"s, "aA"s,    "e"s, "Aa"s,      "e"s,
                            "bB"s,      "e"s, "Bb"s,    "e"s, "cC"s,      "e"s,
                            "Cc"s,      "e"s, "aaCac"s, "e"s, "acbbACb"s, "e"s,
                            "ABabccc"s, "e"s}));
    REQUIRE(!presentation::are_rules_sorted(p));
    REQUIRE(!presentation::are_rules_sorted(p, LexCmp()));
    presentation::sort_each_rule(p, LexCmp());
    presentation::sort_rules(p, LexCmp());
    REQUIRE(presentation::are_rules_sorted(p, LexCmp()));
    REQUIRE(p.rules
            == std::vector({"Ae"s, "A"s,     "Be"s, "B"s,       "Ce"s, "C"s,
                            "ae"s, "a"s,     "be"s, "b"s,       "ce"s, "c"s,
                            "eA"s, "A"s,     "e"s,  "ABabccc"s, "e"s,  "Aa"s,
                            "eB"s, "B"s,     "e"s,  "Bb"s,      "eC"s, "C"s,
                            "e"s,  "Cc"s,    "e"s,  "aA"s,      "ea"s, "a"s,
                            "e"s,  "aaCac"s, "e"s,  "acbbACb"s, "e"s,  "bB"s,
                            "eb"s, "b"s,     "e"s,  "cC"s,      "ec"s, "c"s,
                            "ee"s, "e"s}));
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "021",
                                   "helpers remove_duplicate_rules",
                                   "[quick][presentation-helpers]",
                                   std::string,
                                   word_type,
                                   StaticVector) {
    using W = TestType;
    Presentation<W> p;
    p.rules.push_back(W({0, 1, 2, 1}));
    REQUIRE_THROWS_AS(presentation::remove_duplicate_rules(p),
                      LibsemigroupsException);
    p.rules.push_back(W({0, 0}));
    presentation::add_rule_no_checks(p, W({0, 0}), W({0, 1, 2, 1}));
    p.alphabet_from_rules();
    REQUIRE(p.rules.size() == 4);
    presentation::remove_duplicate_rules(p);
    REQUIRE(p.rules.size() == 2);
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "022",
                                   "helpers reduce_complements",
                                   "[quick][presentation-helpers]",
                                   std::string,
                                   word_type,
                                   StaticVector) {
    using W = TestType;
    Presentation<W> p;
    p.rules.push_back(W({0, 1, 2, 1}));
    REQUIRE_THROWS_AS(presentation::reduce_complements(p),
                      LibsemigroupsException);
    p.rules.push_back(W({1, 2, 1}));

    presentation::add_rule_no_checks(p, W({1, 2, 1}), W({1, 1, 2, 1}));
    presentation::add_rule_no_checks(p, W({1, 1, 2, 1}), W({1, 1}));
    presentation::add_rule_no_checks(p, W({1, 1}), W({1, 2, 1}));
    presentation::add_rule_no_checks(p, W({1, 2, 1}), W({0}));
    p.alphabet_from_rules();
    presentation::reduce_complements(p);
    presentation::sort_each_rule(p);
    presentation::sort_rules(p);
    REQUIRE(p.rules
            == std::vector<W>({{1, 1},
                               {0},
                               {1, 2, 1},
                               {0},
                               {0, 1, 2, 1},
                               {0},
                               {1, 1, 2, 1},
                               {0}}));
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "023",
                          "helpers reduce_complements - std::string",
                          "[quick][presentation-helpers]") {
    using words::human_readable_letter;

    Presentation<std::string> p;
    presentation::add_rule_no_checks(p, "abcb"s, "bcb"s);
    presentation::add_rule_no_checks(p, "bcb"s, "bbcb"s);
    presentation::add_rule_no_checks(p, "bbcb"s, "bb"s);
    presentation::add_rule_no_checks(p, "bb"s, "bcb"s);
    presentation::add_rule_no_checks(p, "bcb"s, "a"s);
    p.alphabet_from_rules();
    presentation::reduce_complements(p);
    presentation::sort_each_rule(p);
    presentation::sort_rules(p);
    REQUIRE(p.rules
            == std::vector(
                {"bb"s, "a"s, "bcb"s, "a"s, "abcb"s, "a"s, "bbcb"s, "a"s}));
    REQUIRE(p.alphabet_v4().letters() == "abc");
    presentation::normalize_alphabet(p);
    REQUIRE(p.alphabet_v4().letter_no_checks(0) == 0);
    REQUIRE(p.alphabet_v4().letter_no_checks(1) == 1);
    REQUIRE(p.alphabet_v4().letter_no_checks(2) == 2);
    validate(p);

    presentation::add_rule_no_checks(p, "abcb"s, "ecb"s);
    REQUIRE(!p.alphabet_v4().contains('e'));
    // Not valid
    REQUIRE_THROWS_AS(presentation::normalize_alphabet(p),
                      LibsemigroupsException);
    p.alphabet_from_rules();
    presentation::add_rule_no_checks(p, "abcd"s, "bcb"s);
    REQUIRE_THROWS_AS(presentation::normalize_alphabet(p),
                      LibsemigroupsException);
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "024",
                                   "helpers balance_no_checks (3 args)",
                                   "[quick][presentation-helpers]",
                                   std::string,
                                   word_type) {
    // TODO(1) Add StaticVector.
    // Can't do this until StaticVector has .front or . end
    using W = TestType;

    Presentation<W> p;
    p.contains_empty_word(true);
    presentation::add_rule_no_checks(p, W({1, 1, 1, 1, 1, 1, 1, 1}), W({}));
    REQUIRE(p.rules == std::vector<W>({W({1, 1, 1, 1, 1, 1, 1, 1}), W({})}));
    presentation::balance_no_checks(p, W({1}), W({1}));
    REQUIRE(p.rules == std::vector<W>({W({1, 1, 1, 1}), W({1, 1, 1, 1})}));

    presentation::add_rule_no_checks(p, W({1, 1, 1}), W({1, 1, 1, 1, 1, 1}));
    presentation::balance_no_checks(p, W({1}), W({1}));
    REQUIRE(p.rules
            == std::vector<W>(
                {{1, 1, 1, 1}, {1, 1, 1, 1}, {1, 1, 1, 1, 1}, {1, 1, 1, 1}}));

    presentation::add_rule_no_checks(p, W({1, 1}), W({}));
    REQUIRE(p.rules
            == std::vector<W>({{1, 1, 1, 1},
                               {1, 1, 1, 1},
                               {1, 1, 1, 1, 1},
                               {1, 1, 1, 1},
                               {1, 1},
                               {}}));
    presentation::balance_no_checks(p, W({1}), W({1}));
    REQUIRE(p.rules
            == std::vector<W>({{1, 1, 1, 1},
                               {1, 1, 1, 1},
                               {1, 1, 1, 1, 1},
                               {1, 1, 1, 1},
                               {1, 1},
                               {}}));

    presentation::add_rule_no_checks(
        p, W({1, 2, 2, 1}), W({2, 1, 1, 1, 1, 1, 1, 1, 1, 2}));
    presentation::balance_no_checks(p, W({2}), W({1}));
    REQUIRE(p.rules
            == std::vector<W>({{1, 1, 1, 1},
                               {1, 1, 1, 1},
                               {1, 1, 1, 1, 1},
                               {1, 1, 1, 1},
                               {1, 1},
                               {},
                               {1, 1, 1, 1, 1, 1, 1, 1},
                               {1, 1, 2, 2, 1, 1}}));
    presentation::balance_no_checks(p, W({1}), W({3}));
    REQUIRE(p.rules
            == std::vector<W>({{1, 1, 1, 1},
                               {1, 1, 1, 1},
                               {1, 1, 1, 1, 1},
                               {1, 1, 1, 1},
                               {1},
                               {3},
                               {1, 1, 1, 1, 1, 1, 1},
                               {1, 1, 2, 2, 1, 1, 3}}));
    presentation::add_rule_no_checks(
        p, W({2, 1, 1, 1, 1, 1, 1, 2, 2, 2}), W({}));
    presentation::balance_no_checks(p, W({1, 2}), W({3, 4}));
    REQUIRE(p.rules
            == std::vector<W>({{1, 1, 1, 1},
                               {1, 1, 1, 1},
                               {1, 1, 1, 1, 1},
                               {1, 1, 1, 1},
                               {3},
                               {1},
                               {1, 1, 2, 2, 1, 1, 3},
                               {1, 1, 1, 1, 1, 1, 1},
                               {2, 1, 1, 1, 1},
                               {4, 4, 4, 3, 3}}));
    presentation::add_rule_no_checks(p, W({1, 2, 3, 1, 2, 4}), W({}));
    presentation::balance_no_checks(p, W({1, 2, 3}), W({5, 6, 7}));
    REQUIRE(p.rules
            == std::vector<W>({{1, 1, 1, 1},
                               {1, 1, 1, 1},
                               {1, 1, 1, 1, 1},
                               {1, 1, 1, 1},
                               {3},
                               {1},
                               {1, 1, 2, 2, 1, 1, 3},
                               {1, 1, 1, 1, 1, 1, 1},
                               {4, 4, 4, 3, 3},
                               {2, 1, 1, 1, 1},
                               {1, 2, 4},
                               {7, 6, 5}}));
    p.init(W({0, 1, 2}));
    p.rules = {{1, 1, 1, 1, 1, 1, 1, 1},
               {},
               {2, 2, 2, 1, 1, 1},
               {},
               {2, 2, 2, 2, 2},
               {2, 2}};
    presentation::balance_no_checks(p, W({0, 1}), W({1, 0}));
    REQUIRE(p.rules
            == std::vector<W>({{1, 1, 1, 1},
                               {0, 0, 0, 0},
                               {2, 2, 2},
                               {0, 0, 0},
                               {2, 2, 2, 2, 2},
                               {2, 2}}));
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "025",
                                   "helpers balance_no_checks (2 args)",
                                   "[quick][presentation-helpers]",
                                   std::string,
                                   word_type) {
    // TODO(1) Add StaticVector.
    // Can't do this until StaticVector has .front or . end
    using W = TestType;

    Presentation p(W({0}));
    p.contains_empty_word(true);

    presentation::add_rule(p, W({0, 0, 0, 0, 0, 0, 0, 0}), W({}));
    REQUIRE(p.rules == std::vector<W>({{0, 0, 0, 0, 0, 0, 0, 0}, {}}));
    presentation::balance_no_checks(p, W({0}));
    REQUIRE(p.rules == std::vector<W>({{0, 0, 0, 0}, {0, 0, 0, 0}}));
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "026",
                          "helpers balance (3 args, word_type)",
                          "[quick][presentation-helpers]") {
    Presentation<word_type> p(2);
    p.contains_empty_word(true);
    presentation::add_rule(p, 00000000_w, ""_w);
    presentation::balance(p, 0_w, 0_w);
    REQUIRE(p.rules == std::vector<word_type>({0000_w, 0000_w}));
    REQUIRE_EXCEPTION_MSG(
        presentation::balance(p, 00_w, 0_w),
        "invalid alphabet [0, 0], duplicate letter 0 found in position 1, "
        "first occurrence in position 0");
    REQUIRE_EXCEPTION_MSG(
        presentation::balance(p, 01_w, 00_w),
        "duplicate inverse, found 0 in position 1, first occurrence in "
        "position 0");
    REQUIRE_EXCEPTION_MSG(presentation::balance(p, 01_w, 0_w),
                          "invalid number of inverses, expected 2 but found 1");
    REQUIRE_EXCEPTION_MSG(presentation::balance(p, 21_w, 12_w),
                          "invalid letter 2, valid letters are [0, 1]");
  }

  // Separate test because exception messages are different
  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "027",
                          "helpers balance (3 args, std::string)",
                          "[quick][presentation-helpers]") {
    Presentation p(std::string({0, 1}));
    p.contains_empty_word(true);
    presentation::add_rule(
        p, std::string({0, 0, 0, 0, 0, 0, 0, 0}), std::string({}));
    presentation::balance(p, std::string(1, 0), std::string(1, 0));
    REQUIRE(p.rules == std::vector<std::string>({{0, 0, 0, 0}, {0, 0, 0, 0}}));
    REQUIRE_EXCEPTION_MSG(
        presentation::balance(p, {0, 0}, {0}),
        "invalid alphabet (char values) [0, 0], duplicate letter (char with "
        "value) 0 found in position 1, first occurrence in position 0");
    REQUIRE_EXCEPTION_MSG(
        presentation::balance(p, {0, 1}, {0, 0}),
        "duplicate inverse, found (char with value) 0 in position 1, first "
        "occurrence in position 0");
    REQUIRE_EXCEPTION_MSG(presentation::balance(p, {0, 1}, {0}),
                          "invalid number of inverses, expected 2 but found 1");
    REQUIRE_EXCEPTION_MSG(presentation::balance(p, {2, 1}, {1, 2}),
                          "invalid letter (char with value) 2, valid letters "
                          "are (char values) [0, 1]");
    p.init("ab"s);
    p.contains_empty_word(true);
    p.rules = {"aaaaaaaaa", "b"};
    presentation::balance(p, "ab"s, "ba"s);
    REQUIRE(p.rules == std::vector({"aaaaa"s, "bbbbb"s}));
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "028",
                          "helpers balance (2 args, std::string)",
                          "[quick][presentation-helpers]") {
    Presentation p("ab"s);
    p.contains_empty_word(true);

    p.rules = {"aaaaaaaaa", "b"};
    presentation::balance_no_checks(p, "ba"s);
    REQUIRE(p.rules == std::vector({"aaaaa"s, "bbbbb"s}));

    p.rules = {"aaaaaaaaa", "b"};
    presentation::balance_no_checks(p, "ab"s);
    REQUIRE(p.rules == std::vector({"aaaaa"s, "baaaa"s}));

    p.init(std::string({0, 1}));
    p.contains_empty_word(true);
    p.rules = {{
                   0,
                   0,
                   0,
                   0,
                   0,
                   0,
                   0,
                   0,
                   0,
               },
               {1}};
    presentation::balance_no_checks(p, {0, 1});

    REQUIRE(p.rules
            == std::vector<std::string>({{0, 0, 0, 0, 0}, {1, 0, 0, 0, 0}}));
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "029",
                          "helpers balance (1 arg)",
                          "[quick][presentation-helpers]") {
    Presentation p("abc"s);
    p.contains_empty_word(true);

    p.rules = {"ab",
               "",
               "ba",
               "",
               "aaaaaaaaaaaaa",
               "",
               "bbbbbbbb",
               "",
               "cccccccccccc",
               "cccccc",
               "bbbbbbbbccccccaaaaccccaaaaaaa",
               ""};

    presentation::balance(p);
    REQUIRE(p.rules
            == std::vector({"ab"s,
                            ""s,
                            "ba"s,
                            ""s,
                            "aaaaaaa"s,
                            "bbbbbb"s,
                            "bbbb"s,
                            "aaaa"s,
                            "cccccccccccc"s,
                            "cccccc"s,
                            "bccccccaaaacccc"s,
                            "aaaaaaabbbbbbb"s}));

    p.rules = {"",
               "ab",
               "aaaaaaaaaaaaa",
               "",
               "bbbbbbbb",
               "",
               "ba",
               "",
               "cccccccccccc",
               "cccccc",
               "bbbbbbbbccccccaaaaccccaaaaaaa",
               ""};
    presentation::balance(p);
    REQUIRE(p.rules
            == std::vector({"ab"s,
                            ""s,
                            "aaaaaaa"s,
                            "bbbbbb"s,
                            "bbbb"s,
                            "aaaa"s,
                            "ba"s,
                            ""s,
                            "cccccccccccc"s,
                            "cccccc"s,
                            "bccccccaaaacccc"s,
                            "aaaaaaabbbbbbb"s}));
    p.rules = {"", "aa", "ba", ""};
    // ba = 1 doesn't count because we are missing ab=1 also
    REQUIRE_NOTHROW(presentation::balance(p));

    p.rules = {"", "aa", "ba", "", "ab", ""};
    REQUIRE_EXCEPTION_MSG(
        presentation::balance(p),
        "the rules \"ab\" = \"\" (rule 2) and \"\" = \"aa\" (rule 0) yield the "
        "conflicting values 'b' != 'a' for the inverse of 'a', please use the "
        "2- or 3-argument version of this function to explicitly specify the "
        "inverses");
    p.rules = {"", "ab", "ba", "", "cb", "", "bc", ""};
    REQUIRE_EXCEPTION_MSG(
        presentation::balance(p),
        "the rules \"bc\" = \"\" (rule 3) and \"ba\" = \"\" (rule 1) yield the "
        "conflicting values 'c' != 'a' for the inverse of 'b', please use the "
        "2- or 3-argument version of this function to explicitly specify the "
        "inverses");
    p.rules = {"", "ab", "cb"};
    REQUIRE_THROWS_AS(presentation::balance(p), LibsemigroupsException);

    p.rules.clear();
    p.contains_empty_word(false);
    REQUIRE_NOTHROW(presentation::balance(p));
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "030",
                          "helpers balance_no_checks "
                          "(std::string)",
                          "[quick][presentation-helpers]") {
    Presentation<std::string> p;
    p.contains_empty_word(true);
    presentation::add_rule_no_checks(p, "aaaaaaaa"s, ""s);
    presentation::balance_no_checks(p, "a"s, "a"s);
    presentation::add_rule_no_checks(p, "aaa"s, "aaaaaa"s);
    presentation::balance_no_checks(p, "a"s, "a"s);
    presentation::add_rule_no_checks(p, "aa"s, ""s);
    presentation::balance_no_checks(p, "a"s, "a"s);
    presentation::add_rule_no_checks(p, "abba"s, "baaaaaaaab"s);
    presentation::balance_no_checks(p, "b"s, "a"s);
    presentation::balance_no_checks(p, "a"s, "c"s);
    presentation::add_rule_no_checks(p, "baaaaaabbb"s, ""s);
    presentation::balance_no_checks(p, "ab"s, "cd"s);
    presentation::add_rule_no_checks(p, "abcabd"s, ""s);
    presentation::balance_no_checks(p, "abc"s, "efg"s);
    REQUIRE(p.rules
            == std::vector(  // codespell:begin-ignore
                {"aaaa"s,
                 "aaaa"s,
                 "aaaaa"s,
                 "aaaa"s,
                 "c"s,
                 "a"s,
                 "aabbaac"s,
                 "aaaaaaa"s,
                 "dddcc"s,
                 "baaaa"s,
                 "abd"s,
                 "gfe"s}));  // codespell:end-ignore
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "031",
                                   "helpers sort_each_rule",
                                   "[quick][presentation-helpers]",
                                   std::string,
                                   word_type,
                                   StaticVector) {
    using W = TestType;

    Presentation<W> p;
    p.rules.push_back(W({0, 1, 2, 1}));
    REQUIRE_THROWS_AS(presentation::sort_each_rule(p), LibsemigroupsException);
    p.rules.push_back(W({1, 2, 1}));

    presentation::add_rule_no_checks(p, W({1, 2, 1}), W({1, 1, 2, 1}));
    presentation::add_rule_no_checks(p, W({1, 1, 2, 1}), W({1, 1}));
    presentation::add_rule_no_checks(p, W({1, 1}), W({1, 2, 1}));
    presentation::add_rule_no_checks(p, W({1, 2, 1}), W({0}));
    p.alphabet_from_rules();
    presentation::sort_each_rule(p);
    REQUIRE(p.rules
            == std::vector<W>({{0, 1, 2, 1},
                               {1, 2, 1},
                               {1, 1, 2, 1},
                               {1, 2, 1},
                               {1, 1, 2, 1},
                               {1, 1},
                               {1, 2, 1},
                               {1, 1},
                               {1, 2, 1},
                               {0}}));
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "032",
                                   "helpers sort_rules",
                                   "[quick][presentation-helpers]",
                                   std::string,
                                   word_type,
                                   StaticVector) {
    using W = TestType;
    Presentation<W> p;
    p.rules.push_back(W({0, 1, 2, 1}));
    REQUIRE_THROWS_AS(presentation::sort_rules(p), LibsemigroupsException);
    p.rules.push_back(W({1, 2, 1}));
    presentation::add_rule_no_checks(p, W({1, 2, 1}), W({1, 1, 2, 1}));
    presentation::add_rule_no_checks(p, W({1, 1, 2, 1}), W({1, 1}));
    presentation::add_rule_no_checks(p, W({1, 1}), W({1, 2, 1}));
    presentation::add_rule_no_checks(p, W({1, 2, 1}), W({0}));
    p.alphabet_from_rules();
    presentation::sort_rules(p);
    REQUIRE(p.rules
            == std::vector<W>({{1, 2, 1},
                               {0},
                               {1, 1},
                               {1, 2, 1},
                               {1, 1, 2, 1},
                               {1, 1},
                               {0, 1, 2, 1},
                               {1, 2, 1},
                               {1, 2, 1},
                               {1, 1, 2, 1}}));
    REQUIRE(presentation::are_rules_sorted(p));
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "033",
                                   "helper longest_subword_reducing_length",
                                   "[quick][presentation-helpers]",
                                   std::string,
                                   word_type,
                                   StaticVector) {
    using W = TestType;
    {
      // Normalized alphabet
      Presentation<W> p;
      p.rules.push_back(W({0, 1, 2, 1}));
      REQUIRE_NOTHROW(presentation::longest_subword_reducing_length(p));
      p.rules.push_back(W({1, 2, 1}));
      presentation::add_rule_no_checks(p, W({1, 2, 1}), W({1, 1, 2, 1}));
      presentation::add_rule_no_checks(p, W({1, 1, 2, 1}), W({1, 1}));
      presentation::add_rule_no_checks(p, W({1, 1}), W({1, 2, 1}));
      presentation::add_rule_no_checks(p, W({1, 2, 1}), W({0}));
      p.alphabet_from_rules();
      REQUIRE(presentation::longest_subword_reducing_length(p) == W({1, 2, 1}));
      presentation::replace_subword(p, W({1, 2, 1}), W({3}));
      presentation::add_rule_no_checks(p, W({3}), W({1, 2, 1}));
      REQUIRE(p.rules
              == std::vector<W>({{0, 3},
                                 {3},
                                 {3},
                                 {1, 3},
                                 {1, 3},
                                 {1, 1},
                                 {1, 1},
                                 {3},
                                 {3},
                                 {0},
                                 {3},
                                 {1, 2, 1}}));
    }
    {
      // Non-normalized alphabet
      Presentation<W> p;
      presentation::add_rule_no_checks(p, W({1, 2, 4, 2}), W({2, 4, 2}));
      presentation::add_rule_no_checks(p, W({2, 4, 2}), W({2, 2, 4, 2}));
      presentation::add_rule_no_checks(p, W({2, 2, 4, 2}), W({2, 2}));
      presentation::add_rule_no_checks(p, W({2, 2}), W({2, 4, 2}));
      presentation::add_rule_no_checks(p, W({2, 4, 2}), W({1}));
      p.alphabet_from_rules();
      REQUIRE(presentation::longest_subword_reducing_length(p) == W({2, 4, 2}));
      presentation::replace_subword(p, W({2, 4, 2}), W({0}));
      presentation::add_rule_no_checks(p, W({0}), W({2, 4, 2}));
      REQUIRE(p.rules
              == std::vector<W>({{1, 0},
                                 {0},
                                 {0},
                                 {2, 0},
                                 {2, 0},
                                 {2, 2},
                                 {2, 2},
                                 {0},
                                 {0},
                                 {1},
                                 {0},
                                 {2, 4, 2}}));
    }
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "034",
                                   "helpers redundant_rule",
                                   "[quick][presentation-helpers][no-valgrind]",
                                   std::string,
                                   word_type,
                                   StaticVector) {
    using W = TestType;
    FroidurePin<Bipartition> S;
    S.add_generator(Bipartition({{1, -1}, {2, -2}, {3, -3}, {4, -4}}));
    S.add_generator(Bipartition({{1, -2}, {2, -3}, {3, -4}, {4, -1}}));
    S.add_generator(Bipartition({{1, -2}, {2, -1}, {3, -3}, {4, -4}}));
    S.add_generator(Bipartition({{1, 2}, {3, -3}, {4, -4}, {-1, -2}}));
    REQUIRE(S.size() == 105);

    auto p = to<Presentation<W>>(S);
    REQUIRE(presentation::length(p) == 359);
    presentation::remove_duplicate_rules(p);
    REQUIRE(presentation::length(p) == 359);
    presentation::reduce_complements(p);
    REQUIRE(presentation::length(p) == 359);
    presentation::sort_each_rule(p);
    presentation::sort_rules(p);

    REQUIRE(presentation::length(p) == 359);
    REQUIRE(p.rules.size() == 86);

    p.alphabet_from_rules();
    auto it = knuth_bendix::redundant_rule(p, std::chrono::milliseconds(100));
    // This is commented out because redundant_rule is non-deterministic
    // REQUIRE(*it == W({2, 1, 3, 1, 1, 2, 1, 2}));
    // REQUIRE(*(it + 1) == W({1, 1, 2, 1, 3, 1, 2, 1}));
    p.rules.erase(it, it + 2);
    validate(p);
    // while (it != p.rules.cend()) { // Too time consuming and indeterminant
    //   REQUIRE(std::distance(it, p.rules.cend()) % 2 == 0);
    //   p.rules.erase(it, it + 2);
    //   validate(p);
    //   it = knuth_bendix::redundant_rule(p, std::chrono::milliseconds(8));
    // }
    // REQUIRE(presentation::length(p) == 343);
    REQUIRE(p.rules.size() == 84);
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "035",
                                   "helpers remove_trivial_rules",
                                   "[quick][presentation-helpers]",
                                   std::string,
                                   word_type,
                                   StaticVector) {
    using W = TestType;
    Presentation<W> p;
    p.rules.push_back(W({0, 1, 2, 1}));
    REQUIRE_THROWS_AS(presentation::remove_trivial_rules(p),
                      LibsemigroupsException);
    p.rules.push_back(W({1, 2, 1}));
    presentation::add_rule_no_checks(p, W({1, 2, 1}), W({1, 2, 1}));
    presentation::add_rule_no_checks(p, W({1, 1, 2, 1}), W({1, 1}));
    presentation::add_rule_no_checks(p, W({1, 2, 1}), W({1, 2, 1}));
    presentation::add_rule_no_checks(p, W({1, 2, 1}), W({0}));
    presentation::add_rule_no_checks(p, W({0}), W({0}));
    presentation::add_rule_no_checks(p, W({1}), W({1}));
    presentation::add_rule_no_checks(p, W({2}), W({2}));

    presentation::remove_trivial_rules(p);
    REQUIRE(
        p.rules
        == std::vector<W>(
            {{0, 1, 2, 1}, {1, 2, 1}, {1, 1, 2, 1}, {1, 1}, {1, 2, 1}, {0}}));
    presentation::remove_trivial_rules(p);
    REQUIRE(
        p.rules
        == std::vector<W>(
            {{0, 1, 2, 1}, {1, 2, 1}, {1, 1, 2, 1}, {1, 1}, {1, 2, 1}, {0}}));
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "036",
                                   "helpers replace_subword",
                                   "[quick][presentation-helpers]",
                                   std::string,
                                   word_type,
                                   StaticVector) {
    using W = TestType;
    Presentation<W> p;
    p.rules.push_back(W({0, 1, 2, 1}));
    // existing, replacement
    REQUIRE_NOTHROW(presentation::replace_subword(p, W({0}), W({1})));
    p.rules.push_back(W({1, 2, 1}));
    presentation::add_rule_no_checks(p, W({1, 1, 2, 1}), W({1, 1}));
    presentation::add_rule_no_checks(p, W({1, 2, 1}), W({0}));

    presentation::replace_subword(p, W({0}), W({1}));
    REQUIRE(
        p.rules
        == std::vector<W>(
            {{1, 1, 2, 1}, {1, 2, 1}, {1, 1, 2, 1}, {1, 1}, {1, 2, 1}, {1}}));

    presentation::replace_subword(p, W({0}), W({1}));
    REQUIRE(
        p.rules
        == std::vector<W>(
            {{1, 1, 2, 1}, {1, 2, 1}, {1, 1, 2, 1}, {1, 1}, {1, 2, 1}, {1}}));

    presentation::replace_subword(p, W({1, 2, 1}), W({0}));
    REQUIRE(p.rules == std::vector<W>({{1, 0}, {0}, {1, 0}, {1, 1}, {0}, {1}}));

    presentation::replace_subword(p, W({42, 42}), W({0}));
    REQUIRE(p.rules == std::vector<W>({{1, 0}, {0}, {1, 0}, {1, 1}, {0}, {1}}));

    p.rules.clear();
    presentation::add_rule_no_checks(p,
                                     W({1, 2, 1, 2, 1, 1, 2, 1, 2, 1, 1, 2, 1}),
                                     W({1, 2, 1, 1, 2, 1, 2, 1}));
    presentation::replace_subword(p, W({1, 2, 1}), W({1}));
    REQUIRE(p.rules == std::vector<W>({{1, 2, 1, 1, 2, 1, 1}, {1, 1, 2, 1}}));
    presentation::replace_subword(p, W({1, 2, 1}), W({1}));
    REQUIRE(p.rules == std::vector<W>({{1, 1, 1}, {1, 1}}));
    // Test for when existing is a suffix of replacement
    p.rules.clear();
    presentation::add_rule_no_checks(p,
                                     W({1, 2, 1, 2, 1, 1, 2, 1, 2, 1, 1, 2, 1}),
                                     W({1, 2, 1, 1, 2, 1, 2, 1}));
    presentation::replace_subword(p, W({1, 2}), W({1, 1, 2}));
    REQUIRE(p.rules
            == std::vector<W>(
                {{1, 1, 2, 1, 1, 2, 1, 1, 1, 2, 1, 1, 2, 1, 1, 1, 2, 1},
                 {1, 1, 2, 1, 1, 1, 2, 1, 1, 2, 1}}));

    auto check = [&p](W const& input,
                      W const& existing,
                      W const& replacement,
                      W const& expected) {
      p.rules = {input, W(), input};
      presentation::replace_subword(p, existing, replacement);
      REQUIRE(p.rules == std::vector<W>({expected, W(), expected}));
    };

    // Skip overlapping matches and matches created by replacement/deletion.
    check(W({0, 0, 0, 0, 0}), W({0, 0}), W({0, 1}), W({0, 1, 0, 1, 0}));
    check(W({0, 0, 1, 1}), W({0, 1}), W(), W({0, 1}));
    check(W({0, 1, 0, 1, 0}),
          W({0, 1}),
          W({0, 1, 0, 1}),
          W({0, 1, 0, 1, 0, 1, 0, 1, 0}));

    // Compact unmatched spans, including a prefix and a trailing suffix.
    check(W({2, 2, 2, 0, 0, 1, 2, 2, 2, 0, 0, 1, 2, 2, 2}),
          W({0, 0, 1}),
          W({0}),
          W({2, 2, 2, 0, 2, 2, 2, 0, 2, 2, 2}));
    check(W({2, 0, 1, 2, 0, 1, 2}),
          W({0, 1}),
          W({0, 0, 0}),
          W({2, 0, 0, 0, 2, 0, 0, 0, 2}));

    // Exercise full-capacity StaticVector inputs and outputs.
    check(W(size_t(64), 0), W({0}), W({1}), W(size_t(64), 1));
    check(W(size_t(64), 0), W({0, 0}), W({1}), W(size_t(32), 1));
    check(W(size_t(64), 0), W({0}), W(), W());
    check(W(size_t(32), 0), W({0}), W({1, 1}), W(size_t(64), 1));
    check(W(size_t(64), 0), W({1}), W({1, 1}), W(size_t(64), 0));
    check(W({0}), W({0, 0}), W({1, 1, 1}), W({0}));
    // TODO(later) the below doesn't currently throw.
    // if constexpr (std::is_same_v<W, StaticVector>) {
    //   p.init(2);
    //   presentation::add_rule(p, W(size_t(32), 0), W(size_t(33), 0));
    //   auto const original_rules = p.rules;

    //   REQUIRE_EXCEPTION_MSG(
    //       presentation::replace_subword(p, W({0}), W({1, 1})),
    //       "replacing the subword would exceed the maximum word length of
    //       64");
    //   REQUIRE(p.rules == original_rules);
    // }
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "037",
                          "helpers replace_subword (std::string)",
                          "[quick][presentation-helpers]") {
    Presentation<std::string> p;
    presentation::add_rule_no_checks(p, "abababab"s, "bbaabb"s);
    presentation::replace_subword(p, "ab"s, "c"s);
    REQUIRE(p.rules == std::vector({"cccc"s, "bbacb"s}));
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "038",
                                   "helpers replace_word",
                                   "[quick][presentation-helpers]",
                                   std::string,
                                   word_type,
                                   StaticVector) {
    using W = TestType;
    Presentation<W> p;
    presentation::add_rule_no_checks(p, W({0, 1, 0}), W({}));
    p.alphabet_from_rules();
    presentation::replace_word(p, W({}), W({2}));
    REQUIRE(p.rules == std::vector<W>{{0, 1, 0}, {2}});

    p.rules.clear();
    presentation::add_rule_no_checks(p, W({0, 1, 0}), W({2, 1}));
    presentation::add_rule_no_checks(p, W({1, 1, 2}), W({1, 2, 1}));
    presentation::add_rule_no_checks(p, W({2, 1, 2, 1}), W({2, 2}));
    presentation::add_rule_no_checks(p, W({2, 1}), W({0, 1, 1}));
    p.alphabet_from_rules();
    presentation::replace_word(p, W({2, 1}), W({1, 2}));
    REQUIRE(p.rules
            == std::vector<W>{{0, 1, 0},
                              {1, 2},
                              {1, 1, 2},
                              {1, 2, 1},
                              {2, 1, 2, 1},
                              {2, 2},
                              {1, 2},
                              {0, 1, 1}});

    p.rules.clear();
    presentation::add_rule_no_checks(p, W({0, 1, 0}), W({1, 0, 1}));
    presentation::add_rule_no_checks(p, W({0, 1, 1}), W({1, 0, 1, 0}));
    p.alphabet_from_rules();
    presentation::replace_word(p, W({1, 0, 1}), W({}));
    REQUIRE(p.rules == std::vector<W>{{0, 1, 0}, {}, {0, 1, 1}, {1, 0, 1, 0}});
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "039",
                                   "helpers longest_rule",
                                   "[quick][presentation-helpers]",
                                   std::string,
                                   word_type,
                                   StaticVector) {
    using W = TestType;
    Presentation<W> p;
    REQUIRE(presentation::longest_rule(p) == p.rules.cend());
    REQUIRE(presentation::shortest_rule(p) == p.rules.cend());
    p.rules.push_back(W({0, 1, 2, 1}));
    REQUIRE_THROWS_AS(presentation::longest_rule(p), LibsemigroupsException);
    p.rules.push_back(W({1, 2, 1}));
    presentation::add_rule_no_checks(p, W({1, 1, 2, 1}), W({1, 1}));
    presentation::add_rule_no_checks(p, W({1, 2, 1}), W({0}));
    REQUIRE(*presentation::longest_rule(p) == W({0, 1, 2, 1}));
    REQUIRE_THROWS_AS(*presentation::longest_rule(
                          presentation::longest_rule(p) + 1, p.rules.cend()),
                      LibsemigroupsException);
    REQUIRE(*presentation::longest_rule(presentation::longest_rule(p) + 2,
                                        p.rules.cend())
            == W({1, 1, 2, 1}));
    REQUIRE(*presentation::shortest_rule(p) == W({1, 2, 1}));
    REQUIRE(*presentation::shortest_rule(p.rules.cbegin(),
                                         presentation::shortest_rule(p))
            == W({1, 1, 2, 1}));
    REQUIRE_THROWS_AS(*presentation::shortest_rule(
                          p.rules.cbegin(), presentation::shortest_rule(p) - 1),
                      LibsemigroupsException);
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "040",
                                   "longest_rule corner case",
                                   "[quick][presentation-helpers]",
                                   std::string,
                                   word_type,
                                   StaticVector) {
    using W = TestType;
    Presentation<W> p;
    presentation::add_rule_no_checks(p, W{}, W{});
    presentation::add_rule_no_checks(p, W{}, W{});
    REQUIRE(presentation::longest_rule(p) == p.rules.cbegin());
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "041",
                                   "helpers longest_rule_length",
                                   "[quick][presentation-helpers]",
                                   std::string,
                                   word_type,
                                   StaticVector) {
    using W = TestType;
    Presentation<W> p;
    REQUIRE(presentation::longest_rule_length(p) == 0);
    REQUIRE(presentation::shortest_rule_length(p) == 0);
    p.rules.push_back(W({0, 1, 2, 1}));
    REQUIRE_THROWS_AS(presentation::longest_rule_length(p),
                      LibsemigroupsException);
    p.rules.push_back(W({1, 2, 1}));
    presentation::add_rule_no_checks(p, W({1, 1, 2, 1}), W({1, 1}));
    presentation::add_rule_no_checks(p, W({1, 2, 1}), W({0}));
    REQUIRE(presentation::longest_rule_length(p) == 7);
    REQUIRE_THROWS_AS(presentation::longest_rule_length(
                          presentation::longest_rule(p) + 1, p.rules.cend()),
                      LibsemigroupsException);
    REQUIRE(presentation::longest_rule_length(presentation::longest_rule(p) + 2,
                                              p.rules.cend())
            == 6);

    REQUIRE(presentation::shortest_rule_length(p) == 4);
    REQUIRE_THROWS_AS(presentation::shortest_rule_length(
                          presentation::shortest_rule(p) + 1, p.rules.cend()),
                      LibsemigroupsException);
    REQUIRE(
        presentation::shortest_rule_length(p.rules.cbegin(), p.rules.cend() - 2)
        == 6);
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "042",
                                   "helpers remove_redundant_generators",
                                   "[quick][presentation-helpers]",
                                   word_type,
                                   std::string,
                                   StaticVector) {
    using W = TestType;
    Presentation p(W({0, 1, 2}));
    p.rules.push_back(W({0, 1, 2, 1}));
    REQUIRE_THROWS_AS(presentation::remove_redundant_generators(p),
                      LibsemigroupsException);
    p.rules.push_back(W({1, 2, 1}));

    presentation::add_rule_no_checks(p, W({1, 1, 2, 1}), W({1, 1}));
    presentation::add_rule_no_checks(p, W({1, 2, 1}), W({0}));

    presentation::remove_redundant_generators(p);
    REQUIRE(p.alphabet_v4().letters() == W({1, 2}));
    REQUIRE(p.rules
            == std::vector<W>(
                {{1, 2, 1, 1, 2, 1}, {1, 2, 1}, {1, 1, 2, 1}, {1, 1}}));
    presentation::remove_redundant_generators(p);
    REQUIRE(p.alphabet_v4().letters() == W({1, 2}));
    REQUIRE(p.rules
            == std::vector<W>(
                {{1, 2, 1, 1, 2, 1}, {1, 2, 1}, {1, 1, 2, 1}, {1, 1}}));

    p.rules.clear();
    p.init(W({0, 1, 2}));
    presentation::add_rule_no_checks(p, W({0, 1, 2, 1}), W({1, 2, 1}));
    presentation::add_rule_no_checks(p, W({1, 1, 2, 1}), W({1, 1}));
    presentation::add_rule_no_checks(p, W({1}), W({0}));
    presentation::add_rule_no_checks(p, W({1, 2, 1}), W({0}));
    presentation::remove_redundant_generators(p);
    REQUIRE(p.alphabet_v4().letters() == W({0, 2}));
    REQUIRE(
        p.rules
        == std::vector<W>(
            {{0, 0, 2, 0}, {0, 2, 0}, {0, 0, 2, 0}, {0, 0}, {0, 2, 0}, {0}}));

    p.rules.clear();
    presentation::add_rule_no_checks(p, W({0, 1, 2, 1}), W({1, 2, 1}));
    presentation::add_rule_no_checks(p, W({1, 1, 2, 1}), W({1, 1}));
    presentation::add_rule_no_checks(p, W({0}), W({1}));
    presentation::add_rule_no_checks(p, W({1, 2, 1}), W({0}));
    p.alphabet_from_rules();
    presentation::remove_redundant_generators(p);
    REQUIRE(
        p.rules
        == std::vector<W>(
            {{0, 0, 2, 0}, {0, 2, 0}, {0, 0, 2, 0}, {0, 0}, {0, 2, 0}, {0}}));

    p.rules.clear();
    presentation::add_rule_no_checks(p, W({0, 1, 2, 1}), W({1, 2, 1}));
    presentation::add_rule_no_checks(p, W({1, 1, 2, 1}), W({1, 1}));
    presentation::add_rule_no_checks(p, W({1}), W({0}));
    presentation::add_rule_no_checks(p, W({1, 2, 1}), W({0}));
    p.alphabet_from_rules();
    presentation::remove_redundant_generators(p);
    REQUIRE(
        p.rules
        == std::vector<W>(
            {{0, 0, 2, 0}, {0, 2, 0}, {0, 0, 2, 0}, {0, 0}, {0, 2, 0}, {0}}));
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "043",
                          "helpers remove_redundant_generators",
                          "[quick][presentation-helpers]") {
    Presentation p("abcdefghi"s);
    presentation::add_rule(p, "d"s, "ffg"s);
    presentation::add_rule(p, "bcbc"s, "cc"s);
    presentation::add_rule(p, "bbb"s, "d"s);
    presentation::add_rule(p, "biib"s, "e"s);
    presentation::add_rule(p, "iii"s, "h"s);
    presentation::add_rule(p, "h"s, "gg"s);
    presentation::add_rule(p, "d"s, "iii"s);

    presentation::remove_redundant_generators(p);

    REQUIRE(p.alphabet_v4().letters() == "abcfgi");
    REQUIRE(
        p.rules
        == std::vector(
            {"bcbc"s, "cc"s, "bbb"s, "ffg"s, "iii"s, "gg"s, "ffg"s, "iii"s}));
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "044",
                                   "helpers reverse",
                                   "[quick][presentation-helpers]",
                                   word_type,
                                   std::string,
                                   StaticVector) {
    using W = TestType;
    Presentation<W> p;
    presentation::add_rule_no_checks(p, W({0, 1, 2, 1}), W({1, 2, 1}));
    presentation::add_rule_no_checks(p, W({1, 1, 2, 1}), W({1, 1}));
    presentation::add_rule_no_checks(p, W({1, 2, 1}), W({0}));

    presentation::reverse(p);
    REQUIRE(
        p.rules
        == std::vector<W>(
            {{1, 2, 1, 0}, {1, 2, 1}, {1, 2, 1, 1}, {1, 1}, {1, 2, 1}, {0}}));

    presentation::reverse(p);
    REQUIRE(
        p.rules
        == std::vector<W>(
            {{0, 1, 2, 1}, {1, 2, 1}, {1, 1, 2, 1}, {1, 1}, {1, 2, 1}, {0}}));
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "045",
                          "replace_subword with empty word",
                          "[quick][presentation-helpers]") {
    Presentation<std::string> p(2);
    p.contains_empty_word(true);
    presentation::add_rule_no_checks(p, "aaa"s, ""s);
    validate(p);
    REQUIRE_THROWS_AS(presentation::replace_subword(p, {}, {'c'}),
                      LibsemigroupsException);
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "046",
                          "change_alphabet",
                          "[quick][presentation-helpers]") {
    Presentation p("ab"s);
    presentation::add_rule(p, "ba"s, "abaaabaa"s);
    presentation::replace_word_with_new_generator(p, "ba"s);
    presentation::change_alphabet(p, "abc"s);
    REQUIRE(p.rules == std::vector({"c"s, "acaaca"s, "c"s, "ba"s}));
    REQUIRE(p.alphabet_v4().letters() == "abc");
    REQUIRE_NOTHROW(validate(p));
    // Alphabet wrong size
    REQUIRE_THROWS_AS(presentation::change_alphabet(p, "ab"s),
                      LibsemigroupsException);
    REQUIRE_THROWS_AS(presentation::change_alphabet(p, "aab"s),
                      LibsemigroupsException);
    REQUIRE(p.alphabet_v4().letters() == "abc");
    REQUIRE(p.rules == std::vector({"c"s, "acaaca"s, "c"s, "ba"s}));
    presentation::change_alphabet(p, "bac"s);
    REQUIRE(p.rules == std::vector({"c"s, "bcbbcb"s, "c"s, "ab"s}));
    REQUIRE(p.alphabet_v4().letters() == "bac");

    presentation::change_alphabet(p, "xyz"s);
    REQUIRE(p.rules == std::vector({"z"s, "xzxxzx"s, "z"s, "yx"s}));
    REQUIRE(p.alphabet_v4().letters() == "xyz");

    presentation::change_alphabet(p, "xyt"s);
    REQUIRE(p.rules == std::vector({"t"s, "xtxxtx"s, "t"s, "yx"s}));
    REQUIRE(p.alphabet_v4().letters() == "xyt");

    p.init("ab"s);
    p.rules = {"ba"s, "a"s};
    REQUIRE_EXCEPTION_MSG(
        presentation::change_alphabet(p, std::move(p.rules[0])),
        "the new alphabet \"ba\" cannot be one of the rules of the "
        "presentation, but it is item 0 in the rules");
    REQUIRE(p.alphabet_v4().letters() == "ab");
    REQUIRE(p.rules == std::vector({"ba"s, "a"s}));

    p.rules = {"a"s, "ba"s};
    REQUIRE_EXCEPTION_MSG(
        presentation::change_alphabet(p, std::move(p.rules[1])),
        "the new alphabet \"ba\" cannot be one of the rules of the "
        "presentation, but it is item 1 in the rules");
    REQUIRE(p.alphabet_v4().letters() == "ab");
    REQUIRE(p.rules == std::vector({"a"s, "ba"s}));

    Presentation<std::string> q;
    std::string               alphabet = "ab";
    REQUIRE(&q.init(alphabet).alphabet_v4() == &q.alphabet_v4());
    REQUIRE(alphabet == "ab");
    q.rules = {"ab"s, "ba"s};

    std::string new_alphabet = "xy";
    presentation::change_alphabet_no_checks(q, new_alphabet);
    REQUIRE(new_alphabet == "xy");
    REQUIRE(q.alphabet_v4().letters() == "xy");
    REQUIRE(q.rules == std::vector({"xy"s, "yx"s}));

    presentation::change_alphabet_no_checks(q, "ab"s);
    REQUIRE(q.alphabet_v4().letters() == "ab");
    REQUIRE(q.rules == std::vector({"ab"s, "ba"s}));

    new_alphabet = "yx";
    presentation::change_alphabet(q, new_alphabet);
    REQUIRE(new_alphabet == "yx");
    REQUIRE(q.alphabet_v4().letters() == "yx");
    REQUIRE(q.rules == std::vector({"yx"s, "xy"s}));

    presentation::change_alphabet(q, "yx"s);
    REQUIRE(q.alphabet_v4().letters() == "yx");
    REQUIRE(q.rules == std::vector({"yx"s, "xy"s}));

    REQUIRE(&q.alphabet_v4().init("ab"s) == &q.alphabet_v4());
    REQUIRE(q.alphabet_v4().letters() == "ab");
    REQUIRE_THROWS_AS(q.init("aa"s), LibsemigroupsException);
    REQUIRE(q.alphabet_v4().letters() == "ab");

    Presentation r("ab"s);
    r.rules = {"ba"s, "a"s};
    presentation::change_alphabet(r, r.rules[0]);
    REQUIRE(r.alphabet_v4().letters() == "ba");
    REQUIRE(r.rules == std::vector({"ab"s, "b"s}));
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "047",
                          "normalize_alphabet",
                          "[quick][presentation-helpers]") {
    Presentation p("axy"s);
    presentation::normalize_alphabet(p);
    REQUIRE(p.alphabet_v4().letters() == std::string({0, 1, 2}));
    Presentation q(word_type({0, 10, 12}));
    presentation::normalize_alphabet(q);
    REQUIRE(q.alphabet_v4().letters() == word_type({0, 1, 2}));
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "048",
                          "longest_subword_reducing_length issue",
                          "[quick][presentation-helpers]") {
    Presentation p("a"s);
    presentation::add_rule(p, "aaaaaaaaaaaaaaaaaaa"s, "a"s);
    REQUIRE(presentation::longest_subword_reducing_length(p) == "aaaaaa");
    presentation::replace_word_with_new_generator(p, "aaaaaa"s);
    REQUIRE(presentation::longest_subword_reducing_length(p) == "");
    REQUIRE(p.rules == std::vector({"bbba"s, "a"s, "b"s, "aaaaaa"s}));
    REQUIRE(presentation::length(p) == 12);
    p.rules = std::vector({"bba"s, "a"s, "b"s, "aaaaaaaa"s});
    REQUIRE(presentation::length(p) == 13);

    p.init("ab"s);
    presentation::add_rule(p, "baaaaaaaaaaaaaaaaaaa"s, "a"s);
    REQUIRE(presentation::longest_subword_reducing_length(p) == "aaaaaa");

    p.init("ab"s);
    p.rules.clear();
    presentation::add_rule(p, "aaaaaaaaaaaaaaaa"s, "a"s);
    presentation::add_rule(p, "bbbbbbbbbbbbbbbb"s, "b"s);
    presentation::add_rule(p, "abb"s, "baa"s);
    REQUIRE(presentation::length(p) == 40);
    auto w = presentation::longest_subword_reducing_length(p);
    REQUIRE(w == "bbbb");
    presentation::replace_word_with_new_generator(p, w);
    REQUIRE(presentation::length(p) == 33);
    REQUIRE(p.rules
            == std::vector({"aaaaaaaaaaaaaaaa"s,
                            "a"s,
                            "cccc"s,
                            "b"s,
                            "abb"s,
                            "baa"s,
                            "c"s,
                            "bbbb"s}));
    w = presentation::longest_subword_reducing_length(p);
    REQUIRE(w == "aaaa");
    presentation::replace_word_with_new_generator(p, w);
    REQUIRE(presentation::length(p) == 26);
    REQUIRE(p.rules
            == std::vector({"dddd"s,
                            "a"s,
                            "cccc"s,
                            "b"s,
                            "abb"s,
                            "baa"s,
                            "c"s,
                            "bbbb"s,
                            "d"s,
                            "aaaa"s}));
    w = presentation::longest_subword_reducing_length(p);
    REQUIRE(w == "");
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "049",
                                   "make_semigroup",
                                   "[quick][presentation-helpers]",
                                   word_type,
                                   std::string,
                                   StaticVector) {
    using W = TestType;
    Presentation<W> p;
    presentation::add_rule_no_checks(p, W({0, 0}), W({}));
    presentation::add_rule_no_checks(p, W({1, 1}), W({}));
    presentation::add_rule_no_checks(p, W({2, 2}), W({}));
    presentation::add_rule_no_checks(p, W({0, 1, 0, 1, 0, 1}), W({}));
    presentation::add_rule_no_checks(p, W({1, 2, 1, 0, 1, 2, 1, 0}), W({}));
    presentation::add_rule_no_checks(p, W({2, 0, 2, 1, 2, 0, 2, 1}), W({0, 3}));

    p.alphabet_from_rules();
    auto e = presentation::make_semigroup(p);
    REQUIRE(p.rules
            == std::vector<W>({{0, 0},
                               {e},
                               {1, 1},
                               {e},
                               {2, 2},
                               {e},
                               {0, 1, 0, 1, 0, 1},
                               {e},
                               {1, 2, 1, 0, 1, 2, 1, 0},
                               {e},
                               {2, 0, 2, 1, 2, 0, 2, 1},
                               {0, 3},
                               {0, e},
                               {0},
                               {e, 0},
                               {0},
                               {1, e},
                               {1},
                               {e, 1},
                               {1},
                               {2, e},
                               {2},
                               {e, 2},
                               {2},
                               {3, e},
                               {3},
                               {e, 3},
                               {3},
                               {e, e},
                               {e}}));
    REQUIRE(presentation::make_semigroup(p) == UNDEFINED);
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "050",
                          "greedy_reduce_length",
                          "[quick][presentation-helpers]") {
    Presentation p("ab"s);
    p.rules.clear();
    presentation::add_rule(p, "aaaaaaaaaaaaaaaa"s, "a"s);
    presentation::add_rule(p, "bbbbbbbbbbbbbbbb"s, "b"s);
    presentation::add_rule(p, "abb"s, "baa"s);
    REQUIRE(presentation::length(p) == 40);
    presentation::greedy_reduce_length(p);
    REQUIRE(presentation::length(p) == 26);
    REQUIRE(p.rules
            == std::vector({"dddd"s,
                            "a"s,
                            "cccc"s,
                            "b"s,
                            "abb"s,
                            "baa"s,
                            "c"s,
                            "bbbb"s,
                            "d"s,
                            "aaaa"s}));
    REQUIRE(presentation::longest_subword_reducing_length(p) == "");
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "051",
                          "greedy_reduce_length_and_number_of_gens",
                          "[quick][presentation-helpers]") {
    Presentation p1("ab"s);
    p1.rules.clear();
    presentation::add_rule(p1, "aaaaaa"s, "a"s);
    presentation::add_rule(p1, "bbbbbb"s, "b"s);
    presentation::add_rule(p1, "abb"s, "baa"s);
    Presentation<std::string> q1(p1);

    REQUIRE(presentation::length(p1) == 20);
    REQUIRE(p1.alphabet_v4().size() == 2);

    presentation::greedy_reduce_length_and_number_of_gens(p1);
    REQUIRE(presentation::length(p1) == 20);
    REQUIRE(p1.alphabet_v4().size() == 2);
    REQUIRE(presentation::longest_subword_reducing_length(p1) != "");

    presentation::greedy_reduce_length(q1);
    REQUIRE(presentation::length(q1) == 18);
    REQUIRE(q1.alphabet_v4().size() == 4);
    REQUIRE(presentation::longest_subword_reducing_length(q1) == "");
    REQUIRE(p1 != q1);

    Presentation p2("ab"s);
    presentation::add_rule(p2, "aaaaaaaaaaaaaaaa"s, "a"s);
    presentation::add_rule(p2, "bbbbbbbbbbbbbbbb"s, "b"s);
    presentation::add_rule(p2, "abb"s, "baa"s);
    Presentation<std::string> q2(p2);
    presentation::greedy_reduce_length(p2);
    presentation::greedy_reduce_length_and_number_of_gens(q2);
    REQUIRE(p2 == q2);
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "052",
                          "aaaaaaaab = aaaaaaaaab strong compression",
                          "[quick][presentation-helpers]") {
    Presentation p("ab"s);
    presentation::add_rule(p, "aaaaaaaab"s, "aaaaaaaaab"s);
    REQUIRE(presentation::strongly_compress(p));
    REQUIRE(p.rules
            == decltype(p.rules)({std::string({0}), std::string({1, 0})}));

    p.rules = {"adadnadnasnamdnamdna", "akdjskadjksajdaldja"};
    p.alphabet_from_rules();

    REQUIRE(presentation::strongly_compress(p));
    REQUIRE(presentation::reduce_to_2_generators(p));
    REQUIRE(!presentation::reduce_to_2_generators(p));
    REQUIRE(p.rules
            == decltype(p.rules)(
                {std::string(19, 0), std::string({1}) + std::string(17, 0)}));

    // Only works for 1-relation monoids at present
    p = Presentation("ab"s);
    presentation::add_rule(p, "aaaaaaaab"s, "aaaaaaaaab"s);
    presentation::add_rule(p, "aaaaaaaab"s, "aaaaaaaaab"s);
    REQUIRE(!presentation::strongly_compress(p));
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "053",
                          "case where strong compression doesn't "
                          "work",
                          "[quick][presentation-helpers]") {
    Presentation p("ab"s);
    presentation::add_rule(p, "abaaaabab"s, "abbabaaaab"s);
    REQUIRE(presentation::strongly_compress(p));
    REQUIRE(p.rules
            == decltype(p.rules)({std::string({0, 1, 2, 2, 3, 0, 4}),
                                  std::string({5, 6, 4, 0, 1, 2, 2, 3})}));

    auto q = p;
    REQUIRE(presentation::reduce_to_2_generators(q));
    REQUIRE(q.rules
            == decltype(q.rules)({std::string({0, 0, 0, 0, 0, 0, 0}),
                                  std::string({1, 0, 0, 0, 0, 0, 0, 0})}));

    q = p;
    REQUIRE(presentation::reduce_to_2_generators(q, 1));
    REQUIRE(q.rules
            == decltype(q.rules)({std::string({0, 1, 1, 1, 1, 0, 1}),
                                  std::string({1, 1, 1, 0, 1, 1, 1, 1})}));
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "054",
                          "proof that",
                          "[quick][presentation-helpers]") {
    Presentation p("ab"s);
    presentation::add_rule(p, "aabb"s, "aaabaaab"s);
    REQUIRE(presentation::strongly_compress(p));
    presentation::reverse(p);
    REQUIRE(p.rules
            == decltype(p.rules)(
                {std::string({2, 1, 0}), std::string({1, 0, 0, 3, 1, 0, 0})}));

    auto q = p;
    REQUIRE(presentation::reduce_to_2_generators(q));
    REQUIRE(q.rules
            == decltype(q.rules)(
                {std::string({0, 1, 0}), std::string({1, 0, 0, 0, 1, 0, 0})}));

    q = p;
    REQUIRE(presentation::reduce_to_2_generators(q, 1));
    REQUIRE(q.rules
            == decltype(q.rules)({std::string({0, 1, 1}), std::string(7, 1)}));

    // Wrong index
    REQUIRE_THROWS_AS(presentation::reduce_to_2_generators(q, 2),
                      LibsemigroupsException);
    q = p;
    presentation::add_rule(
        q, std::string({0, 0, 1, 1}), std::string({0, 0, 0, 1, 0, 0, 0, 1}));
    // not 1-relation
    REQUIRE(!presentation::reduce_to_2_generators(q, 1));

    q.rules = {std::string(5, 0), {0}};
    REQUIRE(!presentation::reduce_to_2_generators(q));

    q.rules = {std::string(5, 0), {}};
    REQUIRE(!presentation::reduce_to_2_generators(q));

    q.rules = {{0, 1, 2, 0, 2, 1, 0, 1, 0, 1}, {}};
    REQUIRE(!presentation::reduce_to_2_generators(q));
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "055",
                          "decompression",
                          "[quick][presentation-helpers]") {
    Presentation p("ab"s);
    p.rules = {"aabb", "aaabaab"};
    REQUIRE(presentation::strongly_compress(p));
    REQUIRE(p.rules
            == decltype(p.rules)(
                {std::string({0, 1, 2}), std::string({0, 0, 1, 3, 0, 1})}));
    REQUIRE(!presentation::reduce_to_2_generators(p));
    presentation::reverse(p);
    REQUIRE(presentation::reduce_to_2_generators(p));
    REQUIRE(p.rules
            == decltype(p.rules)(
                {std::string({0, 1, 0}), std::string({1, 0, 0, 1, 0, 0})}));
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "056",
                          "sort_rules bug",
                          "[quick][presentation-helpers]") {
    std::string prefix1 = "dabd", suffix1 = "cbb", prefix2 = "abbaba",
                suffix2 = "c";

    REQUIRE(!lenlex_cmp(chain(prefix1, suffix1), chain(prefix2, suffix2)));

    Presentation p("bacd"s);
    p.rules = {"baabbabaa",
               "abaaba",
               "abbaba",
               "c",
               "abb",
               "d",
               "daba",
               "c",
               "dabd",
               "cbb",
               "dbaca",
               "caba",
               "dbacc",
               "cabc",
               "dbacd",
               "cabd",
               "abaaba",
               "baca",
               "abaabc",
               "bacc",
               "abaabd",
               "bacd",
               "cbaaba",
               "ddaca",
               "cbaabc",
               "ddacc",
               "cbaabd",
               "ddacd",
               "cbbaba",
               "dabc",
               "dabcbb",
               "cbbabd",
               "bacaaba",
               "ababaca",
               "bacaabc",
               "ababacc",
               "bacaabd",
               "ababacd",
               "bacbaca",
               "abadaca",
               "bacbacc",
               "abadacc",
               "bacbacd",
               "abadacd",
               "dabcaba",
               "cbbbaca",
               "dabcabc",
               "cbbbacc",
               "dabcabd",
               "cbbbacd",
               "ddacaaba",
               "cbabaca",
               "ddacaabc",
               "cbabacc",
               "ddacaabd",
               "cbabacd",
               "ddacbaca",
               "cbadaca",
               "ddacbacc",
               "cbadacc",
               "ddacbacd",
               "cbadacd",
               "abababaca",
               "dacaaba",
               "abababacc",
               "dacaabc",
               "abababacd",
               "dacaabd",
               "ababadaca",
               "dacbaca",
               "ababadacc",
               "dacbacc",
               "ababadacd",
               "dacbacd",
               "daababaca",
               "ccaaba",
               "daababacc",
               "ccaabc",
               "daababacd",
               "ccaabd",
               "daabadaca",
               "ccbaca",
               "daabadacc",
               "ccbacc",
               "daabadacd",
               "ccbacd",
               "bacababaca",
               "abadacaaba",
               "bacababacc",
               "abadacaabc",
               "bacababacd",
               "abadacaabd",
               "bacabadaca",
               "abadacbaca",
               "bacabadacc",
               "abadacbacc",
               "bacabadacd",
               "abadacbacd",
               "dabcbabaca",
               "cbbdacaaba",
               "dabcbabacc",
               "cbbdacaabc",
               "dabcbabacd",
               "cbbdacaabd",
               "dabcbadaca",
               "cbbdacbaca",
               "dabcbadacc",
               "cbbdacbacc",
               "dabcbadacd",
               "cbbdacbacd",
               "abaaababaca",
               "bacacaaba",
               "abaaababacc",
               "bacacaabc",
               "abaaababacd",
               "bacacaabd",
               "abaaabadaca",
               "bacacbaca",
               "abaaabadacc",
               "bacacbacc",
               "abaaabadacd",
               "bacacbacd",
               "cbaaababaca",
               "ddacacaaba",
               "cbaaababacc",
               "ddacacaabc",
               "cbaaababacd",
               "ddacacaabd",
               "cbaaabadaca",
               "ddacacbaca",
               "cbaaabadacc",
               "ddacacbacc",
               "cbaaabadacd",
               "ddacacbacd",
               "cbbaababaca",
               "dabccaaba",
               "cbbaababacc",
               "dabccaabc",
               "cbbaababacd",
               "dabccaabd",
               "cbbaabadaca",
               "dabccbaca",
               "cbbaabadacc",
               "dabccbacc",
               "cbbaabadacd",
               "dabccbacd",
               "ddacababaca",
               "cbadacaaba",
               "ddacababacc",
               "cbadacaabc",
               "ddacababacd",
               "cbadacaabd",
               "ddacabadaca",
               "cbadacbaca",
               "ddacabadacc",
               "cbadacbacc",
               "ddacabadacd",
               "cbadacbacd",
               "ababadacbaca",
               "dacabadaca",
               "ababadacbacc",
               "dacabadacc",
               "ababadacbacd",
               "dacabadacd",
               "bacaaababaca",
               "ababacacaaba",
               "bacaaababacc",
               "ababacacaabc",
               "bacaaababacd",
               "ababacacaabd",
               "bacaaabadaca",
               "ababacacbaca",
               "bacaaabadacc",
               "ababacacbacc",
               "bacaaabadacd",
               "ababacacbacd",
               "daabadacbaca",
               "ccabadaca",
               "daabadacbacc",
               "ccabadacc",
               "daabadacbacd",
               "ccabadacd",
               "bacabadacbaca",
               "abadacabadaca",
               "bacabadacbacc",
               "abadacabadacc",
               "bacabadacbacd",
               "abadacabadacd",
               "dabcbadacaaba",
               "cbbdacababaca",
               "dabcbadacaabc",
               "cbbdacababacc",
               "dabcbadacaabd",
               "cbbdacababacd",
               "dabcbadacbaca",
               "cbbdacabadaca",
               "dabcbadacbacc",
               "cbbdacabadacc",
               "dabcbadacbacd",
               "cbbdacabadacd",
               "ddacaaababaca",
               "cbabacacaaba",
               "ddacaaababacc",
               "cbabacacaabc",
               "ddacaaababacd",
               "cbabacacaabd",
               "ddacaaabadaca",
               "cbabacacbaca",
               "ddacaaabadacc",
               "cbabacacbacc",
               "ddacaaabadacd",
               "cbabacacbacd",
               "abaaabadacbaca",
               "bacacabadaca",
               "abaaabadacbacc",
               "bacacabadacc",
               "abaaabadacbacd",
               "bacacabadacd",
               "cbaaabadacbaca",
               "ddacacabadaca",
               "cbaaabadacbacc",
               "ddacacabadacc",
               "cbaaabadacbacd",
               "ddacacabadacd",
               "cbbaabadacbaca",
               "dabccabadaca",
               "cbbaabadacbacc",
               "dabccabadacc",
               "cbbaabadacbacd",
               "dabccabadacd",
               "ddacabadacbaca",
               "cbadacabadaca",
               "ddacabadacbacc",
               "cbadacabadacc",
               "ddacabadacbacd",
               "cbadacabadacd",
               "bacaaabadacbaca",
               "ababacacabadaca",
               "bacaaabadacbacc",
               "ababacacabadacc",
               "bacaaabadacbacd",
               "ababacacabadacd",
               "dabcbabacacaaba",
               "cbbdacaaababaca",
               "dabcbabacacaabc",
               "cbbdacaaababacc",
               "dabcbabacacaabd",
               "cbbdacaaababacd",
               "dabcbabacacbaca",
               "cbbdacaaabadaca",
               "dabcbabacacbacc",
               "cbbdacaaabadacc",
               "dabcbabacacbacd",
               "cbbdacaaabadacd",
               "dabcbadacabadaca",
               "cbbdacabadacbaca",
               "dabcbadacabadacc",
               "cbbdacabadacbacc"};
    REQUIRE(p.rules.size() == 258);

    validate(p);
    presentation::sort_each_rule(p);
    presentation::sort_rules(p);
    REQUIRE(presentation::are_rules_sorted(p));
    REQUIRE(p.rules
            == std::vector({"abb"s,
                            "d"s,
                            "daba"s,
                            "c"s,
                            "abbaba"s,
                            "c"s,
                            "dabd"s,
                            "cbb"s,
                            "dbaca"s,
                            "caba"s,
                            "dbacc"s,
                            "cabc"s,
                            "dbacd"s,
                            "cabd"s,
                            "abaaba"s,
                            "baca"s,
                            "abaabc"s,
                            "bacc"s,
                            "abaabd"s,
                            "bacd"s,
                            "cbbaba"s,
                            "dabc"s,
                            "cbaaba"s,
                            "ddaca"s,
                            "cbaabc"s,
                            "ddacc"s,
                            "cbaabd"s,
                            "ddacd"s,
                            "dabcbb"s,
                            "cbbabd"s,
                            "bacaaba"s,
                            "ababaca"s,
                            "bacaabc"s,
                            "ababacc"s,
                            "bacaabd"s,
                            "ababacd"s,
                            "bacbaca"s,
                            "abadaca"s,
                            "bacbacc"s,
                            "abadacc"s,
                            "bacbacd"s,
                            "abadacd"s,
                            "dabcaba"s,
                            "cbbbaca"s,
                            "dabcabc"s,
                            "cbbbacc"s,
                            "dabcabd"s,
                            "cbbbacd"s,
                            "baabbabaa"s,
                            "abaaba"s,
                            "daababaca"s,
                            "ccaaba"s,
                            "daababacc"s,
                            "ccaabc"s,
                            "daababacd"s,
                            "ccaabd"s,
                            "daabadaca"s,
                            "ccbaca"s,
                            "daabadacc"s,
                            "ccbacc"s,
                            "daabadacd"s,
                            "ccbacd"s,
                            "ddacaaba"s,
                            "cbabaca"s,
                            "ddacaabc"s,
                            "cbabacc"s,
                            "ddacaabd"s,
                            "cbabacd"s,
                            "ddacbaca"s,
                            "cbadaca"s,
                            "ddacbacc"s,
                            "cbadacc"s,
                            "ddacbacd"s,
                            "cbadacd"s,
                            "abababaca"s,
                            "dacaaba"s,
                            "abababacc"s,
                            "dacaabc"s,
                            "abababacd"s,
                            "dacaabd"s,
                            "ababadaca"s,
                            "dacbaca"s,
                            "ababadacc"s,
                            "dacbacc"s,
                            "ababadacd"s,
                            "dacbacd"s,
                            "abaaababaca"s,
                            "bacacaaba"s,
                            "abaaababacc"s,
                            "bacacaabc"s,
                            "abaaababacd"s,
                            "bacacaabd"s,
                            "abaaabadaca"s,
                            "bacacbaca"s,
                            "abaaabadacc"s,
                            "bacacbacc"s,
                            "abaaabadacd"s,
                            "bacacbacd"s,
                            "bacababaca"s,
                            "abadacaaba"s,
                            "bacababacc"s,
                            "abadacaabc"s,
                            "bacababacd"s,
                            "abadacaabd"s,
                            "bacabadaca"s,
                            "abadacbaca"s,
                            "bacabadacc"s,
                            "abadacbacc"s,
                            "bacabadacd"s,
                            "abadacbacd"s,
                            "cbbaababaca"s,
                            "dabccaaba"s,
                            "cbbaababacc"s,
                            "dabccaabc"s,
                            "cbbaababacd"s,
                            "dabccaabd"s,
                            "cbbaabadaca"s,
                            "dabccbaca"s,
                            "cbbaabadacc"s,
                            "dabccbacc"s,
                            "cbbaabadacd"s,
                            "dabccbacd"s,
                            "dabcbabaca"s,
                            "cbbdacaaba"s,
                            "dabcbabacc"s,
                            "cbbdacaabc"s,
                            "dabcbabacd"s,
                            "cbbdacaabd"s,
                            "dabcbadaca"s,
                            "cbbdacbaca"s,
                            "dabcbadacc"s,
                            "cbbdacbacc"s,
                            "dabcbadacd"s,
                            "cbbdacbacd"s,
                            "cbaaababaca"s,
                            "ddacacaaba"s,
                            "cbaaababacc"s,
                            "ddacacaabc"s,
                            "cbaaababacd"s,
                            "ddacacaabd"s,
                            "cbaaabadaca"s,
                            "ddacacbaca"s,
                            "cbaaabadacc"s,
                            "ddacacbacc"s,
                            "cbaaabadacd"s,
                            "ddacacbacd"s,
                            "daabadacbaca"s,
                            "ccabadaca"s,
                            "daabadacbacc"s,
                            "ccabadacc"s,
                            "daabadacbacd"s,
                            "ccabadacd"s,
                            "ddacababaca"s,
                            "cbadacaaba"s,
                            "ddacababacc"s,
                            "cbadacaabc"s,
                            "ddacababacd"s,
                            "cbadacaabd"s,
                            "ddacabadaca"s,
                            "cbadacbaca"s,
                            "ddacabadacc"s,
                            "cbadacbacc"s,
                            "ddacabadacd"s,
                            "cbadacbacd"s,
                            "ababadacbaca"s,
                            "dacabadaca"s,
                            "ababadacbacc"s,
                            "dacabadacc"s,
                            "ababadacbacd"s,
                            "dacabadacd"s,
                            "bacaaababaca"s,
                            "ababacacaaba"s,
                            "bacaaababacc"s,
                            "ababacacaabc"s,
                            "bacaaababacd"s,
                            "ababacacaabd"s,
                            "bacaaabadaca"s,
                            "ababacacbaca"s,
                            "bacaaabadacc"s,
                            "ababacacbacc"s,
                            "bacaaabadacd"s,
                            "ababacacbacd"s,
                            "ddacaaababaca"s,
                            "cbabacacaaba"s,
                            "ddacaaababacc"s,
                            "cbabacacaabc"s,
                            "ddacaaababacd"s,
                            "cbabacacaabd"s,
                            "ddacaaabadaca"s,
                            "cbabacacbaca"s,
                            "ddacaaabadacc"s,
                            "cbabacacbacc"s,
                            "ddacaaabadacd"s,
                            "cbabacacbacd"s,
                            "abaaabadacbaca"s,
                            "bacacabadaca"s,
                            "abaaabadacbacc"s,
                            "bacacabadacc"s,
                            "abaaabadacbacd"s,
                            "bacacabadacd"s,
                            "bacabadacbaca"s,
                            "abadacabadaca"s,
                            "bacabadacbacc"s,
                            "abadacabadacc"s,
                            "bacabadacbacd"s,
                            "abadacabadacd"s,
                            "cbbaabadacbaca"s,
                            "dabccabadaca"s,
                            "cbbaabadacbacc"s,
                            "dabccabadacc"s,
                            "cbbaabadacbacd"s,
                            "dabccabadacd"s,
                            "dabcbadacaaba"s,
                            "cbbdacababaca"s,
                            "dabcbadacaabc"s,
                            "cbbdacababacc"s,
                            "dabcbadacaabd"s,
                            "cbbdacababacd"s,
                            "dabcbadacbaca"s,
                            "cbbdacabadaca"s,
                            "dabcbadacbacc"s,
                            "cbbdacabadacc"s,
                            "dabcbadacbacd"s,
                            "cbbdacabadacd"s,
                            "cbaaabadacbaca"s,
                            "ddacacabadaca"s,
                            "cbaaabadacbacc"s,
                            "ddacacabadacc"s,
                            "cbaaabadacbacd"s,
                            "ddacacabadacd"s,
                            "ddacabadacbaca"s,
                            "cbadacabadaca"s,
                            "ddacabadacbacc"s,
                            "cbadacabadacc"s,
                            "ddacabadacbacd"s,
                            "cbadacabadacd"s,
                            "bacaaabadacbaca"s,
                            "ababacacabadaca"s,
                            "bacaaabadacbacc"s,
                            "ababacacabadacc"s,
                            "bacaaabadacbacd"s,
                            "ababacacabadacd"s,
                            "dabcbabacacaaba"s,
                            "cbbdacaaababaca"s,
                            "dabcbabacacaabc"s,
                            "cbbdacaaababacc"s,
                            "dabcbabacacaabd"s,
                            "cbbdacaaababacd"s,
                            "dabcbabacacbaca"s,
                            "cbbdacaaabadaca"s,
                            "dabcbabacacbacc"s,
                            "cbbdacaaabadacc"s,
                            "dabcbabacacbacd"s,
                            "cbbdacaaabadacd"s,
                            "dabcbadacabadaca"s,
                            "cbbdacabadacbaca"s,
                            "dabcbadacabadacc"s,
                            "cbbdacabadacbacc"s}));

    std::vector<std::string> expected;
    for (auto it = p.rules.cbegin(); it < p.rules.cend(); it += 2) {
      expected.push_back(*it + *(it + 1));
    }
    std::vector<std::string> found = expected;
    std::sort(found.begin(), found.end(), LenLexCmp());
    REQUIRE(found == expected);
    for (size_t i = 0; i != found.size(); ++i) {
      REQUIRE(std::make_pair(found[i], i) == std::make_pair(expected[i], i));
    }
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "057",
                          "meaningful exception messages",
                          "[quick][presentation-helpers]") {
    using literals::operator""_w;
    {
      Presentation p(std::string({0, 1}));
      REQUIRE_EXCEPTION_MSG(
          presentation::add_inverse_rules(p, {0, 0}),
          "duplicate inverse, found (char with value) 0 in position 1, first "
          "occurrence in position 0");
      p.init(3);
      REQUIRE_EXCEPTION_MSG(
          presentation::add_inverse_rules(p, {'b', 'c', 'a'}),
          "invalid inverses, 'a' ^ -1 = 'b' but 'b' ^ -1 = 'c'");
      REQUIRE_EXCEPTION_MSG(
          presentation::add_inverse_rules(p, {'b', 'a', 'c'}, 'a'),
          "invalid inverses, the identity is 'a', but 'a' ^ -1 = 'b'");
      p.init("abc"s);
      REQUIRE_EXCEPTION_MSG(
          presentation::add_inverse_rules(p, "aab"s),
          "duplicate inverse, found 'a' in position 1, first occurrence in "
          "position 0");
      REQUIRE_EXCEPTION_MSG(
          presentation::add_inverse_rules(p, "bca"s),
          "invalid inverses, 'a' ^ -1 = 'b' but 'b' ^ -1 = 'c'");
    }

    // TODO(1): Uncomment if we re-add strings
    // over small ints, or delete.
    // {
    //   Presentation<std::basic_string<uint8_t>>
    //   p; p.init({97, 98});
    //   REQUIRE_EXCEPTION_MSG(
    //       p.alphabet_v4().throw_if_letter_not_in_init(99),
    //                         "invalid letter
    //                         99, valid
    //                         letters are [97,
    //                         98]");
    //   REQUIRE_EXCEPTION_MSG(
    //       p.alphabet_v4().throw_if_letter_not_in_init(147),
    //                         "invalid letter
    //                         147, valid
    //                         letters are [97,
    //                         98]");
    //   p.init({0, 1});
    //   REQUIRE_EXCEPTION_MSG(
    //       p.alphabet_v4().throw_if_letter_not_in_alphabet('c'),
    //                         "invalid letter
    //                         99, valid
    //                         letters are [0,
    //                         1]");
    //   REQUIRE_EXCEPTION_MSG(
    //       p.init(257), "expected a value
    //       in the range [0, 257), found
    //       257");
    //   REQUIRE_EXCEPTION_MSG(p.init({0,
    //   1, 0}),
    //                         "invalid
    //                         alphabet [0, 1,
    //                         0], duplicate
    //                         letter 0!");
    //   REQUIRE_EXCEPTION_MSG(p.init({0,
    //   1, 0}),
    //                         "invalid
    //                         alphabet [0, 1,
    //                         0], duplicate
    //                         letter 0!");
    //   REQUIRE_EXCEPTION_MSG(presentation::add_inverse_rules(p,
    //   {0, 0}),
    //                         "invalid
    //                         inverses, the
    //                         letter 0 is
    //                         duplicated!");
    //   p.init(3);
    //   REQUIRE_EXCEPTION_MSG(presentation::add_inverse_rules(p,
    //   {1, 2, 0}),
    //                         "invalid
    //                         inverses, 0 ^ -1
    //                         = 1 but 1 ^ -1 =
    //                         2");
    //   REQUIRE_EXCEPTION_MSG(
    //       presentation::add_inverse_rules(p,
    //       {1, 0, 2}, 0), "invalid inverses,
    //       the identity is 0, but 0 ^ -1 =
    //       1");
    //   p.init({0, 1, 2});
    //   REQUIRE_EXCEPTION_MSG(presentation::add_inverse_rules(p,
    //   {0, 0, 1}),
    //                         "invalid
    //                         inverses, the
    //                         letter 0 is
    //                         duplicated!");
    //   REQUIRE_EXCEPTION_MSG(presentation::add_inverse_rules(p,
    //   {1, 2, 0}),
    //                         "invalid
    //                         inverses, 0 ^ -1
    //                         = 1 but 1 ^ -1 =
    //                         2");
    // }

    {
      Presentation<std::vector<uint8_t>> p;
      p.init(2);
      p.contains_empty_word(true);
      REQUIRE_EXCEPTION_MSG(
          presentation::add_inverse_rules(p, {0, 0}),
          "duplicate inverse, found 0 in position 1, first occurrence in "
          "position 0");
      p.init(3);
      REQUIRE_EXCEPTION_MSG(presentation::add_inverse_rules(p, {1, 2, 0}),
                            "invalid inverses, 0 ^ -1 = 1 but 1 ^ -1 = 2");
    }
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "058",
                          "to_human_readble_repr",
                          "[quick][presentation-helpers]") {
    {
      Presentation<std::string> p;
      presentation::add_rule_no_checks(p, "abcb"s, "aa"s);
      p.alphabet_from_rules();
      presentation::add_identity_rules(p, 'a');
      REQUIRE(
          to_human_readable_repr(p)
          == "<semigroup presentation with 3 letters, 6 rules, and length 21>");
    }
    {
      Presentation<std::string> p;
      p.contains_empty_word(true);
      presentation::add_rule_no_checks(p, "abcb"s, "aa"s);
      p.alphabet_from_rules();
      presentation::add_identity_rules(p, 'a');
      REQUIRE(
          to_human_readable_repr(p)
          == "<monoid presentation with 3 letters, 6 rules, and length 21>");
    }
    {
      Presentation<std::string> p;
      REQUIRE(
          to_human_readable_repr(p)
          == "<semigroup presentation with 0 letters, 0 rules, and length 0>");
    }
    {
      Presentation p("a"s);
      REQUIRE(
          to_human_readable_repr(p)
          == "<semigroup presentation with 1 letter, 0 rules, and length 0>");
    }
    {
      Presentation p("a"s);
      presentation::add_rule_no_checks(p, "aa"s, "a"s);
      REQUIRE(
          to_human_readable_repr(p)
          == "<semigroup presentation with 1 letter, 1 rule, and length 3>");
    }
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "059",
                          "to_gap_string",
                          "[quick][presentation-helpers]") {
    Presentation<std::string> p;

    p.init(50);
    std::string var_name("my_var");
    REQUIRE_NOTHROW(presentation::to_gap_string(p, var_name));

    p.init();
    p.init("byr"s);
    presentation::add_rule(p, "byyb"s, "ybr"s);
    presentation::add_rule(p, "yb"s, "by"s);
    presentation::add_rule(p, "rby"s, "yb"s);

    REQUIRE(presentation::to_gap_string(p, var_name)
            == "F := FreeSemigroup(\"b\", \"y\", \"r\");\n"
               "AssignGeneratorVariables(F);;\n"
               "R := [\n"
               "       [b * y * y * b, y * b * r],\n"
               "       [y * b, b * y],\n"
               "       [r * b * y, y * b]\n"
               "     ];\n"
               "my_var := F / R;\n");

    p.contains_empty_word(true);
    presentation::add_rule(p, "ryb"s, ""s);
    REQUIRE(presentation::to_gap_string(p, var_name)
            == "F := FreeMonoid(\"b\", \"y\", \"r\");\n"
               "AssignGeneratorVariables(F);;\n"
               "R := [\n"
               "       [b * y * y * b, y * b * r],\n"
               "       [y * b, b * y],\n"
               "       [r * b * y, y * b],\n"
               "       [r * y * b, One(F)]\n"
               "     ];\n"
               "my_var := F / R;\n");
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "060",
                          "to_gap_string",
                          "[quick][presentation-helpers]") {
    Presentation<word_type> p(3);
    std::string             var_name("my_var");

    presentation::add_rule(p, 0101_w, 012_w);
    presentation::add_rule(p, 012_w, 0_w);
    presentation::add_rule(p, 120_w, 11_w);

    REQUIRE(presentation::to_gap_string(p)
            == "F := FreeSemigroup(\"s0\", \"s1\", \"s2\");\n"
               "AssignGeneratorVariables(F);;\n"
               "R := [\n"
               "       [s0 * s1 * s0 * s1, s0 * s1 * s2],\n"
               "       [s0 * s1 * s2, s0],\n"
               "       [s1 * s2 * s0, s1 * s1]\n"
               "     ];\n"
               "S := F / R;\n");

    p.contains_empty_word(true);
    REQUIRE(presentation::to_gap_string(p)
            == "F := FreeMonoid(\"m0\", \"m1\", \"m2\");\n"
               "AssignGeneratorVariables(F);;\n"
               "R := [\n"
               "       [m0 * m1 * m0 * m1, m0 * m1 * m2],\n"
               "       [m0 * m1 * m2, m0],\n"
               "       [m1 * m2 * m0, m1 * m1]\n"
               "     ];\n"
               "S := F / R;\n");
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "061",
                          "longest_subword_reducing_length #01",
                          "[quick][presentation-helpers]") {
    using literals::        operator""_w;
    Presentation<word_type> p(4);
    presentation::add_rule(p, 1212_w, 0_w);
    presentation::add_rule(p, 1213121312131213_w, 0_w);

    REQUIRE(presentation::longest_subword_reducing_length(p) == 1213_w);
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "062",
                          "longest_subword_reducing_length #02",
                          "[quick][presentation-helpers]") {
    Presentation p("ab"s);
    presentation::add_rule(p, "aaaaa"s, "bbb"s);
    presentation::add_rule(p, "ababa"s, "aaabaabaaabaa"s);
    REQUIRE(presentation::longest_subword_reducing_length(p) == "aba");
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "063",
                          "longest_subword_reducing_length #03",
                          "[quick][presentation-helpers]") {
    Presentation p("abc"s);
    p.contains_empty_word(true);
    presentation::add_rule(p, "aaaaa"s, "bbb"s);
    presentation::add_rule(p, "cba"s, "aaccaca"s);
    presentation::add_rule(p, "aba"s, ""s);
    REQUIRE(presentation::longest_subword_reducing_length(p) == "");
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "064",
                          "longest_subword_reducing_length #04",
                          "[quick][presentation-helpers]") {
    using literals::        operator""_w;
    Presentation<word_type> p(4);
    presentation::add_rule(p, 00_w, 10_w);
    presentation::add_rule(p, 01_w, 20_w);
    presentation::add_rule(p, 02_w, 30_w);
    presentation::add_rule(p, 03_w, 11_w);
    presentation::add_rule(p, 23_w, 222_w);
    presentation::add_rule(
        p, 12121212121212_w, 12131213121312131213121312131213_w);
    REQUIRE(presentation::longest_subword_reducing_length(p) == 12131213_w);
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "065",
                          "longest_subword_reducing_length #05",
                          "[quick][presentation-helpers]") {
    using literals::        operator""_w;
    Presentation<word_type> p(5);
    p.contains_empty_word(true);
    presentation::add_rule(p, 00_w, 10_w);
    presentation::add_rule(p, 01_w, 20_w);
    presentation::add_rule(p, 02_w, 30_w);
    presentation::add_rule(p, 03_w, 11_w);
    presentation::add_rule(p, 23_w, 222_w);
    presentation::add_rule(p, 12121212121212_w, 44444444_w);
    presentation::add_rule(p, 1213_w, {});

    REQUIRE(presentation::longest_subword_reducing_length(p) == 12_w);
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "066",
                          "longest_subword_reducing_length #06",
                          "[quick][presentation-helpers]") {
    using literals::        operator""_w;
    Presentation<word_type> p(6);
    p.contains_empty_word(true);
    presentation::add_rule(p, 00_w, 10_w);
    presentation::add_rule(p, 01_w, 20_w);
    presentation::add_rule(p, 02_w, 30_w);
    presentation::add_rule(p, 03_w, 11_w);
    presentation::add_rule(p, 23_w, 222_w);
    presentation::add_rule(p, 5555555_w, 44444444_w);
    presentation::add_rule(p, 513_w, 12_w);

    REQUIRE(presentation::longest_subword_reducing_length(p) == 4444_w);
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "067",
                          "longest_subword_reducing_length #07",
                          "[quick][presentation-helpers]") {
    Presentation p("abc"s);
    p.contains_empty_word(true);
    presentation::add_rule(p, "aaaaaaaaaaaaaa"s, "bbbbbbbbbbbbbb"s);
    presentation::add_rule(p, "cccccccccccccc"s, "aaaaba"s);
    presentation::add_rule(p, "bbb"s, "bbbbab"s);
    presentation::add_rule(p, "aaa"s, "aaaaca"s);
    presentation::add_rule(p, "ccc"s, "ccccac"s);
    presentation::add_rule(p, "aaa"s, "bbbbcb"s);
    presentation::add_rule(p, "ccc"s, "ccccbc"s);
    presentation::add_rule(p, "bbb"s, ""s);

    REQUIRE(presentation::longest_subword_reducing_length(p) == "ccc");
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "068",
                          "longest_subword_reducing_length #08",
                          "[quick][presentation-helpers]") {
    Presentation p("abcd"s);
    presentation::add_rule(p, "aaaaaaaaaaaaaa"s, "bbbbbbbbbbbbbb"s);
    presentation::add_rule(p, "ddddcc"s, "aaaaba"s);
    presentation::add_rule(p, "bbb"s, "bbbbab"s);
    presentation::add_rule(p, "aaa"s, "aaaaca"s);
    presentation::add_rule(p, "dcac"s, "aaa"s);
    presentation::add_rule(p, "bbbbcb"s, "dcbc"s);
    presentation::add_rule(p, "bbb"s, "ccc"s);

    REQUIRE(presentation::longest_subword_reducing_length(p) == "bbb");
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "069",
                          "longest_subword_reducing_length #09",
                          "[quick][presentation-helpers]") {
    Presentation p("ab"s);
    presentation::add_rule(p, "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"s, "bbb"s);
    presentation::add_rule(
        p, "ababa"s, "aaaaaaaaaaaaaaaabaaaabaaaaaaaaaaaaaaaabaaaa"s);

    REQUIRE(presentation::longest_subword_reducing_length(p) == "aaaa");
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "070",
                          "longest_subword_reducing_length #10",
                          "[quick][presentation-helpers]") {
    Presentation p("abcABC"s);
    p.contains_empty_word(true);
    presentation::add_rule(p, "aBCbac"s, "bACbaacA"s);
    presentation::add_rule(p, "accAABab"s, ""s);

    REQUIRE(presentation::longest_subword_reducing_length(p) == "");
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "071",
                          "greedy_reduce_length",
                          "[quick][presentation-helpers]") {
    // Want to go over the number 127, in case char's are signed, to check that
    // this works properly.
    Presentation<std::string> p(127);
    p.contains_empty_word(true);
    p.rules = {"aaaaaaaaaaaaaaaaaaaaaa", ""};

    presentation::greedy_reduce_length_and_number_of_gens(p);
    REQUIRE(p.alphabet_v4().size() == 128);

    p.init(128).contains_empty_word(true);
    p.rules = {"aaaaaaaaaaaaaaaaaaaaaa", ""};

    presentation::greedy_reduce_length_and_number_of_gens(p);
    REQUIRE(p.alphabet_v4().size() == 129);

    p.init(255).contains_empty_word(true);
    p.rules = {"aaaaaaaaaaaaaaaaaaaaaa", ""};
    presentation::greedy_reduce_length_and_number_of_gens(p);
    REQUIRE(p.alphabet_v4().size() == 256);

    p.init(256).contains_empty_word(true);
    p.rules = {"aaaaaaaaaaaaaaaaaaaaaa", ""};
    REQUIRE_THROWS_AS(presentation::greedy_reduce_length_and_number_of_gens(p),
                      LibsemigroupsException);
    REQUIRE(p.alphabet_v4().size() == 256);
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "072",
                                   "add_cyclic_conjugates",
                                   "[quick][presentation-helpers]",
                                   std::string,
                                   word_type,
                                   StaticVector) {
    using Word = TestType;

    Presentation p(Word({97, 98, 99}));
    p.contains_empty_word(true);

    presentation::add_cyclic_conjugates(p, {97, 98, 99});
    presentation::add_cyclic_conjugates(p, {97, 97, 97});

    // TODO(later) fix the duplicates here!
    REQUIRE(p.rules
            == std::vector<Word>({{97, 98, 99},
                                  {},
                                  {98, 99, 97},
                                  {},
                                  {99, 97, 98},
                                  {},
                                  {97, 98, 99},
                                  {},
                                  {97, 97, 97},
                                  {},
                                  {97, 97, 97},
                                  {},
                                  {97, 97, 97},
                                  {},
                                  {97, 97, 97},
                                  {}}));

    REQUIRE_THROWS_AS(presentation::add_cyclic_conjugates(p, {100, 101}),
                      LibsemigroupsException);
    p.contains_empty_word(false);
    REQUIRE_THROWS_AS(presentation::add_cyclic_conjugates(p, {99, 97, 99}),
                      LibsemigroupsException);
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "073",
                          "add_cyclic_conjugates(std::string)",
                          "[quick][presentation-helpers]") {
    Presentation p("abc"s);
    p.contains_empty_word(true);
    presentation::add_cyclic_conjugates(p, "bca"s);
    presentation::add_cyclic_conjugates(p, "abc"s);
    REQUIRE(p.rules
            == std::vector({"bca"s,
                            ""s,
                            "cab"s,
                            ""s,
                            "abc"s,
                            ""s,
                            "bca"s,
                            ""s,
                            "abc"s,
                            ""s,
                            "bca"s,
                            ""s,
                            "cab"s,
                            ""s,
                            "abc"s,
                            ""s}));
    REQUIRE_THROWS_AS(presentation::add_cyclic_conjugates(p, "de"s),
                      LibsemigroupsException);
    p.contains_empty_word(false);
    REQUIRE_THROWS_AS(presentation::add_cyclic_conjugates(p, "caca"s),
                      LibsemigroupsException);
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "074",
                          "to_report_string",
                          "[quick][presentation-helpers]") {
    Presentation<std::string> p;
    REQUIRE(presentation::to_report_string(p)
            == "|A| = 0, |R| = 0, |u| + |v| ∈ "
               "[0, 0], "
               "∑(|u| + |v|) = 0\n");
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "075",
                          "throw_if_bad_inverses 2 args",
                          "[quick][presentation-helpers]") {
    Presentation p("abc"s);
    REQUIRE_EXCEPTION_MSG(presentation::throw_if_bad_inverses(p, "adc"s),
                          "invalid letter 'd', valid letters are \"abc\"");
    REQUIRE_EXCEPTION_MSG(
        presentation::throw_if_bad_inverses(p, "bca"s),
        "invalid inverses, 'a' ^ -1 = 'b' but 'b' ^ -1 = 'c'");
    REQUIRE_EXCEPTION_MSG(
        presentation::throw_if_bad_inverses(p, "aac"s),
        "duplicate inverse, found 'a' in position 1, first occurrence in "
        "position 0");
    REQUIRE_EXCEPTION_MSG(presentation::throw_if_bad_inverses(p, "ac"s),
                          "invalid number of inverses, expected 3 but found 2");

    p.init("ab"s);
    REQUIRE_EXCEPTION_MSG(presentation::throw_if_bad_inverses(p, "xy"s),
                          "invalid letter 'x', valid letters are \"ab\"");
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "076",
                          "throw_if_bad_inverses 3 args",
                          "[quick][presentation-helpers]") {
    Presentation p("abc"s);
    REQUIRE_NOTHROW(presentation::throw_if_bad_inverses(p, "ab"s, "ab"s));
    REQUIRE_NOTHROW(presentation::throw_if_bad_inverses(p, "ab"s, "ba"s));
    REQUIRE_EXCEPTION_MSG(presentation::throw_if_bad_inverses(p, "bc"s, "ac"s),
                          "invalid letter 'a', valid letters are \"bc\"");
    REQUIRE_EXCEPTION_MSG(
        presentation::throw_if_bad_inverses(p, "aa"s, "bb"s),
        "invalid alphabet \"aa\", duplicate letter 'a' found in position 1, "
        "first occurrence in position 0");
    REQUIRE_EXCEPTION_MSG(
        presentation::throw_if_bad_inverses(p, "ab"s, "bb"s),
        "duplicate inverse, found 'b' in position 1, first occurrence in "
        "position 0");
    REQUIRE_EXCEPTION_MSG(presentation::throw_if_bad_inverses(p, "ab"s, "bac"s),
                          "invalid letter 'c', valid letters are \"ab\"");
    REQUIRE_EXCEPTION_MSG(presentation::throw_if_bad_inverses(p, "abc"s, "ba"s),
                          "invalid number of inverses, expected 3 but found 2");
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "077",
                          "is_rule (std::string)",
                          "[quick][presentation-helpers]") {
    Presentation p("abc"s);
    p.contains_empty_word(true);
    p.rules = {"aaa", "", "ba", "", "ba", "ab"};
    REQUIRE(presentation::is_rule(p, "ba"s, "ab"s));
    REQUIRE(!presentation::is_rule(p, "ba"s, "aa"s));
    REQUIRE(!presentation::is_rule(p, "ba"s, "aa"s));
    REQUIRE(presentation::is_rule(p, "aaa"s, ""s));
    REQUIRE(!presentation::is_rule(p, ""s, "ba"s));

    p.rules = {"aaa", "", "ba", "", "ba"};
    REQUIRE_THROWS_AS(presentation::is_rule(p, ""s, ""s),
                      LibsemigroupsException);
    REQUIRE(presentation::is_rule_no_checks(p, "ba"s, ""s));
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "078",
                          "find_rule (std::string)",
                          "[quick][presentation-helpers]") {
    Presentation p("abc"s);
    p.contains_empty_word(true);
    p.rules = {"aaa", "", "ba", "", "ba", "ab"};

    auto it = presentation::find_rule(p, "ba"s, "ab"s);
    REQUIRE(std::distance(p.rules.begin(), it) == 4);

    it = presentation::find_rule(p, "ba"s, "aa"s);
    REQUIRE(it == p.rules.end());

    it = presentation::find_rule(p, "aaa"s, ""s);
    REQUIRE(std::distance(p.rules.begin(), it) == 0);

    p.rules = {"aaa", "", "ba", "", "ba"};
    REQUIRE_THROWS_AS(presentation::find_rule(p, ""s, ""s),
                      LibsemigroupsException);
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "079",
                          "index_rule (std::string)",
                          "[quick][presentation-helpers]") {
    Presentation p("abc"s);
    p.contains_empty_word(true);
    p.rules = {"aaa", "", "ba", "", "ba", "ab"};

    REQUIRE(presentation::index_rule(p, "ba"s, "ab"s) == 4);
    REQUIRE(presentation::index_rule(p, "ba"s, "aa"s) == UNDEFINED);
    REQUIRE(presentation::index_rule(p, "aaa"s, ""s) == 0);
    REQUIRE(presentation::index_rule(p, ""s, "ba"s) == UNDEFINED);

    p.rules = {"aaa", "", "ba", "", "ba"};
    REQUIRE_THROWS_AS(presentation::index_rule(p, ""s, ""s),
                      LibsemigroupsException);
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "080",
                          "index_rule (word_type)",
                          "[quick][presentation-helpers]") {
    Presentation<word_type> p(3);
    p.contains_empty_word(true);
    p.rules = {000_w, ""_w, 10_w, ""_w, 10_w, 01_w};

    REQUIRE(presentation::index_rule(p, 10_w, 01_w) == 4);
    REQUIRE(presentation::index_rule(p, 10_w, 00_w) == UNDEFINED);
    REQUIRE(presentation::index_rule(p, 000_w, ""_w) == 0);
    REQUIRE(presentation::index_rule(p, ""_w, 10_w) == UNDEFINED);
    REQUIRE(presentation::index_rule(p, {}, {1, 0}) == UNDEFINED);
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "081",
                                   "commutator",
                                   "[quick][presentation-helpers]",
                                   std::string,
                                   word_type) {
    using W = TestType;
    Presentation<W> p;
    p.contains_empty_word(true);
    SECTION("alphabet specified, inverses specified") {
      // All empty
      REQUIRE(presentation::commutator(W{}, W{}, W{}, W{}) == W{});

      // At least one empty word
      REQUIRE(presentation::commutator(W{0}, W{}, W{0}, W{1}) == W{1, 0});
      REQUIRE(presentation::commutator(W{}, W{0}, W{0}, W{1}) == W{1, 0});
      REQUIRE(presentation::commutator(W{0, 1}, W{}, W{0, 1}, W{2, 3})
              == W{3, 2, 0, 1});
      REQUIRE(presentation::commutator(W{}, W{0, 1}, W{0, 1}, W{2, 3})
              == W{3, 2, 0, 1});
      REQUIRE(presentation::commutator(W{}, W{0, 1}, W{0, 1}, W{1, 0})
              == W{0, 1, 0, 1});
      REQUIRE(presentation::commutator(W{0, 1}, W{}, W{0, 1}, W{1, 0})
              == W{0, 1, 0, 1});

      // No empty words
      REQUIRE(presentation::commutator(
                  W{0, 1, 2}, W{1, 0, 1}, W{0, 1, 2}, W{3, 4, 5})
              == W{5, 4, 3, 4, 3, 4, 0, 1, 2, 1, 0, 1});
      REQUIRE(presentation::commutator(
                  W{0, 1, 2}, W{1, 0, 1}, W{0, 1, 2}, W{2, 1, 0})
              == W{0, 1, 2, 1, 2, 1, 0, 1, 2, 1, 0, 1});
    }

    SECTION("alphabet inferred, inverses specified") {
      REQUIRE(presentation::commutator(p, W{}, W{}, W{}) == W{});

      p.alphabet_v4().init(W({0, 1, 2}));
      REQUIRE(presentation::commutator(p, W{0, 1}, W{1}, W{1, 0, 2})
              == W{0, 1, 0, 0, 1, 1});
      REQUIRE(presentation::commutator(p, W{0, 1}, W{1}, W{0, 1, 2})
              == W{1, 0, 1, 0, 1, 1});
      REQUIRE(presentation::commutator(p, W{0, 1}, W{1}, W{0, 2, 1})
              == W{2, 0, 2, 0, 1, 1});
    }

    SECTION("alphabet inferred, inverses inferred") {
      REQUIRE(presentation::commutator(p, W{}, W{}) == W{});

      p.alphabet_v4().init(W({0, 1, 2}));
      presentation::add_rule(p, W({0, 2}), W({}));
      presentation::add_rule(p, W({2, 0}), W({}));
      REQUIRE(presentation::commutator(p, W{0, 0}, W{2})
              == W{2, 2, 0, 0, 0, 2});
      REQUIRE_THROWS_AS(presentation::commutator(p, W{0, 0}, W{1}),
                        LibsemigroupsException);
    }
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "082",
                          "commutator exceptions (string)",
                          "[quick][presentation-helpers]") {
    using W = std::string;
    SECTION("alphabet specified, inverses specified ") {
      REQUIRE_EXCEPTION_MSG(
          std::ignore = presentation::commutator(W{0}, W{}, W{}, W{}),
          "invalid letter (char with value) 0, there are no letters in the "
          "alphabet");
      REQUIRE_EXCEPTION_MSG(
          std::ignore = presentation::commutator(W{}, W{0}, W{}, W{}),
          "invalid letter (char with value) 0, there are no letters in the "
          "alphabet");
      REQUIRE_EXCEPTION_MSG(
          std::ignore = presentation::commutator(W{}, W{}, W{0}, W{}),
          "invalid number of inverses, expected 1 but found 0");
      REQUIRE_EXCEPTION_MSG(
          std::ignore = presentation::commutator(W{}, W{}, W{}, W{0}),
          "invalid number of inverses, expected 0 but found 1");
      REQUIRE_EXCEPTION_MSG(
          std::ignore = presentation::commutator(W{}, W{}, W{0, 0}, W{0, 1}),
          "duplicate letter in alphabet, found (char with value) 0 in position "
          "1, first occurrence in position 0");
      REQUIRE_EXCEPTION_MSG(
          std::ignore = presentation::commutator(W{}, W{}, W{0, 1}, W{0, 0}),
          "duplicate inverse, found (char with value) 0 in position 1, first "
          "occurrence in position 0");
      REQUIRE_EXCEPTION_MSG(
          std::ignore
          = presentation::commutator(W{}, W{}, W{0, 1, 2}, W{1, 2, 0}),
          "invalid inverses, (char with value) 0 ^ -1 = (char with value) 1 "
          "but (char with value) 1 ^ -1 = (char with value) 2");
    }
    SECTION("alphabet inferred, inverses specified") {
      Presentation<W> p;
      p.contains_empty_word(true);
      REQUIRE_EXCEPTION_MSG(
          std::ignore = presentation::commutator(p, W{0}, W{}, W{}),
          "invalid letter (char with value) 0, there are no letters in the "
          "alphabet");

      p.alphabet_v4().init(W({0}));
      REQUIRE_EXCEPTION_MSG(std::ignore
                            = presentation::commutator(p, W{1}, W{}, W{0}),
                            "invalid letter (char with value) 1, valid letters "
                            "are (char values) [0]");
      REQUIRE_EXCEPTION_MSG(std::ignore
                            = presentation::commutator(p, W{}, W{1}, W{0}),
                            "invalid letter (char with value) 1, valid letters "
                            "are (char values) [0]");
      REQUIRE_EXCEPTION_MSG(
          std::ignore = presentation::commutator(p, W{}, W{}, W{}),
          "invalid number of inverses, expected 1 but found 0");
      REQUIRE_EXCEPTION_MSG(std::ignore
                            = presentation::commutator(p, W{}, W{}, W{1}),
                            "invalid letter (char with value) 1, valid letters "
                            "are (char values) [0]");

      p.init(W({0, 1}));
      REQUIRE_EXCEPTION_MSG(
          std::ignore = presentation::commutator(p, W{}, W{}, W{0, 0}),
          "duplicate inverse, found (char with value) 0 in position 1, first "
          "occurrence in position 0");
      REQUIRE_EXCEPTION_MSG(std::ignore
                            = presentation::commutator(p, W{}, W{}, W{0, 2}),
                            "invalid letter (char with value) 2, valid letters "
                            "are (char values) [0, 1]");

      p.init(W({0, 1, 2}));
      REQUIRE_EXCEPTION_MSG(std::ignore
                            = presentation::commutator(p, W{}, W{}, W{1, 2, 0}),
                            "invalid inverses, (char with value) 0 ^ -1 = "
                            "(char with value) 1 but "
                            "(char with value) 1 ^ -1 = (char with value) 2");
    }
    SECTION("alphabet inferred, inverses inferred") {
      Presentation<W> p;
      p.contains_empty_word(true);
      REQUIRE_EXCEPTION_MSG(
          std::ignore = presentation::commutator(p, W{0}, W{}),
          "invalid letter (char with value) 0, there are no letters in the "
          "alphabet");

      p.alphabet_v4().init(W({0}));
      REQUIRE_EXCEPTION_MSG(std::ignore
                            = presentation::commutator(p, W{1}, W{}),
                            "invalid letter (char with value) 1, valid letters "
                            "are (char values) [0]");
      REQUIRE_EXCEPTION_MSG(std::ignore
                            = presentation::commutator(p, W{}, W{1}),
                            "invalid letter (char with value) 1, valid letters "
                            "are (char values) [0]");

      p.alphabet_v4().init(W({0, 1}));
      presentation::add_rule(p, W({0, 0}), W({}));
      presentation::add_rule(p, W({0, 1}), W({}));
      // TODO(1): Replace the following with a REQUIRE_EXCEPTION_MESSAGE. For
      // some reason, the string comparison fails. The output should be:
      // "the rules (char values) [0, 1] = "" (rule 1) and (char values) [0, 0]
      // = "" (rule 0) yield the conflicting values (char with value) 1 != (char
      // with value) 0 for the inverse of (char with value) 0, please use the 2-
      // or 3- argument version of this function to explicitly specify the
      // inverses"
      //
      // TODO(1): Better exception message here; the "2- or 3- argument
      // version of this function" refers to <try_detect_group_inverses>.
      REQUIRE_THROWS_AS(std::ignore = presentation::commutator(p, W{}, W{}),
                        LibsemigroupsException);
      p.init();
      p.contains_empty_word(true);
      p.alphabet_v4().init(W({0, 1, 2}));
      // 0 and 1 have inverses, but 2 does not
      presentation::add_rule(p, W({0, 1}), W({}));
      presentation::add_rule(p, W({1, 0}), W({}));

      using Catch::Matchers::EndsWith;
      using Catch::Matchers::MessageMatches;

      std::string const prefix = "invalid letter (char with value) 2, valid "
                                 "letters are (char values) ";

      REQUIRE_THROWS_MATCHES(std::ignore
                             = presentation::commutator(p, W{0, 1, 2}, W{1, 2}),
                             LibsemigroupsException,
                             MessageMatches(EndsWith(prefix + "[0, 1]")
                                            || EndsWith(prefix + "[1, 0]")));
    }
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "083",
                                   "add_commutator_rules",
                                   "[quick][presentation-helpers]",
                                   std::string,
                                   word_type) {
    using W = TestType;
    using L = typename Presentation<W>::native_letter_type;
    Presentation p(W({0, 1, 2, 3}));
    p.contains_empty_word(true);
    SECTION("alphabet + inverses provided") {
      presentation::add_commutator_rule(
          p, W({0}), W({1}), W({0, 1}), W({2, 3}));
      presentation::add_commutator_rule(
          p, W({2, 0}), W({1}), W({2, 1, 0}), W({0, 3, 2}), L(0));

      REQUIRE(p.rules
              == std::vector<W>({{2, 3, 0, 1}, {}, {2, 0, 3, 2, 0, 1}, {0}}));

      p.rules.clear();
      p.contains_empty_word(false);
      REQUIRE_EXCEPTION_MSG(
          presentation::add_commutator_rule(
              p, W({0}), W({1}), W({0, 1}), W({2, 3})),
          "the identity was not specified as an argument, so the empty word is "
          "used by default, but contains_empty_word() returns false!");
      REQUIRE(p.rules.empty());
    }
    SECTION("alphabet inferred + inverses provided") {
      presentation::add_commutator_rule(p, W({0}), W({1}), W({2, 3, 0, 1}));
      presentation::add_commutator_rule(
          p, W({2, 0}), W({1}), W({2, 3, 0, 1}), L(0));

      REQUIRE(p.rules
              == std::vector<W>({{2, 3, 0, 1}, {}, {2, 0, 3, 2, 0, 1}, {0}}));

      p.rules.clear();
      p.contains_empty_word(false);
      REQUIRE_EXCEPTION_MSG(
          presentation::add_commutator_rule(p, W({0}), W({1}), W({2, 3, 0, 1})),
          "the identity was not specified as an argument, so the empty word is "
          "used by default, but contains_empty_word() returns false!");
      REQUIRE(p.rules.empty());
    }
    SECTION("alphabet + inverses inferred") {
      presentation::add_rule(p, W({0, 2}), W({}));
      presentation::add_rule(p, W({2, 0}), W({}));
      presentation::add_commutator_rule(p, W({2, 0}), W({0}));
      presentation::add_commutator_rule(p, W({2, 0}), W({0}), L(0));
      REQUIRE_THROWS_AS(presentation::add_commutator_rule(p, W({3}), W({0})),
                        LibsemigroupsException);
      REQUIRE(p.rules
              == std::vector<W>({{0, 2},
                                 {},
                                 {2, 0},
                                 {},
                                 {2, 0, 2, 2, 0, 0},
                                 {},
                                 {2, 0, 2, 2, 0, 0},
                                 {0}}));
      p.rules.clear();
      p.contains_empty_word(false);

      REQUIRE_EXCEPTION_MSG(
          presentation::add_commutator_rule(p, W({2, 0}), W({0})),
          "the identity was not specified as an argument, so the empty word is "
          "used by default, but contains_empty_word() returns false!");
      REQUIRE(p.rules.empty());
    }
    SECTION("empty commutator with an explicit identity") {
      auto const& alphabet = p.alphabet_v4().letters();
      W const     inverses = {1, 0, 2, 3};
      L const     id       = 3;
      auto const  message
          = "the 2nd and 3rd arguments must not both be "
            "empty, since contains_empty_word() returns false "
            "the added commutator would have empty left-hand side";

      p.contains_empty_word(false);
      presentation::add_commutator_rule(p, W{}, W{0}, alphabet, inverses, id);
      presentation::add_commutator_rule(p, W{1}, W{}, inverses, id);
      auto const original = p.rules;
      REQUIRE(original == std::vector<W>({{1, 0}, {3}, {0, 1}, {3}}));

      REQUIRE_EXCEPTION_MSG(presentation::add_commutator_rule(
                                p, W{}, W{}, alphabet, inverses, id),
                            message);
      REQUIRE_EXCEPTION_MSG(
          presentation::add_commutator_rule(p, W{}, W{}, inverses, id),
          message);
      REQUIRE_EXCEPTION_MSG(presentation::add_commutator_rule(p, W{}, W{}, id),
                            message);
      REQUIRE(p.rules == original);

      p.contains_empty_word(true);
      presentation::add_commutator_rule(p, W{}, W{}, id);
      REQUIRE(p.rules == std::vector<W>({{1, 0}, {3}, {0, 1}, {3}, {}, {3}}));
    }
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "084",
                          "empty letter + inverses intersection",
                          "[quick][presentation-helpers]") {
    Presentation p("abxy"s);
    p.contains_empty_word(true);
    REQUIRE_EXCEPTION_MSG(
        presentation::add_commutator_rule(p, "y"s, "x"s, "ab"s, "xy"s),
        "invalid letter 'y', valid letters are \"ab\"");
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "085",
                          "add_commutator_rule exceptions (string)",
                          "[quick][presentation-helpers]") {
    using W = std::string;
    Presentation<W> p;
    SECTION("alphabet specified, inverses specified ") {
      REQUIRE_THROWS_AS(
          presentation::add_commutator_rule(p, W{0}, W{}, W{}, W{}),
          LibsemigroupsException);
      p.contains_empty_word(true);
      p.alphabet_v4().init(W({0}));
      // The words are not over the provided alphabet
      REQUIRE_EXCEPTION_MSG(
          presentation::add_commutator_rule(p, W{0}, W{}, W{}, W{}),
          "invalid letter (char with value) 0, there are no letters in the "
          "alphabet");
      REQUIRE_EXCEPTION_MSG(
          presentation::add_commutator_rule(p, W{}, W{0}, W{}, W{}),
          "invalid letter (char with value) 0, there are no letters in the "
          "alphabet");

      // The words are not over the presentation's alphabet
      REQUIRE_EXCEPTION_MSG(
          presentation::add_commutator_rule(p, W{1}, W{}, W{0}, W{0}),
          "invalid letter (char with value) 1, valid letters are (char values) "
          "[0]");
      REQUIRE_EXCEPTION_MSG(
          presentation::add_commutator_rule(p, W{}, W{1}, W{0}, W{0}),
          "invalid letter (char with value) 1, valid letters are (char values) "
          "[0]");

      // The provided alphabet and inverses are not over the presentation's
      // alphabet
      REQUIRE_EXCEPTION_MSG(
          presentation::add_commutator_rule(p, W{}, W{}, W{1}, W{}),
          "invalid letter (char with value) 1, valid letters are (char values) "
          "[0]");
      REQUIRE_EXCEPTION_MSG(
          presentation::add_commutator_rule(p, W{}, W{}, W{}, W{1}),
          "invalid letter (char with value) 1, valid letters are (char values) "
          "[0]");

      // Alphabet and inverses contain duplicates
      p.init(W({0, 1}));
      REQUIRE_EXCEPTION_MSG(
          presentation::add_commutator_rule(p, W{}, W{}, W{0, 0}, W{0, 1}),
          "duplicate letter in alphabet, found (char with value) 0 in position "
          "1, first occurrence in position 0");
      REQUIRE_EXCEPTION_MSG(
          presentation::add_commutator_rule(p, W{}, W{}, W{0, 1}, W{0, 0}),
          "duplicate inverse, found (char with value) 0 in position 1, first "
          "occurrence in position 0");

      // The inverses are not valid
      p.init(W({0, 1, 2}));
      REQUIRE_EXCEPTION_MSG(
          presentation::add_commutator_rule(
              p, W{}, W{}, W{0, 1, 2}, W{1, 2, 0}),
          "invalid inverses, (char with value) 0 ^ -1 = (char with value) 1 "
          "but (char with value) 1 ^ -1 = (char with value) 2");

      // The id is not in the presentation's alphabet
      REQUIRE_EXCEPTION_MSG(presentation::add_commutator_rule(
                                p, W{0}, W{0}, W{0, 1, 2}, W{2, 1, 0}, char{4}),
                            "invalid letter (char with value) 4, valid letters "
                            "are (char values) [0, ..., 2]");
    }

    SECTION("alphabet inferred, inverses specified") {
      p.contains_empty_word(true);
      REQUIRE_EXCEPTION_MSG(
          presentation::add_commutator_rule(p, W{0}, W{}, W{}),
          "invalid letter (char with value) 0, there are no letters in the "
          "alphabet");
      p.alphabet_v4().init(W({0}));
      // The words are not over the presentation's alphabet
      REQUIRE_EXCEPTION_MSG(
          presentation::add_commutator_rule(p, W{1}, W{}, W{0}),
          "invalid letter (char with value) 1, valid letters are (char values) "
          "[0]");
      REQUIRE_EXCEPTION_MSG(
          presentation::add_commutator_rule(p, W{}, W{1}, W{0}),
          "invalid letter (char with value) 1, valid letters are (char values) "
          "[0]");

      // The provided inverses are not over the presentation's alphabet
      REQUIRE_EXCEPTION_MSG(
          presentation::add_commutator_rule(p, W{}, W{}, W{1}),
          "invalid letter (char with value) 1, valid letters are (char values) "
          "[0]");

      // Inverses contain duplicates
      p.alphabet_v4().init(W({0, 1}));
      REQUIRE_EXCEPTION_MSG(
          presentation::add_commutator_rule(p, W{}, W{}, W{0, 0}),
          "duplicate inverse, found (char with value) 0 in position 1, first "
          "occurrence in position 0");

      // The inverses are not valid
      p.alphabet_v4().init(W({0, 1, 2}));
      REQUIRE_EXCEPTION_MSG(
          presentation::add_commutator_rule(p, W{}, W{}, W{1, 2, 0}),
          "invalid inverses, (char with value) 0 ^ -1 = (char with value) 1 "
          "but (char with value) 1 ^ -1 = (char with value) 2");

      // The id is not in the presentation's alphabet
      REQUIRE_EXCEPTION_MSG(
          presentation::add_commutator_rule(p, W{}, W{}, W{2, 1, 0}, char{4}),
          "invalid letter (char with value) 4, valid letters are (char values) "
          "[0, ..., 2]");
    }
    SECTION("alphabet inferred, inverses inferred") {
      p.contains_empty_word(true);
      REQUIRE_EXCEPTION_MSG(
          presentation::add_commutator_rule(p, W{0}, W{}),
          "invalid letter (char with value) 0, there are no letters in the "
          "alphabet");

      p.alphabet_v4().init(W({0}));
      // The words are not over the presentation's alphabet
      REQUIRE_EXCEPTION_MSG(presentation::add_commutator_rule(p, W{1}, W{}),
                            "invalid letter (char with value) 1, valid letters "
                            "are (char values) [0]");
      REQUIRE_EXCEPTION_MSG(presentation::add_commutator_rule(p, W{}, W{1}),
                            "invalid letter (char with value) 1, valid letters "
                            "are (char values) [0]");

      p.alphabet_v4().init(W({0, 1}));
      presentation::add_rule(p, W({0, 0}), W({}));
      presentation::add_rule(p, W({0, 1}), W({}));
      // TODO(1): Replace the following with a REQUIRE_EXCEPTION_MESSAGE. For
      // some reason, the string comparison fails. The output should be:
      // "the rules (char values) [0, 1] = "" (rule 1) and (char values) [0, 0]
      // = "" (rule 0) yield the conflicting values (char with value) 1 != (char
      // with value) 0 for the inverse of (char with value) 0, please use the 2-
      // or 3- argument version of this function to explicitly specify the
      // inverses"
      //
      // TODO(1): Better exception message here; the "2- or 3- argument
      // version of this function" refers to <try_detect_group_inverses>.
      REQUIRE_THROWS_AS(presentation::add_commutator_rule(p, W{}, W{}),
                        LibsemigroupsException);
      p.init();
      p.contains_empty_word(true);
      p.alphabet_v4().init(W({0, 1, 2}));
      // 0 and 1 have inverses, but 2 does not
      presentation::add_rule(p, W({0, 1}), W({}));
      presentation::add_rule(p, W({1, 0}), W({}));
      // The words are not over the subset of the presentation's alphabet that
      // has inverses
      using Catch::Matchers::EndsWith;
      using Catch::Matchers::MessageMatches;

      std::string const prefix = "invalid letter (char with value) 2, valid "
                                 "letters are (char values) ";

      REQUIRE_THROWS_MATCHES(
          presentation::add_commutator_rule(p, W{0, 1, 2}, W{1, 2}),
          LibsemigroupsException,
          MessageMatches(EndsWith(prefix + "[0, 1]")
                         || EndsWith(prefix + "[1, 0]")));

      // The id is not in the presentation's alphabet
      REQUIRE_EXCEPTION_MSG(
          presentation::add_commutator_rule(p, W{}, W{}, char{3}),
          "invalid letter (char with value) 3, valid letters are (char values) "
          "[0, ..., 2]");
    }
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "086",
                          "to_ace_string",
                          "[quick][presentation-helpers]") {
    Presentation p("abc"s);
    p.contains_empty_word(true);
    presentation::add_rule_no_checks(p, "aBCbac"s, ""s);
    presentation::add_rule_no_checks(p, "bACbaacA"s, ""s);
    presentation::add_rule_no_checks(p, "accAABab"s, ""s);
    REQUIRE(presentation::to_ace_string(p) == R"xxx(Group: a, b, c;
wo: 4g; # workspace size, adjust as necessary
Rel: aBCbac, bACbaacA, accAABab;
Mess: 100000; # message frequency, adjust as necessary
End;)xxx");
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "087",
                          "Higman-Sims to_ace_string",
                          "[quick][presentation-helpers]") {
    Presentation p("ab"s);
    p.contains_empty_word(true);
    using literals::operator""_p;

    presentation::add_rule_no_checks(p, "a^2"_p, ""s);
    presentation::add_rule_no_checks(p, "b^5"_p, ""s);
    presentation::add_rule_no_checks(p, "(ab)^11"_p, ""s);
    presentation::add_rule_no_checks(p, "(ab^2)^10"_p, ""s);
    presentation::add_rule_no_checks(p, "(a,b)^5"_p, ""s);
    presentation::add_rule_no_checks(p, "(a,b^2)^6"_p, ""s);
    presentation::add_rule_no_checks(p, "(a,bab)^3"_p, ""s);
    presentation::add_rule_no_checks(
        p, "ababab^2aBaB^2aBab^2abab(aB^2)^4"_p, ""s);
    presentation::add_rule_no_checks(
        p, "ab(ab^2(aB^2)^2)^2ab^2abab^2(aBab^2)^2"_p, ""s);
    presentation::add_rule_no_checks(
        p, "abab(ab^2)^2ab(aB)^2ab(ab^2)^2ababaB^2aBaB^2"_p, ""s);
    presentation::add_rule_no_checks(p, "(ababab^2aBaB^2ababaB)^2"_p, ""s);
    presentation::add_rule_no_checks(
        p, "(ababab^2)^2ababaBabab(ab^2)^3ababaB"_p, ""s);
    presentation::add_rule_no_checks(
        p, "ab(abab^2)^3ababab^2aBabaB^2abaBab^2"_p, ""s);

    REQUIRE(presentation::to_ace_string(p) == R"xxx(Group: a, b;
wo: 4g; # workspace size, adjust as necessary
Rel: aa, bbbbb, ababababababababababab, abbabbabbabbabbabbabbabbabbabb, ABabABabABabABabABab, ABBabbABBabbABBabbABBabbABBabbABBabb, ABABababABABababABABabab, abababbaBaBBaBabbababaBBaBBaBBaBB, ababbaBBaBBabbaBBaBBabbababbaBabbaBabb, abababbabbabaBaBababbabbababaBBaBaBB, abababbaBaBBababaBabababbaBaBBababaB, abababbabababbababaBabababbabbabbababaB, abababbababbababbabababbaBabaBBabaBabb;
Mess: 100000; # message frequency, adjust as necessary
End;)xxx");
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "088",
                          "Mathieu M11 to_ace_string",
                          "[quick][presentation-helpers]") {
    Presentation p("ab"s);
    p.contains_empty_word(true);
    using literals::operator""_p;

    presentation::add_rule_no_checks(p, "a^2"_p, ""s);
    presentation::add_rule_no_checks(p, "b^4"_p, ""s);
    presentation::add_rule_no_checks(p, "(ab)^11"_p, ""s);
    presentation::add_rule_no_checks(p, "(ab^2)^6"_p, ""s);
    presentation::add_rule_no_checks(p, "ababaBabab^2aBabaBaB"_p, ""s);

    REQUIRE(presentation::to_ace_string(p) == R"xxx(Group: a, b;
wo: 4g; # workspace size, adjust as necessary
Rel: aa, bbbb, ababababababababababab, abbabbabbabbabbabb, ababaBababbaBabaBaB;
Mess: 100000; # message frequency, adjust as necessary
End;)xxx");
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "089",
                          "to_ace_string exceptions",
                          "[quick][presentation-helpers]") {
    Presentation p("abAB"s);
    REQUIRE_EXCEPTION_MSG(std::ignore = presentation::to_ace_string(p),
                          "expected alphabet to consist only of lowercase "
                          "letters, found \"abAB\"!");

    p.init("ab"s);
    p.rules = {"aa", "a", "b"};
    REQUIRE_EXCEPTION_MSG(
        std::ignore = presentation::to_ace_string(p),
        "expected even number of words in \"rules\", found 3");
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "090",
                          "to_ace_string word_type",
                          "[quick][presentation-helpers]") {
    Presentation<word_type> p(2);
    p.contains_empty_word(true);

    presentation::add_rule(p, "00"_w, ""_w);
    presentation::add_rule(p, "111"_w, ""_w);
    presentation::add_rule(p, "0101"_w, ""_w);
    REQUIRE(presentation::to_ace_string(p) == R"xxx(Group: a, b;
wo: 4g; # workspace size, adjust as necessary
Rel: aa, bbb, abab;
Mess: 100000; # message frequency, adjust as necessary
End;)xxx");
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "091",
                          "remove_trivial_rules perf",
                          "[quick][presentation-helpers]") {
    Presentation p("ab"s);
    p.contains_empty_word(true);
    std::vector rules(50'000, ""s);
    p.rules = rules;
    presentation::add_rule(p, "aaa"s, ""s);
    p.rules.insert(p.rules.end(), rules.begin(), rules.end());
    presentation::add_rule(p, "bbbbb"s, ""s);
    p.rules.insert(p.rules.end(), rules.begin(), rules.end());
    presentation::add_rule(p, "abababababa"s, "ababab"s);
    p.rules.insert(p.rules.end(), rules.begin(), rules.end());

    presentation::remove_trivial_rules(p);
    REQUIRE(p.rules
            == std::vector(
                {"aaa"s, ""s, "bbbbb"s, ""s, "abababababa"s, "ababab"s}));
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "092",
                          "replace_subword perf",
                          "[quick][presentation-helpers][no-valgrind]") {
    Presentation p("ab"s);
    p.contains_empty_word(true);
    p.rules = random_strings("ab"s, 2'000'000, 8, 9) | rx::to_vector();

    REQUIRE(p.rules.size() == 2'000'000);

    presentation::replace_subword(p, "a"s, "b"s);
    auto rule = p.rules[393450];
    REQUIRE(rule.size() == 8);
    REQUIRE(std::all_of(
        rule.begin(), rule.end(), [](auto letter) { return letter == 'b'; }));
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "093",
                          "try_detect_group_inverses requires both products",
                          "[quick][presentation-helpers]") {
    Presentation p(01_w);
    p.contains_empty_word(true);
    presentation::add_rule(p, 01_w, word_type{});

    auto [letters, inverses] = presentation::try_detect_group_inverses(p);
    REQUIRE(letters.empty());
    REQUIRE(inverses.empty());

    presentation::add_rule(p, 10_w, word_type{});
    std::tie(letters, inverses) = presentation::try_detect_group_inverses(p);
    // letters is constructed by traversing a std::unordered_map so the order is
    // not guaranteed
    REQUIRE((letters == 01_w || letters == 10_w));
    REQUIRE(inverses == word_type({letters[1], letters[0]}));
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "094",
                          "strong_compress bug",
                          "[quick][presentation-helpers]") {
    Presentation p("abd"s);  // codespell:ignore
    p.rules = {"ada", "aba"};

    REQUIRE(presentation::strongly_compress(p));
    REQUIRE(p.rules == std::vector({std::string({0, 1}), std::string({2, 3})}));
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "095",
                          "strongly_compress at the uint8_t letter limit",
                          "[quick][presentation-helpers]") {
    using Word = std::vector<uint8_t>;

    // The left side has 255 distinct adjacent pairs: (0, 1), ..., (254, 0).
    Word lhs(255);
    std::iota(lhs.begin(), lhs.end(), 0);
    lhs.push_back(0);

    Presentation<Word> p;
    p.rules = {std::move(lhs), {0, 0, 0}};
    p.alphabet_from_rules();

    SECTION("the 256th pair can be used twice") {
      REQUIRE(presentation::strongly_compress(p));
      REQUIRE(p.alphabet_v4().size() == 256);
      REQUIRE(p.rules[1] == Word({255, 255}));
    }

    SECTION("the 257th pair on the right leaves the presentation unchanged") {
      // (0, 0) takes the last available ID, then (0, 254) needs one more.
      p.rules[1]          = {0, 0, 254, 0};
      auto const original = p;
      REQUIRE_THROWS_AS(std::ignore = presentation::strongly_compress(p),
                        LibsemigroupsException);
      REQUIRE(p == original);
      REQUIRE(p.contains_empty_word() == original.contains_empty_word());
    }
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "096",
                          "replace_word_with_new_generator x1",
                          "[quick][presentation-helpers]") {
    Presentation p("ab"s);
    presentation::add_rule(p, "ba"s, "abaaabaa"s);
    // Check that using one of the rules doesn't mess up the presentation
    presentation::replace_word_with_new_generator(p, p.rules[0]);
    REQUIRE(p.rules == std::vector({"c"s, "acaaca"s, "c"s, "ba"s}));
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "097",
                                   "replace_word_with_new_generator x2",
                                   "[quick][presentation-helpers]",
                                   std::vector<uint8_t>,
                                   std::string) {
    using Letter = typename TestType::value_type;

    size_t max_alphabet = std::numeric_limits<Letter>::max()
                          - std::numeric_limits<Letter>::min() + 1;

    Presentation<TestType> p;
    p.init(max_alphabet - 1);
    p.rules = {{0, 1}, {0}};

    REQUIRE_NOTHROW(
        presentation::replace_word_with_new_generator(p, TestType({0})));
    REQUIRE(p.alphabet_v4().size() == max_alphabet);
    REQUIRE_EXCEPTION_MSG(
        presentation::replace_word_with_new_generator(p, {1}),
        "there are currently 256 letters in the alphabet, adding 1 new letter "
        "would exceed the max_size() (== 256) of the alphabet");
    REQUIRE_EXCEPTION_MSG(
        presentation::replace_word_with_new_generator(p, TestType({})),
        "the arguments must not describe the empty word");
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "098",
                          "make_semigroup when there are too many letters",
                          "[quick][presentation-helpers]") {
    Presentation<StaticVector> p;
    p.init(StaticVector::max_size());
    p.contains_empty_word(true);

    REQUIRE_EXCEPTION_MSG(
        std::ignore = presentation::make_semigroup(p),
        "there are currently 64 letters in the alphabet, adding 1 new letter "
        "would exceed the max_size() (== 64) of the alphabet");
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "099",
                          "to-func when narrowing and too many letters",
                          "[quick][presentation-helpers]") {
    Presentation<std::vector<uint16_t>> p;
    p.init(257);

    REQUIRE_EXCEPTION_MSG(
        std::ignore = v4::to<Presentation<std::vector<uint8_t>>>(p),
        "the size of the alphabet of the argument is too large for the Result "
        "type, expected a value in the range [0, 256), but found 257");
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "100",
                          "strongly_compress when too many letters",
                          "[quick][presentation-helpers]") {
    Presentation<detail::StaticVector1<uint16_t, 4>> p(3);
    p.rules = {{0, 1, 2, 0}, {0, 2, 1, 0}};

    REQUIRE_EXCEPTION_MSG(
        std::ignore = presentation::strongly_compress(p),
        "there are currently 3 letters in the alphabet, "
        "strong compression would add at least 2 new letters "
        "which would exceed the max_size() (== 4) of the alphabet");
  }

  LIBSEMIGROUPS_TEST_CASE(
      "Presentation",
      "101",
      "replace_word_with_new_generator rejects an unknown letter",
      "[quick][presentation-helpers]") {
    Presentation p("ab"s);
    p.contains_empty_word(true);
    presentation::add_rule(p, "ab"s, ""s);
    auto const original = p;

    // 'c' would be the next generator added to this alphabet.
    REQUIRE_EXCEPTION_MSG(
        presentation::replace_word_with_new_generator(p, "ac"s),
        "invalid letter 'c', valid letters are \"ab\"");
    REQUIRE(p == original);
    REQUIRE(p.contains_empty_word() == original.contains_empty_word());
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "102",
                          "add_inverse_rules exceptions",
                          "[quick][presentation-helpers]") {
    Presentation p("aAe"s);
    auto const   inverses = "Aae"s;

    SECTION("invalid inverse or identity") {
      REQUIRE_EXCEPTION_MSG(presentation::add_inverse_rules(p, "Axe"s, 'e'),
                            "invalid letter 'x', valid letters are \"aAe\"");
      REQUIRE_EXCEPTION_MSG(presentation::add_inverse_rules(p, inverses, 'x'),
                            "invalid letter 'x', valid letters are \"aAe\"");
      REQUIRE_EXCEPTION_MSG(
          presentation::add_inverse_rules(p, inverses),
          "when no identity element is specified the presentation must "
          "contain the empty word, did you mean to call "
          "contains_empty_word(true) first?");
      REQUIRE(p.rules.empty());
    }

    SECTION("explicit identity with an empty alphabet") {
      Presentation<std::string> empty;
      REQUIRE_EXCEPTION_MSG(
          presentation::add_inverse_rules(empty, ""s, 'e'),
          "invalid letter 'e', there are no letters in the alphabet");
    }

    SECTION("invalid existing rules") {
      p.rules = {"a"};
      REQUIRE_EXCEPTION_MSG(
          presentation::add_inverse_rules(p, inverses, 'e'),
          "expected even number of words in \"rules\", found 1");
      p.rules = {"a", "x"};
      REQUIRE_EXCEPTION_MSG(presentation::add_inverse_rules(p, inverses, 'e'),
                            "invalid letter 'x', valid letters are \"aAe\"");
      p.rules = {"a", ""};
      REQUIRE_EXCEPTION_MSG(
          presentation::add_inverse_rules(p, inverses, 'e'),
          "the presentation does not contain the empty word, did you mean to "
          "call contains_empty_word(true) first?");
    }
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "104",
                          "add_rules exceptions",
                          "[quick][presentation-helpers]") {
    Presentation p("ab"s);
    p.rules             = {"aa", "a"};
    auto const original = p.rules;

    SECTION("cannot add a presentation to itself") {
      REQUIRE_EXCEPTION_MSG(
          presentation::add_rules(p, p),
          "cannot add the rules of the presentation to itself, expected "
          "distinct presentations as arguments");
      REQUIRE(p.rules == original);
    }

    SECTION("odd number of input words") {
      Presentation q("ab"s);
      q.rules = {"ab", "ba", "bb", "b"};
      REQUIRE_EXCEPTION_MSG(
          presentation::add_rules(p, q.rules.cbegin(), q.rules.cend() - 1),
          "expected even number of words in \"rules\", found 3");
      REQUIRE(p.rules == original);

      q.rules.pop_back();
      REQUIRE_EXCEPTION_MSG(
          presentation::add_rules(p, q),
          "expected even number of words in \"rules\", found 3");
      REQUIRE(p.rules == original);
    }

    SECTION("a later rule contains a letter outside the destination alphabet") {
      Presentation q("abc"s);
      q.rules = {"ab", "ba", "a", "c"};
      REQUIRE_THROWS_AS(presentation::add_rules(p, q), LibsemigroupsException);
      REQUIRE(p.rules == std::vector({"aa"s, "a"s, "ab"s, "ba"s}));
    }

    SECTION("the destination forbids the empty word") {
      Presentation q("ab"s);
      q.contains_empty_word(true);
      q.rules = {"a", ""};
      REQUIRE_EXCEPTION_MSG(
          presentation::add_rules(p, q),
          "the presentation does not contain the empty word, did you mean to "
          "call contains_empty_word(true) first?");
      REQUIRE(p.rules == original);
    }
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "105",
                          "to with a fixed maximum rule word length",
                          "[quick][presentation-helpers]") {
    using Result = Presentation<StaticVector>;
    Presentation p("a"s);
    presentation::add_rule(p, "a"s, std::string(StaticVector::max_size(), 'a'));
    REQUIRE(v4::to<Result>(p).rules.back().size() == StaticVector::max_size());

    p.rules.back().push_back('a');
    REQUIRE_EXCEPTION_MSG(std::ignore = v4::to<Result>(p),
                          "the rule with index 1 has size 65 which exceeds the "
                          "maximum size 64 of Result::native_word_type");
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "106",
                          "add_commutator_rule word length limit",
                          "[quick][presentation-helpers]") {
    using W = detail::StaticVector1<uint16_t, 4>;
    Presentation<W> p(3);
    W const         inverses{1, 0, 2};

    presentation::add_commutator_rule(p, W{0}, W{1}, inverses, 2);
    REQUIRE(p.rules == std::vector<W>({{1, 0, 0, 1}, {2}}));
    auto const original = p;

    REQUIRE_EXCEPTION_MSG(
        presentation::add_commutator_rule(p, W{0}, W({1, 1}), inverses, 2),
        "adding the commutator would result in a rule of length 6 "
        "which exceeds the maximum size 4 of Result::native_word_type");
    REQUIRE(p == original);
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "107",
                          "strongly_compress with a = aa",
                          "[quick][presentation-helpers]") {
    Presentation p("a"s);
    presentation::add_rule(p, "a"s, "aa"s);

    REQUIRE(presentation::strongly_compress(p));
    REQUIRE(p.rules == std::vector({""s, "\0"s}));
    REQUIRE(p.alphabet_v4().letters() == "\0"s);
    REQUIRE(p.contains_empty_word());
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "108",
                          "balance validates when empty words are forbidden",
                          "[quick][presentation-helpers]") {
    Presentation p("a"s);
    p.contains_empty_word(false);

    p.rules = {"a"};
    REQUIRE_EXCEPTION_MSG(
        presentation::balance(p),
        "expected even number of words in \"rules\", found 1");

    p.rules = {"a", ""};
    REQUIRE_EXCEPTION_MSG(
        presentation::balance(p),
        "the presentation does not contain the empty word, did you mean to "
        "call contains_empty_word(true) first?");
  }

  LIBSEMIGROUPS_TEST_CASE("Presentation",
                          "109",
                          "can_be_normalized at the signed byte limit",
                          "[quick][presentation-helpers]") {
    for (size_t n : {127, 128, 129}) {
      CAPTURE(n);
      std::vector<int8_t> letters(n);
      std::iota(letters.begin(), letters.end(), -1);
      Presentation p(letters);

      REQUIRE(alphabet::can_be_normalized(p.alphabet_v4()) == (n <= 128));
      if (n <= 128) {
        presentation::normalize_alphabet(p);
        REQUIRE(alphabet::is_normalized(p.alphabet_v4()));
      } else {
        REQUIRE_THROWS_AS(presentation::normalize_alphabet(p),
                          LibsemigroupsException);
      }
    }
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "110",
                                   "sort_rules and are_rules_sorted errors",
                                   "[quick][presentation-helpers]",
                                   std::string,
                                   word_type,
                                   StaticVector) {
    using W = TestType;
    Presentation p(W({0, 1, 2}));
    presentation::add_rule(p, W({0}), W({2}));
    presentation::add_rule(p, W({0}), W({1}));
    auto const original = p.rules;

    auto const check = [&p](auto const& cmp, std::string const& expected) {
      REQUIRE_EXCEPTION_MSG(presentation::sort_rules(p, cmp), expected);
      REQUIRE_EXCEPTION_MSG(
          std::ignore = presentation::are_rules_sorted(p, cmp), expected);
    };

    SECTION("custom comparator") {
      auto const cmp = [](auto, auto, auto, auto) -> bool {
        LIBSEMIGROUPS_EXCEPTION("comparator failed");
      };
      check(cmp, "comparator failed");
    }

    SECTION("WtLexCmp has no weight for the letter 2") {
      WtLexCmp const cmp({1, 2});
      check(
          cmp,
          "letter value not compatible with weights, expected value in [0, 2), "
          "found 2 in position 1");
    }

    SECTION("the alphabet of LenLexCmp omits the letter 2") {
      LenLexCmp const cmp(Alphabet(W({0, 1})));

      auto const expected
          = std::is_same_v<W, std::string>
                ? "invalid letter (char with value) 2, valid letters "
                  "are (char values) [0, 1]"
                : "invalid letter 2, valid letters are [0, 1]";
      check(cmp, expected);
    }

    REQUIRE(p.rules == original);
  }

  namespace {
    template <template <typename, bool> class Cmp, typename W, typename... Args>
    void check_sort_rules(Presentation<W> const& p,
                          Alphabet<W> const&     alphabet,
                          Args const&... args) {
      auto const check = [&p](auto const& cmp) {
        INFO(to_human_readable_repr(cmp));
        REQUIRE(!presentation::are_rules_sorted(p, cmp));
        auto q = p;
        presentation::sort_rules(q, cmp);
        REQUIRE(presentation::are_rules_sorted(q, cmp));

        // Each original rule must still occur with its sides in the same order.
        REQUIRE(q.rules.size() == p.rules.size());
        std::vector<W> words;
        for (size_t i = 0; i < p.rules.size(); i += 2) {
          REQUIRE(
              presentation::find_rule_no_checks(q, p.rules[i], p.rules[i + 1])
              != q.rules.end());
          words.push_back(rx::chain(q.rules[i], q.rules[i + 1])
                          | rx::append(W{}));
        }
        // Use the two-word overload on explicitly concatenated rules.
        REQUIRE(std::is_sorted(words.begin(), words.end(), cmp));

        // Leave only the last two rules out of order.
        auto const end = q.rules.end();
        std::rotate(end - 4, end - 2, end);
        REQUIRE(!presentation::are_rules_sorted(q, cmp));
      };

      check(Cmp<Default, true>(args...));
      check(Cmp<W, true>(alphabet, args...));

      INFO("checks disabled");
      check(Cmp<Default, false>(args...));
      check(Cmp<W, false>(alphabet, args...));
    }
  }  // namespace

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "111",
                                   "sort_rules and are_rules_sorted (Cmp)",
                                   "[quick][presentation-helpers]",
                                   std::string,
                                   word_type,
                                   StaticVector) {
    using W = TestType;
    Presentation p(W({0, 1, 2}));
    p.contains_empty_word(true);

    // These rules give distinct orders for all 14 comparators with each
    // of the two alphabets, including ties in length or weight.
    presentation::add_rule(p, W({1}), W({2, 1}));
    presentation::add_rule(p, W({0}), W({2}));
    presentation::add_rule(p, W({2}), W({0}));
    presentation::add_rule(p, W({0}), W({1}));
    presentation::add_rule(p, W({2, 2}), W({0}));
    presentation::add_rule(p, W({1}), W{});
    presentation::add_rule(p, W{}, W({2}));
    presentation::add_rule(p, W({1}), W({0}));

    Alphabet<W> const         alphabet(W({2, 0, 1}));
    std::vector<size_t> const weights{2, 3, 1};
    std::vector<size_t> const levels{1, 0, 1};

    check_sort_rules<LexCmp>(p, alphabet);
    check_sort_rules<RevLexCmp>(p, alphabet);
    check_sort_rules<LenLexCmp>(p, alphabet);
    check_sort_rules<RevLenLexCmp>(p, alphabet);
    check_sort_rules<RPOCmp>(p, alphabet);
    check_sort_rules<RevRPOCmp>(p, alphabet);
    check_sort_rules<WrCmp>(p, alphabet, levels);
    check_sort_rules<RevWrCmp>(p, alphabet, levels);
    check_sort_rules<WtLexCmp>(p, alphabet, weights);
    check_sort_rules<RevWtLexCmp>(p, alphabet, weights);
    check_sort_rules<WtLenLexCmp>(p, alphabet, weights);
    check_sort_rules<RevWtLenLexCmp>(p, alphabet, weights);
    check_sort_rules<LenWtLexCmp>(p, alphabet, weights);
    check_sort_rules<RevLenWtLexCmp>(p, alphabet, weights);
  }

#ifdef LIBSEMIGROUPS_ALGLIB_ENABLED
  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "112",
                                   "find_weights simple",
                                   "[quick][presentation-helpers]",
                                   word_type,
                                   std::string,
                                   StaticVector) {
    using W = TestType;
    auto rg = ReportGuard(false);

    Presentation<W> p;
    p.alphabet(W{0, 1, 2});
    presentation::add_rule(p, W{2}, W{1});
    presentation::add_rule(p, W{1}, W{0});

    auto result = presentation::find_weights(p);
    REQUIRE(result.has_value());
    REQUIRE(result.value() == std::vector<size_t>{1, 1, 1});
    for (size_t i = 0; i < p.rules.size(); i += 2) {
      REQUIRE(wt_lenlex_cmp(result.value(), p.rules[i + 1], p.rules[i]));
    }
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "113",
                                   "find_weights simple x2",
                                   "[quick][presentation-helpers]",
                                   word_type,
                                   std::string,
                                   StaticVector) {
    using W = TestType;
    auto rg = ReportGuard(false);

    Presentation<W> p;
    p.alphabet(W{0, 1, 2});
    presentation::add_rule(p, W{0}, W{1});
    presentation::add_rule(p, W{1}, W{2});

    auto result = presentation::find_weights(p);
    REQUIRE(result.has_value());
    REQUIRE(result.value() == std::vector<size_t>{7, 2, 1});
    for (size_t i = 0; i < p.rules.size(); i += 2) {
      REQUIRE(wt_lenlex_cmp(result.value(), p.rules[i + 1], p.rules[i]));
    }
  }
  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "113",
                                   "find_weights simple x3",
                                   "[quick][presentation-helpers]",
                                   word_type,
                                   std::string,
                                   StaticVector) {
    using W = TestType;
    auto rg = ReportGuard(false);

    Presentation<W> p;
    p.alphabet(W{0, 1, 2});
    presentation::add_rule(p, W{0, 1}, W{1});
    presentation::add_rule(p, W{1, 2}, W{2});
    presentation::add_rule(p, W{2, 0}, W{0});

    auto result = presentation::find_weights(p);
    REQUIRE(result.has_value());
    REQUIRE(result.value() == std::vector<size_t>{1, 1, 1});
    for (size_t i = 0; i < p.rules.size(); i += 2) {
      REQUIRE(wt_lenlex_cmp(result.value(), p.rules[i + 1], p.rules[i]));
    }
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("Presentation",
                                   "114",
                                   "find_weights no solution",
                                   "[quick][presentation-helpers]",
                                   word_type,
                                   std::string,
                                   StaticVector) {
    using W = TestType;
    auto rg = ReportGuard(false);

    Presentation<W> p;
    p.alphabet(W{0, 1, 2});
    presentation::add_rule(p, W{0}, W{1});
    presentation::add_rule(p, W{1}, W{2});
    presentation::add_rule(p, W{2}, W{0});

    auto result = presentation::find_weights(p);
    REQUIRE(!result.has_value());
  }
#endif  // LIBSEMIGROUPS_ALGLIB_ENABLED
}  // namespace libsemigroups
