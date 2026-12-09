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

// This file contains implementations of the internal helpers for greedy
// reduction, alphabet normalization, and argument validation.

#include <iterator>     // for begin, distance, end
#include <limits>       // for numeric_limits
#include <type_traits>  // for is_same_v
#include <utility>      // for swap

#include "libsemigroups/constants.hpp"             // for UNDEFINED
#include "libsemigroups/debug.hpp"                 // for LIBSEMIGROUPS_DEBUG
#include "libsemigroups/exception.hpp"             // for throw_if_duplicates
#include "libsemigroups/presentation-helpers.hpp"  // for length, etc.

#include "print.hpp"  // for to_printable

namespace libsemigroups {
  namespace detail {
    template <typename P>
    void greedy_reduce_length(P& p) {
      validate(p);
      auto w = presentation::longest_subword_reducing_length(p);
      while (!w.empty()) {
        // Don't use replace_word_with_new_generator_no_checks because we want
        // to make sure it's really possible to add a new generator each time
        // here (i.e. that the word types are wide enough to accommodate these).
        presentation::replace_word_with_new_generator(p, w);
        w = presentation::longest_subword_reducing_length(p);
      }
    }

    template <typename P>
    void greedy_reduce_length_and_number_of_gens(P& p) {
      validate(p);
      auto w = presentation::longest_subword_reducing_length(p);
      while (!w.empty()) {
        P copy(p);
        // Don't use replace_word_with_new_generator_no_checks because we want
        // to make sure it's really possible to add a new generator each time
        // here (i.e. that the word types are wide enough to accommodate these).
        presentation::replace_word_with_new_generator(p, w);
        w = presentation::longest_subword_reducing_length(p);
        if (presentation::length(p) + p.alphabet_v4().size()
            >= presentation::length(copy) + copy.alphabet_v4().size()) {
          std::swap(copy, p);
          break;
        }
      }
    }

    template <typename P>
    void normalize_alphabet(P& p) {
      using Letter = typename P::native_letter_type;
      detail::throw_if_cannot_normalize(
          p, static_cast<size_t>(std::numeric_limits<Letter>::max()));
      validate(p);
      detail::normalize_alphabet_no_checks(p);
#ifdef LIBSEMIGROUPS_DEBUG
      validate(p);
#endif
    }

    template <typename Word>
    void throw_if_alphabet_is_rule(Presentation<Word> const& p,
                                   Word const&               alphabet) {
      for (auto it = p.rules.begin(); it != p.rules.end(); ++it) {
        if (&*it == &alphabet) {
          LIBSEMIGROUPS_EXCEPTION(
              "the new alphabet {} cannot be one of the rules of the "
              "presentation, but it is item {} in the rules",
              detail::to_printable(alphabet),
              std::distance(p.rules.begin(), it));
        }
      }
    }

    template <typename WordOutput, typename Word>
    void throw_if_any_rule_too_big(Presentation<Word> const& p) {
      if constexpr (!std::is_same_v<WordOutput, Word>) {
        for (auto it = p.rules.begin(); it != p.rules.end(); ++it) {
          if (it->size() > WordOutput{}.max_size()) {
            LIBSEMIGROUPS_EXCEPTION(
                "the rule with index {} has size {} which exceeds the maximum "
                "size {} of Result::native_word_type",
                std::distance(p.rules.begin(), it),
                it->size(),
                WordOutput{}.max_size());
          }
        }
      }
    }

    template <typename Word>
    void throw_if_bad_args_for_add_commutator(Presentation<Word> const& p,
                                              Alphabet<Word> const& alphabet,
                                              Word const&           x,
                                              Word const&           y,
                                              typename Word::value_type id) {
      alphabet.throw_if_letter_not_in_alphabet(std::begin(x), std::end(x));
      alphabet.throw_if_letter_not_in_alphabet(std::begin(y), std::end(y));

      if (!p.contains_empty_word() && x.empty() && y.empty()) {
        LIBSEMIGROUPS_EXCEPTION(
            "the 2nd and 3rd arguments must not both be empty, since "
            "contains_empty_word() returns false the added commutator would "
            "have empty left-hand side");
      }
      if (id != UNDEFINED) {
        p.alphabet_v4().throw_if_letter_not_in_alphabet(id);
      } else if (!p.contains_empty_word()) {
        LIBSEMIGROUPS_EXCEPTION(
            "the identity was not specified as an argument, "
            "so the empty word is used by default, but contains_empty_word() "
            "returns false!")
      }
      if (2 * (x.size() + y.size()) > Word{}.max_size()) {
        LIBSEMIGROUPS_EXCEPTION(
            "adding the commutator would result in a rule of length {} "
            "which exceeds the maximum size {} of Result::native_word_type",
            2 * (x.size() + y.size()),
            Word{}.max_size());
      }
    }

    template <typename Word>
    void throw_if_bad_inverses(Word const& alphabet, Word const& inverses) {
      if (alphabet.size() != inverses.size()) {
        LIBSEMIGROUPS_EXCEPTION(
            "invalid number of inverses, expected {} but found {}",
            alphabet.size(),
            inverses.size());
      }

      throw_if_duplicates(inverses.begin(), inverses.end(), "inverse");

      Alphabet alphabet_obj(alphabet);

      // Check that (x ^ - 1) ^ -1 = x
      for (size_t i = 0; i < inverses.size(); ++i) {
        if (alphabet_obj.contains(inverses[i])) {
          size_t j = alphabet_obj.index(inverses[i]);
          if (inverses[j] != alphabet[i]) {
            LIBSEMIGROUPS_EXCEPTION(
                "invalid inverses, {} ^ -1 = {} but {} ^ -1 = {}",
                to_printable(alphabet[i]),
                to_printable(inverses[i]),
                to_printable(alphabet[j]),
                to_printable(inverses[j]));
          }
        }
      }
    }

    template <typename Word>
    void throw_if_cannot_normalize(Presentation<Word> const& p,
                                   size_t                    max_letter) {
      auto const n = p.alphabet_v4().size();
      if (n != 0 && n - 1 > max_letter) {
        LIBSEMIGROUPS_EXCEPTION("cannot normalize an alphabet of size {}, the "
                                "largest representable letter is {}",
                                n,
                                max_letter);
      }
    }

    template <typename Iterator>
    void throw_if_empty(Iterator first, Iterator last, std::string_view msg) {
      if (first == last) {
        LIBSEMIGROUPS_EXCEPTION(
            "the {}arguments must not describe the empty word", msg);
      }
    }
  }  // namespace detail
}  // namespace libsemigroups
