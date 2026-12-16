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

#ifndef LIBSEMIGROUPS_PRESENTATION_HELPERS_HPP_
#define LIBSEMIGROUPS_PRESENTATION_HELPERS_HPP_

#include <algorithm>         // for search, for_each, copy
#include <cmath>             // for pow
#include <cstddef>           // for size_t
#include <initializer_list>  // for end, begin
#include <iterator>          // for cbegin, cend, distance
#include <numeric>           // for accumulate
#include <optional>          // for optional, nullopt
#include <string>            // for string, basic_string
#include <string_view>       // for basic_string_view
#include <tuple>             // for tie, tuple
#include <type_traits>       // for is_same_v, enable_if_t
#include <unordered_map>     // for unordered_map
#include <unordered_set>     // for unordered_set
#include <utility>           // for pair, move, swap
#include <vector>            // for vector

#include "adapters.hpp"            // for Hash, EqualTo
#include "alphabet-class.hpp"      // for Alphabet
#include "alphabet-helpers.hpp"    // for first_unused_letter
#include "config.hpp"              // for LIBSEMIGROUPS_ALGLIB_ENABLED
#include "constants.hpp"           // for UNDEFINED, POSITIVE_...
#include "debug.hpp"               // for LIBSEMIGROUPS_ASSERT
#include "exception.hpp"           // for throw_if_duplicates
#include "order.hpp"               // for lenlex_cmp, LenLexCmp
#include "presentation-class.hpp"  // for throw_if_odd_number_...
#include "ranges.hpp"              // for seq, chain, operator|
#include "types.hpp"               // for word_type
#include "ukkonen.hpp"             // for Ukkonen, add_words
#include "words-helpers.hpp"       // for human_readable_letter

#include "detail/containers.hpp"      // for DynamicArray2
#include "detail/fmt.hpp"             // for format
#include "detail/int-range.hpp"       // for IntRange
#include "detail/print.hpp"           // for to_printable
#include "detail/string.hpp"          // for group_digits, maximu...
#include "detail/uf.hpp"              // for Duf
#include "detail/weight-finding.hpp"  // for get_weights

namespace libsemigroups {

  //! \ingroup presentations_group
  //!
  //! \brief Namespace for Presentation helper functions.
  //!
  //! Defined in `presentation-helpers.hpp`.
  //!
  //! This namespace contains various helper functions for the class
  //! \ref Presentation. These functions could be functions of \ref Presentation
  //! but they only use public member functions of \ref Presentation, and so
  //! they are declared as free functions instead.
  namespace presentation {

    //! \brief Add a commutator rule.
    //!
    //! Adds the rule \f$x^{-1}y^{-1}xy = id\f$ to \p p. The letter `a` with
    //! index `i` in `inverses` is the inverse of the letter in `alphabet` with
    //! index `i`. If \p id is \ref UNDEFINED, then the right-hand side is the
    //! empty word.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //! \param x the first word in the commutator.
    //! \param y the second word in the commutator.
    //! \param alphabet the alphabet, which should be a superset of the letters
    //! in \p x and \p y.
    //! \param inverses the inverses of the letters in \p alphabet.
    //! \param id the identity letter, or \ref UNDEFINED for the empty word.
    //!
    //! \throws LibsemigroupsException if \p alphabet or \p inverses contains,
    //! or \p id is, a letter not belonging to `p.alphabet_v4().letters()`;
    //! \throws LibsemigroupsException if  \p x or \p y contains a letter
    //! not belonging to \p alphabet;
    //! \throws LibsemigroupsException if \p alphabet contains duplicates;
    //! \throws LibsemigroupsException if \p inverses are not valid inverses for
    //! \p alphabet;
    //! \throws LibsemigroupsException if \ref contains_empty_word returns
    //! \c false and either:
    //! * \p id is \ref UNDEFINED; or
    //! * both \p x and \p y are empty.
    //! \throws LibsemigroupsException if the generated commutator cannot be
    //! stored in a \c Word (i.e. `2 * (x.size() + y.size()) >
    //! Word{}.max_size()`).
    //!
    //! \sa
    //! \ref throw_if_bad_inverses
    //! \ref throw_if_word_not_over_alphabet and
    //! \ref Presentation::throw_if_letter_not_in_alphabet.
    template <typename Word>
    void add_commutator_rule(Presentation<Word>& p,
                             Word const&         x,
                             Word const&         y,
                             Word const&         alphabet,
                             Word const&         inverses,
                             typename Presentation<Word>::native_letter_type id
                             = UNDEFINED);

    //! \brief Add a commutator rule.
    //!
    //! Adds the rule \f$x^{-1}y^{-1}xy = id\f$ to \p p. The letter `a` with
    //! index `i` in \p inverses is the inverse of the letter in
    //! `p.alphabet_v4().letters()` with index `i`. If \p id is \ref UNDEFINED,
    //! then the right-hand side is the empty word.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //! \param x the first word in the commutator.
    //! \param y the second word in the commutator.
    //! \param inverses the inverses of the letters in
    //! `p.alphabet_v4().letters()`.
    //! \param id the identity letter, or \ref UNDEFINED for the empty word.
    //!
    //! \throws LibsemigroupsException if \p inverses contains,
    //! or \p id is, a letter not belonging to `p.alphabet_v4().letters()`;
    //! \throws LibsemigroupsException if  \p x or \p y contains a letter
    //! not belonging to \p alphabet;
    //! \throws LibsemigroupsException if \p inverses are not valid inverses for
    //! \ref alphabet_v4;
    //! \throws LibsemigroupsException if \ref contains_empty_word returns
    //! \c false and either:
    //! * \p id is \ref UNDEFINED; or
    //! * both \p x and \p y are empty.
    //! \throws LibsemigroupsException if the generated commutator cannot be
    //! stored in a \c Word (i.e. `2 * (x.size() + y.size()) >
    //! Word{}.max_size()`).
    //!
    //! \sa
    //! \ref throw_if_bad_inverses and
    //! \ref Presentation::throw_if_letter_not_in_alphabet.
    template <typename Word>
    void add_commutator_rule(Presentation<Word>& p,
                             Word const&         x,
                             Word const&         y,
                             Word const&         inverses,
                             typename Presentation<Word>::native_letter_type id
                             = UNDEFINED);

    //! \brief Add a commutator rule.
    //!
    //! Adds the rule \f$x^{-1}y^{-1}xy = id\f$ to \p p, after attempting to
    //! detect inverses from the rules in \p p, using
    //! \ref try_detect_group_inverses. If \p id is \ref UNDEFINED, then the
    //! right-hand side is the empty word.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //! \param x the first word in the commutator.
    //! \param y the second word in the commutator.
    //! \param id the identity letter, or \ref UNDEFINED for the empty word.
    //!
    //! \throws LibsemigroupsException if \p x or \p y contains, or \p id is. a
    //! letter not belonging to `p.alphabet_v4().letters()`;
    //! \throws LibsemigroupsException if
    //! \ref try_detect_group_inverses throws, or if \p x or \p y contains a
    //! letter for which no inverse was detected.
    //! \throws LibsemigroupsException if \ref contains_empty_word returns
    //! \c false and either:
    //! * \p id is \ref UNDEFINED; or
    //! * both \p x and \p y are empty.
    //! \throws LibsemigroupsException if the generated commutator cannot be
    //! stored in a \c Word (i.e. `2 * (x.size() + y.size()) >
    //! Word{}.max_size()`).
    //!
    //! \sa
    //! \ref Presentation::throw_if_letter_not_in_alphabet,
    //! \ref try_detect_group_inverses and \ref throw_if_word_not_over_alphabet.
    template <typename Word>
    void add_commutator_rule(Presentation<Word>&                             p,
                             Word const&                                     x,
                             Word const&                                     y,
                             typename Presentation<Word>::native_letter_type id
                             = UNDEFINED);

    //! \brief Add a commutator rule without checks.
    //!
    //! Adds the rule \f$x^{-1}y^{-1}xy = id\f$ to \p p. The letter `a` with
    //! index `i` in `inverses` is the inverse of the letter in `alphabet` with
    //! index `i`. If \p id is \ref UNDEFINED, then the right-hand side is the
    //! empty word.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //! \param x the first word in the commutator.
    //! \param y the second word in the commutator.
    //! \param alphabet the alphabet, which should be a superset of the letters
    //! in \p x and \p y.
    //! \param inverses the inverses of the letters in \p alphabet.
    //! \param id the identity letter, or \ref UNDEFINED for the empty word.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! No checks are performed on the arguments.
    // TODO(1): InversePresentation specific implementation
    template <typename Word>
    void add_commutator_rule_no_checks(
        Presentation<Word>&                             p,
        Word const&                                     x,
        Word const&                                     y,
        Word const&                                     alphabet,
        Word const&                                     inverses,
        typename Presentation<Word>::native_letter_type id = UNDEFINED);

    //! \brief Add a commutator rule without checks.
    //!
    //! Adds the rule \f$x^{-1}y^{-1}xy = id\f$ to \p p. The letter `a` with
    //! index `i` in \p inverses is the inverse of the letter in
    //! `p.alphabet_v4().letters()` with index `i`. If \p id is \ref UNDEFINED,
    //! then the right-hand side is the empty word.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //! \param x the first word in the commutator.
    //! \param y the second word in the commutator.
    //! \param inverses the inverses of the letters in
    //! `p.alphabet_v4().letters()`.
    //! \param id the identity letter, or \ref UNDEFINED for the empty word.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! No checks are performed on the arguments.
    template <typename Word>
    void add_commutator_rule_no_checks(
        Presentation<Word>&                             p,
        Word const&                                     x,
        Word const&                                     y,
        Word const&                                     inverses,
        typename Presentation<Word>::native_letter_type id = UNDEFINED) {
      add_commutator_rule_no_checks(
          p, x, y, p.alphabet_v4().letters(), inverses, id);
    }

    //! \brief Add a commutator rule without checks.
    //!
    //! Adds the rule \f$x^{-1}y^{-1}xy = id\f$ to \p p, after attempting to
    //! detect inverses from the rules in \p p, using
    //! \ref try_detect_group_inverses. If \p id is \ref UNDEFINED, then the
    //! right-hand side is the empty word.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //! \param x the first word in the commutator.
    //! \param y the second word in the commutator.
    //! \param id the identity letter, or \ref UNDEFINED for the empty word.
    //!
    //! \throws LibsemigroupsException if \ref try_detect_group_inverses throws.
    //!
    //! \warning
    //! No checks are performed on \p x, \p y, or \p id.
    template <typename Word>
    void add_commutator_rule_no_checks(
        Presentation<Word>&                             p,
        Word const&                                     x,
        Word const&                                     y,
        typename Presentation<Word>::native_letter_type id = UNDEFINED);

    //! \brief Add rules so specific letters commute.
    //!
    //! Adds rules to \p p of the form \f$uv = vu\f$ for every letter \f$u\f$ in
    //! \p letters1 and \f$v\f$ in \p letters2.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to add rules to.
    //! \param letters1 the first collection of letters to add rules for.
    //! \param letters2 the second collection of letters to add rules for.
    //!
    //! \throws LibsemigroupsException if any letter in \p letters1 or
    //! \p letters2 is not in `p.alphabet_v4().letters()`.
    template <typename Word>
    void add_commutes_rules(Presentation<Word>& p,
                            Word const&         letters1,
                            Word const&         letters2);

