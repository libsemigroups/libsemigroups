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
#include "constants.hpp"           // for UNDEFINED, POSITIVE_...
#include "debug.hpp"               // for LIBSEMIGROUPS_ASSERT
#include "exception.hpp"           // for throw_if_duplicates
#include "order.hpp"               // for lenlex_cmp, LenLexCmp
#include "presentation-class.hpp"  // for throw_if_odd_number_...
#include "ranges.hpp"              // for seq, chain, operator|
#include "types.hpp"               // for word_type
#include "ukkonen.hpp"             // for Ukkonen, add_words
#include "words-helpers.hpp"       // for human_readable_letter

#include "detail/fmt.hpp"     // for format
#include "detail/print.hpp"   // for to_printable
#include "detail/string.hpp"  // for group_digits, maximu...
#include "detail/uf.hpp"      // for Duf

namespace libsemigroups {

  //! \ingroup presentations_group
  //!
  //! \brief Namespace for Presentation helper functions.
  //!
  //! Defined in `presentation.hpp`.
  //!
  //! This namespace contains various helper functions for the class
  //! \ref Presentation. These functions could be functions of \ref Presentation
  //! but they only use public member functions of \ref Presentation, and so
  //! they are declared as free functions instead.
  namespace presentation {

    //! \brief Throw if the distance between iterators is not even.
    //!
    //! This function throws an exception if the distance between \p first and
    //! \p last is not an even number.
    //!
    //! \tparam Iterator the type of the arguments.
    //!
    //! \param first iterator pointing at the first words.
    //! \param last iterator pointing one beyond the last word.
    //!
    //! \throws LibsemigroupsException if the distance from \p first to \p last
    //! is not even.
    // TODO deprecate
    template <typename Iterator>
    void throw_if_odd_number_of_rules(Iterator first, Iterator last) {
      detail::throw_if_odd_number_of_rules(first, last);
    }

    //! \brief Throw if the number of words in a presentation is odd.
    //!
    //! This function throws an exception if number of words in `p.rules` is
    //! odd.
    //!
    //! \tparam Word the type of the words in the Presentation \p p.
    //!
    //! \param p the presentation to check.
    //!
    //! \throws LibsemigroupsException if the number of words in `p.rules`
    //! is not even.
    // TODO deprecate
    template <typename Word>
    void throw_if_odd_number_of_rules(Presentation<Word> const& p) {
      detail::throw_if_odd_number_of_rules(p.rules.cbegin(), p.rules.cend());
    }

    //! \brief Throws if the presentation isn't normalized.
    //!
    //! This function throws a LibsemigroupsException if the
    //! \ref Presentation::alphabet of \p p is not `0` to
    //! `p.alphabet().size() - 1`.
    //!
    //! The second parameter \p arg is used in the formatting of the exception
    //! message to specify which parameter the presentation \p p corresponds to
    //! in the calling function.
    //!
    //! \param p the presentation to check.
    //! \param arg the position of \p p in calling function's argument list
    //! (defaults to `"1st"`).
    //!
    //! \throws LibsemigroupsException if the alphabet of \p p is not `0` to
    //! `p.alphabet.size()`.
    //!
    //! \sa \ref is_normalized.
    template <typename Word>
    void throw_if_not_normalized(Presentation<Word> const& p,
                                 std::string_view          arg = "1st");

    //! \brief Check if the presentation is normalized.
    //!
    //! This function returns `true` if the \ref Presentation::alphabet of
    //! \p p is `0` to `p.alphabet().size() - 1` and `false` otherwise.
    //!
    //! \param p the presentation to check.
    //!
    //! \returns Whether or not the presentation \p p is normalized.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \sa \ref throw_if_not_normalized.
    template <typename Word>
    [[nodiscard]] bool is_normalized(Presentation<Word> const& p);

    //! \brief Check rules against the alphabet of \p p.
    //!
    //! Check if every rule of in `[first, last)` consists of letters belonging
    //! to the alphabet of \p p.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \tparam Iterator the type of the second and third arguments.
    //! \param p the presentation whose alphabet is being checked against.
    //! \param first iterator pointing at the first rule to check.
    //! \param last iterator pointing one beyond the last rule to check.
    //!
    //! \throws LibsemigroupsException if any word contains a letter not in
    //! `p.alphabet()`.
    //!
    //! \complexity
    //! Worst case \f$O(mnt)\f$ where \f$m\f$ is the length of the longest
    //! word, \f$n\f$ is the size of the \p p 's alphabet and \f$t\f$ is the
    //! distance between \p first and \p last.
    // TODO deprecate
    template <typename Word, typename Iterator>
    void throw_if_bad_rules(Presentation<Word> const& p,
                            Iterator                  first,
                            Iterator                  last) {
      // TODO(0) check if there are an odd number of rules
      for (auto it = first; it != last; ++it) {
        p.throw_if_empty_word_not_allowed(it->cbegin(), it->cend());
        p.alphabet_v4().throw_if_letter_not_in_alphabet(it->cbegin(),
                                                        it->cend());
      }
    }

    //! \brief Throws an exception if \p inverses fails the inverse consistency
    //! checks for \p alphabet.
    //!
    //! Checks that \p alphabet and \p inverses have the same length, that
    //! \p inverses contains no duplicate letters, and that whenever the
    //! \f$i\f$th letter of \p inverses is the \f$j\f$th letter of \p alphabet,
    //! the \f$j\f$th letter of \p inverses is the \f$i\f$th letter of
    //! \p alphabet. In other words, the inverse map is checked to be an
    //! involution wherever it maps into \p alphabet.
    //!
    //! \tparam Word the type of \p alphabet and \p inverses.
    //!
    //! \param alphabet the alphabet.
    //! \param inverses the proposed inverses for \p alphabet.
    //!
    //! \throws LibsemigroupsException if \p alphabet and \p inverses have
    //! different lengths, if \p inverses contains a duplicate letter, or if
    //! the inverse map fails the consistency check described above.
    //!
    //! \complexity
    //! Worst case \f$O(n^2)\f$ where \f$n\f$ is the length of \p alphabet.
    //!
    //! \note
    //! This function does not check that \p alphabet is duplicate-free or that
    //! every letter in \p inverses belongs to \p alphabet. Callers requiring
    //! these checks should perform them separately or use an overload taking a
    //! \ref Presentation.
    // TODO deprecate and move into detail
    template <typename Word>
    void throw_if_bad_inverses(Word const& alphabet, Word const& inverses);

    //! \brief Throws an exception if \p inverses does not define valid
    //! inverses.
    //!
    //! This function checks if the values in \p inverses are valid semigroup
    //! inverses for `p.alphabet()`. Specifically, it checks that the \f$i\f$th
    //! value in \p inverses is an inverse for the \f$i\f$th value in
    //! `p.alphabet()`.
    //!
    //! Let \f$x_i\f$ be the \f$i\f$th letter in `p.alphabet()`, and
    //! let \f$y_i\f$ be the \f$i\f$th letter in \p inverses. Then this function
    //! checks that:
    //! * `p.alphabet()` and \p inverses contain the same letters;
    //! * \p inverses are duplicate-free;
    //! * if \f$x_i = y_j\f$, then \f$x_j = y_i\f$ and therefore that
    //! \f$(x_i^{-1})^{-1} = x_i\f$.
    //!
    //! \tparam Word the type of the words in the presentation and of
    //! \p inverses.
    //! \param p the presentation.
    //! \param inverses the proposed inverses for `p.alphabet()`.
    //!
    //! \throws LibsemigroupsException if any of the conditions listed above
    //! do not hold.
    // TODO deprecate and move into detail
    template <typename Word>
    void throw_if_bad_inverses(Presentation<Word> const& p,
                               Word const&               inverses) {
      p.alphabet_v4().throw_if_letter_not_in_alphabet(inverses.begin(),
                                                      inverses.end());
      throw_if_bad_inverses(p.alphabet(), inverses);
    }

