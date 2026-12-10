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

// This file contains declarations of internal helpers for Presentation and
// InversePresentation.

#ifndef LIBSEMIGROUPS_DETAIL_PRESENTATION_HELPERS_HPP_
#define LIBSEMIGROUPS_DETAIL_PRESENTATION_HELPERS_HPP_

#include <cstddef>      // for size_t
#include <iterator>     // for begin, distance, end
#include <limits>       // for numeric_limits
#include <numeric>      // for iota
#include <string_view>  // for string_view
#include <type_traits>  // for is_same_v
#include <utility>      // for move, pair
#include <utility>      // for swap
#include <vector>       // for vector

#include "libsemigroups/alphabet-class.hpp"        // for Alphabet
#include "libsemigroups/constants.hpp"             // for UNDEFINED
#include "libsemigroups/debug.hpp"                 // for LIBSEMIGROUPS_DEBUG
#include "libsemigroups/exception.hpp"             // for throw_if_duplicates
#include "libsemigroups/presentation-class.hpp"    // for Presentation
#include "libsemigroups/presentation-helpers.hpp"  // for length, etc.
#include "libsemigroups/ukkonen.hpp"               // for Ukkonen

#include "print.hpp"  // for to_printable

namespace libsemigroups {
  // The generic helpers below need to see the InversePresentation overloads
  // as well as the Presentation overloads when their templates are defined.
  template <typename Word>
  class InversePresentation;

  namespace presentation {
    template <typename Word>
    void change_alphabet_no_checks(Presentation<Word>& p, Word&& w);

    template <typename Word>
    void change_alphabet_no_checks(InversePresentation<Word>& p, Word&& w);

    template <typename Word>
    auto replace_word_with_new_generator(InversePresentation<Word>& p,
                                         Word const&                w);
  }  // namespace presentation

  template <typename Word>
  void validate(InversePresentation<Word> const& p);

  namespace detail {

    // The next two functions are declared here so that we can use them in
    // inverse-presentation-helpers.hpp too, where
    // replace_word_with_new_generator and "auto copy(p);" do different things.
    template <typename P>
    void greedy_reduce_length(P& p);

    template <typename P>
    void greedy_reduce_length_and_number_of_gens(P& p);

    template <typename P>
    void normalize_alphabet_no_checks(P& p) {
      typename P::native_word_type new_alphabet(p.alphabet_v4().size(), 0);
      std::iota(new_alphabet.begin(), new_alphabet.end(), size_t(0));
      presentation::change_alphabet_no_checks(p, std::move(new_alphabet));
    }

    template <typename P>
    void normalize_alphabet(P& p);

    template <typename Word>
    void throw_if_alphabet_is_rule(Presentation<Word> const& p,
                                   Word const&               alphabet);

    // NOTE: this is only used in a single place, maybe not required as a
    // separate function
    template <typename WordOutput, typename Word>
    void throw_if_any_rule_too_big(Presentation<Word> const& p);

    template <typename Word>
    void throw_if_bad_args_for_add_commutator(Presentation<Word> const& p,
                                              Alphabet<Word> const& alphabet,
                                              Word const&           x,
                                              Word const&           y,
                                              typename Word::value_type id);

    // Checks involution, and for lack of duplicates, doesn't check that
    // everything in alphabet is also in inverses!!
    template <typename Word>
    void throw_if_bad_inverses(Word const& alphabet, Word const& inverses);

    template <typename Word>
    void throw_if_cannot_normalize(Presentation<Word> const& p,
                                   size_t                    max_letter);

    template <typename Iterator>
    void throw_if_empty(Iterator         first,
                        Iterator         last,
                        std::string_view msg = "");

    class GreedyReduceHelper {
     private:
      size_t              _best;
      int                 _best_goodness;
      std::vector<size_t> _distance_from_root;
      std::vector<size_t> _num_leafs;
      std::vector<size_t> _scratch;
      std::vector<size_t> _suffix_index;

     public:
      using const_iterator = typename Ukkonen::const_iterator;

      explicit GreedyReduceHelper(Ukkonen const& u);

      GreedyReduceHelper()                                     = delete;
      GreedyReduceHelper(GreedyReduceHelper const&)            = delete;
      GreedyReduceHelper(GreedyReduceHelper&&)                 = delete;
      GreedyReduceHelper& operator=(GreedyReduceHelper const&) = delete;
      GreedyReduceHelper& operator=(GreedyReduceHelper&&)      = delete;
      ~GreedyReduceHelper();

      void pre_order(Ukkonen const& u, size_t v);
      void post_order(Ukkonen const& u, size_t v);
      std::pair<const_iterator, const_iterator> yield(Ukkonen const& u);
    };
  }  // namespace detail
}  // namespace libsemigroups

#include "presentation-helpers.tpp"

#endif  // LIBSEMIGROUPS_DETAIL_PRESENTATION_HELPERS_HPP_