    //! \brief Add rules so specific letters commute.
    //!
    //! Adds rules to \p p of the form \f$uv = vu\f$ for every pair of letters
    //! \f$u, v\f$ in \p letters.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to add rules to.
    //! \param letters the collection of letters to add rules for.
    //!
    //! \throws LibsemigroupsException if any letter in \p letters is not in
    //! `p.alphabet_v4().letters()`.
    template <typename Word>
    void add_commutes_rules(Presentation<Word>& p, Word const& letters);

    //! \brief Add rules so specific letters commute with specific words.
    //!
    //! Adds rules to \p p of the form \f$uv = vu\f$ for every letter \f$u\f$ in
    //! \p letters and word \f$v\f$ in \p words.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to add rules to.
    //! \param letters the collection of letters to add rules for.
    //! \param words the collection of words to add rules for.
    //!
    //! \throws LibsemigroupsException if any letter in \p letters, or any
    //! letter in any word in \p words, is not in `p.alphabet_v4().letters()`.
    template <typename Word>
    void add_commutes_rules(Presentation<Word>&      p,
                            Word const&              letters,
                            std::vector<Word> const& words);

    //! \brief Add rules so specific letters commute.
    //!
    //! Adds rules to \p p of the form \f$uv = vu\f$ for every letter \f$u\f$ in
    //! \p letters1 and \f$v\f$ in \p letters2.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to add rules to.
    //! \param letters1 the first collection of letters to add rules for.
    //! \param letters2 the second collection of letters to add rules for.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! No checks that the arguments describe words over the alphabet of \p p
    //! are performed.
    template <typename Word>
    void add_commutes_rules_no_checks(Presentation<Word>& p,
                                      Word const&         letters1,
                                      Word const&         letters2);

    //! \brief Add rules so specific letters commute.
    //!
    //! Adds rules to \p p of the form \f$uv = vu\f$ for every pair of letters
    //! \f$u, v\f$ in \p letters.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to add rules to.
    //! \param letters the collection of letters to add rules for.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! No checks that the arguments describe words over the alphabet of \p p
    //! are performed.
    template <typename Word>
    void add_commutes_rules_no_checks(Presentation<Word>& p,
                                      Word const&         letters) {
      add_commutes_rules_no_checks(p, letters, letters);
    }

    //! \brief Add rules so specific letters commute with specific words.
    //!
    //! Adds rules to \p p of the form \f$uv = vu\f$ for every letter \f$u\f$ in
    //! \p letters and word \f$v\f$ in \p words.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to add rules to.
    //! \param letters the collection of letters to add rules for.
    //! \param words the collection of words to add rules for.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! No checks that the arguments describe words over the alphabet of \p p
    //! are performed.
    template <typename Word>
    void add_commutes_rules_no_checks(Presentation<Word>&      p,
                                      Word const&              letters,
                                      std::vector<Word> const& words);

    //! \brief Add all cyclic permutations of a word as relators in a
    //! presentation.
    //!
    //! This function adds one rule with left-hand side \c w and right-hand side
    //! the empty word to the presentation \p p, for every cyclic
    //! permutation \c w of \p relator.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //! \param relator the word.
    //!
    //! \throws LibsemigroupsException if \p relator contains any letters not
    //! belonging to `p.alphabet_v4()`.
    //!
    //! \throws LibsemigroupsException if \p p does not contain the empty word.
    //!
    //! \throws LibsemigroupsException if \p relator is empty.
    //!
    //!
    //! \note If multiple cyclic permutations of \p relator are equal, then
    //! there will be duplicate rules added to the presentation \p p. You can
    //! remove these by calling \ref remove_duplicate_rules.
    template <typename Word>
    void add_cyclic_conjugates(Presentation<Word>& p, Word const& relator);

    //! \brief Add all cyclic permutations of a word as relators in a
    //! presentation.
    //!
    //! This function adds one rule with left-hand side \c w and right-hand side
    //! the empty word to the presentation \p p, for every cyclic
    //! permutation \c w of \p relator.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //! \param relator the word.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \note If multiple cyclic permutations of \p relator are equal, then
    //! there will be duplicate rules added to the presentation \p p. You can
    //! remove these by calling \ref remove_duplicate_rules.
    //!
    //! \warning
    //! This function performs no checks that the letters in \p relator belong
    //! to the alphabet of \p p or that \p p contains the empty word.
    template <typename Word>
    void add_cyclic_conjugates_no_checks(Presentation<Word>& p,
                                         Word const&         relator);

    //! \brief Add rules that define idempotents.
    //!
    //! Adds rules to \p p of the form \f$a^2 = a\f$ for every letter \f$a\f$ in
    //! \p letters.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to add rules to.
    //! \param letters the letters to make idempotent.
    //!
    //! \throws LibsemigroupsException if any letter in \p letters is not in
    //! `p.alphabet_v4().letters()`.
    template <typename Word>
    void add_idempotent_rules(Presentation<Word>& p, Word const& letters);

    //! \brief Add rules that define idempotents.
    //!
    //! Adds rules to \p p of the form \f$a^2 = a\f$ for every letter \f$a\f$ in
    //! \p letters.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to add rules to.
    //! \param letters the letters to make idempotent.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! No checks that the arguments describe words over the alphabet of \p p
    //! are performed.
    template <typename Word>
    void add_idempotent_rules_no_checks(Presentation<Word>& p,
                                        Word const&         letters);

    //! \brief Add rules for an identity element.
    //!
    //! Adds rules of the form \f$ae = ea = a\f$ for every letter \f$a\f$ in
    //! the alphabet of \p p, and \f$e ^ 2 = e\f$ where \f$e\f$ is the
    //! second parameter.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to add rules to.
    //! \param e the identity element.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \complexity
    //! Linear in the number of rules.
    template <typename Word>
    void add_identity_rules_no_checks(
        Presentation<Word>&                             p,
        typename Presentation<Word>::native_letter_type e);

    //! \brief Add rules for an identity element.
    //!
    //! Adds rules of the form \f$ae = ea = a\f$ for every letter \f$a\f$ in
    //! the alphabet of \p p, where \f$e\f$ is the second parameter.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to add rules to.
    //! \param e the identity element.
    //!
    //! \throws LibsemigroupsException if \p e is not a letter in
    //! `p.alphabet_v4().letters()`.
    //!
    //! \complexity
    //! Linear in the number of rules.
    template <typename Word>
    void add_identity_rules(Presentation<Word>&                             p,
                            typename Presentation<Word>::native_letter_type e);

    //! \brief Add rules for inverses.
    //!
    //! The letter \c a with index \c i in \p vals is the inverse of the
    //! letter in `alphabet_v4().letters()` with index \c i. The rules added are
    //! \f$a_ib_i = e\f$ where the alphabet is \f$\{a_1, \ldots, a_n\}\f$; the
    //! 2nd parameter \p vals is \f$\{b_1, \ldots, b_n\}\f$; and \f$e\f$ is the
    //! 3rd parameter.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to add rules to.
    //! \param vals the inverses.
    //! \param e the identity element (defaults to \ref UNDEFINED, meaning use
    //! the empty word).
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \complexity
    //! Amortized linear time in the size of the alphabet of \p p.
    //!
    //! \warning
    //! No checks that the arguments describe words over the alphabet of \p p
    //! are performed. See \ref add_identity_rules for details of the
    //! pre-conditions on the arguments.
    template <typename Word>
    void add_inverse_rules_no_checks(
        Presentation<Word>&                             p,
        Word const&                                     vals,
        typename Presentation<Word>::native_letter_type e = UNDEFINED);

    //! \brief Add rules for inverses.
    //!
    //! The letter \c a with index \c i in \p vals is the inverse of the
    //! letter in `alphabet_v4().letters()` with index \c i. The rules added are
    //! \f$a_ib_i = e\f$ where the alphabet is \f$\{a_1, \ldots, a_n\}\f$; the
    //! 2nd parameter \p vals is \f$\{b_1, \ldots, b_n\}\f$; and \f$e\f$ is the
    //! 3rd parameter.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to add rules to.
    //! \param vals the inverses.
    //! \param e the identity element (defaults to \ref UNDEFINED, meaning use
    //! the empty word).
    //!
    //! \throws LibsemigroupsException if any of the following apply:
    //! * the length of \p vals is not equal to `alphabet_v4().size()`;
    //! * the letters in \p vals are not exactly those in `alphabet_v4()`
    //! (perhaps in a different order);
    //! * \f$(a_i ^ {-1}) ^ {-1} = a_i\f$ does not hold for some \f$i\f$;
    //! * if \p e is \ref UNDEFINED and `p.contains_empty_word()` is \c false;
    //! * if \p e is not \ref UNDEFINED and  \f$e ^ {-1} = e\f$ does not hold.
    //!
    //! \complexity
    //! In addition to the cost of `validate(p)` amortized linear time in the
    //! maximum of the size of \p vals.
    //!
    //! \sa \ref validate(Presentation<Word> const&)
    template <typename Word>
    void add_inverse_rules(Presentation<Word>&                             p,
                           Word const&                                     vals,
                           typename Presentation<Word>::native_letter_type e
                           = UNDEFINED);

    //! \brief Add rules that define involutions.
    //!
    //! Adds rules to \p p of the form \f$a^2 = \varepsilon\f$ for every letter
    //! \f$a\f$ in \p letters.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to add rules to.
    //! \param letters the letters to add involution rules for.
    //!
    //! \throws LibsemigroupsException if any letter in \p letters is not in
    //! `p.alphabet_v4().letters()`, or if `p.contains_empty_word()` returns
    //! `false`.
    template <typename Word>
    void add_involution_rules(Presentation<Word>& p, Word const& letters);

    //! \brief Add rules that define involutions.
    //!
    //! Adds rules to \p p of the form \f$a^2 = \varepsilon\f$ for every letter
    //! \f$a\f$ in \p letters.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to add rules to.
    //! \param letters the letters to add involution rules for.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! No checks that the arguments describe words over the alphabet of \p p
    //! are performed.
    template <typename Word>
    void add_involution_rules_no_checks(Presentation<Word>& p,
                                        Word const&         letters);

    //! \brief Add a rule to the presentation by reference and check.
    //!
    //! Adds the rule with left-hand side \p lhop and right-hand side \p rhop
    //! to the rules, after checking that \p lhop and \p rhop consist entirely
    //! of letters in the alphabet of \p p.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //! \param lhop the left-hand side of the rule.
    //! \param rhop the right-hand side of the rule.
    //!
    //! \throws LibsemigroupsException if \p lhop or \p rhop contains any
    //! letters not belonging to `p.alphabet_v4().letters()`.
    template <typename Word>
    void add_rule(Presentation<Word>& p, Word const& lhop, Word const& rhop) {
      p.add_rule(lhop.begin(), lhop.end(), rhop.begin(), rhop.end());
    }

    //! \brief Add a rule to the presentation by reference.
    //!
    //! Adds the rule with left-hand side \p lhop and right-hand side \p rhop
    //! to the rules.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //! \param lhop the left-hand side of the rule.
    //! \param rhop the right-hand side of the rule.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! No checks that the arguments describe words over the alphabet of the
    //! presentation are performed.
    template <typename Word>
    void add_rule_no_checks(Presentation<Word>& p,
                            Word const&         lhop,
                            Word const&         rhop) {
      p.add_rule_no_checks(lhop.begin(), lhop.end(), rhop.begin(), rhop.end());
    }