    //! \brief Throws an exception if the argument \p inverses does not define
    //! valid inverses for \p letters.
    //!
    //! This function checks if the values in \p inverses are valid semigroup
    //! inverses for \p letters. Specifically, it
    //! checks that the \f$i\f$th value in \p inverses is an inverse for the
    //! \f$i\f$th value in `letters`.
    //!
    //! Let \f$x_i\f$ be the \f$i\f$th letter in \p letters, and
    //! let \f$y_i\f$ be the \f$i\f$th letter in \p inverses. Then this function
    //! checks that:
    //! * every letter in \p letters belongs to `p.alphabet()`;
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
    // TODO deprecate and move into detail
    template <typename Word>
    void throw_if_bad_inverses(Presentation<Word> const& p,
                               Word const&               letters,
                               Word const&               inverses);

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
    //! letters not belonging to `p.alphabet()`.
    template <typename Word>
    void add_rule(Presentation<Word>& p, Word const& lhop, Word const& rhop) {
      p.add_rule(lhop.begin(), lhop.end(), rhop.begin(), rhop.end());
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
    //! belonging to `p.alphabet()`.
    template <typename Word, typename Iterator>
    void add_rules(Presentation<Word>& p, Iterator first, Iterator last) {
      for (auto it = first; it != last; it += 2) {
        add_rule(p, *it, *(it + 1));
      }
    }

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
    //! presentation are performed.
    template <typename Word, typename Iterator>
    void add_rules_no_checks(Presentation<Word>& p,
                             Iterator            first,
                             Iterator            last) {
      for (auto it = first; it != last; it += 2) {
        add_rule_no_checks(p, *it, *(it + 1));
      }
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
      add_rules_no_checks(p, q.rules.cbegin(), q.rules.cend());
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
    //! \throws LibsemigroupsException if any rule contains any letters not
    //! belonging to `p.alphabet()`.
    template <typename Word>
    void add_rules(Presentation<Word>& p, Presentation<Word> const& q) {
      add_rules(p, q.rules.cbegin(), q.rules.cend());
    }

    //! \brief Check if a presentation contains a rule.
    //!
    //! Checks if the rule with left-hand side \p lhs and right-hand side \p rhs
    //! is contained in \p p.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //! \param lhs the left-hand side of the rule.
    //! \param rhs the right-hand side of the rule.
    //!
    //! \returns A value of type `bool`.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \complexity
    //! Linear in the number of rules.
    template <typename Word>
    [[nodiscard]] bool contains_rule(Presentation<Word>& p,
                                     Word const&         lhs,
                                     Word const&         rhs);

    //! \brief Add rules for an identity element.
    //!
    //! Adds rules of the form \f$ae = ea = a\f$ for every letter \f$a\f$ in
    //! the alphabet of \p p, and where \f$e\f$ is the second parameter.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to add rules to.
    //! \param e the identity element.
    //!
    //! \throws LibsemigroupsException if \p e is not a letter in
    //! `p.alphabet()`.
    //!
    //! \complexity
    //! Linear in the number of rules.
    template <typename Word>
    void add_identity_rules(Presentation<Word>&                             p,
                            typename Presentation<Word>::native_letter_type e);

    //! \brief Add rules for a zero element.
    //!
    //! Adds rules of the form \f$az = za = z\f$ for every letter \f$a\f$ in
    //! the alphabet of \p p, and where \f$z\f$ is the second parameter.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to add rules to.
    //! \param z the zero element.
    //!
    //! \throws LibsemigroupsException if \p z is not a letter in
    //! `p.alphabet()`.
    //!
    //! \complexity
    //! Linear in the number of rules.
    template <typename Word>
    void add_zero_rules(Presentation<Word>&                             p,
                        typename Presentation<Word>::native_letter_type z);

    //! \brief Add rules for inverses.
    //!
    //! The letter \c a with index \c i in \p vals is the inverse of the
    //! letter in `alphabet()` with index \c i. The rules added are \f$a_ib_i
    //! = e\f$ where the alphabet is \f$\{a_1, \ldots, a_n\}\f$; the 2nd
    //! parameter \p vals is \f$\{b_1, \ldots, b_n\}\f$; and \f$e\f$ is the
    //! 3rd parameter.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to add rules to.
    //! \param vals the inverses.
    //! \param e the identity element (defaults to \ref UNDEFINED, meaning use
    //! the empty word).
    //!
    //! \throws LibsemigroupsException if any of the following apply:
    //! * the length of \p vals is not equal to `alphabet().size()`;
    //! * the letters in \p vals are not exactly those in `alphabet()`
    //! (perhaps in a different order);
    //! * \f$(a_i ^ {-1}) ^ {-1} = a_i\f$ does not hold for some \f$i\f$;
    //! * \f$e ^ {-1} = e\f$ does not hold
    //!
    //! \complexity
    //! \f$O(n)\f$ where \f$n\f$ is `p.alphabet().size()`.
    // TODO(v4): split into two overloads one with "e" and one without
    template <typename Word>
    void add_inverse_rules(Presentation<Word>&                             p,
                           Word const&                                     vals,
                           typename Presentation<Word>::native_letter_type e
                           = UNDEFINED);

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

    //! \brief Sort the left-hand and right-hand side of each rule by lenlex.
    //!
    //! Sort each rule \f$u = v\f$ so that the left-hand side is lenlex
    //! greater than the right-hand side.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation whose rules should be sorted.
    //!
    //! \throws LibsemigroupsException if `p.rules.size()` is odd.
    //!
    //! \complexity
    //! Linear in the number of rules.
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
    //! \throws LibsemigroupsException if `p.rules.size()` is odd.
    //!
    //! \complexity
    //! Linear in the number of rules.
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
    bool are_rules_sorted(Presentation<Word> const& p, Compare cmp);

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
    bool are_rules_sorted(Presentation<Word> const& p) {
      return are_rules_sorted(p, LenLexCmp());
    }

    //! \brief Return the longest common subword of the rules.
    //!
    //! If it is possible to find a subword \f$w\f$ of the rules \f$u_1 = v_1,
    //! \ldots, u_n = v_n\f$ such that the introduction of a new generator
    //! \f$z\f$ and the relation \f$z = w\f$ reduces the `presentation::length`
    //! of the presentation, then this function returns the longest such word
    //! \f$w\f$. If no such word can be found, then a word of length \f$0\f$ is
    //! returned.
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
    Word longest_subword_reducing_length(Presentation<Word>& p);

    //! \brief Replace non-overlapping instances of a subword via iterators.
    //!
    //! If \f$w=\f$`[first, last)` is a word, then this function replaces
    //! every non-overlapping instance of \f$w\f$ in every rule, adds a new
    //! generator \f$z\f$, and the rule \f$w = z\f$. The new generator and
    //! rule are added even if \f$w\f$ is not a subword of any rule.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \tparam Iterator the type of the 2nd and 3rd parameters (iterators).
    //! \param p the presentation.
    //! \param first the start of the subword to replace.
    //! \param last one beyond the end of the subword to replace.
    //!
    //! \throws LibsemigroupsException if `first == last`.
    // TODO(later) complexity
    template <typename Word, typename Iterator>
    typename Presentation<Word>::native_letter_type
    replace_word_with_new_generator(Presentation<Word>& p,
                                    Iterator            first,
                                    Iterator            last);

    //! \brief Replace non-overlapping instances of a word with a new generator
    //! via const reference.
    //!
    //! This function replaces every non-overlapping instance (from left to
    //! right) of \p w in every rule, adds a new generator \f$z\f$, and the rule
    //! \f$w = z\f$. The new generator and rule are added even if \p w  is not a
    //! subword of any rule.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //! \param w the subword to replace.
    //!
    //! \returns The new generator added.
    //!
    //! \throws LibsemigroupsException if \p w is empty.
    // TODO(later) complexity
    template <typename Word>
    typename Presentation<Word>::native_letter_type
    replace_word_with_new_generator(Presentation<Word>& p, Word const& w) {
      return replace_word_with_new_generator(p, w.cbegin(), w.cend());
    }

    //! \brief Replace non-overlapping instances of a subword by another word.
    //!
    //! If \p existing and \p replacement are words, then this function
    //! replaces every non-overlapping instance of \p existing in every rule
    //! by \p replacement. The presentation \p p is changed in-place.
    //!
    //! \tparam Word the type of the words in the presentation.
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
    //! `[first_replacement, last_replacement)`. The presentation \p p  is
    //! changed in-place
    //!
    //! \tparam Iterator1 the type of the first two parameters (iterators, or
    //! pointers).
    //! \tparam Iterator2 the type of the second two parameters (iterators,
    //! or pointers).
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
    template <typename Word, typename Iterator1, typename Iterator2>
    void replace_subword(Presentation<Word>& p,
                         Iterator1           first_existing,
                         Iterator1           last_existing,
                         Iterator2           first_replacement,
                         Iterator2           last_replacement);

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
    size_t length(Iterator first, Iterator last);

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
    size_t length(Presentation<Word> const& p) {
      return length(p.rules.cbegin(), p.rules.cend());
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

    //! \brief Reverse every rule.
    //!
    //! Reverse every rule.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p an rvalue reference for a presentation.
    //!
    //! \returns An rvalue reference to the reversed presentation.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    // This is the only place that JDE can find where a helper that modifies its
    // first argument is not void. This is deliberate, since if we weren't to
    // return anything, the first parameter would go out of scope immediately
    // after this call and this function would be pointless.
    template <typename Word>
    Presentation<Word>&& reverse(Presentation<Word>&& p) {
      for (auto& rule : p.rules) {
        std::reverse(rule.begin(), rule.end());
      }
      return std::move(p);
    }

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
    //! \ref Presentation::throw_if_bad_alphabet_or_rules throws on the initial
    //! presentation.
    template <typename Word>
    void normalize_alphabet(Presentation<Word>& p);
    // TODO(later) any function that touches the alphabet requires a version of
    // InversePresentation, which also touches the inverses

    //! \brief Change or re-order the alphabet without checking.
    //!
    //! This function replaces `p.alphabet()` with \p new_alphabet and
    //! re-writes the rules in \p p using the new alphabet.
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

    //! \copydoc change_alphabet(Presentation<Word>&, Word const&)
    template <typename Word>
    void change_alphabet(Presentation<Word>& p, Word&& new_alphabet);

    //! \brief Change or re-order the alphabet.
    //!
    //! This function replaces `p.alphabet()` with \p new_alphabet, where
    //! possible, and re-writes the rules in the presentation using the new
    //! alphabet.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //! \param new_alphabet the replacement alphabet.
    //!
    //! \throws LibsemigroupsException if:
    //! * \ref Presentation::throw_if_bad_alphabet_or_rules throws on the
    //!   initial presentation;
    //! * the size of `p.alphabet()` and \p new_alphabet do not agree;
    //! * \p new_alphabet contains duplicate letters; or
    //! * \p new_alphabet is passed as an rvalue and refers to an element of
    //!   `p.rules`.
    template <typename Word>
    void change_alphabet(Presentation<Word>& p, Word const& new_alphabet) {
      // Call the rvalue ref version
      change_alphabet(p, Word(new_alphabet));
    }

    //! \brief Return an iterator pointing at the left-hand side of the first
    //! rule of maximal length in the given range.
    //!
    //! Returns an iterator pointing at the left-hand side of the first
    //! rule of maximal length in the given range.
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
    Iterator longest_rule(Iterator first, Iterator last);

    //! \brief Return an iterator pointing at the left-hand side of the first
    //! rule in the presentation with maximal length.
    //!
    //! Returns an iterator pointing at the left-hand side of the first
    //! rule in the presentation with maximal length.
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
    typename std::vector<Word>::const_iterator
    longest_rule(Presentation<Word> const& p) {
      return longest_rule(p.rules.cbegin(), p.rules.cend());
    }

    //! \brief Return an iterator pointing at the left-hand side of the first
    //! rule of minimal length in the given range.
    //!
    //! Returns an iterator pointing at the left-hand side of the first
    //! rule of minimal length in the given range.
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
    Iterator shortest_rule(Iterator first, Iterator last);

    //! \brief Return an iterator pointing at the left-hand side of the first
    //! rule in the presentation with minimal length.
    //!
    //! Returns an iterator pointing at the left-hand side of the first
    //! rule in the presentation with minimal length.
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
    typename std::vector<Word>::const_iterator
    shortest_rule(Presentation<Word> const& p) {
      return shortest_rule(p.rules.cbegin(), p.rules.cend());
    }

    //! \brief Return the maximum length of a rule in the given range.
    //!
    //! Returns the maximum length of a rule in the given range.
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
    //! \throws LibsemigroupsException if the length of \p p.rules is odd.
    template <typename Iterator>
    typename Iterator::value_type::size_type longest_rule_length(Iterator first,
                                                                 Iterator last);

    //! \brief Return the maximum length of a rule in the presentation.
    //!
    //! Returns the maximum length of a rule in the presentation.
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
    typename Word::size_type longest_rule_length(Presentation<Word> const& p) {
      return longest_rule_length(p.rules.cbegin(), p.rules.cend());
    }

    //! \brief Return the minimum length of a rule in the given range.
    //!
    //! Returns the minimum length of a rule in the given range.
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
    //! \throws LibsemigroupsException if the length of \p p.rules is odd.
    template <typename Iterator>
    typename Iterator::value_type::size_type
    shortest_rule_length(Iterator first, Iterator last);

    //! \brief Return the minimum length of a rule in the presentation.
    //!
    //! Returns the minimum length of a rule in the presentation.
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
    typename Word::size_type shortest_rule_length(Presentation<Word> const& p) {
      return shortest_rule_length(p.rules.cbegin(), p.rules.cend());
    }

    //! \brief Remove any trivially redundant generators.
    //!
    //! If one side of any of the rules in the presentation \p p is a letter
    //! \c a and the other side of the rule does not contain \c a, then this
    //! function replaces every occurrence of \c a in every rule by the other
    //! side of the rule. This substitution is performed for every such
    //! rule in the presentation; and the trivial rules (with both sides being
    //! identical) are removed. If both sides of a rule are letters, then the
    //! greater letter is replaced by the lesser one.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //!
    //! \throws LibsemigroupsException if `p.rules.size()` is odd.
    template <typename Word>
    void remove_redundant_generators(Presentation<Word>& p);

    //! \brief Return the first letter **not** in the alphabet of a
    //! presentation.
    //!
    //! This function returns `letter(p, i)` when `i` is the least possible
    //! value such that `!p.in_alphabet(letter(p, i))` if such a letter
    //! exists.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //!
    //! \returns A `native_letter_type`.
    //!
    //! \throws LibsemigroupsException if \p p already has an alphabet of
    //! the maximum possible size supported by `native_letter_type`.
    // TODO(v4) remove in favour of direct call to alphabet helper of the same
    // name, can't currently do this because we don't expose the Alphabet in
    // Presentation.
    template <typename Word>
    typename Presentation<Word>::native_letter_type
    first_unused_letter(Presentation<Word> const& p);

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
    //! \throws LibsemigroupsException if `replace_word` or
    //!  `add_identity_rules` does.
    template <typename Word>
    typename Presentation<Word>::native_letter_type
    make_semigroup(Presentation<Word>& p);

    //! \brief Greedily reduce the length of the presentation using
    //! `longest_subword_reducing_length`.
    //!
    //! This function repeatedly calls
    //! `presentation::longest_subword_reducing_length` and
    //! `presentation::replace_subword` to introduce a new generator and reduce
    //! the length of the presentation \p p until
    //! `presentation::longest_subword_reducing_length` returns the empty word.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //!
    //! \throws LibsemigroupsException if
    //! `presentation::longest_subword_reducing_length` or
    //!  `presentation::replace_word` does.
    template <typename Word>
    void greedy_reduce_length(Presentation<Word>& p);

    //! \brief Greedily reduce the length and number of generators of the
    //! presentation.
    //!
    //! This function repeatedly calls
    //! `presentation::longest_subword_reducing_length` and
    //! `presentation::replace_subword` to introduce a new generator to try to
    //! reduce the length of the presentation \p p and the number of generators.
    //! This is done until either
    //! `presentation::longest_subword_reducing_length` returns the empty word,
    //! or the new length and number of generators is greater than or equal to
    //! that of the presentation in the previous iteration.
    //!
    //! In the latter case, the presentation \p p gets restored to the state it
    //! was in after the previous iteration.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //!
    //! \throws LibsemigroupsException if
    //! `presentations::longest_subword_reducing_length` or
    //!  `presentations::replace_word` does.
    template <typename Word>
    void greedy_reduce_length_and_number_of_gens(Presentation<Word>& p);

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
    bool is_strongly_compressible(Presentation<Word> const& p);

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
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \sa
    //! * \ref is_strongly_compressible
    // not noexcept because is_strongly_compressible isn't
    template <typename Word>
    bool strongly_compress(Presentation<Word>& p);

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
    bool reduce_to_2_generators(Presentation<Word>& p, size_t index = 0);

    //! \brief Try to detect group inverses.
    //!
    //! This function tries to deduce group theoretic inverses defined by the
    //! rules of the presentation \p p as following: the rules of the
    //! presentation where one side has length 2 and the other has length 0 are
    //! detected. For any such rule we remember that the first letter is a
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
    //! \ref Presentation::throw_if_bad_alphabet_or_rules throws.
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
    //! \throws LibsemigroupsException if
    //! \ref Presentation::throw_if_bad_alphabet_or_rules throws.
    //! \throws LibsemigroupsException if conflicting inverses for any letter
    //! are detected.
    template <typename Word>
    std::pair<Word, Word>
    try_detect_group_inverses(Presentation<Word> const& p);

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
                                        Word const&         letters) {
      for (auto x : letters) {
        add_rule_no_checks(p, Word({x, x}), Word({x}));
      }
    }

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
    //! `p.alphabet()`.
    template <typename Word>
    void add_idempotent_rules(Presentation<Word>& p, Word const& letters) {
      p.throw_if_empty_word_not_allowed(std::cbegin(letters),
                                        std::cend(letters));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::cbegin(letters),
                                                      std::cend(letters));
      add_idempotent_rules_no_checks(p, letters);
    }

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
                                        Word const&         letters) {
      for (auto x : letters) {
        add_rule_no_checks(p, Word({x, x}), Word({}));
      }
    }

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
    //! `p.alphabet()`, or if `p.contains_empty_word()` returns `false`.
    template <typename Word>
    void add_involution_rules(Presentation<Word>& p, Word const& letters);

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
    //! Adds rules to \p p of the form \f$uv = vu\f$ for every letter \f$u\f$ in
    //! \p letters1 and \f$v\f$ in \p letters2.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation to add rules to.
    //! \param letters1 the first collection of letters to add rules for.
    //! \param letters2 the second collection of letters to add rules for.
    //!
    //! \throws LibsemigroupsException if any letter in \p letters1 or
    //! \p letters2 is not in `p.alphabet()`.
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
    //! `p.alphabet()`.
    template <typename Word>
    void add_commutes_rules(Presentation<Word>& p, Word const& letters) {
      p.throw_if_empty_word_not_allowed(std::cbegin(letters),
                                        std::cend(letters));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::cbegin(letters),
                                                      std::cend(letters));
      add_commutes_rules_no_checks(p, letters);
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
    //! letter in any word in \p words, is not in `p.alphabet()`.
    template <typename Word>
    void add_commutes_rules(Presentation<Word>&      p,
                            Word const&              letters,
                            std::vector<Word> const& words);

