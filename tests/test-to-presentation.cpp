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

#include <algorithm>         // for fill,  max_element
#include <cctype>            // for isprint
#include <cstdint>           // for uint8_t, uint16_t
#include <initializer_list>  // for initializer_list
#include <string>            // for basic_string, operator==
#include <unordered_map>     // for operator==, operator!=
#include <utility>           // for move
#include <vector>            // for vector

#include "test-main.hpp"  // for LIBSEMIGROUPS_TEST_CASE

#include "libsemigroups/bipart.hpp"        // for Bipartition
#include "libsemigroups/cong.hpp"          // for Congruence
#include "libsemigroups/constants.hpp"     // for operator!=, operator==
#include "libsemigroups/exception.hpp"     // for LibsemigroupsException
#include "libsemigroups/froidure-pin.hpp"  // for FroidurePin
#include "libsemigroups/kambites.hpp"      // for Kambites, add_generating_pair
#include "libsemigroups/presentation.hpp"  // for Presentation, change_...
#include "libsemigroups/stephen.hpp"       // for Stephen
#include "libsemigroups/to-presentation.hpp"  // for v4::to<Presentation>
#include "libsemigroups/todd-coxeter.hpp"     // for ToddCoxeter
#include "libsemigroups/types.hpp"            // for word_type, congruence_kind
#include "libsemigroups/words-helpers.hpp"    // for operator""_w

#include "libsemigroups/detail/containers.hpp"  // for StaticVector1, operat...
#include "libsemigroups/detail/report.hpp"      // for ReportGuard
#include "libsemigroups/detail/string.hpp"      // for operator<<

namespace libsemigroups {
  using literals::     operator""_w;
  using std::literals::operator""s;

  using detail::StaticVector1;

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("to<Presentation>",
                                   "013",
                                   "from FroidurePin",
                                   "[quick][to_presentation]",
                                   word_type,
                                   (StaticVector1<uint16_t, 8>),
                                   std::string) {
    FroidurePin<Bipartition> S;
    S.add_generator(make<Bipartition>({{1, -1}, {2, -2}, {3, -3}, {4, -4}}));
    S.add_generator(make<Bipartition>({{1, -2}, {2, -3}, {3, -4}, {4, -1}}));
    S.add_generator(make<Bipartition>({{1, -2}, {2, -1}, {3, -3}, {4, -4}}));
    S.add_generator(make<Bipartition>({{1, 2}, {3, -3}, {4, -4}, {-1, -2}}));
    REQUIRE(S.size() == 105);

    auto p = to<Presentation<TestType>>(S);
    REQUIRE(p.alphabet_v4().size() == 4);
    REQUIRE(p.rules.size() == 86);
    REQUIRE(presentation::length(p) == 359);
    REQUIRE(std::max_element(p.rules.cbegin(),
                             p.rules.cend(),
                             [](auto const& x, auto const& y) {
                               return x.size() < y.size();
                             })
                ->size()
            == 8);
    validate(p);
  }

  LIBSEMIGROUPS_TEST_CASE("to<Presentation>",
                          "033",
                          "from FroidurePin with a fixed maximum word length",
                          "[quick][to_presentation]") {
    FroidurePin<Bipartition> S;
    S.add_generator(make<Bipartition>({{1, -2}, {2, -1}}));
    S.run();

    using Word = StaticVector1<uint16_t, 3>;
    REQUIRE(to<Presentation<Word>>(S).rules
            == std::vector<Word>({{0, 0, 0}, {0}}));

    using ShortWord = StaticVector1<uint16_t, 2>;
    REQUIRE_EXCEPTION_MSG(
        to<Presentation<ShortWord>>(S),
        "the FroidurePin rule with index 0 has left-hand side of size 3 which "
        "exceeds the maximum size 2 of Result::native_word_type");
  }