    //! \brief Add the rules stored in the range `[first, last)`.
    //!
    //! This function adds the rules stored in the range `[first, last)` to
    //! \p p.
    //!
    //! Before it is added, each rule is checked to check it contains
    //! only letters of the alphabet of \p p. If the \f$n\f$th rule causes this
    //! function to throw, the first \f$n-1\f$ rules will still be added to
    //! \p p.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \tparam Iterator the type of the second and third arguments.
    //! \param p the presentation.
    //! \param first iterator pointing at the first rule to add.
    //! \param last iterator pointing one beyond the last rule to add.
    //!
    //! \throws LibsemigroupsException if any rule contains any letters not
    //! belonging to `p.alphabet_v4().letters()`.
    //!
    //! \throws LibsemigroupsException if the length distance from \p first to
    //! \p last is odd.
    //!
    //! \warning The iterators \p first and \p last must not point into
    //! `p.rules`.
    template <typename Word, typename Iterator>
    void add_rules(Presentation<Word>& p, Iterator first, Iterator last) {
      detail::throw_if_odd_number_of_rules(first, last);
      for (auto it = first; it != last; it += 2) {
        add_rule(p, *it, *(it + 1));
      }
    }

    //! \brief Add the rules of \p q to \p p.
    //!
    //! Adds all the rules of the second argument \p q to the first argument
    //! \p p which is modified in-place.
    //!
    //! Before it is added, each rule is checked to check it contains
    //! only letters of the alphabet of \p p. If the \f$n\f$th rule causes this
    //! function to throw, the first \f$n-1\f$ rules will still be added to
    //! \p p.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to add rules to.
    //! \param q the presentation with the rules to add.
    //!
    //! \basic_guarantee
    //!
    //! \throws LibsemigroupsException if any rule contains any letters not
    //! belonging to `p.alphabet_v4().letters()`.
    //!
    //! \throws LibsemigroupsException if the length of \p q.rules is odd.
    //!
    //! \throws LibsemigroupException if \p p and \p q are the same object.
    template <typename Word>
    void add_rules(Presentation<Word>& p, Presentation<Word> const& q);

    //! \brief Add the rules stored in the range `[first, last)`.
    //!
    //! This function adds the rules stored in the range `[first, last)` to the
    //! presentation \p p.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \tparam Iterator the type of the second and third arguments.
    //! \param p the presentation.
    //! \param first iterator pointing at the first rule to add.
    //! \param last iterator pointing one beyond the last rule to add.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! No checks that the arguments describe words over the alphabet of the
    //! presentation are performed. The iterators \p first and \p last must not
    //! point into `p.rules`.
    template <typename Word, typename Iterator>
    void add_rules_no_checks(Presentation<Word>& p,
                             Iterator            first,
                             Iterator            last) {
      p.rules.insert(p.rules.end(), first, last);
    }

    //! \brief Add the rules of \p q to \p p.
    //!
    //! Adds all the rules of the second argument \p q to the first argument
    //! \p p which is modified in-place.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to add rules to.
    //! \param q the presentation with the rules to add.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! No checks that the arguments describe words over the alphabet of the
    //! presentation are performed.
    template <typename Word>
    void add_rules_no_checks(Presentation<Word>&       p,
                             Presentation<Word> const& q) {
      LIBSEMIGROUPS_ASSERT(&p != &q);
      add_rules_no_checks(p, q.rules.cbegin(), q.rules.cend());
    }

    //! \brief Add rules for a zero element.
    //!
    //! Adds rules of the form \f$az = za = a\f$ for every letter \f$a\f$ in
    //! the alphabet of \p p, and \f$z ^ 2 = z\f$ where \f$z\f$ is the
    //! second parameter.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to add rules to.
    //! \param z the zero element.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \complexity
    //! Linear in the number of rules.
    template <typename Word>
    void
    add_zero_rules_no_checks(Presentation<Word>&                             p,
                             typename Presentation<Word>::native_letter_type z);

    //! \brief Add rules for a zero element.
    //!
    //! Adds rules of the form \f$az = za = z\f$ for every letter \f$a\f$ in
    //! the alphabet of \p p where \f$z\f$ is the second parameter.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to add rules to.
    //! \param z the zero element.
    //!
    //! \throws LibsemigroupsException if \p z is not a letter in
    //! `p.alphabet_v4().letters()`.
    //!
    //! \complexity
    //! Linear in the number of rules.
    template <typename Word>
    void add_zero_rules(Presentation<Word>&                             p,
                        typename Presentation<Word>::native_letter_type z);

    //! \brief Check the rules are sorted relative to \p cmp .
    //!
    //! Check if the rules \f$u_1 = v_1, \ldots, u_n = v_n\f$ satisfy
    //! \f$u_1v_1 < \cdots < u_nv_n\f$ where \f$<\f$ is the order described by
    //! \p cmp .
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \tparam Compare the type of the compare function.
    //! \param p the presentation to check.
    //! \param cmp the comparison function.
    //!
    //! \returns A value of type `bool`.
    //!
    //! \throws LibsemigroupsException if `p.rules.size()` is odd.
    //!
    //! \sa
    //! * \ref sort_rules(Presentation<Word>& p, Compare cmp)
    template <typename Word, typename Compare>
    [[nodiscard]] bool are_rules_sorted(Presentation<Word> const& p,
                                        Compare                   cmp);

    //! \brief Check the rules are sorted relative to lenlex.
    //!
    //! Check if the rules \f$u_1 = v_1, \ldots, u_n = v_n\f$ satisfy
    //! \f$u_1v_1 < \cdots < u_nv_n\f$ where \f$<\f$ is lenlex order.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to check.
    //!
    //! \returns A value of type `bool`.
    //!
    //! \throws LibsemigroupsException if `p.rules.size()` is odd.
    //!
    //! \sa
    //! * \ref sort_rules(Presentation<Word>& p)
    template <typename Word>
    [[nodiscard]] bool are_rules_sorted(Presentation<Word> const& p) {
      return are_rules_sorted(p, LenLexCmp());
    }

    //! \brief Balance the length of the left-hand and right-hand sides.
    //!
    //! See
    //! \ref balance_no_checks(Presentation<Word>&, Word const&, Word const&)
    //! for details about this function.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //! \param letters the letters that can be replaced in the left-hand side.
    //! \param inverses the inverses of the letters.
    //!
    //! \throws LibsemigroupsException if
    //! \ref validate(Presentation<Word> const&) throws.
    //! \throws LibsemigroupsException if \ref throw_if_bad_inverses throws when
    //! called with \p letters and \p inverses. This does not check that the
    //! values in \p inverses are actually inverses for the values in
    //! \p letters, and balances the relations as described in
    //! \ref balance_no_checks(Presentation<Word>&, Word const&, Word const&)
    //! assuming that this is the case.
    template <typename Word>
    void balance(Presentation<Word>& p,
                 Word const&         letters,
                 Word const&         inverses);

    //! \brief Balance the length of the left-hand and right-hand sides.
    //!
    //! This function just calls
    //! \ref balance_no_checks(Presentation<Word>&, Word const&, Word const&)
    //! where the 2nd parameter is defined to be `p.alphabet_v4().letters()`.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //! \param inverses the inverses of the letters.
    //!
    //! \throws LibsemigroupsException if
    //! \ref validate(Presentation<Word> const&) throws.
    //! \throws LibsemigroupsException if \ref throw_if_bad_inverses throws
    //! when called with `p.alphabet_v4().letters()` and \p inverses. This
    //! function does not check that the values in \p inverses are actually
    //! inverses for the values in `p.alphabet_v4().letters()`, and balances the
    //! relations as described in
    //! \ref balance_no_checks(Presentation<Word>&, Word const&, Word const&)
    //! assuming that this is the case.
    template <typename Word>
    void balance(Presentation<Word>& p, Word const& inverses);

    //! \brief Detect inverses and balance the length of the left-hand and
    //! right-hand sides.
    //!
    //! This function calls
    //! \ref balance_no_checks(Presentation<Word>&, Word const&, Word const&)
    //! where the 2nd and 3rd arguments are deduced from the rules in the
    //! using \ref try_detect_group_inverses.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //!
    //! \throws LibsemigroupsException if
    //! \ref validate(Presentation<Word> const&) throws.
    //! \throws LibsemigroupsException if conflicting inverses for any letter
    //! are detected.
    // There's no no_check version of this function because we need to try and
    // detect the inverse and if we cannot we have to throw an exception.
    template <typename Word>
    void balance(Presentation<Word>& p);

    //! \brief Balance the length of the left-hand and right-hand sides.
    //!
    //! This function first sorts the sides of each rules so that the larger
    //! side of the rule is on the left. Then for each rule, while the last
    //! letter of the left-hand side is in \p letters, the last letter of the
    //! left-hand side is removed and the corresponding value in \p inverses is
    //! appended to the end of the right-hand side. Next, while the first
    //! letter of the left-hand side is in \p letters, the first letter of the
    //! left-hand side is removed and the corresponding value in \p inverses is
    //! appended to the front of the right-hand side.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //! \param letters the letters that can be replaced in the left-hand side.
    //! \param inverses the inverses of the letters.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! This function assumes that the semigroup defined by \p p is isomorphic
    //! to a group, and that \p inverses are valid. However, this function does
    //! no checks on its arguments. If the previous assumptions do not hold,
    //! there is no guarantee the semigroup \f$S\f$ defined by \p p before
    //! this function is called will be isomorphic to the semigroup \f$S'\f$
    //! defined by \p p after this function is called.
    template <typename Word>
    void balance_no_checks(Presentation<Word>& p,
                           Word const&         letters,
                           Word const&         inverses);

    //! \brief Balance the length of the left-hand and right-hand sides.
    //!
    //! This function just calls
    //! \ref balance_no_checks(Presentation<Word>&, Word const&, Word const&)
    //! where the 2nd parameter is defined to be `p.alphabet_v4().letters()`.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //! \param inverses the inverses of the letters.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! This function assumes that the semigroup defined by \p p is isomorphic
    //! to a group, and that \p inverses are valid. However, this function does
    //! no checks on its arguments. If the previous assumptions do not hold,
    //! there is no guarantee the semigroup \f$S\f$ defined by \p p before
    //! this function is called will be isomorphic to the semigroup \f$S'\f$
    //! defined by \p p after this function is called.
    template <typename Word>
    void balance_no_checks(Presentation<Word>& p, Word const& inverses) {
      balance_no_checks(p, p.alphabet_v4().letters(), inverses);
    }

    //! \copydoc change_alphabet(Presentation<Word>&, Word const&)
    template <typename Word>
    void change_alphabet(Presentation<Word>& p, Word&& new_alphabet);

    //! \brief Change or re-order the alphabet.
    //!
    //! This function replaces `p.alphabet_v4().letters()` with \p new_alphabet,
    //! where possible, and re-writes the rules in the presentation using the
    //! new alphabet.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //! \param new_alphabet the replacement alphabet.
    //!
    //! \throws LibsemigroupsException if:
    //! * \ref validate(Presentation<Word> const&) throws on the
    //!   initial presentation;
    //! * the size of `p.alphabet_v4().letters()` and \p new_alphabet do not
    //! agree;
    //! * \p new_alphabet contains duplicate letters; or
    //! * \p new_alphabet is passed as an rvalue and refers to an element of
    //!   `p.rules`.
    template <typename Word>
    void change_alphabet(Presentation<Word>& p, Word const& new_alphabet) {
      // Call the rvalue ref version
      change_alphabet(p, Word(new_alphabet));
    }

    // TODO(later) any function that touches the alphabet requires a version of
    // InversePresentation, which also touches the inverses