    ////////////////////////////////////////////////////////////////////////
    // commutator - Word
    ////////////////////////////////////////////////////////////////////////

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
    Word commutator_no_checks(Word const& x,
                              Word const& y,
                              Word const& alphabet,
                              Word const& inverses);

    //! \brief Return the commutator of two words without checks.
    //!
    //! Returns the word \f$x^{-1}y^{-1}xy\f$. The letter `a` with index `i`
    //! in \p inverses is the inverse of the letter in `p.alphabet()` with
    //! index `i`.
    //!
    //! \tparam Word the type of the words.
    //!
    //! \param p the presentation.
    //! \param x the first word in the commutator.
    //! \param y the second word in the commutator.
    //! \param inverses the inverses of the letters in `p.alphabet()`.
    //!
    //! \returns The commutator \f$x^{-1}y^{-1}xy\f$.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! No checks are performed on the arguments.
    template <typename Word>
    Word commutator_no_checks(Presentation<Word> const& p,
                              Word const&               x,
                              Word const&               y,
                              Word const&               inverses) {
      return commutator_no_checks(x, y, p.alphabet(), inverses);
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
    Word commutator_no_checks(Presentation<Word> const& p,
                              Word const&               x,
                              Word const&               y) {
      auto [alphabet, inverses] = try_detect_group_inverses(p);
      return commutator_no_checks(x, y, alphabet, inverses);
    }

    //! \brief Return the commutator of two words.
    //!
    //! Returns the word \f$x^{-1}y^{-1}xy\f$. The letter `a` with index `i`
    //! in `inverses` is the inverse of the letter in `alphabet` with index `i`.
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
    //! \throws LibsemigroupsException if \p alphabet contains duplicates, if
    //! \p inverses are not valid inverses for \p alphabet, or if \p x or \p y
    //! contains a letter not belonging to \p alphabet.
    //!
    //! \sa
    //! \ref throw_if_bad_inverses and
    //! \ref throw_if_word_not_over_alphabet.
    template <typename Word>
    Word commutator(Word const& x,
                    Word const& y,
                    Word const& alphabet,
                    Word const& inverses);

    //! \brief Return the commutator of two words.
    //!
    //! Returns the word \f$x^{-1}y^{-1}xy\f$. The letter `a` with index `i`
    //! in \p inverses is the inverse of the letter in `p.alphabet()` with
    //! index `i`.
    //!
    //! \tparam Word the type of the words.
    //!
    //! \param p the presentation.
    //! \param x the first word in the commutator.
    //! \param y the second word in the commutator.
    //! \param inverses the inverses of the letters in `p.alphabet()`.
    //!
    //! \returns The commutator \f$x^{-1}y^{-1}xy\f$.
    //!
    //! \throws LibsemigroupsException if \p inverses are not valid inverses
    //! for `p.alphabet()`, or if \p x or \p y contains a letter not belonging
    //! to `p.alphabet()`.
    //!
    //! \sa
    //! \ref throw_if_bad_inverses and
    //! \ref Presentation::throw_if_letter_not_in_alphabet.
    template <typename Word>
    Word commutator(Presentation<Word> const& p,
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
    //! belonging to `p.alphabet()`, if \ref try_detect_group_inverses throws,
    //! or if \p x or \p y contains a letter for which no inverse was detected.
    //!
    //! \sa
    //! \ref try_detect_group_inverses and
    //! \ref Presentation::throw_if_letter_not_in_alphabet.
    template <typename Word>
    Word commutator(Presentation<Word> const& p, Word const& x, Word const& y);

    ////////////////////////////////////////////////////////////////////////
    // add_commutator_rules - Word
    ////////////////////////////////////////////////////////////////////////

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
        typename Presentation<Word>::native_letter_type id = UNDEFINED) {
      Word lhs = commutator_no_checks(x, y, alphabet, inverses);
      Word rhs = (id == UNDEFINED ? Word({}) : Word({id}));
      add_rule_no_checks(p, lhs, rhs);
    }

    //! \brief Add a commutator rule without checks.
    //!
    //! Adds the rule \f$x^{-1}y^{-1}xy = id\f$ to \p p. The letter `a` with
    //! index `i` in \p inverses is the inverse of the letter in `p.alphabet()`
    //! with index `i`. If \p id is \ref UNDEFINED, then the right-hand side is
    //! the empty word.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //! \param x the first word in the commutator.
    //! \param y the second word in the commutator.
    //! \param inverses the inverses of the letters in `p.alphabet()`.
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
      add_commutator_rule_no_checks(p, x, y, p.alphabet(), inverses, id);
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
        typename Presentation<Word>::native_letter_type id = UNDEFINED) {
      auto [alphabet, inverses] = try_detect_group_inverses(p);
      add_commutator_rule_no_checks(p, x, y, alphabet, inverses, id);
    }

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
    //! \throws LibsemigroupsException if \p alphabet, \p inverses, \p x, \p y,
    //! or \p id contains a letter not belonging to `p.alphabet()`; if
    //! \p alphabet contains duplicates; if \p inverses are not valid inverses
    //! for \p alphabet; or if \p x or \p y contains a letter not belonging to
    //! \p alphabet.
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
    //! index `i` in \p inverses is the inverse of the letter in `p.alphabet()`
    //! with index `i`. If \p id is \ref UNDEFINED, then the right-hand side is
    //! the empty word.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //! \param x the first word in the commutator.
    //! \param y the second word in the commutator.
    //! \param inverses the inverses of the letters in `p.alphabet()`.
    //! \param id the identity letter, or \ref UNDEFINED for the empty word.
    //!
    //! \throws LibsemigroupsException if \p inverses, \p x, \p y, or \p id
    //! contains a letter not belonging to `p.alphabet()`, or if \p inverses
    //! are not valid inverses for `p.alphabet()`.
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
    //! \throws LibsemigroupsException if \p x, \p y, or \p id contains a
    //! letter not belonging to `p.alphabet()`, if
    //! \ref try_detect_group_inverses throws, or if \p x or \p y contains a
    //! letter for which no inverse was detected.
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
    //! \tparam Word1 the type of the words in the presentation.
    //! \tparam Word2 the type of the words \p letters and \p inverses.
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
    //! there is no guarantee the the semigroup \f$S\f$ defined by \p p before
    //! this function is called will be isomorphic to the semigroup \f$S'\f$
    //! defined by \p p after this function is called.
    template <typename Word>
    void balance_no_checks(Presentation<Word>& p,
                           Word const&         letters,
                           Word const&         inverses);

