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

#ifndef LIBSEMIGROUPS_PRESENTATION_HELPERS_DEPRECATED_HPP_
#define LIBSEMIGROUPS_PRESENTATION_HELPERS_DEPRECATED_HPP_

#include <cstring>           // for strlen
#include <initializer_list>  // for initializer_list
#include <string>            // for basic_string, string
#include <string_view>       // for basic_string_view
#include <utility>           // for pair
#include <vector>            // for vector

#include "alphabet-class.hpp"        // for Alphabet::throw_if_l...
#include "constants.hpp"             // for UNDEFINED
#include "exception.hpp"             // for find_duplicates, thr...
#include "presentation-class.hpp"    // for Presentation
#include "presentation-helpers.hpp"  // for balance_no_checks
#include "ranges.hpp"                // for enumerate

#include "detail/fmt.hpp"  // for format

namespace libsemigroups {
  namespace presentation {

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
    //!
    //! \deprecated_warning{overload} Pass the words to `add_commutes_rules` as
    //! a `std::vector<Word>`.
    template <typename Word>
    [[deprecated("Pass the words to add_commutes_rules "
                 "as a std::vector<Word>.")]] void
    add_commutes_rules(Presentation<Word>&         p,
                       Word const&                 letters,
                       std::initializer_list<Word> words) {
      add_commutes_rules(p, letters, std::vector(words));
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
    //!
    //! \deprecated_warning{overload} Pass the words to
    //! `add_commutes_rules_no_checks` as a `std::vector<Word>`.
    template <typename Word>
    [[deprecated("Pass the words to add_commutes_rules_no_checks as a "
                 "std::vector<Word>.")]] void
    add_commutes_rules_no_checks(Presentation<Word>&         p,
                                 Word const&                 letters,
                                 std::initializer_list<Word> words) {
      add_commutes_rules_no_checks(p, letters, std::vector(words));
    }

    //! \brief Add all cyclic permutations of a word as relators in a
    //! presentation.
    //!
    //! This function adds one rule with left-hand side \c w and right-hand side
    //! the empty word to the presentation \p p, for every cyclic
    //! permutation \c w of \p relator.
    //!
    //! \tparam Word1 the type of the words in the presentation.
    //! \tparam Word2 the type of the word \p relator.
    //! \param p the presentation.
    //! \param relator the word.
    //!
    //! \throws LibsemigroupsException if \p relator contains any letters not
    //! belonging to `p.alphabet()`.
    //!
    //! \throws LibsemigroupsException if \p p does not contain the empty word.
    //!
    //! \note If multiple cyclic permutations of \p relator are equal, then
    //! there will be duplicate rules added to the presentation \p p. You can
    //! remove these by calling \ref remove_duplicate_rules.
    //!
    //! \deprecated_warning{overload} Use `add_cyclic_conjugates(p,
    //! Word1(relator))` instead.
    template <typename Word1, typename Word2>
    [[deprecated("Use add_cyclic_conjugates(p, Word1(relator)) "
                 "instead.")]] void
    add_cyclic_conjugates(Presentation<Word1>& p, Word2 const& relator) {
      add_cyclic_conjugates(p, Word1(relator));
    }

    //! \brief Add all cyclic permutations of a word as relators in a
    //! presentation.
    //!
    //! This is an overload for
    //! \ref add_cyclic_conjugates(Presentation<Word>&, Word const&)
    //! to allow a string literal for \p relator.
    //!
    //! \deprecated_warning{overload} Use `add_cyclic_conjugates(p,
    //! std::string(relator))` instead.
    [[deprecated("Use add_cyclic_conjugates(p, std::string(relator)) "
                 "instead.")]] inline void
    add_cyclic_conjugates(Presentation<std::string>& p, char const* relator) {
      add_cyclic_conjugates(p, std::string(relator));
    }

    //! \brief Add all cyclic permutations of a word as relators in a
    //! presentation.
    //!
    //! This is an overload for
    //! \ref add_cyclic_conjugates_no_checks(Presentation<Word>&, Word const&)
    //! to allow a different word type for \p relator.
    //!
    //! \deprecated_warning{overload} Use `add_cyclic_conjugates_no_checks(p,
    //! Word1(relator))` instead.
    template <typename Word1, typename Word2>
    [[deprecated("Use add_cyclic_conjugates_no_checks(p, Word1(relator)) "
                 "instead.")]] void
    add_cyclic_conjugates_no_checks(Presentation<Word1>& p,
                                    Word2 const&         relator) {
      add_cyclic_conjugates_no_checks(p, Word1(relator));
    }

    //! \brief Add all cyclic permutations of a word as relators in a
    //! presentation.
    //!
    //! This is an overload for
    //! \ref add_cyclic_conjugates_no_checks(Presentation<Word>&, Word const&)
    //! to allow a string literal for \p relator.
    //!
    //! \deprecated_warning{overload} Use `add_cyclic_conjugates_no_checks(p,
    //! std::string(relator))` instead.
    [[deprecated("Use add_cyclic_conjugates_no_checks(p, std::string(relator)) "
                 "instead.")]] inline void
    add_cyclic_conjugates_no_checks(Presentation<std::string>& p,
                                    char const*                relator) {
      add_cyclic_conjugates_no_checks(p, std::string(relator));
    }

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
    //!
    //! \deprecated_warning{overload} Use `add_inverse_rules(p,
    //! std::string(vals), e)` instead.
    [[deprecated("Use add_inverse_rules(p, std::string(vals), e) "
                 "instead.")]] void
    add_inverse_rules(Presentation<std::string>& p,
                      char const*                vals,
                      char                       e = UNDEFINED);

    //! \brief Add a rule to the presentation by `char const*`.
    //!
    //! Adds the rule with left-hand side \p lhop and right-hand side \p rhop
    //! to the rules.
    //!
    //! \param p the presentation.
    //! \param lhop the left-hand side of the rule.
    //! \param rhop the right-hand side of the rule.
    //!
    //! \throws LibsemigroupsException if \p lhop or \p rhop contains any
    //! letters not belonging to `p.alphabet()`.
    //!
    //! \deprecated_warning{overload} Use `add_rule(p, std::string(lhop),
    //! std::string(rhop))` instead.
    [[deprecated("Use add_rule(p, std::string(lhop), std::string(rhop)) "
                 "instead.")]] void
    add_rule(Presentation<std::string>& p, char const* lhop, char const* rhop);

    //! \brief Add a rule to the presentation by `string const &` and
    //! `char const*`.
    //!
    //! Adds the rule with left-hand side \p lhop and right-hand side \p rhop
    //! to the rules.
    //!
    //! \param p the presentation.
    //! \param lhop the left-hand side of the rule.
    //! \param rhop the right-hand side of the rule.
    //!
    //! \throws LibsemigroupsException if \p lhop or \p rhop contains any
    //! letters not belonging to `p.alphabet()`.
    //!
    //! \deprecated_warning{overload} Use `add_rule(p, lhop, std::string(rhop))`
    //! instead.
    [[deprecated("Use add_rule(p, lhop, std::string(rhop)) "
                 "instead.")]] void
    add_rule(Presentation<std::string>& p,
             std::string const&         lhop,
             char const*                rhop);

    //! \brief Add a rule to the presentation by `char const*` and
    //! `string const &`.
    //!
    //! Adds the rule with left-hand side \p lhop and right-hand side \p rhop
    //! to the rules.
    //!
    //! \param p the presentation.
    //! \param lhop the left-hand side of the rule.
    //! \param rhop the right-hand side of the rule.
    //!
    //! \throws LibsemigroupsException if \p lhop or \p rhop contains any
    //! letters not belonging to `p.alphabet()`.
    //!
    //! \deprecated_warning{overload} Use `add_rule(p, std::string(lhop), rhop)`
    //! instead.
    [[deprecated("Use add_rule(p, std::string(lhop), rhop) "
                 "instead.")]] void
    add_rule(Presentation<std::string>& p,
             char const*                lhop,
             std::string const&         rhop);

    //! \brief Add a rule to the presentation by `initializer_list`.
    //!
    //! Adds the rule with left-hand side \p lhop and right-hand side \p rhop
    //! to the rules.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \tparam Letter the type of the values in the `initializer_list`.
    //! \param p the presentation.
    //! \param lhop the left-hand side of the rule.
    //! \param rhop the right-hand side of the rule.
    //!
    //! \throws LibsemigroupsException if \p lhop or \p rhop contains any
    //! letters not belonging to `p.alphabet()`.
    //!
    //! \deprecated_warning{overload} Pass the two iterator ranges to
    //! `p.add_rule` instead.
    template <typename Word, typename Letter>
    [[deprecated("Pass the two iterator ranges "
                 "to p.add_rule instead.")]] void
    add_rule(Presentation<Word>&           p,
             std::initializer_list<Letter> lhop,
             std::initializer_list<Letter> rhop) {
      p.add_rule(lhop.begin(), lhop.end(), rhop.begin(), rhop.end());
    }

    //! \brief Add a rule to the presentation by `char const*`.
    //!
    //! Adds the rule with left-hand side \p lhop and right-hand side \p rhop
    //! to the rules.
    //!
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
    //!
    //! \deprecated_warning{overload} Use `add_rule_no_checks(p,
    //! std::string(lhop), std::string(rhop))` instead.
    [[deprecated("Use add_rule_no_checks(p, std::string(lhop), "
                 "std::string(rhop)) instead.")]] void
    add_rule_no_checks(Presentation<std::string>& p,
                       char const*                lhop,
                       char const*                rhop);

    //! \brief Add a rule to the presentation by `string const&` and
    //! `char const*`.
    //!
    //! Adds the rule with left-hand side \p lhop and right-hand side \p rhop
    //! to the rules.
    //!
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
    //!
    //! \deprecated_warning{overload} Use `add_rule_no_checks(p, lhop,
    //! std::string(rhop))` instead.
    [[deprecated("Use add_rule_no_checks(p, lhop, std::string(rhop)) "
                 "instead.")]] void
    add_rule_no_checks(Presentation<std::string>& p,
                       std::string const&         lhop,
                       char const*                rhop);

    //! \brief Add a rule to the presentation by `char const*` and
    //! `string const&`.
    //!
    //! Adds the rule with left-hand side \p lhop and right-hand side \p rhop
    //! to the rules.
    //!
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
    //!
    //! \deprecated_warning{overload} Use `add_rule_no_checks(p,
    //! std::string(lhop), rhop)` instead.
    [[deprecated("Use add_rule_no_checks(p, std::string(lhop), rhop) "
                 "instead.")]] void
    add_rule_no_checks(Presentation<std::string>& p,
                       char const*                lhop,
                       std::string const&         rhop);

    //! \brief Add a rule to the presentation by `initializer_list`.
    //!
    //! Adds the rule with left-hand side \p lhop and right-hand side \p rhop
    //! to the rules.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \tparam Letter the type of the values in the `initializer_list`.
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
    //!
    //! \deprecated_warning{overload} Pass the two iterator ranges to
    //! `p.add_rule_no_checks` instead.
    template <typename Word, typename Letter>
    [[deprecated("Pass the two iterator ranges to p.add_rule_no_checks "
                 "instead.")]] void
    add_rule_no_checks(Presentation<Word>&           p,
                       std::initializer_list<Letter> lhop,
                       std::initializer_list<Letter> rhop) {
      p.add_rule_no_checks(lhop.begin(), lhop.end(), rhop.begin(), rhop.end());
    }

    //! \brief Balance the length of the left-hand and right-hand sides.
    //!
    //! This overload constructs words of type \c Word1 from \p letters and
    //! \p inverses.
    //!
    //! \deprecated_warning{overload} Pass both \p letters and \p inverses to
    //! `balance_no_checks` as `Word1` objects.
    template <typename Word1, typename Word2>
    [[deprecated("Pass letters and inverses to balance_no_checks as Word1 "
                 "objects.")]] void
    balance_no_checks(Presentation<Word1>& p,
                      Word2 const&         letters,
                      Word2 const&         inverses) {
      balance_no_checks(p, Word1(letters), Word1(inverses));
    }

    //! \brief Balance the length of the left-hand and right-hand sides.
    //!
    //! This is an overload for
    //! \ref balance_no_checks(Presentation<Word>&, Word const&, Word const&)
    //! to allow std::string_view to be used for the parameters \p letters and
    //! \p inverses.
    //!
    //! \deprecated_warning{overload} Pass both \p letters and \p inverses to
    //! `balance_no_checks` as `std::string` objects.
    [[deprecated("Pass letters and inverses to balance_no_checks as "
                 "std::string objects.")]] static inline void
    balance_no_checks(Presentation<std::string>& p,
                      std::string_view           letters,
                      std::string_view           inverses) {
      balance_no_checks(p, std::string(letters), std::string(inverses));
    }

    //! \brief Balance the length of the left-hand and right-hand sides.
    //!
    //! This is an overload for
    //! \ref balance_no_checks(Presentation<Word>&, Word const&, Word const&)
    //! to allow string literals to be used for the parameters \p letters and
    //! \p inverses.
    //!
    //! \deprecated_warning{overload} Pass both \p letters and \p inverses to
    //! `balance_no_checks` as `std::string` objects.
    [[deprecated("Pass letters and inverses to balance_no_checks as "
                 "std::string objects.")]] static inline void
    balance_no_checks(Presentation<std::string>& p,
                      char const*                letters,
                      char const*                inverses) {
      balance_no_checks(p, std::string(letters), std::string(inverses));
    }

    //! \brief Change or re-order the alphabet.
    //!
    //! This function replaces `p.alphabet()` with \p new_alphabet where
    //! possible, and re-writes the rules in the presentation using the new
    //! alphabet.
    //!
    //! \param p the presentation.
    //! \param new_alphabet the replacement alphabet.
    //!
    //! \throws LibsemigroupsException if the size of `p.alphabet()` and
    //! \p new_alphabet do not agree.
    //!
    //! \deprecated_warning{overload} Use `change_alphabet(p,
    //! std::string(new_alphabet))` instead.
    [[deprecated("Use change_alphabet(p, std::string(new_alphabet)) "
                 "instead.")]] inline void
    change_alphabet(Presentation<std::string>& p, char const* new_alphabet) {
      change_alphabet(p, std::string(new_alphabet));
    }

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
    //!
    //! \deprecated_warning{function} Use
    //! `alphabet::first_unused_letter(p.alphabet_v4())` instead.
    template <typename Word>
    [[deprecated("Use alphabet::first_unused_letter(p.alphabet_v4()) "
                 "instead!")]] [[nodiscard]]
    typename Presentation<Word>::native_letter_type
    first_unused_letter(Presentation<Word> const& p);

    //! \brief Check if the presentation is normalized.
    //!
    //! This function returns `true` if the \ref Presentation::alphabet of
    //! \p p is `0` to `p.alphabet_v4().size() - 1` and `false`
    //! otherwise.
    //!
    //! \param p the presentation to check.
    //!
    //! \returns Whether or not the presentation \p p is normalized.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \sa \ref throw_if_not_normalized.
    //!
    //! \deprecated_warning{function} Use
    //! `alphabet::is_normalized(p.alphabet_v4())` instead.
    template <typename Word>
    [[deprecated("Use alphabet::is_normalized(p.alphabet_v4()) "
                 "instead.")]] [[nodiscard]] bool
    is_normalized(Presentation<Word> const& p);

    //! \brief Replace non-overlapping instances of a subword by another word by
    //! `char const*`.
    //!
    //! This function replaces every non-overlapping instance of \p existing in
    //! every rule by \p replacement. The presentation \p p is changed in-place.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //! \param existing the word to be replaced.
    //! \param replacement the replacement word.
    //!
    //! \throws LibsemigroupsException if `existing` is empty.
    //!
    //! \deprecated_warning{overload} Pass both \p existing and \p replacement
    //! to `replace_subword` as `std::string` objects.
    [[deprecated("Pass existing and replacement to replace_subword as "
                 "std::string objects.")]] inline void
    replace_subword(Presentation<std::string>& p,
                    char const*                existing,
                    char const*                replacement) {
      replace_subword(p,
                      existing,
                      existing + std::strlen(existing),
                      replacement,
                      replacement + std::strlen(replacement));
    }

    template <typename Word, typename Iterator1, typename Iterator2>
    [[deprecated(
        "Use the version with a single Iterator template parameter")]] void
    replace_subword(Presentation<Word>& p,
                    Iterator1           first_existing,
                    Iterator1           last_existing,
                    Iterator2           first_replacement,
                    Iterator2           last_replacement);

    //! \brief Replace non-overlapping instances of a subword via `char const*`.
    //!
    //! If \f$w=\f$`[first, last)` is a word, then replaces every
    //! non-overlapping instance (from left to right) of \f$w\f$ in every
    //! rule, adds a new generator \f$z\f$, and the rule \f$w = z\f$. The new
    //! generator and rule are added even if \f$w\f$ is not a subword of any
    //! rule.
    //!
    //! \param p the presentation.
    //! \param w the subword to replace.
    //!
    //! \returns The new generator added.
    //!
    //! \throws LibsemigroupsException if \p w is empty.
    //!
    //! \deprecated_warning{overload} Use `replace_word_with_new_generator(p,
    //! std::string(w))` instead.
    [[deprecated("Use replace_word_with_new_generator(p, std::string(w)) "
                 "instead.")]]
    typename Presentation<std::string>::native_letter_type
    replace_word_with_new_generator(Presentation<std::string>& p,
                                    char const*                w);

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
    template <typename Word>
    [[deprecated("Use the overload taking an lvalue "
                 "instead!")]] [[nodiscard]] Presentation<Word>&&
    reverse(Presentation<Word>&& p) {
      for (auto& rule : p.rules) {
        std::reverse(rule.begin(), rule.end());
      }
      return std::move(p);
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
    //! \deprecated_warning{overload} For inverses within \p alphabet, use
    //! `throw_if_bad_inverses(Presentation<Word>(alphabet), inverses)`. This
    //! also checks that the alphabet has distinct letters and contains every
    //! inverse.
    template <typename Word>
    [[deprecated("For inverses within the alphabet, use "
                 "throw_if_bad_inverses(Presentation<Word>(alphabet), "
                 "inverses).")]] void
    throw_if_bad_inverses(Word const& alphabet, Word const& inverses);

    //! \brief Throws an exception if \p inverses does not define valid
    //! inverses.
    //!
    //! This overload permits the type of \p inverses to differ from the word
    //! type of \p p.
    //!
    //! \tparam Word1 the type of the words in the presentation.
    //! \tparam Word2 the type of \p inverses.
    //! \param p the presentation.
    //! \param inverses the proposed inverses for `p.alphabet()`.
    //!
    //! \throws LibsemigroupsException if \p inverses does not define valid
    //! inverses for `p.alphabet()`.
    //!
    //! \deprecated_warning{overload} Use `throw_if_bad_inverses(p,
    //! Word1(inverses))` instead. This also validates \p p.
    template <typename Word1, typename Word2>
    [[deprecated("Use throw_if_bad_inverses(p, Word1(inverses)) "
                 "instead.")]] void
    throw_if_bad_inverses(Presentation<Word1> const& p, Word2 const& inverses) {
      p.throw_if_letter_not_in_alphabet(inverses.begin(), inverses.end());
      throw_if_bad_inverses(p.alphabet(), Word1(inverses));
    }

    //! \brief Throws an exception if \p inverses does not define valid
    //! inverses for \p letters.
    //!
    //! This overload permits the types of \p letters and \p inverses to differ
    //! from the word type of \p p.
    //!
    //! \tparam Word1 the type of the words in the presentation.
    //! \tparam Word2 the type of \p letters and \p inverses.
    //! \param p the presentation.
    //! \param letters the letters in the alphabet.
    //! \param inverses the proposed inverses for \p letters.
    //!
    //! \throws LibsemigroupsException if \p inverses does not define valid
    //! inverses for \p letters.
    //!
    //! \deprecated_warning{overload} Use `throw_if_bad_inverses(p,
    //! Word1(letters), Word1(inverses))` instead.
    template <typename Word1, typename Word2>
    [[deprecated("Use throw_if_bad_inverses(p, Word1(letters), "
                 "Word1(inverses)) instead.")]] void
    throw_if_bad_inverses(Presentation<Word1> const& p,
                          Word2 const&               letters,
                          Word2 const&               inverses);

    //! \brief Throws an exception if a word contains duplicate letters.
    //!
    //! Checks whether any value occurs more than once in \p word.
    //!
    //! \tparam Word the type of \p word.
    //!
    //! \param word the word to check.
    //! \param where a description of where \p word came from, used in the
    //! exception message.
    //!
    //! \throws LibsemigroupsException if \p word contains a duplicate letter.
    //!
    //! \complexity
    //! Linear in the length of \p word.
    //!
    //! \deprecated_warning{function} For alphabet letters, construct
    //! `Alphabet<Word>{word}`. Its constructor throws on a duplicate and
    //! supplies its own exception message.
    template <typename Word>
    [[deprecated("For alphabet letters, construct Alphabet<Word>{word} to "
                 "check for duplicates.")]] void
    throw_if_contains_duplicates(Word const& word, std::string_view where);

    //! \brief Throws if the presentation isn't normalized.
    //!
    //! This function throws a LibsemigroupsException if the
    //! \ref Presentation::alphabet of \p p is not `0` to
    //! `p.alphabet_v4().size() - 1`.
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
    //!
    //! \deprecated_warning{function} Use
    //! `alphabet::throw_if_not_normalized(p.alphabet_v4(), arg)` instead.
    template <typename Word>
    [[deprecated("Use alphabet::throw_if_not_normalized(p.alphabet_v4(), arg) "
                 "instead.")]] void
    throw_if_not_normalized(Presentation<Word> const& p,
                            std::string_view          arg = "1st");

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
    //!
    //! \deprecated_warning{overload} Check whether `std::distance(first, last)
    //! % 2 != 0` instead.
    template <typename Iterator>
    [[deprecated("Check whether std::distance(first, last) % 2 != 0 "
                 "instead.")]] void
    throw_if_odd_number_of_rules(Iterator first, Iterator last) {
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
    //!
    //! \deprecated_warning{overload} Check whether `p.rules.size() % 2 != 0`,
    //! or use `validate(p)` to check the entire presentation.
    template <typename Word>
    [[deprecated("Check p.rules.size() % 2 != 0, or use validate(p) to check "
                 "the entire presentation.")]] void
    throw_if_odd_number_of_rules(Presentation<Word> const& p) {
      detail::throw_if_odd_number_of_rules(p.rules.cbegin(), p.rules.cend());
    }

    //! \brief Throws an exception if a word is not over an alphabet.
    //!
    //! Checks whether every letter in \p word belongs to \p alphabet.
    //!
    //! \tparam Word the type of \p alphabet and \p word.
    //!
    //! \param alphabet the valid letters.
    //! \param word the word to check.
    //!
    //! \throws LibsemigroupsException if \p word contains a letter not in
    //! \p alphabet.
    //!
    //! \complexity
    //! On average \f$O(m + n)\f$, worst case \f$O(n^2 + mn)\f$, where \f$m\f$
    //! is the length of \p word and \f$n\f$ is the length of \p alphabet.
    //!
    //! \deprecated_warning{function} Construct an \ref Alphabet from
    //! \p alphabet and pass `word.cbegin()` and `word.cend()` to
    //! \ref Alphabet::throw_if_letter_not_in_alphabet.
    template <typename Word>
    [[deprecated(
        "Construct an Alphabet from alphabet and pass the word's "
        "iterators to Alphabet::throw_if_letter_not_in_alphabet.")]] void
    throw_if_word_not_over_alphabet(Word const& alphabet, Word const& word);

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
    //! \ref validate(Presentation<Word> const&) throws.
    //! \throws LibsemigroupsException if conflicting inverses for any letter
    //! are detected.
    //!
    //! \deprecated_warning{function} Use
    //! \ref try_detect_group_inverses(Presentation<Word> const&, Word&, Word&)
    //! instead.
    template <typename Word>
    [[deprecated("Use try_detect_group_inverses(p, letters, inverses) "
                 "instead.")]] void
    try_detect_inverses(Presentation<Word> const& p,
                        Word&                     letters,
                        Word&                     inverses) {
      try_detect_group_inverses(p, letters, inverses);
    }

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
    //! \ref validate(Presentation<Word> const&) throws.
    //! \throws LibsemigroupsException if conflicting inverses for any letter
    //! are detected.
    //!
    //! \deprecated_warning{function} Use
    //! \ref try_detect_group_inverses(Presentation<Word> const&) instead.
    template <typename Word>
    [[deprecated("Use try_detect_group_inverses(p) "
                 "instead.")]] std::pair<Word, Word>
    try_detect_inverses(Presentation<Word> const& p) {
      return try_detect_group_inverses(p);
    }

  }  // namespace presentation
}  // namespace libsemigroups

#include "presentation-helpers-deprecated.tpp"

#endif  // LIBSEMIGROUPS_PRESENTATION_HELPERS_DEPRECATED_HPP_