    //! \brief Change or re-order the alphabet without checking.
    //!
    //! This function replaces `p.alphabet_v4().letters()` with \p new_alphabet
    //! and re-writes the rules in \p p using the new alphabet.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //! \param new_alphabet the replacement alphabet.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! This function does not validate its arguments. The presentation must be
    //! valid, the old and new alphabets must have the same size, and the new
    //! alphabet must not contain duplicate letters. If \p new_alphabet is
    //! passed as an rvalue, it must not refer to an element of `p.rules`.
    template <typename Word>
    void change_alphabet_no_checks(Presentation<Word>& p, Word&& new_alphabet);

    //! \copydoc change_alphabet_no_checks(Presentation<Word>&, Word&&)
    template <typename Word>
    void change_alphabet_no_checks(Presentation<Word>& p,
                                   Word const&         new_alphabet) {
      // Call the rvalue ref version
      change_alphabet_no_checks(p, Word(new_alphabet));
    }

    //! \brief Return the commutator of two words.
    //!
    //! Returns the word \f$x^{-1}y^{-1}xy\f$. The letter `a` with index `i`
    //! in \p inverses is the inverse of the letter in \p alphabet with index
    //! `i`. Letters in \p inverses do not have to belong to \p alphabet.
    //!
    //!  \tparam Word the type of the words.
    //!
    //!  \param x the first word in the commutator.
    //!  \param y the second word in the commutator.
    //!  \param alphabet the alphabet, which should be a superset of the letters
    //!  in \p x and \p y.
    //!  \param inverses the inverses of the letters in \p alphabet.
    //!
    //!  \returns The commutator \f$x^{-1}y^{-1}xy\f$.
    //!
    //!  \throws LibsemigroupsException if \p alphabet contains duplicates, if
    //!  \p inverses are not valid inverses for \p alphabet, or if \p x or \p y
    //!  contains a letter not belonging to \p alphabet.
    //!
    //!  \sa
    //!  \ref throw_if_bad_inverses and
    //!  \ref throw_if_word_not_over_alphabet.
    template <typename Word>
    [[nodiscard]] Word commutator(Word const& x,
                                  Word const& y,
                                  Word const& alphabet,
                                  Word const& inverses);

    //! \brief Return the commutator of two words.
    //!
    //! Returns the word \f$x^{-1}y^{-1}xy\f$. The letter `a` with index `i`
    //! in \p inverses is the inverse of the letter in
    //! `p.alphabet_v4().letters()` with index `i`.
    //!
    //! \tparam Word the type of the words.
    //!
    //! \param p the presentation.
    //! \param x the first word in the commutator.
    //! \param y the second word in the commutator.
    //! \param inverses the inverses of the letters in
    //! `p.alphabet_v4().letters()`.
    //!
    //! \returns The commutator \f$x^{-1}y^{-1}xy\f$.
    //!
    //! \throws LibsemigroupsException if \p inverses are not valid inverses
    //! for `p.alphabet_v4().letters()`, or if \p x or \p y contains a letter
    //! not belonging to `p.alphabet_v4().letters()`.
    //!
    //! \sa
    //! \ref throw_if_bad_inverses and
    //! \ref Presentation::throw_if_letter_not_in_alphabet.
    template <typename Word>
    [[nodiscard]] Word commutator(Presentation<Word> const& p,
                                  Word const&               x,
                                  Word const&               y,
                                  Word const&               inverses);

    //! \brief Return the commutator of two words.
    //!
    //! Returns the word \f$x^{-1}y^{-1}xy\f$, after attempting to detect
    //! inverses from the rules in \p p, using \ref try_detect_group_inverses.
    //!
    //! \tparam Word the type of the words.
    //!
    //! \param p the presentation.
    //! \param x the first word in the commutator.
    //! \param y the second word in the commutator.
    //!
    //! \returns The commutator \f$x^{-1}y^{-1}xy\f$.
    //!
    //! \throws LibsemigroupsException if \p x or \p y contains a letter not
    //! belonging to `p.alphabet_v4().letters()`, if
    //! \ref try_detect_group_inverses throws, or if \p x or \p y contains a
    //! letter for which no inverse was detected.
    //!
    //! \sa
    //! \ref try_detect_group_inverses and
    //! \ref Presentation::throw_if_letter_not_in_alphabet.
    template <typename Word>
    [[nodiscard]] Word commutator(Presentation<Word> const& p,
                                  Word const&               x,
                                  Word const&               y);

    //! \brief Return the commutator of two words without checks.
    //!
    //! Returns the word \f$x^{-1}y^{-1}xy\f$. The letter `a` with index `i`
    //! in \p inverses is the inverse of the letter in \p alphabet with index
    //! `i`.
    //!
    //! \tparam Word the type of the words.
    //!
    //! \param x the first word in the commutator.
    //! \param y the second word in the commutator.
    //! \param alphabet the alphabet, which should be a superset of the letters
    //! in \p x and \p y.
    //! \param inverses the inverses of the letters in \p alphabet.
    //!
    //! \returns The commutator \f$x^{-1}y^{-1}xy\f$.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! No checks are performed on the arguments.
    template <typename Word>
    [[nodiscard]] Word commutator_no_checks(Word const& x,
                                            Word const& y,
                                            Word const& alphabet,
                                            Word const& inverses);

    //! \brief Return the commutator of two words without checks.
    //!
    //! Returns the word \f$x^{-1}y^{-1}xy\f$. The letter `a` with index `i`
    //! in \p inverses is the inverse of the letter in
    //! `p.alphabet_v4().letters()` with index `i`.
    //!
    //! \tparam Word the type of the words.
    //!
    //! \param p the presentation.
    //! \param x the first word in the commutator.
    //! \param y the second word in the commutator.
    //! \param inverses the inverses of the letters in
    //! `p.alphabet_v4().letters()`.
    //!
    //! \returns The commutator \f$x^{-1}y^{-1}xy\f$.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! No checks are performed on the arguments.
    template <typename Word>
    [[nodiscard]] Word commutator_no_checks(Presentation<Word> const& p,
                                            Word const&               x,
                                            Word const&               y,
                                            Word const& inverses) {
      return commutator_no_checks(x, y, p.alphabet_v4().letters(), inverses);
    }

    //! \brief Return the commutator of two words without checks.
    //!
    //! Returns the word \f$x^{-1}y^{-1}xy\f$, after attempting to detect
    //! inverses from the rules in \p p, using \ref try_detect_group_inverses.
    //!
    //! \tparam Word the type of the words.
    //!
    //! \param p the presentation.
    //! \param x the first word in the commutator.
    //! \param y the second word in the commutator.
    //!
    //! \returns The commutator \f$x^{-1}y^{-1}xy\f$.
    //!
    //! \throws LibsemigroupsException if \ref try_detect_group_inverses throws.
    //!
    //! \warning
    //! No checks are performed on \p x or \p y.
    template <typename Word>
    [[nodiscard]] Word commutator_no_checks(Presentation<Word> const& p,
                                            Word const&               x,
                                            Word const&               y);

    //! \brief Check if a presentation contains a rule.
    //!
    //! This function checks if `is_rule(p, lhs, rhs)` or
    //! `is_rule(p, rhs, lhs)`.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //! \param lhs the left-hand side of the rule.
    //! \param rhs the right-hand side of the rule.
    //!
    //! \returns A value of type `bool`.
    //!
    //! \throws LibsemigroupsException if the length of \p p.rules is odd.
    //!
    //! \complexity
    //! Linear in the number of rules.
    //!
    //! \sa \ref is_rule
    template <typename Word>
    [[nodiscard]] bool contains_rule(Presentation<Word> const& p,
                                     Word const&               lhs,
                                     Word const&               rhs);

    //! \brief Find a rule.
    //!
    //! This function returns an iterator `it` pointing at the first
    //! occurrence of \p lhs in an even index position of `p.rules` such
    //! that `it + 1` points at \p rhs if it exists. If no such position
    //! exists, then `p.rules.end()` is returned.
    //!
    //! \param p the presentation.
    //! \param lhs the left-hand side of the rule.
    //! \param rhs the right-hand side of the rule.
    //!
    //! \returns An iterator.
    //!
    //! \throws LibsemigroupsException if
    //! \ref validate(Presentation<Word> const&) throws.
    template <typename Word>
    [[nodiscard]] typename std::vector<Word>::iterator
    find_rule(Presentation<Word>& p, Word const& lhs, Word const& rhs);

    //! \brief Find a rule.
    //!
    //! This function returns an iterator `it` pointing at the first
    //! occurrence of \p lhs in an even index position of `p.rules` such
    //! that `it + 1` points at \p rhs. If no such position
    //! exists, then `p.rules.end()` is returned.
    //!
    //! \param p the presentation.
    //! \param lhs the left-hand side of the rule.
    //! \param rhs the right-hand side of the rule.
    //!
    //! \returns An iterator.
    //!
    //! \throws LibsemigroupsException if
    //! \ref validate(Presentation<Word> const&) throws.
    template <typename Word>
    [[nodiscard]] typename std::vector<Word>::const_iterator
    find_rule(Presentation<Word> const& p, Word const& lhs, Word const& rhs) {
      return find_rule(const_cast<Presentation<Word>&>(p), lhs, rhs);
    }

    //! \brief Find a rule.
    //!
    //! This function returns an iterator `it` pointing at the first
    //! occurrence of \p lhs in an even index position of `p.rules` such
    //! that `it + 1` points at \p rhs. If no such position
    //! exists, then `p.rules.end()` is returned.
    //!
    //! \param p the presentation.
    //! \param lhs the left-hand side of the rule.
    //! \param rhs the right-hand side of the rule.
    //!
    //! \returns An iterator.
    //!
    //! \warning
    //! This function does no checks on its argument. In particular, it does not
    //! check that \p p is properly defined, namely that the length of
    //! `p.rules` is even. If the rule we are trying to find is not in
    //! `p.rules`, then bad things might happen.
    template <typename Word>
    [[nodiscard]] typename std::vector<Word>::iterator
    find_rule_no_checks(Presentation<Word>& p,
                        Word const&         lhs,
                        Word const&         rhs);

    //! \brief Find a rule.
    //!
    //! This function returns an iterator `it` pointing at the first
    //! occurrence of \p lhs in an even index position of `p.rules` such
    //! that `it + 1` points at \p rhs.  If no such position
    //! exists, then `p.rules.end()` is returned.
    //!
    //! \param p the presentation.
    //! \param lhs the left-hand side of the rule.
    //! \param rhs the right-hand side of the rule.
    //!
    //! \returns An iterator.
    //!
    //! \warning
    //! This function does no checks on its argument. In particular, it does not
    //! check that \p p is properly defined, namely that the length of
    //! `p.rules` is even. If the rule we are trying to find is not in
    //! `p.rules`, then bad things might happen.
    template <typename Word>
    [[nodiscard]] typename std::vector<Word>::const_iterator
    find_rule_no_checks(Presentation<Word> const& p,
                        Word const&               lhs,
                        Word const&               rhs) {
      return find_rule_no_checks(const_cast<Presentation<Word>&>(p), lhs, rhs);
    }

#ifdef LIBSEMIGROUPS_ALGLIB_ENABLED
    //! \brief Attempt to find weights such that the rules of the presentation
    //! are oriented with respect to weighted len-lex.
    //!
    //! This function attempts to find a weight for each letter in the alphabet
    //! of \p p such that, for each relation, the left-hand-side is greater than
    //! or equal to the right-hand-side with respect to weighted len-lex. If
    //! this succeeds (that is, if `has_value()` returns true when called on the
    //! returned value of this function), the \f$i\f$-th value in the vector of
    //! weights corresponds to the letter in the alphabet of \p p with index
    //! \f$i\f$.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //!
    //! \returns A \c std::optional containing a \c std::vector of weights if
    //! the search succeeds, and \c std::nullopt otherwise.
    //!
    //! \throws LibsemigroupsException if
    //! `p.throw_if_bad_alphabet_or_rules()` throws.
    template <typename Word>
    [[nodiscard]] std::optional<std::vector<size_t>>
    find_weights(Presentation<Word> const& p);
#endif  // LIBSEMIGROUPS_ALGLIB_ENABLED