    //! \brief Balance the length of the left-hand and right-hand sides.
    //!
    //! This function just calls
    //! \ref balance_no_checks(Presentation<Word1>&, Word2 const&, Word2 const&)
    //! where the 2nd parameter is defined to be `p.alphabet()`.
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
    //! there is no guarantee the the semigroup \f$S\f$ defined by \p p before
    //! this function is called will be isomorphic to the semigroup \f$S'\f$
    //! defined by \p p after this function is called.
    template <typename Word>
    void balance_no_checks(Presentation<Word>& p, Word const& inverses) {
      balance_no_checks(p, p.alphabet(), inverses);
    }

    //! \brief Balance the length of the left-hand and right-hand sides.
    //!
    //! See
    //! \ref balance_no_checks(Presentation<Word1>&, Word2 const&, Word2 const&)
    //! for details about this function.
    //!
    //! \tparam Word1 the type of the words in the presentation.
    //! \tparam Word2 the type of the words \p letters and \p inverses.
    //! \param p the presentation.
    //! \param letters the letters that can be replaced in the left-hand side.
    //! \param inverses the inverses of the letters.
    //!
    //! \throws LibsemigroupsException if
    //! \ref Presentation::throw_if_bad_alphabet_or_rules throws.
    //! \throws LibsemigroupsException if \ref throw_if_bad_inverses throws when
    //! called with \p letters and \p inverses. This does not check that the
    //! values in \p inverses are actually inverses for the values in
    //! \p letters, and balances the relations as described in
    //! \ref balance_no_checks(Presentation<Word1>&, Word2 const&, Word2 const&)
    //! assuming that this is the case.
    // Note that this doesn't work when Word = std::string and so we also
    // require an overload specifically taking initializer_list's too.
    template <typename Word>
    void balance(Presentation<Word>& p,
                 Word const&         letters,
                 Word const&         inverses) {
      // p.throw_if_bad_alphabet_or_rules(); is checked by throw_if_bad_inverses
      throw_if_bad_inverses(p, letters, inverses);

      balance_no_checks(p, letters, inverses);
    }

    //! \brief Balance the length of the left-hand and right-hand sides.
    //!
    //! This function just calls
    //! \ref balance_no_checks(Presentation<Word1>&, Word2 const&, Word2 const&)
    //! where the 2nd parameter is defined to be `p.alphabet()`.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //! \param inverses the inverses of the letters.
    //!
    //! \throws LibsemigroupsException if
    //! \ref Presentation::throw_if_bad_alphabet_or_rules throws.
    //! \throws LibsemigroupsException if \ref throw_if_bad_inverses throws
    //! when called with `p.alphabet()` and \p inverses. This function does not
    //! check that the values in \p inverses are actually inverses for the
    //! values in `p.alphabet()`, and balances the relations as described in
    //! \ref balance_no_checks(Presentation<Word1>&, Word2 const&, Word2 const&)
    //! assuming that this is the case.
    template <typename Word>
    void balance(Presentation<Word>& p, Word const& inverses) {
      // p.throw_if_bad_alphabet_or_rules(); is checked by throw_if_bad_inverses
      throw_if_bad_inverses(p, p.alphabet(), inverses);
      balance_no_checks(p, p.alphabet(), inverses);
    }

    //! \brief Detect inverses and balance the length of the left-hand and
    //! right-hand sides.
    //!
    //! This function calls
    //! \ref balance_no_checks(Presentation<Word1>&, Word2 const&, Word2 const&)
    //! where the 2nd and 3rd arguments are deduced from the rules in the
    //! using \ref try_detect_group_inverses.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //!
    //! \throws LibsemigroupsException if
    //! \ref Presentation::throw_if_bad_alphabet_or_rules throws.
    //! \throws LibsemigroupsException if conflicting inverses for any letter
    //! are detected.
    // There's no no_check version of this function because we need to try and
    // detect the inverse and if we cannot we have to throw an exception.
    template <typename Word>
    void balance(Presentation<Word>& p);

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

    //! \brief Add all cyclic permutations of a word as relators in a
    //! presentation.
    //!
    //! This is an overload for
    //! \ref add_cyclic_conjugates(Presentation<Word1>&, Word2 const&)
    //! to allow, for example, std::initializer_list to be used for the
    //! parameters \p relator.
    template <typename Word>
    void add_cyclic_conjugates(Presentation<Word>& p, Word const& relator);

    //! \brief Return the code that would create a presentation in GAP.
    //!
    //! This function returns the string of GAP code that could be used to
    //! create an object with the same alphabet and rules as \p p in GAP.
    //! Presentations in GAP are created by taking quotients of free semigroups
    //! or monoids.
    //!
    //! \param p the presentation.
    //! \param var_name the name of the variable to be used in GAP (defaults to
    //! `"S"`).
    std::string to_gap_string(Presentation<word_type> const& p,
                              std::string const&             var_name = "S");

    //! \brief Return the code that would create a presentation in GAP.
    //!
    //! This function returns the string of GAP code that could be used to
    //! create an object with the same alphabet and rules as \p p in GAP.
    //! Presentations in GAP are created by taking quotients of free semigroups
    //! or monoids.
    //!
    //! \param p the presentation.
    //! \param var_name the name of the variable to be used in GAP (defaults to
    //! `"S"`).
    std::string to_gap_string(Presentation<std::string> const& p,
                              std::string const&               var_name = "S");

    //! \brief Return the code that would create a presentation to be used with
    //! ACE.
    //!
    //! This function returns the string of ACE input that could be used to
    //! create an object with the same alphabet and rules as \p p.
    //!
    //! \param p the presentation.
    //!
    //! \throws LibsemigroupsException if
    //! `p.alphabet_v4().throw_if_duplicate_letters()` throws.
    //! \throws LibsemigroupsException if any of the letters in the alphabet of
    //! \p p are not lowercase.
    //!
    //! \note ACE assumes that presentations are group presentations, where the
    //! the alphabet consists of lowercase letters, and inverses correspond to
    //! the equivalent uppercase letters. Therefore, a valid ACE presentation
    //! may not be a valid libsemigroups presentation; for example, it is
    //! possible for relations in an ACE presentation to contain uppercase
    //! letters that are not explicitly named as generators, as long as their
    //! lowercase counterparts are listed as generators.
    std::string to_ace_string(Presentation<std::string> const& p);

    //! \brief Return the code that would create a presentation to be used with
    //! ACE.
    //!
    //! This function returns the string of ACE input that could be used to
    //! create an object with the same alphabet and rules as \p p. The words in
    //! the relations of \p are converted into strings using
    //! \ref words::human_readable_letter.
    //!
    //! \param p the presentation.
    //!
    //! \throws LibsemigroupsException if
    //! `to_ace_string(to<Presentation<std::string>>(p))` would throw.
    //!
    //! \note ACE assumes that presentations are group presentations, where the
    //! the alphabet consists of lowercase letters, and inverses correspond to
    //! the equivalent uppercase letters. Therefore, a valid ACE presentation
    //! may not be a valid libsemigroups presentation; for example, it is
    //! possible for relations in an ACE presentation to contain uppercase
    //! letters that are not explicitly named as generators, as long as their
    //! lowercase counterparts are listed as generators.
    //! words::human_readable_letter
    std::string to_ace_string(Presentation<word_type> const& p);

    //! \brief Find a rule.
    //!
    //! This function returns an iterator `it` pointing at the first
    //! occurrence of \p lhs in an even index position of `p.rules` such
    //! that `it + 1` points at \p rhs.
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
    //! that `it + 1` points at \p rhs.
    //!
    //! \param p the presentation.
    //! \param lhs the left-hand side of the rule.
    //! \param rhs the right-hand side of the rule.
    //!
    //! \returns An iterator.
    //!
    //! \throws LibsemigroupsException if
    //! `p.throw_if_bad_alphabet_or_rules()` throws.
    template <typename Word>
    [[nodiscard]] typename std::vector<Word>::iterator
    find_rule(Presentation<Word>& p, Word const& lhs, Word const& rhs) {
      p.throw_if_bad_alphabet_or_rules();
      return find_rule_no_checks(p, lhs, rhs);
    }

    //! \brief Find a rule.
    //!
    //! This function returns an iterator `it` pointing at the first
    //! occurrence of \p lhs in an even index position of `p.rules` such
    //! that `it + 1` points at \p rhs.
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

    //! \brief Find a rule.
    //!
    //! This function returns an iterator `it` pointing at the first
    //! occurrence of \p lhs in an even index position of `p.rules` such
    //! that `it + 1` points at \p rhs.
    //!
    //! \param p the presentation.
    //! \param lhs the left-hand side of the rule.
    //! \param rhs the right-hand side of the rule.
    //!
    //! \returns An iterator.
    //!
    //! \throws LibsemigroupsException if
    //! `p.throw_if_bad_alphabet_or_rules()` throws.
    template <typename Word>
    [[nodiscard]] typename std::vector<Word>::const_iterator
    find_rule(Presentation<Word> const& p, Word const& lhs, Word const& rhs) {
      return find_rule(const_cast<Presentation<Word>&>(p), lhs, rhs);
    }

    //! \brief Returns the index of a rule or \ref UNDEFINED.
    //!
    //! This function returns the minimum index \c i of \p lhs such that
    //! `p.rules[i + 1]` equals \p rhs; or \ref UNDEFINED if there is not
    //! such rule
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

    //! \brief Returns the index of a rule or \ref UNDEFINED.
    //!
    //! This function returns the minimum index \c i of \p lhs such that
    //! `p.rules[i + 1]` equals \p rhs; or \ref UNDEFINED if there is not
    //! such rule
    //!
    //! \param p the presentation.
    //! \param lhs the left-hand side of the rule.
    //! \param rhs the right-hand side of the rule.
    //!
    //! \returns The index of the rule or \ref UNDEFINED.
    //!
    //! \throws LibsemigroupsException if
    //! `p.throw_if_bad_alphabet_or_rules()` throws.
    template <typename Word>
    [[nodiscard]] size_t index_rule(Presentation<Word> const& p,
                                    Word const&               lhs,
                                    Word const&               rhs) {
      p.throw_if_bad_alphabet_or_rules();
      return index_rule_no_checks(p, lhs, rhs);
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
    //! `p.throw_if_bad_alphabet_or_rules()` throws.
    template <typename Word>
    [[nodiscard]] bool is_rule(Presentation<Word> const& p,
                               Word const&               lhs,
                               Word const&               rhs) {
      return find_rule(p, lhs, rhs) != p.rules.end();
    }

  }  // namespace presentation

