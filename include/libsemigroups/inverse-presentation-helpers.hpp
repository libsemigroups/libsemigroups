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

#ifndef LIBSEMIGROUPS_INVERSE_PRESENTATION_HELPERS_HPP_
#define LIBSEMIGROUPS_INVERSE_PRESENTATION_HELPERS_HPP_

#include <string>       // for string
#include <type_traits>  // for is_same_v, enable_...

#include "inverse-presentation-class.hpp"  // for InversePresentation
#include "presentation-helpers.hpp"        // for to
#include "words-helpers.hpp"               // for human_readable_letter

// TODO(later) function called freely_reduce or something, using Stephen, to
// reduce every rule to a normal_form

namespace libsemigroups {

  namespace presentation {
    //! \brief Change or re-order the alphabet.
    //!
    //! This function replaces `p.alphabet_v4().letters()` with \p new_alphabet,
    //! where possible, and re-writes the rules and inverses in the presentation
    //! using the new alphabet.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the inverse presentation.
    //! \param new_alphabet the replacement alphabet.
    //!
    //! \throws LibsemigroupsException if:
    //! * \ref InversePresentation::throw_if_bad_alphabet_rules_or_inverses
    //!   throws on the initial presentation;
    //! * the size of `p.alphabet_v4().letters()` and \p new_alphabet do not
    //! agree;
    //! * \p new_alphabet contains duplicate letters; or
    //! * \p new_alphabet is passed as an rvalue and refers to an element of
    //!   `p.rules`.
    template <typename Word>
    void change_alphabet(InversePresentation<Word>& p, Word&& new_alphabet);

    //! \copydoc change_alphabet(InversePresentation<Word>&, Word&&)
    template <typename Word>
    void change_alphabet(InversePresentation<Word>& p,
                         Word const&                new_alphabet) {
      change_alphabet(p, Word(new_alphabet));
    }

    //! \brief Change or re-order the alphabet without checking.
    //!
    //! This function replaces `p.alphabet_v4().letters()` with \p new_alphabet
    //! and re-writes the rules and inverses in \p p using the new alphabet.
    //!
    //! \tparam Word the type of the words in the inverse presentation.
    //! \param p the inverse presentation.
    //! \param new_alphabet the replacement alphabet.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! This function does not validate its arguments. The inverse presentation
    //! must be valid, the old and new alphabets must have the same size, and
    //! the new alphabet must not contain duplicate letters. If \p new_alphabet
    //! is passed as an rvalue, it must not refer to an element of `p.rules`.
    template <typename Word>
    void change_alphabet_no_checks(InversePresentation<Word>& p,
                                   Word&&                     new_alphabet);

    //! \copydoc change_alphabet_no_checks(InversePresentation<Word>&, Word&&)
    template <typename Word>
    void change_alphabet_no_checks(InversePresentation<Word>& p,
                                   Word const&                new_alphabet) {
      change_alphabet_no_checks(p, Word(new_alphabet));
    }

    //! \copydoc greedy_reduce_length(Presentation<Word>&)
    template <typename Word>
    void greedy_reduce_length(InversePresentation<Word>& p) {
      detail::greedy_reduce_length(p);
    }

    //! \copydoc greedy_reduce_length_and_number_of_gens(Presentation<Word>&)
    template <typename Word>
    void greedy_reduce_length_and_number_of_gens(InversePresentation<Word>& p) {
      detail::greedy_reduce_length_and_number_of_gens(p);
    }

    //! \brief Return an inverse semigroup generating set.
    //!
    //! This function returns an inverse semigroup generating set of the
    //! semigroup defined by an inverse presentation. More specifically, for
    //! every letter \f$x\f$ in the alphabet of \p p the returned \c Word
    //! contains precisely one of \f$x\f$ and \f$x^{-1}\f$.
    //!
    //! \param p the InversePresentation
    //! \returns the inverse semigroup generating set.
    //!
    //! \throws LibsemigroupsException if `validate(p)` throws.
    //!
    //! \sa inverse_alphabet_no_checks
    template <typename Word>
    [[nodiscard]] Word inverse_alphabet(InversePresentation<Word> const& p);