    //! \brief Greedily reduce the length of the presentation using
    //! `longest_subword_reducing_length`.
    //!
    //! This function repeatedly calls \ref longest_subword_reducing_length and
    //! \ref replace_word_with_new_generator to introduce a new generator and
    //! reduce the length of the presentation \p p until
    //! \ref longest_subword_reducing_length returns the empty word.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //!
    //! \throws LibsemigroupsException if \ref longest_subword_reducing_length
    //! or \ref replace_word_with_new_generator throws.
    //! \throws LibsemigroupsException if `validate(p)` throws.
    //!
    //! \sa \ref validate(Presentation<Word> const&)
    template <typename Word>
    void greedy_reduce_length(Presentation<Word>& p);

    //! \brief Greedily reduce the length and number of generators of the
    //! presentation.
    //!
    //! This function repeatedly calls \ref longest_subword_reducing_length and
    //! \ref replace_word_with_new_generator to introduce a new generator to try
    //! to reduce the length of the presentation \p p and the number of
    //! generators. This is done until either
    //! \ref longest_subword_reducing_length returns the empty word, or the new
    //! length plus number of generators is greater than or equal to that of the
    //! presentation in the previous iteration.
    //!
    //! In the latter case, the presentation \p p gets restored to the state it
    //! was in after the previous iteration.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //!
    //! \throws LibsemigroupsException if
    //! \ref longest_subword_reducing_length or
    //! \ref replace_word_with_new_generator does.
    //!
    //! \throws LibsemigroupsException if `validate(p)` throws.
    //!
    //! \sa \ref validate(Presentation<Word> const&)
    template <typename Word>
    void greedy_reduce_length_and_number_of_gens(Presentation<Word>& p);

    //! \brief Returns the index of a rule or \ref UNDEFINED.
    //!
    //! This function returns the least even index \c i such that
    //! `p.rules[i]` equals \p lhs and `p.rules[i + 1]` equals \p rhs; or
    //! \ref UNDEFINED if there is not such rule
    //!
    //! \param p the presentation.
    //! \param lhs the left-hand side of the rule.
    //! \param rhs the right-hand side of the rule.
    //!
    //! \returns The index of the rule or \ref UNDEFINED.
    //!
    //! \throws LibsemigroupsException if
    //! \ref validate(Presentation<Word> const&) throws.
    template <typename Word>
    [[nodiscard]] size_t index_rule(Presentation<Word> const& p,
                                    Word const&               lhs,
                                    Word const&               rhs);

    //! \brief Returns the index of a rule or \ref UNDEFINED.
    //!
    //! This function returns the least even index \c i such that
    //! `p.rules[i]` equals \p lhs and `p.rules[i + 1]` equals \p rhs; or
    //! \ref UNDEFINED if there is not such rule
    //!
    //! \param p the presentation.
    //! \param lhs the left-hand side of the rule.
    //! \param rhs the right-hand side of the rule.
    //!
    //! \returns The index of the rule or \ref UNDEFINED.
    //!
    //! \warning
    //! This function does no checks on its argument. In particular, it does not
    //! check that \p p is properly defined, namely that the length of
    //! `p.rules` is even. If the rule we are trying to find is not in
    //! `p.rules`, then bad things might happen.
    template <typename Word>
    [[nodiscard]] size_t index_rule_no_checks(Presentation<Word> const& p,
                                              Word const&               lhs,
                                              Word const&               rhs);

    //! \brief Check whether a rule belongs to a presentation.
    //!
    //! This function returns \c true if \p lhs and \p rhs form a rule in \p p.
    //! That is if \p lhs occurs in an even index position in `p.rules` and
    //! \p rhs is the next item in `p.rules`.
    //!
    //! \param p the presentation.
    //! \param lhs the left-hand side of the rule.
    //! \param rhs the right-hand side of the rule.
    //!
    //! \returns Whether or not \p lhs and \p rhs form a rule in \p p.
    //!
    //! \throws LibsemigroupsException if
    //! \ref validate(Presentation<Word> const&) throws.
    template <typename Word>
    [[nodiscard]] bool is_rule(Presentation<Word> const& p,
                               Word const&               lhs,
                               Word const&               rhs) {
      return find_rule(p, lhs, rhs) != p.rules.end();
    }

    //! \brief Check whether a rule belongs to a presentation.
    //!
    //! This function returns \c true if \p lhs and \p rhs form a rule in \p p.
    //! That is if \p lhs occurs in an even index position in `p.rules` and
    //! \p rhs is the next item in `p.rules`.
    //!
    //! \param p the presentation.
    //! \param lhs the left-hand side of the rule.
    //! \param rhs the right-hand side of the rule.
    //!
    //! \returns Whether or not \p lhs and \p rhs form a rule in \p p.
    //!
    //! \warning
    //! This function does no checks on its argument. In particular, it does not
    //! check that \p p is properly defined, namely that the length of
    //! `p.rules` is even. If the rule we are trying to find is not in
    //! `p.rules`, then bad things might happen.
    template <typename Word>
    [[nodiscard]] bool is_rule_no_checks(Presentation<Word> const& p,
                                         Word const&               lhs,
                                         Word const&               rhs) {
      return find_rule_no_checks(p, lhs, rhs) != p.rules.end();
    }

    //! \brief Return `true` if the \f$1\f$-relation presentation can be
    //! strongly compressed.
    //!
    //! A \f$1\f$-relation presentation is *strongly compressible* if both
    //! relation words start with the same letter and end with the same
    //! letter. In other words, if the alphabet of the presentation \p p is
    //! \f$A\f$ and the relation words are of the form \f$aub = avb\f$ where
    //! \f$a, b\in A\f$ (possibly \f$ a = b\f$) and \f$u, v\in A ^ *\f$, then
    //! \p p is strongly compressible. See section 3.2 of
    //! \cite NybergBrodda2021aa for details.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //!
    //! \returns A value of type `bool`.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \sa
    //! * \ref strongly_compress
    // not noexcept because std::vector::operator[] isn't
    template <typename Word>
    [[nodiscard]] bool is_strongly_compressible(Presentation<Word> const& p);

    //! \brief Return the sum of the lengths of all values in the range
    //! `[first, last)`.
    //!
    //! Return the sum of the lengths of all values in the range
    //! `[first, last)`.
    //!
    //! \tparam Iterator the type of the first and second arguments (iterators).
    //! \param first iterator pointing at the first value to calculate the
    //! length of.
    //! \param last iterator pointing one beyond the last value to
    //! calculate the length of.
    //!
    //! \returns A value of type `size_t`.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    template <typename Iterator>
    [[nodiscard]] size_t length(Iterator first, Iterator last);

    //! \brief Return the sum of the lengths of the rules of \p p.
    //!
    //! Returns the sum of the lengths of the rules of \p p.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //!
    //! \returns A value of type `size_t`.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    template <typename Word>
    [[nodiscard]] size_t length(Presentation<Word> const& p) {
      return length(p.rules.cbegin(), p.rules.cend());
    }

    //! \brief Return an iterator pointing at the left-hand side of the first
    //! rule of maximal length in the given range.
    //!
    //! Returns an iterator pointing at the left-hand side of the first
    //! rule of maximal length in the given range; or \p last if the range is
    //! empty.
    //!
    //! The *length* of a rule is defined to be the sum of the lengths of its
    //! left-hand and right-hand sides.
    //!
    //! \tparam Iterator the type of the parameters.
    //! \param first left-hand side of the first rule.
    //! \param last one past the right-hand side of the last rule.
    //!
    //! \returns A value of type `Iterator`.
    //!
    //! \throws LibsemigroupsException if the distance between \p first and
    //! \p last is odd.
    template <typename Iterator>
    [[nodiscard]] Iterator longest_rule(Iterator first, Iterator last);

    //! \brief Return an iterator pointing at the left-hand side of the first
    //! rule in the presentation with maximal length.
    //!
    //! Returns an iterator pointing at the left-hand side of the first
    //! rule in the presentation with maximal length; or `p.rules.cend()` if
    //! `p.rules` is empty.
    //!
    //! The *length* of a rule is defined to be the sum of the lengths of its
    //! left-hand and right-hand sides.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //!
    //! \returns A value of type `std::vector<Word>::const_iterator`.
    //!
    //! \throws LibsemigroupsException if the length of \p p.rules is odd.
    template <typename Word>
    [[nodiscard]] typename std::vector<Word>::const_iterator
    longest_rule(Presentation<Word> const& p) {
      return longest_rule(p.rules.cbegin(), p.rules.cend());
    }

    //! \brief Return the maximum length of a rule in the given range.
    //!
    //! Returns the maximum length of a rule in the given range; or \c 0 if
    //! the range is empty.
    //!
    //! The *length* of a rule is defined to be the sum of the lengths of its
    //! left-hand and right-hand sides.
    //!
    //! \tparam Iterator the type of the parameters.
    //! \param first left-hand side of the first rule.
    //! \param last one past the right-hand side of the last rule.
    //!
    //! \returns A value of type `Iterator::value_type::size_type`.
    //!
    //! \throws LibsemigroupsException if the distance from \p first to
    //! \p last is odd.
    template <typename Iterator>
    [[nodiscard]] typename Iterator::value_type::size_type
    longest_rule_length(Iterator first, Iterator last);

    //! \brief Return the maximum length of a rule in the presentation.
    //!
    //! Returns the maximum length of a rule in the presentation; or \c 0 if
    //! there are no rules.
    //!
    //! The *length* of a rule is defined to be the sum of the lengths of its
    //! left-hand and right-hand sides.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //!
    //! \returns A value of type `Word::size_type`.
    //!
    //! \throws LibsemigroupsException if the length of \p p.rules is odd.
    template <typename Word>
    [[nodiscard]] typename Word::size_type
    longest_rule_length(Presentation<Word> const& p) {
      return longest_rule_length(p.rules.cbegin(), p.rules.cend());
    }

    //! \brief Return the common subword of the rules that would maximally
    //! reduce the length of the presentation if a new generator, equal to the
    //! subword, was added.
    //!
    //! If it is possible to find a subword \f$w\f$ of the rules \f$u_1 = v_1,
    //! \ldots, u_n = v_n\f$ such that the introduction of a new generator
    //! \f$z\f$ and the relation \f$z = w\f$ reduces the `presentation::length`
    //! of the presentation, then this function returns word
    //! \f$w\f$ yielding the largest reduction in length. If no such word can be
    //! found, then a word of length \f$0\f$ is returned.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //!
    //! \returns A value of type \p Word.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    // TODO(later) complexity
    template <typename Word>
    [[nodiscard]] Word longest_subword_reducing_length(Presentation<Word>& p);

    //! \brief Convert a monoid presentation to a semigroup presentation.
    //!
    //! This function modifies its argument in-place by replacing the empty
    //! word in all relations by a new generator, and the identity rules for
    //! that new generator. If `p.contains_empty_word()` is `false`, then the
    //! presentation is not modified and \ref UNDEFINED is returned. If a new
    //! generator is added as the identity, then this generator is returned.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //!
    //! \returns The new generator added, if any, and \ref UNDEFINED if not.
    //!
    //! \throws LibsemigroupsException if \ref replace_word or
    //! \ref add_identity_rules does.
    //! \throws LibsemigroupsException if it is not possible to add an identity
    //! distinct from \ref UNDEFINED (if for example the number of generators
    //! is close to `Word{}.max_size()`).
    template <typename Word>
    [[nodiscard]] typename Presentation<Word>::native_letter_type
    make_semigroup(Presentation<Word>& p);