  ////////////////////////////////////////////////////////////////////////
  // Helpers in the global libsemigroups namespace
  ////////////////////////////////////////////////////////////////////////

  //! \ingroup presentations_group
  //!
  //! \brief Return a human readable representation of a presentation.
  //!
  //! Return a human readable representation of a presentation.
  //!
  //! \tparam Word the type of the words in the presentation.
  //! \param p the presentation.
  //!
  //! \exceptions
  //! \no_libsemigroups_except
  template <typename Word>
  std::string to_human_readable_repr(Presentation<Word> const& p);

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
  //! At worst linear in the sum of the alphabet sizes and numbers of rules.
  // TODO(later) also we could do a more sophisticated version of this
  template <typename Word>
  bool operator==(Presentation<Word> const& lhop,
                  Presentation<Word> const& rhop) {
    return lhop.alphabet() == rhop.alphabet() && lhop.rules == rhop.rules;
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
  //! At worst linear in the sum of the alphabet sizes and numbers of rules.
  template <typename Word>
  bool operator!=(Presentation<Word> const& lhop,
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
    auto to(Presentation<Word> const& p, Func&& f) -> std::enable_if_t<
        std::is_same_v<Presentation<typename Result::native_word_type>, Result>,
        Result>;

    ////////////////////////////////////////////////////////////////////////
    // Presentation -> Presentation
    ////////////////////////////////////////////////////////////////////////

    template <typename Result, typename Word>
    auto to(Presentation<Word> const& p) -> std::enable_if_t<
        std::is_same_v<Presentation<typename Result::native_word_type>, Result>
            && !std::is_same_v<typename Result::native_word_type, Word>,
        Result>;

    // This function is documented above because Doxygen conflates these two
    // functions.
    template <typename Result, typename Word>
    auto to(Presentation<Word> const& p) noexcept
        -> std::enable_if_t<std::is_same_v<Presentation<Word>, Result>,
                            Result const&> {
      return p;
    }

  }  // namespace v4
}  // namespace libsemigroups

namespace libsemigroups {
  namespace detail {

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

  namespace presentation {

    template <typename Word>
    bool is_normalized(Presentation<Word> const& p) {
      using native_letter_type =
          typename Presentation<Word>::native_letter_type;
      auto first = std::begin(p.alphabet()), last = std::end(p.alphabet());
      if (!std::is_sorted(first, last)) {
        return false;
      }
      auto it = std::max_element(first, last);
      return it == last
             || *it == static_cast<native_letter_type>(p.alphabet().size() - 1);
    }