    //! \brief Return an inverse semigroup generating set.
    //!
    //! This function returns an inverse semigroup generating set of the
    //! semigroup defined by an inverse presentation. More specifically, for
    //! every letter \f$x\f$ in the alphabet of \p p the returned \c Word
    //! contains precisely one of \f$x\f$ and \f$x^{-1}\f$.
    //!
    //! \param p the InversePresentation
    //! \returns the inverse semigroup generating set.
    //!
    //! \warning
    //! This function does no checks on its arguments.
    //!
    //! \sa inverse_alphabet
    template <typename Word>
    [[nodiscard]] Word
    inverse_alphabet_no_checks(InversePresentation<Word> const& p);

    //! \brief Invert a word in-place without checking.
    //!
    //! Replaces \p word with its inverse according to the inverses specified
    //! by \p p. More precisely, if `word` is \f$x_1 \cdots x_n\f$, then it is
    //! replaced by \f$x_n^{-1} \cdots x_1^{-1}\f$.
    //!
    //! \tparam Word the type of the words in the inverse presentation.
    //! \param p the inverse presentation specifying the inverse of every
    //! letter.
    //! \param word the word to invert.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! This function does not validate its arguments. The inverse presentation
    //! must be valid, every letter in \p word must belong to its alphabet, and
    //! the inverses of the letters in \p word must also be defined.
    template <typename Word>
    void invert_inplace_no_checks(InversePresentation<Word> const& p,
                                  Word&                            word);

    //! \brief Invert a word in-place.
    //!
    //! Replaces \p word with its inverse according to the inverses specified
    //! by \p p. More precisely, if `word` is \f$x_1 \cdots x_n\f$, then it is
    //! replaced by \f$x_n^{-1} \cdots x_1^{-1}\f$.
    //!
    //! \tparam Word the type of the words in the inverse presentation.
    //! \param p the inverse presentation specifying the inverse of every
    //! letter.
    //! \param word the word to invert.
    //!
    //! \throws LibsemigroupsException if
    //! \ref InversePresentation::throw_if_bad_alphabet_rules_or_inverses
    //! throws, or if \p word contains a letter that does not belong to the
    //! alphabet of \p p.
    template <typename Word>
    void invert_inplace(InversePresentation<Word> const& p, Word& word);

    //! \brief Invert a word without checking.
    //!
    //! Returns the inverse of \p word according to the inverses specified by
    //! \p p. More precisely, if `word` is \f$x_1 \cdots x_n\f$, then the
    //! return value is \f$x_n^{-1} \cdots x_1^{-1}\f$.
    //!
    //! \tparam Word the type of the words in the inverse presentation.
    //! \param p the inverse presentation specifying the inverse of every
    //! letter.
    //! \param word the word to invert.
    //!
    //! \returns The inverse of \p word.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! This function does not validate its arguments. The inverse presentation
    //! must be valid, every letter in \p word must belong to its alphabet, and
    //! the inverses of the letters in \p word must also be defined.
    template <typename Word>
    [[nodiscard]] Word invert_no_checks(InversePresentation<Word> const& p,
                                        Word const&                      word) {
      Word result(word);
      invert_inplace_no_checks(p, result);
      return result;
    }