    //! \brief Normalize the alphabet to \f$\{0, \ldots, n - 1\}\f$.
    //!
    //! Modify the presentation in-place so that the alphabet is \f$\{0, \ldots,
    //! n - 1\}\f$ (or equivalent) and rewrites the inverses and the rules to
    //! use this alphabet.
    //!
    //! If the alphabet is already normalized, then no changes are made to the
    //! presentation.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! No checks are performed on the arguments. See
    //! \ref normalize_alphabet(Presentation<Word>&) for the assumptions on the
    //! arguments.
    template <typename Word>
    void normalize_alphabet_no_checks(Presentation<Word>& p);

    //! \brief Normalize the alphabet to \f$\{0, \ldots, n - 1\}\f$.
    //!
    //! Modify the presentation in-place so that the alphabet is \f$\{0, \ldots,
    //! n - 1\}\f$ (or equivalent) and rewrites the rules to use this alphabet.
    //!
    //! If the alphabet is already normalized, then no changes are made to the
    //! presentation.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //!
    //! \throws LibsemigroupsException if
    //! \ref validate(Presentation<Word> const&) throws on the initial
    //! presentation.
    //!
    //! \throws LibsemigroupsException if any value \f$m\f$ such that
    //! \f$0\leq m < n\f$ cannot be represented by
    //! \ref Presentation::native_letter_type. For example, if \f$n = 129\f$,
    //! then \f$m = 128\f$ cannot be represented as an \c int8_t, since it
    //! overflows and becomes \f$-128\f$.
    template <typename Word>
    void normalize_alphabet(Presentation<Word>& p);

    //! \brief If there are rules \f$u = v\f$ and \f$v = w\f$ where \f$|w| <
    //! |v|\f$, then replace \f$u = v\f$ by \f$u = w\f$.
    //!
    //! Attempts to reduce the length of the words by finding the equivalence
    //! relation on the relation words generated by the pairs of identical
    //! relation words. If \f$\{u_1, u_2, \ldots, u_n\}\f$ are the distinct
    //! words in an equivalence class and \f$u_1\f$ is the lenlex minimum
    //! word in the class, then the relation words are replaced by \f$u_1 =
    //! u_2, u_1 = u_3, \cdots, u_1 = u_n\f$.
    //!
    //! The rules may be reordered by this function even if there are no
    //! reductions found.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to add rules to.
    //!
    //! \throws LibsemigroupsException if `p.rules.size()` is odd.
    //!
    //! \note This function is non-deterministic; different results may be
    //! obtained when compiling with clang vs gcc
    template <typename Word>
    void reduce_complements(Presentation<Word>& p);

    //! \brief Reduce the number of generators in a \f$1\f$-relation
    //! presentation to `2`.
    //!
    //! Reduce the number of generators in a \f$1\f$-relation presentation to
    //! `2`.
    //!
    //! Returns `true` if the \f$1\f$-relation presentation \p p has been
    //! modified and `false` if not.
    //!
    //! A \f$1\f$-relation presentation is *left cycle-free* if the
    //! relation words start with distinct letters. In other words, if the
    //! alphabet of the presentation \p p is \f$A\f$ and the relation words are
    //! of the form \f$au = bv\f$ where \f$a, b\in A\f$ with \f$a \neq b\f$ and
    //! \f$u, v \in A ^ *\f$, then \p p is left cycle-free. The word problem for
    //! a left cycle-free \f$1\f$-relation monoid is solvable if the word
    //! problem for the modified version obtained from this function is
    //! solvable.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //! \param index determines the choice of letter to use, `0` uses
    //! `p.rules[0].front()` and `1` uses `p.rules[1].front()` (defaults to:
    //! `0`).
    //!
    //! \returns A value of type `bool`.
    //!
    //! \throws LibsemigroupsException if \p index is not `0` or `1`.
    template <typename Word>
    [[nodiscard]] bool reduce_to_2_generators(Presentation<Word>& p,
                                              size_t              index = 0);

    //! \brief Remove duplicate rules.
    //!
    //! Removes all but one instance of any duplicate rules (if any). Note
    //! that rules of the form \f$u = v\f$ and \f$v = u\f$ (if any) are
    //! considered duplicates. Also note that the rules may be reordered by
    //! this function even if there are no duplicate rules.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //!
    //! \throws LibsemigroupsException if `p.rules.size()` is odd.
    //!
    //! \complexity
    //! Linear in the number of rules.
    template <typename Word>
    void remove_duplicate_rules(Presentation<Word>& p);

    //! \brief Remove any trivially redundant generators.
    //!
    //! If one side of any of the rules in the presentation \p p is a letter
    //! \c a and the other side of the rule does not contain \c a, then this
    //! function replaces every occurrence of \c a in every rule by the other
    //! side of the rule and remove \c a from the alphabet of \p p. This
    //! substitution is performed for every such rule in the presentation; and
    //! the trivial rules (with both sides being identical) are removed. If both
    //! sides of a rule are letters, then the greater letter is replaced by the
    //! lesser one.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //!
    //! \throws LibsemigroupsException if `validate(p)` throws.
    //!
    //! \sa \ref validate(Presentation<Word> const&)
    template <typename Word>
    void remove_redundant_generators(Presentation<Word>& p);

    //! \brief Remove rules consisting of identical words.
    //!
    //! Removes all instance of rules (if any) where the left-hand side and
    //! the right-hand side are identical.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //!
    //! \throws LibsemigroupsException if `p.rules.size()` is odd.
    //!
    //! \complexity
    //! Linear in the number of rules.
    template <typename Word>
    void remove_trivial_rules(Presentation<Word>& p);

    //! \brief Replace non-overlapping instances of a subword by another word.
    //!
    //! If \p existing and \p replacement are words, then this function
    //! replaces every non-overlapping instance of \p existing in every rule
    //! by \p replacement. The presentation \p p is changed in-place.
    //! The only pre-conditions on the arguments are that \p existing is not
    //! empty, but this is not checked.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //! \param existing the word to be replaced.
    //! \param replacement the replacement word.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! No checks are performed on the arguments. In particular, \p existing
    //! must be non-empty, but this is not checked.
    template <typename Word>
    void replace_subword_no_checks(Presentation<Word>& p,
                                   Word const&         existing,
                                   Word const&         replacement);

    //! \brief Replace non-overlapping instances of a subword by another word.
    //!
    //! If \p existing and \p replacement are words, then this function
    //! replaces every non-overlapping instance of \p existing in every rule
    //! by \p replacement. The presentation \p p is changed in-place.
    //! The only pre-conditions on the arguments are that `existing` is not
    //! empty.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //! \param existing the word to be replaced.
    //! \param replacement the replacement word.
    //!
    //! \throws LibsemigroupsException if `existing` is empty.
    // TODO(later) complexity
    template <typename Word>
    void replace_subword(Presentation<Word>& p,
                         Word const&         existing,
                         Word const&         replacement);

    //! \brief Replace non-overlapping instances of a subword by another word.
    //!
    //! Replaces every non-overlapping instance of
    //! `[first_existing, last_existing)` in every rule by
    //! `[first_replacement, last_replacement)`. The presentation \p p is
    //! changed in-place. The only pre-conditions on the arguments are that
    //! `first_existing != last_existing`.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \tparam Iterator the type of the last 4 parameters (iterators).
    //!
    //! \param p the presentation.
    //! \param first_existing an iterator pointing to the first letter of the
    //! existing subword to be replaced.
    //! \param last_existing an iterator pointing one past the last letter of
    //! the existing subword to be replaced.
    //! \param first_replacement an iterator pointing to the first letter of
    //! the replacement word.
    //! \param last_replacement an iterator pointing one past the last letter
    //! of the replacement word.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! No checks are performed on the arguments. In particular,
    //! \p first_existing must not equal \p last_existing, but this is not
    //! checked.
    template <typename Word, typename Iterator>
    void replace_subword_no_checks(Presentation<Word>& p,
                                   Iterator            first_existing,
                                   Iterator            last_existing,
                                   Iterator            first_replacement,
                                   Iterator            last_replacement);

    //! \brief Replace non-overlapping instances of a subword by another word.
    //!
    //! Replaces every non-overlapping instance of
    //! `[first_existing, last_existing)` in every rule by
    //! `[first_replacement, last_replacement)`. The presentation \p p is
    //! changed in-place. The only pre-conditions on the arguments are that
    //! `first_existing != last_existing`.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \tparam Iterator the type of the last 4 parameters (iterators).
    //!
    //! \param p the presentation.
    //! \param first_existing an iterator pointing to the first letter of the
    //! existing subword to be replaced.
    //! \param last_existing an iterator pointing one past the last letter of
    //! the existing subword to be replaced.
    //! \param first_replacement an iterator pointing to the first letter of
    //! the replacement word.
    //! \param last_replacement an iterator pointing one past the last letter
    //! of the replacement word.
    //!
    //! \throws LibsemigroupsException if `first_existing == last_existing`.
    template <typename Word, typename Iterator>
    void replace_subword(Presentation<Word>& p,
                         Iterator            first_existing,
                         Iterator            last_existing,
                         Iterator            first_replacement,
                         Iterator            last_replacement);

    //! \brief Replace instances of a word on either side of a rule by another
    //! word.
    //!
    //! If \p existing and \p replacement are words, then this function
    //! replaces every instance of \p existing in every rule of the form
    //! \p existing \f$= w\f$ or \f$w = \f$ \p existing, with the word
    //! \p replacement. The presentation \p p is changed in-place.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //! \param existing the word to be replaced.
    //! \param replacement the replacement word.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    template <typename Word>
    void replace_word(Presentation<Word>& p,
                      Word const&         existing,
                      Word const&         replacement);

    //! \brief Replace non-overlapping instances of a subword via iterators.
    //!
    //! If \f$w=\f$`[first, last)` is a word, then this function replaces
    //! every non-overlapping instance of \f$w\f$ in every rule, adds a new
    //! generator \f$z\f$, and the rule \f$w = z\f$. The new generator and
    //! rule are added even if \f$w\f$ is not a subword of any rule.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \tparam Iterator the type of \p first and \p last. It must satisfy the
    //! C++17 forward iterator requirements.
    //! \param p the presentation.
    //! \param first the start of the subword to replace.
    //! \param last one beyond the end of the subword to replace.
    //!
    //! \returns the new generator added.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! No checks are performed on the arguments. See
    //! \ref replace_word_with_new_generator for the assumptions on the
    //! arguments.
    template <typename Word, typename Iterator>
    typename Presentation<Word>::native_letter_type
    replace_word_with_new_generator_no_checks(Presentation<Word>& p,
                                              Iterator            first,
                                              Iterator            last);

    //! \brief Replace non-overlapping instances of a word with a new
    //! generator via const reference.
    //!
    //! This function replaces every non-overlapping instance (from left to
    //! right) of \p w in every rule, adds a new generator \f$z\f$, and the rule
    //! \f$w = z\f$. The new generator and rule are added even if \p w is not a
    //! subword of any rule.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //! \param w the subword to replace.
    //!
    //! \returns The new generator added.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! No checks are performed on the arguments. See
    //! \ref replace_word_with_new_generator for the assumptions on the
    //! arguments.
    // Not nodiscard we sometimes don't want the return value
    // TODO(later) complexity
    template <typename Word>
    typename Presentation<Word>::native_letter_type
    replace_word_with_new_generator_no_checks(Presentation<Word>& p,
                                              Word const&         w) {
      return replace_word_with_new_generator_no_checks(p, w.cbegin(), w.cend());
    }