    template <typename Word>
    void throw_if_not_normalized(Presentation<Word> const& p,
                                 std::string_view          arg) {
      using native_letter_type =
          typename Presentation<Word>::native_letter_type;
      auto first = std::begin(p.alphabet()), last = std::end(p.alphabet());
      if (!std::is_sorted(first, last)) {
        LIBSEMIGROUPS_EXCEPTION("the {} argument (presentation) must have "
                                "sorted alphabet, found {}",
                                arg,
                                detail::to_printable(p.alphabet()));
      }

      auto it = std::max_element(first, last);

      if (it != last
          && *it != static_cast<native_letter_type>(p.alphabet().size() - 1)) {
        LIBSEMIGROUPS_EXCEPTION("the {} argument (presentation) has invalid "
                                "alphabet, expected [0, ..., {}] found {}",
                                arg,
                                p.alphabet().size() - 1,
                                detail::to_printable(p.alphabet()));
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

      detail::throw_if_duplicates(inverses.begin(), inverses.end(), "inverse");

      // Check that (x ^ - 1) ^ -1 = x
      for (size_t i = 0; i < alphabet.size(); ++i) {
        for (size_t j = 0; j < alphabet.size(); ++j) {
          if (alphabet[j] == inverses[i]) {
            if (inverses[j] != alphabet[i]) {
              LIBSEMIGROUPS_EXCEPTION(
                  "invalid inverses, {} ^ -1 = {} but {} ^ -1 = {}",
                  detail::to_printable(alphabet[i]),
                  detail::to_printable(inverses[i]),
                  detail::to_printable(alphabet[j]),
                  detail::to_printable(inverses[j]));
            }
            break;
          }
        }
      }
    }

    template <typename Word>
    void throw_if_bad_inverses(Presentation<Word> const& p,
                               Word const&               letters,
                               Word const&               inverses) {
      if (letters == p.alphabet()) {
        throw_if_bad_inverses(p, inverses);
      } else {
        // Must check that letters is valid because it obviously is when we
        // create q.
        p.throw_if_empty_word_not_allowed(letters.begin(), letters.end());
        p.alphabet_v4().throw_if_letter_not_in_alphabet(letters.begin(),
                                                        letters.end());
        Presentation<Word> q;
        q.alphabet(letters);
        throw_if_bad_inverses(q, inverses);
      }
    }

    template <typename Word>
    std::string to_report_string(Presentation<Word> const& p) {
      using detail::group_digits;
      return fmt::format("|A| = {}, |R| = {}, "
                         "|u| + |v| \u2208 [{}, {}], \u2211(|u| + |v|) = {}\n",
                         group_digits(p.alphabet().size()),
                         group_digits(p.rules.size() / 2),
                         group_digits(shortest_rule_length(p)),
                         group_digits(longest_rule_length(p)),
                         group_digits(length(p)));
    }

    template <typename Word>
    bool contains_rule(Presentation<Word>& p,
                       Word const&         lhs,
                       Word const&         rhs) {
      for (auto it = p.rules.cbegin(); it != p.rules.cend(); it += 2) {
        if ((*it == lhs && *(it + 1) == rhs)
            || (*it == rhs && *(it + 1) == lhs)) {
          return true;
        }
      }
      return false;
    }

    template <typename Word>
    void
    add_identity_rules(Presentation<Word>&                             p,
                       typename Presentation<Word>::native_letter_type id) {
      p.alphabet_v4().throw_if_letter_not_in_alphabet(id);
      for (auto it = p.alphabet().cbegin(); it != p.alphabet().cend(); ++it) {
        Word       lhs = {*it, id};
        Word const rhs = {*it};
        add_rule(p, lhs, rhs);
        if (*it != id) {
          lhs = {id, *it};
          add_rule(p, lhs, rhs);
        }
      }
    }

    template <typename Word>
    void add_zero_rules(Presentation<Word>&                             p,
                        typename Presentation<Word>::native_letter_type z) {
      p.alphabet_v4().throw_if_letter_not_in_alphabet(z);
      for (auto it = p.alphabet().cbegin(); it != p.alphabet().cend(); ++it) {
        Word       lhs = {*it, z};
        Word const rhs = {z};
        add_rule(p, lhs, rhs);
        if (*it != z) {
          lhs = {z, *it};
          add_rule(p, lhs, rhs);
        }
      }
    }

    template <typename Word>
    void add_inverse_rules(Presentation<Word>&                             p,
                           Word const&                                     vals,
                           typename Presentation<Word>::native_letter_type id) {
      throw_if_bad_inverses(p, vals);
      for (size_t i = 0; i < p.alphabet().size(); ++i) {
        if (p.letter_no_checks(i) == id && vals[i] != id) {
          LIBSEMIGROUPS_EXCEPTION(
              "invalid inverses, the identity is {}, but {} ^ -1 = {}",
              detail::to_printable(p.letter_no_checks(i)),
              detail::to_printable(p.letter_no_checks(i)),
              detail::to_printable(vals[i]));
        }
      }
      Word rhs = (id == UNDEFINED ? Word({}) : Word({id}));

      for (size_t i = 0; i < p.alphabet().size(); ++i) {
        Word lhs = {p.letter_no_checks(i), vals[i]};
        if (p.letter_no_checks(i) != id) {
          add_rule_no_checks(p, lhs, rhs);
        }
      }
    }

    template <typename Word>
    void remove_duplicate_rules(Presentation<Word>& p) {
      throw_if_odd_number_of_rules(p);

      std::unordered_set<std::pair<Word, Word>, Hash<std::pair<Word, Word>>>
          relations_set;

      for (auto it = p.rules.begin(); it != p.rules.end(); it += 2) {
        if (lenlex_cmp(*it, *(it + 1))) {
          relations_set.emplace(*it, *(it + 1));
        } else {
          relations_set.emplace(*(it + 1), *it);
        }
      }
      p.rules.clear();
      for (auto const& rel : relations_set) {
        add_rule(p, rel.first, rel.second);
      }
    }

    template <typename Word>
    void remove_trivial_rules(Presentation<Word>& p) {
      throw_if_odd_number_of_rules(p);

      size_t read  = 0;
      size_t write = 0;

      while (read + 1 < p.rules.size()) {
        if (p.rules[read] == p.rules[read + 1]) {
          read += 2;  // Remove both
        } else {
          if (write != read) {
            p.rules[write]     = std::move(p.rules[read]);
            p.rules[write + 1] = std::move(p.rules[read + 1]);
          }
          write += 2;
          read += 2;
        }
      }
      p.rules.resize(write);
    }

    // This appears to be non-deterministic (different results with
    // g++-11 than with clang++). This is reflected in the docs
    template <typename Word>
    void reduce_complements(Presentation<Word>& p) {
      // the first loop below depends on p.rules being of even length
      throw_if_odd_number_of_rules(p);

      libsemigroups::detail::Duf<> duf;
      duf.resize(p.rules.size());
      std::unordered_map<Word, size_t, Hash<Word>, EqualTo<Word>> map;

      // Create equivalence relation of the equal relations
      for (size_t i = 0; i < p.rules.size(); ++i) {
        if (i % 2 == 0) {
          duf.unite(i, i + 1);
        }
        auto const&                      current_word = p.rules[i];
        typename decltype(map)::iterator it;
        bool                             inserted;
        std::tie(it, inserted) = map.emplace(current_word, i);
        if (!inserted) {
          duf.unite(it->second, i);
        }
      }

      // Class index -> index of min. length words in wrt + words
      std::unordered_map<size_t, Word> mins;

      // Find index of minimum length word in every class
      for (auto const& word : p.rules) {
        auto                              i = map.find(word)->second;
        auto                              j = duf.find(i);
        typename decltype(mins)::iterator it;
        bool                              inserted;
        std::tie(it, inserted) = mins.emplace(j, word);
        auto const& min_word   = it->second;
        if (!inserted && lenlex_cmp(word, min_word)) {
          it->second = word;
        }
      }

      p.rules.clear();
      for (auto it = map.cbegin(); it != map.cend(); ++it) {
        auto const& word     = it->first;
        auto const& index    = it->second;
        auto const& min_word = mins.find(duf.find(index))->second;
        if (!std::equal(word.cbegin(),
                        word.cend(),
                        min_word.cbegin(),
                        min_word.cend())) {
          add_rule(p, min_word, word);
        }
      }
    }

    template <typename Word, typename Compare>
    bool sort_each_rule(Presentation<Word>& p, Compare cmp) {
      bool result = false;
      throw_if_odd_number_of_rules(p);
      // Sort each relation so that the lhs is greater than the rhs
      // according to func.
      for (auto it = p.rules.begin(); it < p.rules.end(); it += 2) {
        if (cmp(*it, *(it + 1))) {
          std::swap(*it, *(it + 1));
          result = true;
        }
      }
      return result;
    }

    template <typename Word>
    bool sort_each_rule(Presentation<Word>& p) {
      return sort_each_rule(p, LenLexCmp());
    }

    template <typename Word, typename Compare>
    void sort_rules(Presentation<Word>& p, Compare cmp) {
      using rx::chain;
      using rx::seq;
      using rx::sort;
      using rx::take;
      using rx::to_vector;
      throw_if_odd_number_of_rules(p);

      auto&        rules = p.rules;
      size_t const n     = rules.size() / 2;

      // Create a permutation of the even indexed entries in vec
      // TODO(2) be nice to not have to create perm here but I couldn't quite
      // figure out how to remove it.
      auto perm
          = (seq<size_t>() | take(n) | sort([&rules, &cmp](auto i, auto j) {
               return cmp(chain(rules[2 * i], rules[2 * i + 1]),
                          chain(rules[2 * j], rules[2 * j + 1]));
             })
             | to_vector());
      // Apply the permutation (adapted from
      // detail/stl.hpp:apply_permutation)
      for (size_t i = 0; i < n; ++i) {
        size_t current = i;
        while (i != perm[current]) {
          size_t next = perm[current];
          std::swap(p.rules[2 * current], p.rules[2 * next]);
          std::swap(p.rules[2 * current + 1], p.rules[2 * next + 1]);
          perm[current] = current;
          current       = next;
        }
        perm[current] = current;
      }
    }

    template <typename Word, typename Compare>
    bool are_rules_sorted(Presentation<Word> const& p, Compare cmp) {
      using namespace rx;  // NOLINT(build/namespaces)
      throw_if_odd_number_of_rules(p);
      auto const&  rules = p.rules;
      size_t const n     = rules.size() / 2;
      return is_sorted((seq<size_t>() | take(n)),
                       [&rules, &cmp](auto i, auto j) {
                         return cmp(chain(rules[2 * i], rules[2 * i + 1]),
                                    chain(rules[2 * j], rules[2 * j + 1]));
                       });
    }

    template <typename Word>
    Word longest_subword_reducing_length(Presentation<Word>& p) {
      Ukkonen u;
      ukkonen::add_words(u, p.rules.cbegin(), p.rules.cend());
      detail::GreedyReduceHelper helper(u);
      // Get the best word [first, last) so that replacing every
      // non-overlapping occurrence of [first, last) in p.rules with a new
      // generator "x", and adding "x = [first, last)" as a relation reduces
      // the length of the presentation as much as possible.
      word_type::const_iterator first, last;
      std::tie(first, last) = ukkonen::dfs(u, helper);
      // It'd be more pleasing to return first and last here, but they point
      // at the word contained in the Ukkonen u, which is destroyed after we
      // exit this function.
      return Word(first, last);
    }

    template <typename Word, typename Iterator>
    typename Presentation<Word>::native_letter_type
    replace_word_with_new_generator(Presentation<Word>& p,
                                    Iterator            first,
                                    Iterator            last) {
      auto x = p.add_generator();
      replace_subword(p, first, last, &x, &x + 1);
      p.add_rule_no_checks(&x, &x + 1, first, last);
      return x;
    }

    template <typename Word>
    void replace_subword(Presentation<Word>& p,
                         Word const&         existing,
                         Word const&         replacement) {
      replace_subword(p,
                      existing.cbegin(),
                      existing.cend(),
                      replacement.cbegin(),
                      replacement.cend());
    }

    template <typename Word, typename Iterator1, typename Iterator2>
    void replace_subword(Presentation<Word>& p,
                         Iterator1           first_existing,
                         Iterator1           last_existing,
                         Iterator2           first_replacement,
                         Iterator2           last_replacement) {
      if (first_existing == last_existing) {
        LIBSEMIGROUPS_EXCEPTION(
            "cannot replace the empty word with a new subword, but the 2nd "
            "and 3rd arguments (iterators) are equal and represent the empty "
            "word");
      }
      size_t const M = std::distance(first_existing, last_existing);
      size_t const N = std::distance(first_replacement, last_replacement);

      for (auto& word : p.rules) {
        auto it = std::search(
            word.begin(), word.end(), first_existing, last_existing);
        if (it == word.end()) {
          continue;
        }
        if (M == N) {
          while (it != word.end()) {
            std::copy(first_replacement, last_replacement, it);
            it = std::search(it + M, word.end(), first_existing, last_existing);
          }
        } else if (N < M) {
          // Compact behind the search position, then erase the tail once.
          auto out = it;
          while (it != word.end()) {
            out        = std::copy(first_replacement, last_replacement, out);
            auto first = it + M;
            it  = std::search(first, word.end(), first_existing, last_existing);
            out = std::move(first, it, out);
          }
          word.erase(out, word.end());
        } else {
          // Append to a new word so that each suffix is copied only once.
          Word result(word.begin(), it);
          while (it != word.end()) {
            result.insert(result.end(), first_replacement, last_replacement);
            auto first = it + M;
            it = std::search(first, word.end(), first_existing, last_existing);
            result.insert(result.end(), first, it);
          }
          word = std::move(result);
        }
      }
    }

    template <typename Word>
    void replace_word(Presentation<Word>& p,
                      Word const&         existing,
                      Word const&         replacement) {
      auto rplc_wrd = [&existing, &replacement](Word& word) {
        if (word == existing) {
          word = replacement;
        }
      };
      std::for_each(p.rules.begin(), p.rules.end(), rplc_wrd);
    }

    template <typename Iterator>
    size_t length(Iterator first, Iterator last) {
      auto op = [](size_t val, auto const& x) { return val + x.size(); };
      return std::accumulate(first, last, size_t(0), op);
    }

    template <typename Word>
    void normalize_alphabet(Presentation<Word>& p) {
      using native_letter_type =
          typename Presentation<Word>::native_letter_type;

      p.throw_if_bad_alphabet_or_rules();

      for (auto& rule : p.rules) {
        std::for_each(rule.begin(), rule.end(), [&p](native_letter_type& x) {
          x = words::human_readable_letter<Word>(p.index(x));
        });
      }

      // TODO(v4) replace from here ...
      Word A(p.alphabet().size(), 0);

      // The below assertion exists to insure that we are not badly assigning
      // values. The subsequent pragmas exist to suppress the false-positive
      // warnings produced by g++ 13.2.0
      static_assert(
          std::is_same_v<typename Word::value_type,
                         decltype(words::human_readable_letter<Word>(0))>);

#pragma GCC diagnostic push
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic ignored "-Wstringop-overflow"
#endif
      for (size_t i = 0; i < p.alphabet().size(); ++i) {
        A[i] = words::human_readable_letter<Word>(i);
      }
#pragma GCC diagnostic pop
      p.alphabet(std::move(A));
      // TODO(v4) ... to here by something equivalent to
      // "p._alphabet.init(p.alphabet().size())"
      // which does the same thing
#ifdef LIBSEMIGROUPS_DEBUG
      p.throw_if_bad_alphabet_or_rules();
#endif
    }

    template <typename Word>
    void change_alphabet_no_checks(Presentation<Word>& p, Word&& new_alphabet) {
      if (p.alphabet() == new_alphabet) {
        return;
      }

      LIBSEMIGROUPS_ASSERT(new_alphabet.size() == p.alphabet_v4().size());

      Alphabet actual_new_alphabet(std::move(new_alphabet));

      for (auto& rule : p.rules) {
        std::for_each(
            rule.begin(), rule.end(), [&p, &actual_new_alphabet](auto& letter) {
              letter = actual_new_alphabet.letter_no_checks(
                  p.index_no_checks(letter));
            });
      }
      p.alphabet_no_checks(std::move(actual_new_alphabet));
    }

    template <typename Word>
    void change_alphabet(Presentation<Word>& p, Word&& new_alphabet) {
      p.throw_if_bad_alphabet_or_rules();

      if (new_alphabet.size() != p.alphabet().size()) {
        LIBSEMIGROUPS_EXCEPTION("expected an alphabet of size {}, found {}",
                                p.alphabet().size(),
                                new_alphabet.size());
      }
      detail::throw_if_duplicates(
          new_alphabet.begin(), new_alphabet.end(), "letter in alphabet");
      detail::throw_if_alphabet_is_rule(p, new_alphabet);

      change_alphabet_no_checks(p, std::move(new_alphabet));
    }

    template <typename Iterator>
    Iterator longest_rule(Iterator first, Iterator last) {
      detail::throw_if_odd_number_of_rules(first, last);

      auto   result = last;
      size_t max    = 0;
      for (auto it = first; it != last; it += 2) {
        size_t val = it->size() + (it + 1)->size();
        if (val > max) {
          max    = val;
          result = it;
        }
      }
      return result;
    }

    template <typename Iterator>
    typename Iterator::value_type::size_type
    longest_rule_length(Iterator first, Iterator last) {
      auto it = longest_rule(first, last);
      if (it != last) {
        return it->size() + (it + 1)->size();
      } else {
        return 0;
      }
    }

    template <typename Iterator>
    Iterator shortest_rule(Iterator first, Iterator last) {
      detail::throw_if_odd_number_of_rules(first, last);

      auto   result = last;
      size_t min    = POSITIVE_INFINITY;
      for (auto it = first; it != last; it += 2) {
        size_t val = it->size() + (it + 1)->size();
        if (val < min) {
          min    = val;
          result = it;
        }
      }
      return result;
    }

    template <typename Iterator>
    typename Iterator::value_type::size_type
    shortest_rule_length(Iterator first, Iterator last) {
      auto it = shortest_rule(first, last);
      if (it != last) {
        return it->size() + (it + 1)->size();
      } else {
        return 0;
      }
    }

    template <typename Word>
    void remove_redundant_generators(Presentation<Word>& p) {
      using letter_type_ = typename Presentation<Word>::native_letter_type;
      throw_if_odd_number_of_rules(p);

      remove_trivial_rules(p);
      for (size_t i = 0; i != p.rules.size(); i += 2) {
        auto lhs = p.rules[i];
        auto rhs = p.rules[i + 1];
        if (lhs.size() == 1
            && std::none_of(
                rhs.cbegin(), rhs.cend(), [&lhs](letter_type_ const& a) {
                  return a == lhs[0];
                })) {
          if (rhs.size() == 1 && lhs[0] < rhs[0]) {
            std::swap(lhs, rhs);
          }
          replace_subword(p, lhs, rhs);
          p.remove_generator_no_checks(lhs[0]);
        } else if (rhs.size() == 1
                   && std::none_of(
                       lhs.cbegin(), lhs.cend(), [&rhs](letter_type_ const& a) {
                         return a == rhs[0];
                       })) {
          replace_subword(p, rhs, lhs);
          p.remove_generator_no_checks(rhs[0]);
        }
      }
      remove_trivial_rules(p);
    }

    // TODO(v4) rm
    template <typename Word>
    typename Presentation<Word>::native_letter_type
    first_unused_letter(Presentation<Word> const& p) {
      return alphabet::first_unused_letter(p.alphabet_v4());
    }

    template <typename Word>
    typename Presentation<Word>::native_letter_type
    make_semigroup(Presentation<Word>& p) {
      if (!p.contains_empty_word()) {
        return UNDEFINED;
      }
      auto e         = first_unused_letter(p);
      Word new_alpha = p.alphabet();
      new_alpha.insert(new_alpha.end(), e);
      p.alphabet(new_alpha);
      presentation::replace_word(p, {}, {e});
      presentation::add_identity_rules(p, e);
      p.contains_empty_word(false);
      return e;
    }

    template <typename Word>
    void greedy_reduce_length(Presentation<Word>& p) {
      auto w = longest_subword_reducing_length(p);
      while (!w.empty()) {
        replace_word_with_new_generator(p, w);
        w = longest_subword_reducing_length(p);
      }
    }

    template <typename Word>
    void greedy_reduce_length_and_number_of_gens(Presentation<Word>& p) {
      auto w = longest_subword_reducing_length(p);
      while (!w.empty()) {
        auto copy = p;
        replace_word_with_new_generator(p, w);
        w = longest_subword_reducing_length(p);
        if (presentation::length(p) + p.alphabet().size()
            >= presentation::length(copy) + copy.alphabet().size()) {
          std::swap(copy, p);
          break;
        }
      }
    }

    template <typename Word>
    bool is_strongly_compressible(Presentation<Word> const& p) {
      if (p.rules.size() != 2) {
        return false;
      }
      auto const& u = p.rules[0];
      auto const& v = p.rules[1];
      return !(u.empty() || v.empty() || u.front() != v.front()
               || u.back() != v.back());
    }

    template <typename Word>
    bool strongly_compress(Presentation<Word>& p) {
      if (!is_strongly_compressible(p)) {
        return false;
      }

      auto const& u = p.rules[0];
      auto const& v = p.rules[1];

      size_t k = std::min(static_cast<size_t>(
                              detail::maximum_common_prefix(u, v).first
                              - u.cbegin()),
                          detail::maximum_common_suffix(u, v).size())
                 // TODO(v3): ensure maximum_common_prefix/suffix have
                 // same return type
                 + 1;

      size_t const n = p.alphabet().size();

      auto word_to_num = [&k, &n](auto first, auto last) {
        LIBSEMIGROUPS_ASSERT(static_cast<size_t>(std::distance(first, last))
                             == k);
        (void) k;
        size_t result = 0;
        for (auto it = first; it != last; ++it) {
          result += std::pow(n, it - first) * (*it);
        }
        return result;
      };

      auto compress_word = [&k, &word_to_num](Word const& word) {
        Word result;
        for (auto it = word.cbegin(); it <= word.cend() - k; ++it) {
          result.push_back(word_to_num(it, it + k));
        }
        return result;
      };

      p.rules[0] = compress_word(p.rules[0]);
      p.rules[1] = compress_word(p.rules[1]);
      p.alphabet_from_rules();
      normalize_alphabet(p);
      return true;
    }

    template <typename Word>
    bool reduce_to_2_generators(Presentation<Word>& p, size_t index) {
      if (index > 1) {
        LIBSEMIGROUPS_EXCEPTION("the 2nd argument must be 0 or 1, found {}",
                                index);
      } else if (p.rules.size() != 2) {
        return false;
      }
      auto const& u = p.rules[0];
      auto const& v = p.rules[1];
      if (u.empty() || v.empty() || u.front() == v.front()) {
        return false;
      }

      std::vector<typename Presentation<Word>::native_letter_type>
          non_trivial_scc = {u.front(), v.front()};

      auto const other = non_trivial_scc[(index + 1) % 2];

      for (auto const& x : p.alphabet()) {
        if (x != other) {
          replace_subword(
              p,
              {x},
              {words::human_readable_letter<Word>(non_trivial_scc[index])});
        }
      }
      p.alphabet_from_rules();
      normalize_alphabet(p);
      return true;
    }

    template <typename Word>
    void add_commutes_rules_no_checks(Presentation<Word>& p,
                                      Word const&         letters1,
                                      Word const&         letters2) {
      using words::operator+;
      size_t       m = letters1.size(), n = letters2.size();
      Word const * shorter = &letters1, *longer = &letters2;
      if (m > n) {
        std::swap(shorter, longer);
        std::swap(m, n);
      }
      Presentation<Word> q;
      for (size_t i = 0; i < m; ++i) {
        Word u = {(*shorter)[i]};
        for (size_t j = i; j < n; ++j) {
          Word v = {(*longer)[j]};
          if (u != v) {
            presentation::add_rule_no_checks(q, u + v, v + u);
          }
        }
      }
      presentation::add_rules_no_checks(p, q);
    }

    template <typename Word>
    void add_commutes_rules(Presentation<Word>& p,
                            Word const&         letters1,
                            Word const&         letters2) {
      p.throw_if_empty_word_not_allowed(std::cbegin(letters1),
                                        std::cend(letters1));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::cbegin(letters1),
                                                      std::cend(letters1));
      p.throw_if_empty_word_not_allowed(std::cbegin(letters2),
                                        std::cend(letters2));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::cbegin(letters2),
                                                      std::cend(letters2));
      add_commutes_rules_no_checks(p, letters1, letters2);
    }