  LIBSEMIGROUPS_TEST_CASE("to<Presentation>",
                          "014",
                          "from FroidurePin and alphabet",
                          "[quick][to_presentation]") {
    FroidurePin<Bipartition> S;
    S.add_generator(make<Bipartition>({{1, -1}, {2, -2}, {3, -3}, {4, -4}}));
    S.add_generator(make<Bipartition>({{1, -2}, {2, -3}, {3, -4}, {4, -1}}));
    S.add_generator(make<Bipartition>({{1, -2}, {2, -1}, {3, -3}, {4, -4}}));
    S.add_generator(make<Bipartition>({{1, 2}, {3, -3}, {4, -4}, {-1, -2}}));
    REQUIRE(S.size() == 105);

    auto p = to<Presentation<std::string>>(S);
    // Alphabet too small
    REQUIRE_THROWS_AS(presentation::change_alphabet(p, "abc"s),
                      LibsemigroupsException);
    // Alphabet contains repeats
    REQUIRE_THROWS_AS(presentation::change_alphabet(p, "abca"s),
                      LibsemigroupsException);
    // Alphabet too long
    REQUIRE_THROWS_AS(presentation::change_alphabet(p, "abcde"s),
                      LibsemigroupsException);
    presentation::change_alphabet(p, "abcd"s);

    REQUIRE(p.alphabet_v4().size() == 4);
    REQUIRE(p.rules[8] == "ba");
    REQUIRE(p.rules[9] == "b");
    REQUIRE(presentation::longest_subword_reducing_length(p) == "bcb");
  }

  using string_string     = std::pair<std::string, std::string>;
  using string_word       = std::pair<std::string, word_type>;
  using string_static_vec = std::pair<std::string, StaticVector1<uint8_t, 3>>;

  using word_string     = std::pair<word_type, std::string>;
  using word_word       = std::pair<word_type, word_type>;
  using word_static_vec = std::pair<word_type, StaticVector1<uint8_t, 3>>;