    //! \brief Replace non-overlapping instances of a subword via iterators.
    //!
    //! If \f$w=\f$`[first, last)` is a word, then this function replaces
    //! every non-overlapping instance of \f$w\f$ in every rule, adds a new
    //! generator \f$z\f$, and the rule \f$w = z\f$. The new generator and
    //! rule are added even if \f$w\f$ is not a subword of any rule.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \tparam Iterator the type of \p first and \p last. It must satisfy the
    //! C++17 forward iterator requirements.
    //! \param p the presentation.
    //! \param first the start of the subword to replace.
    //! \param last one beyond the end of the subword to replace.
    //!
    //! \returns the new generator added.
    //!
    //! \throws LibsemigroupsException if `first == last`.
    //! \throws LibsemigroupsException if
    //! `p.alphabet_v4().throw_if_cannot_add_letters(1)` does.
    //! \throws LibsemigroupsException if any letter in the range from \p first
    //! to \p last is out of bounds
    // TODO(later) complexity
    // Not nodiscard we sometimes don't want the return value
    template <typename Word, typename Iterator>
    typename Presentation<Word>::native_letter_type
    replace_word_with_new_generator(Presentation<Word>& p,
                                    Iterator            first,
                                    Iterator            last);

    //! \brief Replace non-overlapping instances of a word with a new
    //! generator via const reference.
    //!
    //! This function replaces every non-overlapping instance (from left to
    //! right) of \p w in every rule, adds a new generator \f$z\f$, and the
    //! rule
    //! \f$w = z\f$. The new generator and rule are added even if \p w  is not
    //! a subword of any rule.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //! \param w the subword to replace.
    //!
    //! \returns The new generator added.
    //!
    //! \throws LibsemigroupsException if \p w is empty.
    // Not nodiscard we sometimes don't want the return value
    // TODO(later) complexity
    template <typename Word>
    typename Presentation<Word>::native_letter_type
    replace_word_with_new_generator(Presentation<Word>& p, Word const& w) {
      return replace_word_with_new_generator(p, w.cbegin(), w.cend());
    }

    //! \brief Reverse every rule.
    //!
    //! Reverse every rule.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    template <typename Word>
    void reverse(Presentation<Word>& p) {
      for (auto& rule : p.rules) {
        std::reverse(rule.begin(), rule.end());
      }
    }

    //! \brief Return an iterator pointing at the left-hand side of the first
    //! rule of minimal length in the given range.
    //!
    //! Returns an iterator pointing at the left-hand side of the first
    //! rule of minimal length in the given range; or \p last if the range is
    //! empty.
    //!
    //! The *length* of a rule is defined to be the sum of the lengths of its
    //! left-hand and right-hand sides.
    //!
    //! \tparam Iterator the type of the parameters.
    //! \param first left-hand side of the first rule.
    //! \param last one past the right-hand side of the last rule.
    //!
    //! \returns A value of type `Iterator`.
    //!
    //! \throws LibsemigroupsException if the distance between \p first and
    //! \p last is odd.
    template <typename Iterator>
    [[nodiscard]] Iterator shortest_rule(Iterator first, Iterator last);

    //! \brief Return an iterator pointing at the left-hand side of the first
    //! rule in the presentation with minimal length.
    //!
    //! Returns an iterator pointing at the left-hand side of the first
    //! rule in the presentation with minimal length; or `p.rules.cend()` if
    //! `p.rules` is empty.
    //!
    //! The *length* of a rule is defined to be the sum of the lengths of its
    //! left-hand and right-hand sides.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //!
    //! \returns A value of type `std::vector<Word>::const_iterator`.
    //!
    //! \throws LibsemigroupsException if the length of \p p.rules is odd.
    template <typename Word>
    [[nodiscard]] typename std::vector<Word>::const_iterator
    shortest_rule(Presentation<Word> const& p) {
      return shortest_rule(p.rules.cbegin(), p.rules.cend());
    }

    //! \brief Return the minimum length of a rule in the given range.
    //!
    //! Returns the minimum length of a rule in the given range; or \c 0 if
    //! there are no rules.
    //!
    //! The *length* of a rule is defined to be the sum of the lengths of its
    //! left-hand and right-hand sides.
    //!
    //! \tparam Iterator the type of the parameters.
    //! \param first left-hand side of the first rule.
    //! \param last one past the right-hand side of the last rule.
    //!
    //! \returns A value of type `Iterator::value_type::size_type`.
    //!
    //! \throws LibsemigroupsException if the distance from \p first to
    //! \p last is odd.
    template <typename Iterator>
    [[nodiscard]] typename Iterator::value_type::size_type
    shortest_rule_length(Iterator first, Iterator last);

    //! \brief Return the minimum length of a rule in the presentation.
    //!
    //! Returns the minimum length of a rule in the presentation; or \c 0 if
    //! there are no rules.
    //!
    //! The *length* of a rule is defined to be the sum of the lengths of its
    //! left-hand and right-hand sides.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //!
    //! \returns A value of type `Word::size_type`.
    //!
    //! \throws LibsemigroupsException if the length of \p p.rules is odd.
    template <typename Word>
    [[nodiscard]] typename Word::size_type
    shortest_rule_length(Presentation<Word> const& p) {
      return shortest_rule_length(p.rules.cbegin(), p.rules.cend());
    }

    //! \brief Sort the left-hand and right-hand side of each rule by lenlex.
    //!
    //! Sort each rule \f$u = v\f$ so that the left-hand side is lenlex
    //! greater than the right-hand side.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation whose rules should be sorted.
    //!
    //! \returns Whether or not any changes were made, \c true for changes,
    //! \c false for no changes.
    //!
    //! \throws LibsemigroupsException if `p.rules.size()` is odd.
    //!
    //! \complexity
    //! Linear in the number of rules.
    // Not nodiscard because sometimes we don't care
    template <typename Word>
    bool sort_each_rule(Presentation<Word>& p);

    //! \brief Sort the left-hand and right-hand side of each rule relative to
    //! \p cmp.
    //!
    //! Sort each rule \f$u = v\f$ so that the left-hand side is greater than
    //! the right-hand side with respect to \p cmp.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \tparam Compare the type of the compare function.
    //! \param p the presentation whose rules should be sorted.
    //! \param cmp the comparison function.
    //!
    //! \returns Whether or not any changes were made, \c true for changes,
    //! \c false for no changes.
    //!
    //! \throws LibsemigroupsException if `p.rules.size()` is odd.
    //!
    //! \complexity
    //! Linear in the number of rules.
    // Not nodiscard because sometimes we don't care
    template <typename Word, typename Compare>
    bool sort_each_rule(Presentation<Word>& p, Compare cmp);

    // TODO(later) is_each_rule_sorted?

    //! \brief Sort all of the rules by \p cmp.
    //!
    //! Sort the rules \f$u_1 = v_1, \ldots, u_n = v_n\f$ so that
    //! \f$u_1v_1 < \cdots < u_nv_n\f$ where \f$<\f$ is the order defined by
    //! \p cmp.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \tparam Compare the type of the compare function.
    //! \param p the presentation to sort.
    //! \param cmp the comparison function.
    //!
    //! \throws LibsemigroupsException if `p.rules.size()` is odd.
    template <typename Word, typename Compare>
    void sort_rules(Presentation<Word>& p, Compare cmp);

    //! \brief Sort all of the rules by lenlex.
    //!
    //! Sort the rules \f$u_1 = v_1, \ldots, u_n = v_n\f$ so that
    //! \f$u_1v_1 < \cdots < u_nv_n\f$ where \f$<\f$ is the lenlex order.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to sort.
    //!
    //! \throws LibsemigroupsException if `p.rules.size()` is odd.
    template <typename Word>
    void sort_rules(Presentation<Word>& p) {
      sort_rules(p, LenLexCmp());
    }

    //! \brief Strongly compress a \f$1\f$-relation presentation.
    //!
    //! Strongly compress a \f$1\f$-relation presentation.
    //!
    //! Returns `true` if the \f$1\f$-relation presentation \p p has been
    //! modified and `false` if not. The word problem is solvable for the
    //! input presentation if it is solvable for the modified version.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //!
    //! \returns A value of type `bool`.
    //!
    //! \throws LibsemigroupsException if a generated letter exceeds the maximum
    //! value that can be stored in a \ref native_letter_type.
    //! \throws LibsemigroupsException if the new alphabet exceeds
    //! `Word{}.max_size()`.
    //!
    //! \sa \ref is_strongly_compressible
    // not noexcept because is_strongly_compressible isn't
    template <typename Word>
    [[nodiscard]] bool strongly_compress(Presentation<Word>& p);

    //! \brief Throws an exception if \p inverses does not define valid
    //! inverses.
    //!
    //! This function checks if the values in \p inverses are valid semigroup
    //! inverses for `p.alphabet_v4().letters()`. Specifically, it checks that
    //! the \f$i\f$th value in \p inverses is an inverse for the \f$i\f$th
    //! value in `p.alphabet_v4().letters()`.
    //!
    //! Let \f$x_i\f$ be the \f$i\f$th letter in `p.alphabet_v4().letters()`,
    //! and let \f$y_i\f$ be the \f$i\f$th letter in \p inverses. Then this
    //! function checks that:
    //! * `p.alphabet_v4().letters()` and \p inverses contain the same
    //! letters;
    //! * \p inverses are duplicate-free;
    //! * if \f$x_i = y_j\f$, then \f$x_j = y_i\f$ and therefore that
    //! \f$(x_i^{-1})^{-1} = x_i\f$.
    //!
    //! \tparam Word the type of the words in the presentation and of
    //! \p inverses.
    //! \param p the presentation.
    //! \param inverses the proposed inverses for `p.alphabet_v4().letters()`.
    //!
    //! \throws LibsemigroupsException if any of the conditions listed above
    //! do not hold.
    //!
    //! \complexity Linear in the length of \p inverses on average, worst case
    //! quadratic.
    template <typename Word>
    void throw_if_bad_inverses(Presentation<Word> const& p,
                               Word const&               inverses);

    //! \brief Throws an exception if the argument \p inverses does not define
    //! valid inverses for \p letters.
    //!
    //! This function checks if the values in \p inverses are valid semigroup
    //! inverses for \p letters. Specifically, it checks that the \f$i\f$th
    //! value in \p inverses is an inverse for the \f$i\f$th value in `letters`.
    //!
    //! Let \f$x_i\f$ be the \f$i\f$th letter in \p letters, and
    //! let \f$y_i\f$ be the \f$i\f$th letter in \p inverses. Then this
    //! function checks that:
    //! * every letter in \p letters belongs to `p.alphabet_v4().letters()`;
    //! * \p letters and \p inverses contain the same letters;
    //! * \p letters and \p inverses are duplicate-free;
    //! * if \f$x_i = y_j\f$, then \f$x_j = y_i\f$ and therefore that
    //! \f$(x_i^{-1})^{-1} = x_i\f$.
    //!
    //! \tparam Word the type of the words in the presentation and of
    //! \p letters and \p inverses.
    //! \param p the presentation.
    //! \param letters the letters in the alphabet.
    //! \param inverses the proposed inverses for \p letters.
    //!
    //! \throws LibsemigroupsException if any of the conditions listed above
    //! do not hold.
    //!
    //! \complexity Linear in the length of \p inverses on average, worst case
    //! quadratic.
    template <typename Word>
    void throw_if_bad_inverses(Presentation<Word> const& p,
                               Word const&               letters,
                               Word const&               inverses);