    //! \brief Invert a word.
    //!
    //! Returns the inverse of \p word according to the inverses specified by
    //! \p p. More precisely, if `word` is \f$x_1 \cdots x_n\f$, then the
    //! return value is \f$x_n^{-1} \cdots x_1^{-1}\f$.
    //!
    //! \tparam Word the type of the words in the inverse presentation.
    //! \param p the inverse presentation specifying the inverse of every
    //! letter.
    //! \param word the word to invert.
    //!
    //! \returns The inverse of \p word.
    //!
    //! \throws LibsemigroupsException if
    //! \ref InversePresentation::throw_if_bad_alphabet_rules_or_inverses
    //! throws, or if \p word contains a letter that does not belong to the
    //! alphabet of \p p.
    template <typename Word>
    [[nodiscard]] Word invert(InversePresentation<Word> const& p,
                              Word const&                      word);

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
    //! \throws LibsemigroupsException if `p.contains_empty_word()` returns
    //! \c true and `validate(p)` throws.
    //!
    //! \sa validate(InversePresentation<Word> const&)
    template <typename Word>
    [[nodiscard]] typename InversePresentation<Word>::native_letter_type
    make_semigroup(InversePresentation<Word>& p);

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
    //! \ref normalize_alphabet(InversePresentation<Word>&) for the assumptions
    //! on the arguments.
    template <typename Word>
    void normalize_alphabet_no_checks(InversePresentation<Word>& p) {
      detail::normalize_alphabet_no_checks(p);
    }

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
    //! \throws LibsemigroupsException if
    //! \ref InversePresentation::throw_if_bad_alphabet_rules_or_inverses throws
    //! on the initial presentation.
    //!
    //! \throws LibsemigroupsException if any value \f$m\f$ such that
    //! \f$0\leq m < n\f$ cannot be represented by
    //! \ref Presentation::native_letter_type. For example, if \f$n = 129\f$,
    //! then \f$m = 128\f$ cannot be represented as an \c int8_t, since it
    //! overflows and becomes \f$-128\f$.
    template <typename Word>
    void normalize_alphabet(InversePresentation<Word>& p) {
      detail::normalize_alphabet(p);
    }

    //! \brief Remove any trivially redundant generators.
    //!
    //! If one side of any of the rules in the presentation \p p is a letter
    //! \c a and the other side of the rule does not contain \c a, then this
    //! function replaces every occurrence of \c a in every rule by the other
    //! side of the rule and removes \c a and its inverse from the alphabet and
    //! the inverses of the presentation. This substitution is performed for
    //! every such rule in the presentation; and the trivial rules (with both
    //! sides being identical) are removed. If both sides of a rule are letters,
    //! then the greater letter is replaced by the lesser one.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //!
    //! \throws LibsemigroupsException if `validate(p)` throws.
    //!
    //! \sa \ref validate(Presentation<Word> const&)
    template <typename Word>
    void remove_redundant_generators(InversePresentation<Word>& p);

    //! \brief Replace non-overlapping instances of a subword via iterators.
    //!
    //! If \f$w=\f$`[first, last)` is a word, then this function replaces
    //! every non-overlapping instance of \f$w\f$ in every rule, adds a new
    //! generator \f$z\f$ and an inverse for \f$z\f$, and the rule \f$w = z\f$.
    //! The new generator and rule are added even if \f$w\f$ is not a subword of
    //! any rule. The inverses of \p p need not be valid, but if they are then
    //! they remain valid after calls to this function.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \tparam Iterator the type of \p first and \p last. It must satisfy the
    //! C++17 forward iterator requirements.
    //! \param p the presentation.
    //! \param first the start of the subword to replace.
    //! \param last one beyond the end of the subword to replace.
    //!
    //! \returns a std::pair containing the new generator and new inverse added
    //! (in that order).
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! No checks are performed on the arguments. See
    //! \ref replace_word_with_new_generator for the assumptions on the
    //! arguments.
    // TODO(later) complexity
    // Not nodiscard we sometimes don't want the return value
    // TODO(later) if the word we are adding is self-inverse (maybe idempotent
    // is the best we can check), then don't add an inverse letter?
    template <typename Word, typename Iterator>
    auto replace_word_with_new_generator_no_checks(InversePresentation<Word>& p,
                                                   Iterator first,
                                                   Iterator last);