  using static_vec_string = std::pair<StaticVector1<uint8_t, 3>, std::string>;
  using static_vec_word   = std::pair<StaticVector1<uint8_t, 3>, word_type>;
  using static_vec_static_vec
      = std::pair<StaticVector1<uint8_t, 3>, StaticVector1<uint8_t, 3>>;

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("to<Presentation>",
                                   "015",
                                   "from present.",
                                   "[quick][to_presentation]",
                                   string_string,
                                   string_word,
                                   string_static_vec,
                                   word_string,
                                   word_word,
                                   word_static_vec,
                                   static_vec_string,
                                   static_vec_word,
                                   static_vec_static_vec) {
    using W1 = typename TestType::first_type;
    using W2 = typename TestType::second_type;

    Presentation<W1> p;
    p.alphabet_v4().init(3);
    p.contains_empty_word(true);
    if constexpr (std::is_same_v<W1, std::string>) {
      presentation::add_rule_no_checks(p, "abc"s, "ab"s);
      presentation::add_rule_no_checks(p, "abc"s, ""s);
    } else {
      presentation::add_rule_no_checks(p, W1({0, 1, 2}), W1({0, 1}));
      presentation::add_rule_no_checks(p, W1({0, 1, 2}), W1({}));
    }
    validate(p);

    Presentation<W2> q = v4::to<Presentation<W2>>(p);
    REQUIRE(q.contains_empty_word());

    if constexpr (std::is_same_v<W2, std::string>) {
      REQUIRE(q.alphabet_v4().letters() == "abc");
      REQUIRE(q.rules == std::vector<W2>({"abc", "ab", "abc", ""}));
    } else {
      REQUIRE(q.alphabet_v4().letters() == W2({0, 1, 2}));
      REQUIRE(q.rules == std::vector<W2>({{0, 1, 2}, {0, 1}, {0, 1, 2}, {}}));
    }
    validate(q);

    // Check p hasn't been destroyed
    REQUIRE(p.contains_empty_word());
    if constexpr (std::is_same_v<W1, std::string>) {
      REQUIRE(p.alphabet_v4().letters() == "abc");
      REQUIRE(p.rules == std::vector<W1>({"abc", "ab", "abc", ""}));
    } else {
      REQUIRE(p.alphabet_v4().letters() == W1({0, 1, 2}));
      REQUIRE(p.rules == std::vector<W1>({{0, 1, 2}, {0, 1}, {0, 1, 2}, {}}));
    }
    validate(p);

    // Check two conversions gets you back to where you started
    REQUIRE(p == v4::to<Presentation<W1>>(q));
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("to<Presentation>",
                                   "016",
                                   "from present. + func.",
                                   "[quick][to_presentation]",
                                   string_string,
                                   string_word,
                                   string_static_vec,
                                   word_string,
                                   word_word,
                                   word_static_vec,
                                   static_vec_string,
                                   static_vec_word,
                                   static_vec_static_vec) {
    using W1 = typename TestType::first_type;
    using W2 = typename TestType::second_type;
    Presentation<W1> p;
    p.alphabet_v4().init(3);
    p.contains_empty_word(true);
    if constexpr (std::is_same_v<W1, std::string>) {
      presentation::add_rule_no_checks(p, "abc"s, "ab"s);
      presentation::add_rule_no_checks(p, "abc"s, ""s);
    } else {
      presentation::add_rule_no_checks(p, W1({0, 1, 2}), W1({0, 1}));
      presentation::add_rule_no_checks(p, W1({0, 1, 2}), W1({}));
    }

    auto f1 = [&p](auto val) {
      return words::human_readable_letter<W2>(p.alphabet_v4().index(val) + 7);
    };
    Presentation<W2> q = v4::to<Presentation<W2>>(p, f1);
    REQUIRE(q.contains_empty_word());
    if constexpr (std::is_same_v<W2, std::string>) {
      REQUIRE(q.alphabet_v4().letters() == "hij");
      REQUIRE(q.rules == std::vector<W2>({"hij", "hi", "hij", ""}));
    } else {
      REQUIRE(q.alphabet_v4().letters() == W2({7, 8, 9}));
      REQUIRE(q.rules == std::vector<W2>({{7, 8, 9}, {7, 8}, {7, 8, 9}, {}}));
    }
    validate(q);

    auto             f2 = [&p](auto val) { return p.alphabet_v4().index(val); };
    Presentation<W2> r  = v4::to<Presentation<W2>>(p, f2);
    REQUIRE(r.contains_empty_word());
    REQUIRE(r.alphabet_v4().letters() == W2({0, 1, 2}));
    REQUIRE(r.rules == std::vector<W2>({{0, 1, 2}, {0, 1}, {0, 1, 2}, {}}));

    validate(r);
  }

  LIBSEMIGROUPS_TEST_CASE("to<Presentation>",
                          "017",
                          "from present. and alphabet",
                          "[quick][to_presentation]") {
    Presentation p(01_w);
    p.contains_empty_word(false);
    presentation::add_rule_no_checks(p, 012_w, 01_w);
    presentation::add_rule_no_checks(p, 012_w, ""_w);
    // intentionally bad
    REQUIRE_THROWS_AS(validate(p), LibsemigroupsException);
    REQUIRE_THROWS_AS(v4::to<Presentation<std::string>>(p),
                      LibsemigroupsException);

    p.alphabet_from_rules();
    REQUIRE(p.alphabet_v4().letters() == word_type({0, 1, 2}));
    validate(p);
    REQUIRE(p.contains_empty_word());
    auto q = v4::to<Presentation<std::string>>(p);
    presentation::change_alphabet(q, "abc"s);
    REQUIRE(q.alphabet_v4().letters() == "abc");
    REQUIRE(q.contains_empty_word());
    REQUIRE(q.rules == std::vector<std::string>({"abc", "ab", "abc", ""}));
    validate(q);
  }

  LIBSEMIGROUPS_TEST_CASE(
      "to<Presentation>",
      "018",
      "use human readable alphabet for v4::to<Presentation>",
      "[quick][presentation]") {
    Presentation p(01_w);
    p.contains_empty_word(true);
    presentation::add_rule(p, 01_w, ""_w);

    auto q = v4::to<Presentation<std::string>>(p);
    REQUIRE(q.alphabet_v4().letters() == "ab");
    REQUIRE(q.rules == std::vector<std::string>({"ab", ""}));
    q = v4::to<Presentation<std::string>>(p);
    presentation::change_alphabet(q, "xy"s);
    REQUIRE(q.alphabet_v4().letters() == "xy");
    REQUIRE(q.rules == std::vector<std::string>({"xy", ""}));
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("to<InversePresentation>",
                                   "019",
                                   "from inv. present.",
                                   "[quick][to_presentation]",
                                   string_string,
                                   string_word,
                                   string_static_vec,
                                   word_string,
                                   word_word,
                                   word_static_vec,
                                   static_vec_string,
                                   static_vec_word,
                                   static_vec_static_vec) {
    using W1 = typename TestType::first_type;
    using W2 = typename TestType::second_type;
    InversePresentation<W1> ip;
    ip.alphabet_v4().init(3);
    ip.contains_empty_word(true);
    if constexpr (std::is_same_v<W1, std::string>) {
      presentation::add_rule_no_checks(ip, "abc"s, "ab"s);
      presentation::add_rule_no_checks(ip, "abc"s, ""s);
      ip.inverses_v4().init("cba");
    } else {
      presentation::add_rule_no_checks(ip, W1({0, 1, 2}), W1({0, 1}));
      presentation::add_rule_no_checks(ip, W1({0, 1, 2}), W1({}));
      ip.inverses_v4().init(W1({2, 1, 0}));
    }
    validate(ip);

    auto iq = v4::to<InversePresentation<W2>>(ip);
    REQUIRE(iq.contains_empty_word());

    if constexpr (std::is_same_v<W2, std::string>) {
      REQUIRE(iq.alphabet_v4().letters() == "abc");
      REQUIRE(iq.rules == std::vector<W2>({"abc", "ab", "abc", ""}));
      REQUIRE(iq.inverses_v4().letters() == "cba");
    } else {
      REQUIRE(iq.alphabet_v4().letters() == W2({0, 1, 2}));
      REQUIRE(iq.rules == std::vector<W2>({{0, 1, 2}, {0, 1}, {0, 1, 2}, {}}));
      REQUIRE(iq.inverses_v4().letters() == W2({2, 1, 0}));
    }
    validate(iq);

    // Check p hasn't been destroyed
    REQUIRE(ip.contains_empty_word());
    if constexpr (std::is_same_v<W1, std::string>) {
      REQUIRE(ip.alphabet_v4().letters() == "abc");
      REQUIRE(ip.rules == std::vector<W1>({"abc", "ab", "abc", ""}));
      REQUIRE(ip.inverses_v4().letters() == "cba");
    } else {
      REQUIRE(ip.alphabet_v4().letters() == W1({0, 1, 2}));
      REQUIRE(ip.rules == std::vector<W1>({{0, 1, 2}, {0, 1}, {0, 1, 2}, {}}));
      REQUIRE(ip.inverses_v4().letters() == W1({2, 1, 0}));
    }
    validate(ip);

    // Check two conversions gets you back to where you
    // started
    REQUIRE(ip == v4::to<InversePresentation<W1>>(iq));

    auto f = [&ip](auto val) { return ip.alphabet_v4().index(val) + 3; };
    InversePresentation<W2> ir = v4::to<InversePresentation<W2>>(ip, f);
    REQUIRE(ir.contains_empty_word());
    REQUIRE(ir.alphabet_v4().letters() == W2({3, 4, 5}));
    REQUIRE(ir.rules == std::vector<W2>({{3, 4, 5}, {3, 4}, {3, 4, 5}, {}}));
    REQUIRE(ir.inverses_v4().letters() == W2({5, 4, 3}));

    validate(ir);
  }

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("to<InversePresentation>",
                                   "020",
                                   "from present.",
                                   "[quick][to_presentation][no-valgrind]",
                                   std::string,
                                   word_type,
                                   (StaticVector1<uint8_t, 6>) ) {
    Presentation<TestType> p;
    p.alphabet_v4().init(3);
    if constexpr (std::is_same_v<TestType, std::string>) {
      presentation::add_rule_no_checks(p, "abc"s, "ab"s);
      presentation::add_rule_no_checks(p, "acb"s, "c"s);
    } else {
      presentation::add_rule_no_checks(
          p, TestType({0, 1, 2}), TestType({0, 1}));
      presentation::add_rule_no_checks(p, TestType({0, 2, 1}), TestType({2}));
    }
    validate(p);

    InversePresentation<TestType> ip = v4::to<InversePresentation>(p);
    REQUIRE(!ip.contains_empty_word());
    REQUIRE(ip.alphabet_v4().letters() == TestType({0, 1, 2, 3, 4, 5}));
    REQUIRE(ip.rules
            == std::vector<TestType>({{0, 1, 2}, {0, 1}, {0, 2, 1}, {2}}));
    REQUIRE(ip.inverses_v4().letters() == TestType({3, 4, 5, 0, 1, 2}));

    {
      Presentation<std::vector<uint16_t>> q;
      q.alphabet_v4().init(32768);
      REQUIRE_NOTHROW(v4::to<InversePresentation>(q));
      q.alphabet_v4().init(32769);
      REQUIRE_THROWS(v4::to<InversePresentation>(q));
    }
  }

  LIBSEMIGROUPS_TEST_CASE("to<Presentation>",
                          "034",
                          "from KnuthBendix with a fixed maximum word length",
                          "[quick][to_presentation]") {
    Presentation p("ab"s);
    presentation::add_rule(p, "aa"s, "a"s);
    presentation::add_rule(p, "bb"s, "ab"s);
    KnuthBendix<std::string> kb(congruence_kind::twosided, p);
    kb.run();

    using Word = StaticVector1<uint16_t, 3>;
    auto q     = to<Presentation<Word>>(kb);
    REQUIRE(presentation::contains_rule(q, Word({1, 0, 1}), Word({0, 1})));

    using ShortWord = StaticVector1<uint16_t, 2>;
    REQUIRE_EXCEPTION_MSG(
        to<Presentation<ShortWord>>(kb),
        "the KnuthBendix active rule with index 2 has left-hand side of "
        "size 3 which exceeds the maximum size 2 of Result::native_word_type");
  }

  LIBSEMIGROUPS_TEST_CASE("to<Presentation<std::string>>",
                          "021",
                          "from KnuthBendix<std::string>",
                          "[quick][to_presentation]") {
    Presentation p("hijkl"s);
    presentation::add_rule(p, "hi"s, "j"s);
    presentation::add_rule(p, "ij"s, "k"s);
    presentation::add_rule(p, "jk"s, "l"s);
    presentation::add_rule(p, "kl"s, "h"s);
    presentation::add_rule(p, "lh"s, "i"s);

    KnuthBendix<std::string> kb(congruence_kind::twosided, p);
    kb.run();

    auto q = to<Presentation<std::string>>(kb);
    REQUIRE(q == to<Presentation>(kb));

    REQUIRE(q.alphabet_v4().letters() == p.alphabet_v4().letters());
    REQUIRE(q.rules.size() == 48);

    presentation::sort_each_rule(q);
    presentation::sort_rules(q);
    REQUIRE(q.rules
            == std::vector<std::string>{
                "hi",  "j",  "hl",  "i",  "ih",  "j",  "ij",  "k",  "ji", "k",
                "jk",  "l",  "kj",  "l",  "kl",  "h",  "lh",  "i",  "lk", "h",
                "hhh", "l",  "iii", "h",  "ik",  "hh", "jh",  "hj", "jj", "hk",
                "jl",  "ii", "kh",  "hk", "ki",  "hh", "kk",  "il", "li", "il",
                "lj",  "ii", "ll",  "hj", "hhj", "il", "iil", "hhk"});
  }

  LIBSEMIGROUPS_TEST_CASE("to<Presentation<std::string>>",
                          "022",
                          "from KnuthBendix<word_type>",
                          "[quick][to_presentation]") {
    using literals::operator""_w;

    Presentation p("56789"_w);
    presentation::add_rule(p, "56"_w, "7"_w);
    presentation::add_rule(p, "67"_w, "8"_w);
    presentation::add_rule(p, "78"_w, "9"_w);
    presentation::add_rule(p, "89"_w, "5"_w);
    presentation::add_rule(p, "95"_w, "6"_w);

    KnuthBendix<word_type> kb(congruence_kind::twosided, p);
    kb.run();

    auto q = to<Presentation<std::string>>(kb);

    REQUIRE(q.alphabet_v4().letters() == "abcde");
    REQUIRE(q.rules.size() == 48);

    presentation::sort_each_rule(q);
    presentation::sort_rules(q);
    REQUIRE(q.rules
            == std::vector<std::string>{
                "ab",  "c",  "ae",  "b",  "ba",  "c",  "bc",  "d",  "cb", "d",
                "cd",  "e",  "dc",  "e",  "de",  "a",  "ea",  "b",  "ed", "a",
                "aaa", "e",  "bbb", "a",  "bd",  "aa", "ca",  "ac", "cc", "ad",
                "ce",  "bb", "da",  "ad", "db",  "aa", "dd",  "be", "eb", "be",
                "ec",  "bb", "ee",  "ac", "aac", "be", "bbe", "aad"});
  }

  LIBSEMIGROUPS_TEST_CASE("to<Presentation<word_type>>",
                          "023",
                          "from KnuthBendix<std::string>",
                          "[quick][to_presentation]") {
    using literals::operator""_w;

    Presentation p("hijkl"s);
    presentation::add_rule(p, "hi"s, "j"s);
    presentation::add_rule(p, "ij"s, "k"s);
    presentation::add_rule(p, "jk"s, "l"s);
    presentation::add_rule(p, "kl"s, "h"s);
    presentation::add_rule(p, "lh"s, "i"s);

    KnuthBendix<std::string> kb(congruence_kind::twosided, p);
    kb.run();

    auto q = to<Presentation<word_type>>(kb);

    REQUIRE(q.alphabet_v4().letters() == "01234"_w);
    REQUIRE(q.rules.size() == 48);

    presentation::sort_each_rule(q);
    presentation::sort_rules(q);
    REQUIRE(q.rules
            == std::vector<word_type>{
                "01"_w, "2"_w,   "04"_w,  "1"_w,  "10"_w,  "2"_w,  "12"_w,
                "3"_w,  "21"_w,  "3"_w,   "23"_w, "4"_w,   "32"_w, "4"_w,
                "34"_w, "0"_w,   "40"_w,  "1"_w,  "43"_w,  "0"_w,  "000"_w,
                "4"_w,  "111"_w, "0"_w,   "13"_w, "00"_w,  "20"_w, "02"_w,
                "22"_w, "03"_w,  "24"_w,  "11"_w, "30"_w,  "03"_w, "31"_w,
                "00"_w, "33"_w,  "14"_w,  "41"_w, "14"_w,  "42"_w, "11"_w,
                "44"_w, "02"_w,  "002"_w, "14"_w, "114"_w, "003"_w});
  }

  LIBSEMIGROUPS_TEST_CASE("to<Presentation<word_type>>",
                          "024",
                          "from KnuthBendix<word_type>",
                          "[quick][to_presentation]") {
    using literals::operator""_w;

    Presentation p("56789"_w);
    presentation::add_rule(p, "56"_w, "7"_w);
    presentation::add_rule(p, "67"_w, "8"_w);
    presentation::add_rule(p, "78"_w, "9"_w);
    presentation::add_rule(p, "89"_w, "5"_w);
    presentation::add_rule(p, "95"_w, "6"_w);

    KnuthBendix<word_type> kb(congruence_kind::twosided, p);
    kb.run();

    auto q = to<Presentation<word_type>>(kb);
    REQUIRE(q == to<Presentation>(kb));

    REQUIRE(q.alphabet_v4().letters() == p.alphabet_v4().letters());
    REQUIRE(q.rules.size() == 48);

    presentation::sort_each_rule(q);
    presentation::sort_rules(q);
    REQUIRE(q.rules
            == std::vector<word_type>{
                "56"_w, "7"_w,   "59"_w,  "6"_w,  "65"_w,  "7"_w,  "67"_w,
                "8"_w,  "76"_w,  "8"_w,   "78"_w, "9"_w,   "87"_w, "9"_w,
                "89"_w, "5"_w,   "95"_w,  "6"_w,  "98"_w,  "5"_w,  "555"_w,
                "9"_w,  "666"_w, "5"_w,   "68"_w, "55"_w,  "75"_w, "57"_w,
                "77"_w, "58"_w,  "79"_w,  "66"_w, "85"_w,  "58"_w, "86"_w,
                "55"_w, "88"_w,  "69"_w,  "96"_w, "69"_w,  "97"_w, "66"_w,
                "99"_w, "57"_w,  "557"_w, "69"_w, "669"_w, "558"_w});
  }

  LIBSEMIGROUPS_TEST_CASE("to<Presentation<word_type>>",
                          "025",
                          "from Kambites<Word>",
                          "[quick][to_presentation]") {
    using literals::operator""_w;
    Presentation    p("56789"_w);
    presentation::add_rule(p, "56"_w, "7"_w);
    presentation::add_rule(p, "67"_w, "8"_w);
    presentation::add_rule(p, "78"_w, "9"_w);
    presentation::add_rule(p, "89"_w, "5"_w);
    presentation::add_rule(p, "95"_w, "6"_w);

    Kambites k(congruence_kind::twosided, p);
    REQUIRE(to<Presentation<word_type>>(k) == p);
    REQUIRE(to<Presentation<std::string>>(k).rules
            == std::vector<std::string>(
                {"ab", "c", "bc", "d", "cd", "e", "de", "a", "ea", "b"}));

    Presentation p_str("abc"s);
    presentation::add_rule(p_str, "aa"s, "b"s);
    presentation::add_rule(p_str, "bb"s, "c"s);
    presentation::add_rule(p_str, "cc"s, "a"s);

    Kambites k_str(congruence_kind::twosided, p_str);
    REQUIRE(to<Presentation<std::string>>(k_str) == p_str);
    REQUIRE(to<Presentation<word_type>>(k_str)
            == v4::to<Presentation<word_type>>(p_str));
  }

  // AI assistance: OpenAI Codex prepared this regression test.
  LIBSEMIGROUPS_TEST_CASE("to<Presentation<word_type>>",
                          "032",
                          "from Kambites with generating pairs",
                          "[quick][to_presentation]") {
    auto rg = ReportGuard(false);

    Presentation          p("abcd"s);
    Kambites<std::string> k(congruence_kind::twosided, p);
    kambites::add_generating_pair(k, "ab", "cd");

    auto const& stored = to<Presentation<std::string>>(k);
    auto        before = to<Presentation<word_type>>(k);
    REQUIRE(&stored == &k.presentation());
    REQUIRE(&stored != &p);
    REQUIRE(stored.rules.empty());
    REQUIRE(before.alphabet_v4().letters() == 0123_w);
    REQUIRE(before.rules.empty());
    REQUIRE(!k.started());

    k.run();

    auto after = to<Presentation<word_type>>(k);
    REQUIRE(p.rules.empty());
    REQUIRE(before.rules.empty());
    REQUIRE(stored.rules == std::vector<std::string>({"ab", "cd"}));
    REQUIRE(after.alphabet_v4().letters() == 0123_w);
    REQUIRE(after.rules == std::vector<word_type>({01_w, 23_w}));
  }

  LIBSEMIGROUPS_TEST_CASE("to<Presentation<word_type>>",
                          "026",
                          "from ToddCoxeter<Word>",
                          "[quick][to_presentation]") {
    using literals::operator""_w;
    Presentation    p("56789"_w);
    presentation::add_rule(p, "56"_w, "7"_w);
    presentation::add_rule(p, "67"_w, "8"_w);
    presentation::add_rule(p, "78"_w, "9"_w);
    presentation::add_rule(p, "89"_w, "5"_w);
    presentation::add_rule(p, "95"_w, "6"_w);

    ToddCoxeter tc(congruence_kind::twosided, p);
    REQUIRE(to<Presentation<word_type>>(tc) == p);
    REQUIRE(to<Presentation<std::string>>(tc).rules
            == std::vector<std::string>(
                {"ab", "c", "bc", "d", "cd", "e", "de", "a", "ea", "b"}));

    Presentation p_str("abc"s);
    presentation::add_rule(p_str, "aa"s, "b"s);
    presentation::add_rule(p_str, "bb"s, "c"s);
    presentation::add_rule(p_str, "cc"s, "a"s);

    ToddCoxeter tc_str(congruence_kind::twosided, p_str);
    REQUIRE(to<Presentation<std::string>>(tc_str) == p_str);
    REQUIRE(to<Presentation<word_type>>(tc_str)
            == v4::to<Presentation<word_type>>(p_str));
  }

  LIBSEMIGROUPS_TEST_CASE("to<Presentation<word_type>>",
                          "027",
                          "from Stephen<Presentation<Word>>",
                          "[quick][to_presentation]") {
    using literals::operator""_w;
    Presentation    p("56789"_w);
    presentation::add_rule(p, "56"_w, "7"_w);
    presentation::add_rule(p, "67"_w, "8"_w);
    presentation::add_rule(p, "78"_w, "9"_w);
    presentation::add_rule(p, "89"_w, "5"_w);
    presentation::add_rule(p, "95"_w, "6"_w);

    Stephen s(p);
    REQUIRE(to<Presentation<word_type>>(s) == p);
    REQUIRE(to<Presentation<std::string>>(s).rules
            == std::vector<std::string>(
                {"ab", "c", "bc", "d", "cd", "e", "de", "a", "ea", "b"}));
  }

  LIBSEMIGROUPS_TEST_CASE("to<Presentation<word_type>>",
                          "028",
                          "from Congruence<word_type> (twosided)",
                          "[quick][to_presentation]") {
    using literals::operator""_w;

    // Test 1: Congruence<word_type> -> Presentation<word_type> (same type)
    Presentation p("56789"_w);
    presentation::add_rule(p, "56"_w, "7"_w);
    presentation::add_rule(p, "67"_w, "8"_w);
    presentation::add_rule(p, "78"_w, "9"_w);
    presentation::add_rule(p, "89"_w, "5"_w);
    presentation::add_rule(p, "95"_w, "6"_w);

    Congruence c(congruence_kind::twosided, p);

    // Should return by const reference when word types match
    REQUIRE(to<Presentation<word_type>>(c) == p);
    REQUIRE(&to<Presentation<word_type>>(c) == &c.presentation());

    // Test 2: Congruence<word_type> -> Presentation<std::string> (convert)
    auto q = to<Presentation<std::string>>(c);
    REQUIRE(q.alphabet_v4().letters() == "abcde");
    REQUIRE(q.rules
            == std::vector<std::string>(
                {"ab", "c", "bc", "d", "cd", "e", "de", "a", "ea", "b"}));
  }

  LIBSEMIGROUPS_TEST_CASE("to<Presentation<std::string>>",
                          "029",
                          "from Congruence<std::string> (twosided)",
                          "[quick][to_presentation]") {
    // Test 1: Congruence<std::string> -> Presentation<std::string> (same type)
    Presentation p_str("abc"s);
    presentation::add_rule(p_str, "aa"s, "b"s);
    presentation::add_rule(p_str, "bb"s, "c"s);
    presentation::add_rule(p_str, "cc"s, "a"s);

    Congruence c_str(congruence_kind::twosided, p_str);

    // Should return by const reference when word types match
    REQUIRE(to<Presentation<std::string>>(c_str) == p_str);
    REQUIRE(&to<Presentation<std::string>>(c_str) == &c_str.presentation());

    // Test 2: Congruence<std::string> -> Presentation<word_type> (convert)
    using literals::operator""_w;
    auto            q = to<Presentation<word_type>>(c_str);
    REQUIRE(q == v4::to<Presentation<word_type>>(p_str));
    REQUIRE(q.alphabet_v4().letters() == 012_w);
    REQUIRE(q.rules
            == std::vector<word_type>({00_w, 1_w, 11_w, 2_w, 22_w, 0_w}));
  }

  LIBSEMIGROUPS_TEST_CASE("to<Presentation<word_type>>",
                          "030",
                          "from Congruence<word_type> (onesided)",
                          "[quick][to_presentation]") {
    using literals::operator""_w;

    Presentation p(01_w);
    presentation::add_rule(p, 000_w, 0_w);
    presentation::add_rule(p, 0_w, 11_w);
    presentation::reverse(p);

    Congruence cong(congruence_kind::onesided, p);

    // Should return by const reference when word types match
    REQUIRE(to<Presentation<word_type>>(cong) == p);
    REQUIRE(&to<Presentation<word_type>>(cong) == &cong.presentation());

    // Should convert to std::string
    auto q = to<Presentation<std::string>>(cong);
    REQUIRE(q.alphabet_v4().letters() == "ab");
    REQUIRE(q.rules == std::vector<std::string>({"aaa", "a", "a", "bb"}));
  }

  LIBSEMIGROUPS_TEST_CASE("to<Presentation<word_type>>",
                          "031",
                          "from Congruence with generating pairs",
                          "[quick][to_presentation]") {
    using literals::operator""_w;

    Presentation p(01_w);
    p.contains_empty_word(true);
    presentation::add_rule(p, 01_w, ""_w);

    Congruence cong(congruence_kind::twosided, p);
    congruence_common::add_generating_pair(cong, 000_w, ""_w);

    // Presentation should not include generating pairs, only original rules
    REQUIRE(to<Presentation<word_type>>(cong) == p);
    REQUIRE(to<Presentation<word_type>>(cong).rules.size() == 2);
    REQUIRE(to<Presentation<word_type>>(cong).contains_empty_word());

    // Should convert to std::string
    auto q = to<Presentation<std::string>>(cong);
    REQUIRE(q.alphabet_v4().letters() == "ab");
    REQUIRE(q.rules == std::vector<std::string>({"ab", ""}));
    REQUIRE(q.contains_empty_word());
  }

}  // namespace libsemigroups
