// libsemigroups - C++ library for semigroups and monoids
// Copyright (C) 2019-2026 James D. Mitchell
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

#include <algorithm>    // for equal
#include <cstddef>      // for size_t
#include <iterator>     // for make_reverse_iterator
#include <string>       // for string
#include <tuple>        // for tie
#include <type_traits>  // for is_same_v, void_t
#include <utility>      // for declval
#include <vector>       // for vector

#include "test-main.hpp"  // for LIBSEMIGROUPS_TEST_CASE, etc.

#include "libsemigroups/types.hpp"  // for word_type

#include "libsemigroups/detail/containers.hpp"  // for StaticVector1
#include "libsemigroups/detail/iterator.hpp"    // for chain_iterators, etc.
#include "libsemigroups/detail/report.hpp"      // for ReportGuard

namespace libsemigroups {

  struct TestEqualTo {
    bool operator()(std::vector<size_t>::const_iterator const& it1,
                    std::vector<size_t>::const_iterator        it2) {
      return it2 != it1;
    }
  };

  struct IteratorTraitsDefault
      : public detail::ConstIteratorTraits<std::vector<size_t>> {};

  struct IteratorTraitsCustomTypes1
      : public detail::ConstIteratorTraits<std::vector<size_t>> {
    using EqualTo = TestEqualTo;
  };

  LIBSEMIGROUPS_TEST_CASE("ConstIteratorStateless", "000", "?", "[quick]") {
    std::vector<size_t> vec(10, 0);

    auto it1
        = detail::ConstIteratorStateless<IteratorTraitsDefault>(vec.cbegin());
    auto it2
        = detail::ConstIteratorStateless<IteratorTraitsDefault>(vec.cbegin());
    REQUIRE(it1 == it2);
    REQUIRE(!(it1 != it2));
    auto it3 = detail::ConstIteratorStateless<IteratorTraitsDefault>(
        vec.cbegin() + 1);
    REQUIRE(!(it3 == it2));
    REQUIRE(it3 != it2);
  }

  LIBSEMIGROUPS_TEST_CASE("ConstIteratorStateless", "001", "?", "[quick]") {
    std::vector<size_t> vec(10, 0);

    auto it1 = detail::ConstIteratorStateless<IteratorTraitsCustomTypes1>(
        vec.cbegin());
    auto it2 = detail::ConstIteratorStateless<IteratorTraitsCustomTypes1>(
        vec.cbegin());
    REQUIRE(!(it1 == it2));
    auto it3 = detail::ConstIteratorStateless<IteratorTraitsCustomTypes1>(
        vec.cbegin() + 1);
    REQUIRE(it3 == it2);
  }

  namespace {
    using ShortWord = detail::StaticVector1<size_t, 3>;

    template <typename L, typename R, typename = void>
    constexpr bool can_chain = false;

    template <typename L, typename R>
    constexpr bool can_chain<
        L,
        R,
        std::void_t<decltype(detail::chain_iterators(std::declval<L>(),
                                                     std::declval<R>()))>>
        = true;
  }  // namespace

  LIBSEMIGROUPS_TEMPLATE_TEST_CASE("ChainIterator",
                                   "002",
                                   "random access across the join",
                                   "[quick][iterator]",
                                   std::string,
                                   word_type,
                                   ShortWord) {
    using W = TestType;
    static_assert(can_chain<W&, W&>);
    static_assert(can_chain<W const&, W const&>);
    static_assert(can_chain<W&, W const&>);
    static_assert(can_chain<W const&, W&>);
    static_assert(!can_chain<W&&, W&>);
    static_assert(!can_chain<W&, W&&>);
    static_assert(!can_chain<W&&, W&&>);
    static_assert(!can_chain<W const&&, W const&>);
    static_assert(!can_chain<W const&, W const&&>);
    static_assert(!can_chain<W const&&, W const&&>);

    W       lhs{0, 1};
    W const rhs{2, 3, 4};
    auto [first, last] = detail::chain_iterators(lhs, rhs);
    static_assert(
        std::is_same_v<decltype(*first), typename W::const_reference>);

    std::vector<typename W::value_type> const expected{0, 1, 2, 3, 4};
    REQUIRE(std::equal(first, last, expected.begin(), expected.end()));
    REQUIRE(std::equal(std::make_reverse_iterator(last),
                       std::make_reverse_iterator(first),
                       expected.rbegin(),
                       expected.rend()));
    REQUIRE(last - first == 5);
    REQUIRE(first - last == -5);
    REQUIRE(first + 2 == last - 3);
    REQUIRE(&first[1] == &lhs[1]);
    REQUIRE((first + 2).operator->() == &rhs[0]);

    auto it = first + 1;
    REQUIRE(*it++ == 1);
    REQUIRE(*it == 2);
    REQUIRE(*--it == 1);
    lhs[1] = 5;
    REQUIRE(*it == 5);
  }

  LIBSEMIGROUPS_TEST_CASE("ChainIterator",
                          "003",
                          "empty words",
                          "[quick][iterator]") {
    std::string const empty;
    std::string       word = "abc";
    auto [first, last]     = detail::chain_iterators(empty, word);
    REQUIRE(std::string(first, last) == word);

    std::tie(first, last) = detail::chain_iterators(word, empty);
    REQUIRE(std::string(first, last) == word);

    std::tie(first, last) = detail::chain_iterators(empty, empty);
    REQUIRE(first == last);
    REQUIRE(last - first == 0);
  }
}  // namespace libsemigroups