    //! \brief Replace non-overlapping instances of a subword via iterators.
    //!
    //! If \f$w=\f$`[first, last)` is a word, then this function replaces
    //! every non-overlapping instance of \f$w\f$ in every rule, adds a new
    //! generator \f$z\f$ and an inverse for \f$z\f$, and the rule \f$w = z\f$.
    //! The new generator and rule are added even if \f$w\f$ is not a subword of
    //! any rule. The inverses of \p p need not be valid, but if they are then
    //! they remain valid after calls to this function.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \tparam Iterator the type of \p first and \p last. It must satisfy the
    //! C++17 forward iterator requirements.
    //! \param p the presentation.
    //! \param first the start of the subword to replace.
    //! \param last one beyond the end of the subword to replace.
    //!
    //! \returns a std::pair containing the new generator and new inverse added
    //! (in that order).
    //!
    //! \throws LibsemigroupsException if `first == last`.
    //! \throws LibsemigroupsException if
    //! `p.alphabet_v4().throw_if_cannot_add_letters(2)` does.
    //! \throws LibsemigroupsException if
    //! `p.inverses_v4().throw_if_cannot_add_letters(2)` does.
    //! \throws LibsemigroupsException if any letter in the range from \p first
    //! to \p last is out of bounds
    template <typename Word, typename Iterator>
    auto replace_word_with_new_generator(InversePresentation<Word>& p,
                                         Iterator                   first,
                                         Iterator                   last);

    //! \brief Replace non-overlapping instances of a subword via iterators.
    //!
    //! If \f$w=\f$`[first, last)` is a word, then this function replaces every
    //! non-overlapping instance of \f$w\f$ in every rule, adds a new generator
    //! \f$z\f$ and an inverse for \f$z\f$, and the rule \f$w = z\f$. The new
    //! generator and rule are added even if \f$w\f$ is not a subword of any
    //! rule. The inverses of \p p need not be valid, but if they are then they
    //! remain valid after calls to this function.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p the presentation.
    //! \param w the word to replace.
    //!
    //! \returns a std::pair containing the new generator and new inverse added
    //! (in that order).
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! No checks are performed on the arguments. See
    //! \ref replace_word_with_new_generator for the assumptions on the
    //! arguments.
    // Not nodiscard we sometimes don't want the return value
    template <typename Word>
    auto replace_word_with_new_generator_no_checks(InversePresentation<Word>& p,
                                                   Word const& w);

    //! \brief Replace non-overlapping instances of a word with a new
    //! generator via const reference.
    //!
    //! If \p w is a word, then this function replaces every non-overlapping
    //! instance of \p w in every rule, adds a new generator \f$z\f$ and an
    //! inverse for \f$z\f$, and the rule \f$w = z\f$. The new generator and
    //! rule are added even if \p w is not a subword of any rule. The inverses
    //! of \p p need not be valid, but if they are then they remain valid after
    //! calls to this function.
    //!
    //! \tparam Word the type of the words in the presentation.
    //!
    //! \param p the presentation.
    //! \param w the subword to replace.
    //!
    //! \returns a std::pair containing the new generator and new inverse added
    //! (in that order).
    //!
    //! \throws LibsemigroupsException if \p w is empty.
    //! \throws LibsemigroupsException if
    //! `p.alphabet_v4().throw_if_cannot_add_letters(2)` does.
    //! \throws LibsemigroupsException if
    //! `p.inverses_v4().throw_if_cannot_add_letters(2)` does.
    //! \throws LibsemigroupsException if any letter in \p w is out of bounds
    // Not nodiscard we sometimes don't want the return value
    template <typename Word>
    auto replace_word_with_new_generator(InversePresentation<Word>& p,
                                         Word const&                w);
  }  // namespace presentation

  ////////////////////////////////////////////////////////////////////////
  // Helpers in the global libsemigroups namespace
  ////////////////////////////////////////////////////////////////////////