    template <typename Word>
    void add_commutes_rules_no_checks(Presentation<Word>&      p,
                                      Word const&              letters,
                                      std::vector<Word> const& words) {
      using words::operator+;

      Presentation<Word> q;
      for (auto a : letters) {
        Word u = {a};
        for (auto const& v : words) {
          if (u != v) {
            presentation::add_rule_no_checks(q, u + v, v + u);
          }
        }
      }
      presentation::add_rules_no_checks(p, q);
    }

    template <typename Word>
    void add_commutes_rules(Presentation<Word>&      p,
                            Word const&              letters,
                            std::vector<Word> const& words) {
      p.throw_if_empty_word_not_allowed(std::cbegin(letters),
                                        std::cend(letters));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::cbegin(letters),
                                                      std::cend(letters));
      for (Word const& word : words) {
        p.throw_if_empty_word_not_allowed(std::cbegin(word), std::cend(word));
        p.alphabet_v4().throw_if_letter_not_in_alphabet(std::cbegin(word),
                                                        std::cend(word));
      }
      add_commutes_rules_no_checks(p, letters, words);
    }

    template <typename Word>
    Word commutator_no_checks(Word const& x,
                              Word const& y,
                              Word const& alphabet,
                              Word const& inverses) {
      Word commutator;
      for (Word const& word : {x, y}) {
        for (auto letter_it = std::crbegin(word); letter_it != std::crend(word);
             ++letter_it) {
          // Get position of letter in <alphabet>, and push the corresponding
          // inverse
          auto it = std::find(
              std::cbegin(alphabet), std::cend(alphabet), *letter_it);
          LIBSEMIGROUPS_ASSERT(it != std::cend(alphabet));
          commutator.push_back(inverses[std::distance(alphabet.cbegin(), it)]);
        }
      }
      commutator.insert(std::end(commutator), std::cbegin(x), std::cend(x));
      commutator.insert(std::end(commutator), std::cbegin(y), std::cend(y));
      return commutator;
    }

    template <typename Word>
    Word commutator(Word const& x,
                    Word const& y,
                    Word const& alphabet,
                    Word const& inverses) {
      detail::throw_if_duplicates(
          alphabet.begin(), alphabet.end(), "letter in alphabet");
      throw_if_bad_inverses(alphabet, inverses);
      Alphabet<Word> lphbt(alphabet);
      lphbt.throw_if_letter_not_in_alphabet(x.cbegin(), x.cend());
      lphbt.throw_if_letter_not_in_alphabet(y.cbegin(), y.cend());

      return commutator_no_checks(x, y, alphabet, inverses);
    }

    template <typename Word>
    Word commutator(Presentation<Word> const& p,
                    Word const&               x,
                    Word const&               y,
                    Word const&               inverses) {
      throw_if_bad_inverses(p, inverses);
      p.throw_if_empty_word_not_allowed(std::cbegin(x), std::cend(x));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::cbegin(x),
                                                      std::cend(x));
      p.throw_if_empty_word_not_allowed(std::cbegin(y), std::cend(y));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::cbegin(y),
                                                      std::cend(y));

      return commutator_no_checks(p, x, y, inverses);
    }