    //! \brief Check rules against the alphabet of \p p.
    //!
    //! Check if every rule of in `[first, last)` consists of letters
    //! belonging to the alphabet of \p p.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \tparam Iterator the type of the second and third arguments.
    //! \param p the presentation whose alphabet is being checked against.
    //! \param first iterator pointing at the first rule to check.
    //! \param last iterator pointing one beyond the last rule to check.
    //!
    //! \throws LibsemigroupsException if any word contains a letter not in
    //! `p.alphabet_v4().letters()`.
    //!
    //! \complexity
    //! Worst case \f$O(mnt)\f$ where \f$m\f$ is the length of the longest
    //! word, \f$n\f$ is the size of the \p p 's alphabet and \f$t\f$ is the
    //! distance between \p first and \p last.
    template <typename Word, typename Iterator>
    void throw_if_bad_rules(Presentation<Word> const& p,
                            Iterator                  first,
                            Iterator                  last) {
      detail::throw_if_bad_rules(p, first, last);
    }

    //! \brief Return the code that would create a presentation to be used
    //! with ACE.
    //!
    //! This function returns the string of ACE input that could be used to
    //! create an object with the same alphabet and rules as \p p.
    //!
    //! \param p the presentation.
    //!
    //! \returns A string containing ACE input file content.
    //!
    //! \throws LibsemigroupsException if
    //! `p.alphabet_v4().throw_if_duplicate_letters()` throws.
    //! \throws LibsemigroupsException if any of the letters in the alphabet
    //! of \p p are not lowercase.
    //! \throws LibsemigroupsException if the length of \p p.rules is odd.
    //!
    //! \note ACE assumes that presentations are group presentations, where
    //! the alphabet consists of lowercase letters, and inverses
    //! correspond to the equivalent uppercase letters. Therefore, a valid ACE
    //! presentation may not be a valid libsemigroups presentation; for
    //! example, it is possible for relations in an ACE presentation to
    //! contain uppercase letters that are not explicitly named as generators,
    //! as long as their lowercase counterparts are listed as generators.
    [[nodiscard]] std::string to_ace_string(Presentation<std::string> const& p);

    //! \brief Return the code that would create a presentation to be used
    //! with ACE.
    //!
    //! This function returns the string of ACE input that could be used to
    //! create an object with the same alphabet and rules as \p p. The words
    //! in the relations of \p are converted into strings using
    //! \ref words::human_readable_letter.
    //!
    //! \param p the presentation.
    //!
    //! \returns A string containing ACE input file content.
    //!
    //! \throws LibsemigroupsException if
    //! `to_ace_string(to<Presentation<std::string>>(p))` would throw.
    //!
    //! \note ACE assumes that presentations are group presentations, where
    //! the alphabet consists of lowercase letters, and inverses
    //! correspond to the equivalent uppercase letters. Therefore, a valid ACE
    //! presentation may not be a valid libsemigroups presentation; for
    //! example, it is possible for relations in an ACE presentation to
    //! contain uppercase letters that are not explicitly named as generators,
    //! as long as their lowercase counterparts are listed as generators.
    //! words::human_readable_letter
    [[nodiscard]] std::string to_ace_string(Presentation<word_type> const& p);

    //! \brief Return the code that would create a presentation in GAP.
    //!
    //! This function returns the string of GAP code that could be used to
    //! create an object with the same alphabet and rules as \p p in GAP.
    //! Presentations in GAP are created by taking quotients of free
    //! semigroups or monoids.
    //!
    //! \param p the presentation.
    //! \param var_name the name of the variable to be used in GAP (defaults
    //! to
    //! `"S"`).
    //!
    //! \returns A string containing GAP input.
    [[nodiscard]] std::string to_gap_string(Presentation<word_type> const& p,
                                            std::string const& var_name = "S");

    //! \brief Return the code that would create a presentation in GAP.
    //!
    //! This function returns the string of GAP code that could be used to
    //! create an object with the same alphabet and rules as \p p in GAP.
    //! Presentations in GAP are created by taking quotients of free
    //! semigroups or monoids.
    //!
    //! \param p the presentation.
    //! \param var_name the name of the variable to be used in GAP (defaults
    //! to
    //! `"S"`).
    //!
    //! \returns A string containing GAP input.
    [[nodiscard]] std::string to_gap_string(Presentation<std::string> const& p,
                                            std::string const& var_name = "S");

    //! \brief Return a representation of a presentation to appear in the
    //! reporting output.
    //!
    //! Return a representation of a presentation that will appear in the
    //! reporting output. The information that is provided is:
    //! - the size of the alphabet (`|A|`);
    //! - the number of rules (`|R|`);
    //! - the range of values of the lengths of the rules (`|u| +  |v|`); and
    //! - the sum of the lengths of the rules (`∑(|u| + |v|)`).
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //!
    //! \returns A value of type `std::string`.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \par Example
    //! \code
    //! Presentation<std::string> p;
    //! presentation::to_report_string(p);
    //! // "|A| = 0, |R| = 0, |u| + |v| ∈ [0, 0], ∑(|u| + |v|) = 0"
    //! \endcode
    template <typename Word>
    [[nodiscard]] std::string to_report_string(Presentation<Word> const& p);

    //! \brief Try to detect group inverses.
    //!
    //! This function tries to deduce group theoretic inverses defined by the
    //! rules of the presentation \p p as following: the rules of the
    //! presentation where one side has length 2 and the other has length 0
    //! are detected. For any such rule we remember that the first letter is a
    //! possible inverse of the second. If rules of the form `ab=1` and `ba=1`
    //! are detected, then \c a has inverse \c b and vice versa. If there are
    //! multiple different such rules and we deduce conflicting values for the
    //! inverse of a letter, then an exception is thrown.
    //!
    //! Those letters where an inverse is detected are pushed into the back of
    //! the parameter \p letters, and the detected inverse is pushed into
    //! \p inverses. The parameters \p letters and \p inverses are modified
    //! in-place, and are not cleared before adding letters or their inverses.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //! \param letters the word to contain the letters with inverses.
    //! \param inverses the word to contain the inverses found.
    //!
    //! \throws LibsemigroupsException if
    //! \ref validate(Presentation<Word> const&) throws.
    //! \throws LibsemigroupsException if conflicting inverses for any letter
    //! are detected.
    template <typename Word>
    void try_detect_group_inverses(Presentation<Word> const& p,
                                   Word&                     letters,
                                   Word&                     inverses);

    //! \brief Try to detect group inverses.
    //!
    //! This function constructs two \c Word objects to store the letters and
    //! inverses, performs
    //! \ref try_detect_group_inverses(Presentation<Word>const&, Word&, Word&)
    //! and then returns the result \c pair as a std::pair where:
    //!
    //! * `pair.first` is the list of letters such that an inverse was
    //! detected;
    //! * `pair.second` is the list of inverses of the letters in `pair.first`
    //! (where the letter in position \c i is the inverse of `pair.first[i]`,
    //! and vice versa).
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //!
    //! \returns A std::pair as described above.
    //!
    //! \throws LibsemigroupsException if
    //! \ref validate(Presentation<Word> const&) throws.
    //! \throws LibsemigroupsException if conflicting inverses for any letter
    //! are detected.
    template <typename Word>
    [[nodiscard]] std::pair<Word, Word>
    try_detect_group_inverses(Presentation<Word> const& p);

  }  // namespace presentation

  ////////////////////////////////////////////////////////////////////////
  // Helpers in the global libsemigroups namespace
  ////////////////////////////////////////////////////////////////////////

  //! \ingroup presentations_group
  //!
  //! \brief Return a human readable representation of a presentation.
  //!
  //! This function returns a human readable representation of a presentation.
  //!
  //! \tparam Word the type of the words in the presentation.
  //! \param p the presentation.
  //!
  //! \returns A string containing a human readable representation.
  //!
  //! \exceptions
  //! \no_libsemigroups_except
  template <typename Word>
  [[nodiscard]] std::string to_human_readable_repr(Presentation<Word> const& p);

  //! \ingroup presentations_group
  //!
  //! \brief Compare for equality.
  //!
  //! Returns \c true if \p lhop equals \p rhop by comparing the
  //! the alphabets and the rules.
  //!
  //! \tparam Word the type of the words in the presentations.
  //! \param lhop a presentation that is to be compared.
  //! \param rhop a presentation that is to be compared.
  //!
  //! \returns A value of type \c bool.
  //!
  //! \exceptions
  //! \no_libsemigroups_except
  //!
  //! \complexity
  //! At worst linear in the sum of the alphabet size, and
  //! \ref presentation::length of \p lhop and/or \p rhop.
  // TODO(later) also we could do a more sophisticated version of this
  template <typename Word>
  [[nodiscard]] bool operator==(Presentation<Word> const& lhop,
                                Presentation<Word> const& rhop) {
    return lhop.alphabet_v4().letters() == rhop.alphabet_v4().letters()
           && lhop.rules == rhop.rules;
  }

  //! \ingroup presentations_group
  //!
  //! \brief Compare for inequality.
  //!
  //! Returns \c true if \p lhop does not equal \p rhop by comparing the
  //! the alphabets and the rules.
  //!
  //! \tparam Word the type of the words in the presentations.
  //! \param lhop a presentation that is to be compared.
  //! \param rhop a presentation that is to be compared.
  //!
  //! \returns A value of type \c bool.
  //!
  //! \exceptions
  //! \no_libsemigroups_except
  //!
  //! \complexity
  //! At worst linear in the sum of the alphabet size, and
  //! \ref presentation::length of \p lhop and/or \p rhop.
  template <typename Word>
  [[nodiscard]] bool operator!=(Presentation<Word> const& lhop,
                                Presentation<Word> const& rhop) {
    return !(lhop == rhop);
  }

  // NOTE: This stuff is in the v4 namespace because it used to be in
  // to-presentation.hpp but due to header include difficulties, we decided to
  // put it back here.
  namespace v4 {
    ////////////////////////////////////////////////////////////////////////
    // Presentation + function -> Presentation
    ////////////////////////////////////////////////////////////////////////

    template <typename Result, typename Word, typename Func>
    [[nodiscard]] auto
    to(Presentation<Word> const& p, Func&& f) -> std::enable_if_t<
        std::is_same_v<Presentation<typename Result::native_word_type>, Result>,
        Result>;

    ////////////////////////////////////////////////////////////////////////
    // Presentation -> Presentation
    ////////////////////////////////////////////////////////////////////////

    template <typename Result, typename Word>
    [[nodiscard]] auto to(Presentation<Word> const& p) -> std::enable_if_t<
        std::is_same_v<Presentation<typename Result::native_word_type>, Result>
            && !std::is_same_v<typename Result::native_word_type, Word>,
        Result>;

    // This function is documented above because Doxygen conflates these two
    // functions.
    template <typename Result, typename Word>
    [[nodiscard]] auto to(Presentation<Word> const& p) noexcept
        -> std::enable_if_t<std::is_same_v<Presentation<Word>, Result>,
                            Result const&> {
      return p;
    }
  }  // namespace v4
}  // namespace libsemigroups

// Must include this header here!!
#include "detail/presentation-helpers.hpp"
#include "presentation-helpers.tpp"

#endif  // LIBSEMIGROUPS_PRESENTATION_HELPERS_HPP_