  //! \ingroup presentations_group
  //!
  //! \brief Compare for inequality.
  //!
  //! Returns \c true if \p lhop does not equal \p rhop by comparing the
  //! the alphabets, inverses, and rules.
  //!
  //! \tparam Word the type of the words in the inverse presentations.
  //! \param lhop an inverse presentation that is to be compared.
  //! \param rhop an inverse presentation that is to be compared.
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
  [[nodiscard]] bool operator!=(InversePresentation<Word> const& lhop,
                                InversePresentation<Word> const& rhop) {
    return !(lhop == rhop);
  }

  //! \ingroup presentations_group
  //!
  //! \brief Compare for equality.
  //!
  //! Returns \c true if \p lhop equals \p rhop by comparing the
  //! the alphabets, inverses, and rules.
  //!
  //! \tparam Word the type of the words in the inverse presentations.
  //! \param lhop an inverse presentation that is to be compared.
  //! \param rhop an inverse presentation that is to be compared.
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
  [[nodiscard]] bool operator==(InversePresentation<Word> const& lhop,
                                InversePresentation<Word> const& rhop) {
    return lhop.alphabet_v4() == rhop.alphabet_v4() && lhop.rules == rhop.rules
           && lhop.inverses_v4() == rhop.inverses_v4();
  }

  //! \ingroup presentations_group
  //!
  //! \brief Return a human readable representation of an InversePresentation.
  //!
  //! Return a human readable representation of an InversePresentation.
  //!
  //! \tparam Word the type of the words in the InversePresentation.
  //! \param p the InversePresentation.
  //!
  //! \returns A string containing a human readable representation.
  //!
  //! \exceptions
  //! \no_libsemigroups_except
  template <typename Word>
  [[nodiscard]] std::string
  to_human_readable_repr(InversePresentation<Word> const& p);

  // NOTE: This stuff is in the v4 namespace because it used to be in
  // to-presentation.hpp but due to header include difficulties, we decided to
  // put it back here.
  namespace v4 {
    ////////////////////////////////////////////////////////////////////////
    // InversePresentation + function -> InversePresentation
    ////////////////////////////////////////////////////////////////////////

    template <typename Result, typename Word, typename Func>
    [[nodiscard]] auto
    to(InversePresentation<Word> const& ip, Func&& f) -> std::enable_if_t<
        std::is_same_v<InversePresentation<typename Result::native_word_type>,
                       Result>,
        Result>;

    ////////////////////////////////////////////////////////////////////////
    // InversePresentation -> InversePresentation
    ////////////////////////////////////////////////////////////////////////

    template <typename Result, typename Word>
    [[nodiscard]] auto
    to(InversePresentation<Word> const& ip) -> std::enable_if_t<
        std::is_same_v<InversePresentation<typename Result::native_word_type>,
                       Result>
            && !std::is_same_v<Word, typename Result::native_word_type>,
        Result> {
      using WordOutput = typename Result::native_word_type;
      return v4::to<InversePresentation<WordOutput>>(ip, [&ip](auto val) {
        return words::human_readable_letter<WordOutput>(
            ip.alphabet_v4().index(val));
      });
    }

    // This function is documented above because Doxygen conflates these two
    // functions.
    template <typename Result, typename Word>
    [[nodiscard]] auto to(InversePresentation<Word> const& ip) noexcept
        -> std::enable_if_t<std::is_same_v<InversePresentation<Word>, Result>,
                            Result const&> {
      return ip;
    }

    ////////////////////////////////////////////////////////////////////////
    // Presentation -> InversePresentation
    ////////////////////////////////////////////////////////////////////////

    template <template <typename...> typename Thing, typename Word>
    [[nodiscard]] auto to(Presentation<Word> const& p) -> std::enable_if_t<
        std::is_same_v<InversePresentation<Word>, Thing<Word>>,
        InversePresentation<Word>>;
  }  // namespace v4

}  // namespace libsemigroups

#include "inverse-presentation-helpers.tpp"

#endif  // LIBSEMIGROUPS_INVERSE_PRESENTATION_HELPERS_HPP_