    template <typename Word>
    Word commutator(Presentation<Word> const& p, Word const& x, Word const& y) {
      p.throw_if_empty_word_not_allowed(std::cbegin(x), std::cend(x));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::cbegin(x),
                                                      std::cend(x));
      p.throw_if_empty_word_not_allowed(std::cbegin(y), std::cend(y));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::cbegin(y),
                                                      std::cend(y));

      auto [alphabet, inverses] = try_detect_group_inverses(p);
      Alphabet<Word> lphbt(alphabet);
      lphbt.throw_if_letter_not_in_alphabet(x.cbegin(), x.cend());
      lphbt.throw_if_letter_not_in_alphabet(y.cbegin(), y.cend());
      return commutator_no_checks(x, y, alphabet, inverses);
    }

    template <typename Word>
    void
    add_commutator_rule(Presentation<Word>& p,
                        Word const&         x,
                        Word const&         y,
                        Word const&         alphabet,
                        Word const&         inverses,
                        typename Presentation<Word>::native_letter_type id) {
      p.throw_if_empty_word_not_allowed(std::begin(alphabet),
                                        std::end(alphabet));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::begin(alphabet),
                                                      std::end(alphabet));
      p.throw_if_empty_word_not_allowed(std::begin(inverses),
                                        std::end(inverses));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::begin(inverses),
                                                      std::end(inverses));
      detail::throw_if_duplicates(
          alphabet.begin(), alphabet.end(), "letter in alphabet");
      throw_if_bad_inverses(alphabet, inverses);
      Alphabet<Word> lphbt(alphabet);
      lphbt.throw_if_letter_not_in_alphabet(x.cbegin(), x.cend());
      lphbt.throw_if_letter_not_in_alphabet(y.cbegin(), y.cend());
      if (id != UNDEFINED) {
        p.alphabet_v4().throw_if_letter_not_in_alphabet(id);
      }

      add_commutator_rule_no_checks(p, x, y, alphabet, inverses, id);
    }

    template <typename Word>
    void
    add_commutator_rule(Presentation<Word>& p,
                        Word const&         x,
                        Word const&         y,
                        Word const&         inverses,
                        typename Presentation<Word>::native_letter_type id) {
      p.throw_if_empty_word_not_allowed(std::begin(inverses),
                                        std::end(inverses));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::begin(inverses),
                                                      std::end(inverses));
      throw_if_bad_inverses(p, inverses);
      p.throw_if_empty_word_not_allowed(std::begin(x), std::end(x));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::begin(x),
                                                      std::end(x));
      p.throw_if_empty_word_not_allowed(std::begin(y), std::end(y));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::begin(y),
                                                      std::end(y));
      if (id != UNDEFINED) {
        p.alphabet_v4().throw_if_letter_not_in_alphabet(id);
      }

      add_commutator_rule_no_checks(p, x, y, inverses, id);
    }

    template <typename Word>
    void
    add_commutator_rule(Presentation<Word>&                             p,
                        Word const&                                     x,
                        Word const&                                     y,
                        typename Presentation<Word>::native_letter_type id) {
      p.throw_if_empty_word_not_allowed(std::begin(x), std::end(x));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::begin(x),
                                                      std::end(x));
      p.throw_if_empty_word_not_allowed(std::begin(y), std::end(y));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::begin(y),
                                                      std::end(y));
      if (id != UNDEFINED) {
        p.alphabet_v4().throw_if_letter_not_in_alphabet(id);
      }

      auto [alphabet, inverses] = try_detect_group_inverses(p);
      Alphabet<Word> lphbt(alphabet);
      lphbt.throw_if_letter_not_in_alphabet(x.cbegin(), x.cend());
      lphbt.throw_if_letter_not_in_alphabet(y.cbegin(), y.cend());

      add_commutator_rule_no_checks(p, x, y, alphabet, inverses, id);
    }

    template <typename Word>
    void balance_no_checks(Presentation<Word>& p,
                           Word const&         letters,
                           Word const&         inverses) {
      // TODO(later) check args (including that p.contains_empty_word)
      // So that longer relations are on the lhs
      presentation::sort_each_rule(p);

      std::unordered_map<typename Word::value_type, size_t> map;

      for (auto [i, x] : rx::enumerate(letters)) {
        map.emplace(x, i);
      }

      for (auto it = p.rules.begin(); it != p.rules.end(); it += 2) {
        auto& l = *it;
        auto& r = *(it + 1);
        // Check that we aren't actually about to remove one of the inverse
        // relations itself
        if (l.size() == 2 && r.empty()) {
          auto mit = map.find(l.front());
          if (mit != map.cend() && l.back() == inverses[mit->second]) {
            continue;
          }
        }

        size_t const min = (l.size() + r.size()) % 2;
        while (l.size() - r.size() > min) {
          auto mit = map.find(l.back());
          if (mit != map.cend()) {
            r.insert(r.end(), inverses[mit->second]);
            l.erase(l.end() - 1);
          } else {
            break;
          }
        }
        while (l.size() - r.size() > min) {
          auto mit = map.find(l.front());
          if (mit != map.cend()) {
            r.insert(r.begin(), inverses[mit->second]);
            l.erase(l.begin());
          } else {
            break;
          }
        }
      }
    }

    template <typename Word>
    void balance(Presentation<Word>& p) {
      p.throw_if_bad_alphabet_or_rules();
      if (!p.contains_empty_word()) {
        return;
      }
      auto [letters, inverses] = try_detect_group_inverses(p);
      balance_no_checks(p, letters, inverses);
    }

    template <typename Word>
    void try_detect_group_inverses(Presentation<Word> const& p,
                                   Word&                     letters,
                                   Word&                     inverses) {
      p.throw_if_bad_alphabet_or_rules();
      using value_type = typename Word::value_type;
      // values in this map are pairs <p> such that <p.first> is a found
      // inverse for the key, and <p.second> is the index of the rule showing
      // this.
      std::unordered_map<value_type, std::pair<value_type, size_t>> map;

      for (size_t pos = 0; pos != p.rules.size(); pos += 2) {
        // We use pointers here so that they can be swapped without changing
        // <p>
        Word const* lhs = &p.rules[pos];
        Word const* rhs = &p.rules[pos + 1];
        if (lhs->empty() && rhs->size() == 2) {
          std::swap(lhs, rhs);
        }
        if (lhs->size() == 2 && rhs->empty()) {
          auto letter = (*lhs)[0], inverse = (*lhs)[1];
          auto [it, inserted] = map.emplace(letter, std::pair{inverse, pos});

          if (!inserted && it->second.first != inverse) {
            value_type alt_inverse = it->second.first;
            size_t     alt_pos     = it->second.second;
            LIBSEMIGROUPS_EXCEPTION(
                "the rules {} = {} (rule {}) and {} = {} (rule {}) yield "
                "the conflicting values {} != {} for the inverse of {}, "
                "please use the 2- or 3-argument version of this function "
                "to explicitly specify the inverses",
                detail::to_printable(*lhs),
                detail::to_printable(*rhs),
                pos / 2,
                detail::to_printable(p.rules[alt_pos]),
                detail::to_printable(p.rules[alt_pos + 1]),
                alt_pos / 2,
                detail::to_printable(inverse),
                detail::to_printable(alt_inverse),
                detail::to_printable(letter));
          }
        }
      }
      for (auto const& [key, val] : map) {
        if (map[val.first].first == key) {
          letters.push_back(key);
          inverses.push_back(val.first);
        }
      }
    }

    template <typename Word>
    std::pair<Word, Word>
    try_detect_group_inverses(Presentation<Word> const& p) {
      Word letters;
      Word inverses;
      try_detect_group_inverses(p, letters, inverses);
      return {letters, inverses};
    }

    template <typename Word>
    void add_involution_rules(Presentation<Word>& p, Word const& letters) {
      p.throw_if_empty_word_not_allowed(std::begin(letters), std::end(letters));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::begin(letters),
                                                      std::end(letters));
      if (!p.contains_empty_word()) {
        LIBSEMIGROUPS_EXCEPTION("this function requires the presentation to "
                                "contain the empty word, did you mean to "
                                "call contains_empty_word(true) first?");
      }
      add_involution_rules_no_checks(p, letters);
    }

    template <typename Word>
    void add_cyclic_conjugates_no_checks(Presentation<Word>& p,
                                         Word const&         relator) {
      for (size_t i = 0; i <= relator.size(); ++i) {
        Word copy(relator);
        std::rotate(copy.begin(), copy.begin() + i, copy.end());
        presentation::add_rule_no_checks(p, copy, Word());
      }
    }

    template <typename Word>
    void add_cyclic_conjugates(Presentation<Word>& p, Word const& relator) {
      // TODO should relator be non-empty too?
      p.alphabet_v4().throw_if_letter_not_in_alphabet(relator.begin(),
                                                      relator.end());
      if (!p.contains_empty_word()) {
        LIBSEMIGROUPS_EXCEPTION("this function requires the presentation to "
                                "contain the empty word, did you mean to "
                                "call contains_empty_word(true) first?");
      }
      add_cyclic_conjugates_no_checks(p, relator);
    }

    template <typename Word>
    typename std::vector<Word>::iterator
    find_rule_no_checks(Presentation<Word>& p,
                        Word const&         lhs,
                        Word const&         rhs) {
      for (auto it = p.rules.begin(); it != p.rules.end(); it += 2) {
        if (*it == lhs && *(it + 1) == rhs) {
          return it;
        }
      }
      return p.rules.end();
    }

    template <typename Word>
    size_t index_rule_no_checks(Presentation<Word> const& p,
                                Word const&               lhs,
                                Word const&               rhs) {
      auto it = find_rule_no_checks(p, lhs, rhs);
      if (it != p.rules.cend()) {
        return std::distance(p.rules.begin(), it);
      }
      return UNDEFINED;
    }
  }  // namespace presentation

  ////////////////////////////////////////////////////////////////////////
  // Helpers in the global libsemigroups namespace
  ////////////////////////////////////////////////////////////////////////

  template <typename Word>
  std::string to_human_readable_repr(Presentation<Word> const& p) {
    using detail::group_digits;
    size_t alphabet_size = p.alphabet().size();
    size_t n_rules       = p.rules.size() / 2;
    return fmt::format(
        "<{} presentation with {} letter{}, {} rule{}, and length {}>",
        (p.contains_empty_word() ? "monoid" : "semigroup"),
        group_digits(alphabet_size),
        (alphabet_size == 1 ? "" : "s"),
        group_digits(n_rules),
        (n_rules == 1 ? "" : "s"),
        group_digits(presentation::length(p)));
  }

  namespace v4 {
    ////////////////////////////////////////////////////////////////////////
    // Presentation + function -> Presentation
    ////////////////////////////////////////////////////////////////////////

    template <typename Result, typename Word, typename Func>
    auto to(Presentation<Word> const& p, Func&& f) -> std::enable_if_t<
        std::is_same_v<Presentation<typename Result::native_word_type>, Result>,
        Result> {
      using WordOutput = typename Result::native_word_type;

      static_assert(
          std::is_invocable_v<std::decay_t<Func>,
                              typename Presentation<Word>::native_letter_type>);

      // Must call p.throw_if_bad_alphabet_or_rules otherwise f(val) may
      // segfault if val is not in the alphabet
      p.throw_if_bad_alphabet_or_rules();
      // TODO(v4) use Alphabet object here instead of duplicating the code
      // from
      // ...
      Result result;
      result.contains_empty_word(p.contains_empty_word());
      WordOutput new_alphabet;
      new_alphabet.resize(p.alphabet().size());
      std::transform(
          p.alphabet().cbegin(), p.alphabet().cend(), new_alphabet.begin(), f);
      // TODO(1) use alphabet_no_checks when it is implemented
      result.alphabet(new_alphabet);
      // TODO(v4) ... to here, can't do it now without constructors/init for
      // Presentations from Alphabet objects
      WordOutput rel;
      for (auto it = p.rules.cbegin(); it != p.rules.cend(); ++it) {
        rel.resize(it->size());
        std::transform(it->cbegin(), it->cend(), rel.begin(), f);
        result.rules.push_back(std::move(rel));
        rel.clear();
      }
      return result;
    }

    ////////////////////////////////////////////////////////////////////////
    // Presentation -> Presentation
    ////////////////////////////////////////////////////////////////////////

    template <typename Result, typename Word>
    auto to(Presentation<Word> const& p) -> std::enable_if_t<
        std::is_same_v<Presentation<typename Result::native_word_type>, Result>
            && !std::is_same_v<typename Result::native_word_type, Word>,
        Result> {
      using WordOutput = typename Result::native_word_type;
      return v4::to<Result>(p, [&p](auto val) {
        return words::human_readable_letter<WordOutput>(p.index(val));
      });
    }

  }  // namespace v4

}  // namespace libsemigroups

#endif  // LIBSEMIGROUPS_PRESENTATION_HELPERS_HPP_
