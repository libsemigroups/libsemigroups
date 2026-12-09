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

#ifndef LIBSEMIGROUPS_PRESENTATION_CLASS_HPP_
#define LIBSEMIGROUPS_PRESENTATION_CLASS_HPP_

#include <initializer_list>  // for initializer_list
#include <iterator>          // for distance
#include <string>            // for basic_string, string
#include <string_view>       // for basic_string_view, str...
#include <type_traits>       // for is_same_v, enable_if_t
#include <utility>           // for move
#include <vector>            // for vector

#include "alphabet-class.hpp"           // for validate, Alphabet
#include "alphabet-helpers.hpp"         // for add_letter
#include "exception.hpp"                // for LIBSEMIGROUPS_EXCEPTION
#include "presentation-deprecated.hpp"  // for PresentationBase

namespace libsemigroups {

  //! \defgroup presentations_group Presentations
  //!
  //! This file contains documentation related to semigroup and monoid
  //! presentations in `libsemigroups`.
  //!
  //! There are three classes and three namespaces with functionality related to
  //! presentations:
  //! * \ref Alphabet "the Alphabet class"
  //! * \ref Presentation "the Presentation class"
  //! * \ref InversePresentation "the InversePresentation class"
  //! * \ref alphabet "Helper functions for alphabets"
  //! * \ref presentation "Helper functions for presentations"
  //! * \ref presentation::examples "Presentations for standard examples".
  //!
  //! For documentation on how to create presentations and/or alphabets from
  //! other `libsemigroups` objects, see the documentation for:
  //!
  //! * `to<Alphabet>` functions \ref to_alphabet_group "here"
  //! * `to<Presentation>` functions \ref to_presentation_group "here".

  //! \ingroup presentations_group
  //!
  //! \brief For an implementation of presentations for semigroups or monoids.
  //!
  //! Defined in `presentation-class.hpp`.
  //!
  //! This class template can be used to construction presentations for
  //! semigroups or monoids and is intended to be used as the input to other
  //! algorithms in `libsemigroups`. The idea is to provide a shallow wrapper
  //! around a vector of words of type `Word`. We refer to this vector of words
  //! as the \a rules of the presentation. In addition to the rules, a
  //! Presentation object has an \a alphabet.
  //!
  //! In a valid presentation, rules will only consist of letters from within
  //! the alphabet; however, for performance reasons, it is possible to update
  //! both the rules and the alphabet independently of each other. For this
  //! reason, it is possible for the alphabet and the rules to become out of
  //! sync. The Presentation class provides some checks that the rules define a
  //! valid presentation, and some related functionality is available in the
  //! namespace `libsemigroups::presentation`.
  //!
  //! \tparam Word the type of the underlying words.
// TODO(v4) remove inheritance from PresentationBase
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
  template <typename Word>
  class Presentation : public PresentationBase {
#pragma GCC diagnostic pop

   public:
    //! \brief Type of the words in the rules of a Presentation object.
    using native_word_type = Word;

    //! \brief Type of the letters in the words that constitute the rules of
    //! a Presentation object.
    using native_letter_type = typename native_word_type::value_type;

    //! \brief Type of a const iterator to either side of a rule.
    using const_iterator =
        typename std::vector<native_word_type>::const_iterator;

    //! \brief Type of an iterator to either side of a rule.
    using iterator = typename std::vector<native_word_type>::iterator;

    //! \brief Size type for rules.
    using size_type = typename std::vector<native_word_type>::size_type;

    using word_type [[deprecated("use native_word_type instead")]]
    = native_word_type;

    using letter_type [[deprecated("use native_letter_type instead")]]
    = native_letter_type;

   private:
    Alphabet<Word> _alphabet;
    bool           _contains_empty_word;

   public:
    //! \brief Data member holding the rules of the presentation.
    //!
    //! The rules can be altered using the member functions of `std::vector`,
    //! and the presentation can be checked for validity using
    //! \ref validate(Presentation<Word> const&).
    std::vector<native_word_type> rules;

    //! \brief Default constructor.
    //!
    //! Constructs an empty presentation with no rules and no alphabet.
    Presentation();

    //! \brief Remove the alphabet and all rules.
    //!
    //! This function clears the alphabet and all rules from the presentation,
    //! putting it back into the state it would be in if it was newly
    //! constructed.
    //!
    //! \returns A reference to `this`.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    Presentation& init();

    //! \brief Construct a presentation by size of alphabet.
    //!
    //!  This function constructs a Presentation object where with alphabet
    //!  `Alphabet<Word>(n)`.
    //!
    //! \param n the size of the alphabet.
    //!
    //! \throws LibsemigroupsException if the value of \p n is greater than
    //! Alphabet<Word>::max_size.
    explicit Presentation(size_type n) : Presentation() {
      _alphabet.init(n);
    }

    //! \brief Re-initialize the presentation by size of alphabet.
    //!
    //! This function replaces re-initializes a Presentation object so that it
    //! is in the same state as if it had been freshly constructed with the same
    //! arguments.
    //!
    //! \param n the size of the alphabet.
    //!
    //! \returns A reference to \c *this.
    //!
    //! \strong_guarantee
    //!
    //! \throws LibsemigroupsException if the value of \p n is greater than
    //! Alphabet<Word>::max_size.
    Presentation& init(size_type n);

    //! \brief Default copy constructor.
    //!
    //! Default copy constructor.
    Presentation(Presentation const&);

    //! \brief Default move constructor.
    //!
    //! Default move constructor.
    Presentation(Presentation&&);

    //! \brief Default copy assignment operator.
    //!
    //! Default copy assignment operator.
    Presentation& operator=(Presentation const&);

    //! \brief Default move assignment operator.
    //!
    //! Default move assignment operator.
    Presentation& operator=(Presentation&&);

    //! \brief Construct from an alphabet.
    //!
    //! This function constructs a Presentation object from an \ref Alphabet.
    //!
    //! \param alphabet the alphabet
    //!
    //! \warning This function does no checks on its argument whatsoever. In
    //! particular, it does not check whether or not \p alphabet is itself
    //! valid.
    explicit Presentation(Alphabet<native_word_type> const& alphabet)
        : Presentation() {
      alphabet_no_checks(alphabet);
    }

    //! \brief Re-initialize from alphabet.
    //!
    //! This function puts a Presentation object back into the same
    //! state as if it had been freshly constructed with the same arguments.
    //!
    //! \param alphabet the alphabet
    //!
    //! \returns A reference to `*this`.
    //!
    //! \strong_guarantee
    //!
    //! \warning This function does no checks on its argument whatsoever. In
    //! particular, it does not check whether or not \p alphabet is valid.
    Presentation& init(Alphabet<native_word_type> const& alphabet);

    //! \copydoc Presentation(Alphabet<native_word_type> const&)
    explicit Presentation(Alphabet<native_word_type>&& alphabet)
        : Presentation() {
      alphabet_no_checks(std::move(alphabet));
    }

    //! \copydoc init(Alphabet<native_word_type> const&)
    Presentation& init(Alphabet<native_word_type>&& alphabet) {
      init();
      // Self-init is okay. Also offers the strong guarantee, since
      // Alphabet::operator=(Alphabet&&) is probably noexcept
      _alphabet = std::move(alphabet);
      return *this;
    }

    //! \brief Construct from letters.
    //!
    //! This function constructs a Presentation object from \p letters.
    //!
    //! \param letters the letters of the alphabet.
    //!
    //! \throws LibsemigroupsException if the constructor of Alphabet with
    //! argument \p letters throws, i.e. if there are duplicates in \p letters
    //! or \p inverses.
    explicit Presentation(native_word_type const& letters)
        : Presentation(Alphabet(letters)) {}

    //! \brief Re-initialize from letters.
    //!
    //! This function puts a Presentation object back into the same
    //! state as if it had been freshly constructed with the same arguments.
    //!
    //! \param letters the letters of the alphabet.
    //!
    //! \returns A reference to `*this`.
    //!
    //! \throws LibsemigroupsException if the constructor of Alphabet with
    //! argument \p letters throws, i.e. if there are duplicates in \p letters
    //! or \p inverses.
    Presentation& init(native_word_type const& letters);

    //! \copydoc Presentation(native_word_type const&)
    explicit Presentation(native_word_type&& letters)
        : Presentation(Alphabet(std::move(letters))) {}

    //! \copydoc init(native_word_type const&)
    Presentation& init(native_word_type&& letters);

    ~Presentation();

    //! \brief Return the alphabet of the presentation.
    //!
    //! Returns the alphabet of the presentation.
    //!
    //! \returns A const reference to \c Presentation::native_word_type.
    //!
    //! \exceptions
    //! \noexcept
    //!
    //! \complexity
    //! Constant.
    //!
    //! \deprecated_warning{function} Use `alphabet_v4().letters()` instead.
    [[deprecated("Use alphabet_v4().letters() "
                 "instead!")]] [[nodiscard]] native_word_type const&
    alphabet() const noexcept {
      return _alphabet.letters();
    }

    //! \brief Set the alphabet without checking its validity.
    //!
    //! Replaces the alphabet by moving \p new_alphabet into the presentation
    //! without checking that the new alphabet is valid. The rules are not
    //! modified.
    //!
    //! \param new_alphabet the replacement alphabet.
    //!
    //! \returns A const reference to \c *this.
    //!
    //! \sa
    //! * \ref presentation::change_alphabet
    //! * \ref validate(Presentation<Word> const&)
    Presentation& alphabet_no_checks(Alphabet<Word>&& new_alphabet) {
      // TODO(later) what if new_alphabet is the same as _alphabet? same in lots
      // of places presumably
      _alphabet = std::move(new_alphabet);
      return *this;
    }

    //! \brief Set the alphabet from an rvalue reference.
    //!
    //! Replaces the alphabet by moving \p new_alphabet into the presentation
    //! after checking that the new alphabet is valid. The rules are not
    //! modified.
    //!
    //! \param new_alphabet the replacement alphabet.
    //!
    //! \returns A const reference to \c *this.
    //!
    //! \throws LibsemigroupsException if \p new_alphabet contains duplicate
    //! letters.
    //!
    //! \warning
    //! This function does not verify that the rules in the presentation (if
    //! any) consist of letters belonging to the alphabet.
    //!
    //! \sa
    //! * \ref alphabet_no_checks(Alphabet<Word>&&)
    //! * \ref validate(Presentation<Word> const&)
    Presentation const& alphabet(Alphabet<Word>&& new_alphabet) {
      validate(new_alphabet);
      return alphabet_no_checks(std::move(new_alphabet));
    }

    //! \brief Set the alphabet without checking its validity.
    //!
    //! Replaces the alphabet by copying \p new_alphabet into the presentation
    //! without checking that the new alphabet is valid. The rules are not
    //! modified.
    //!
    //! \param new_alphabet the replacement alphabet.
    //!
    //! \returns A const reference to \c *this.
    //!
    //! \sa
    //! * \ref presentation::change_alphabet
    //! * \ref validate(Presentation<Word> const&)
    Presentation& alphabet_no_checks(Alphabet<Word> const& new_alphabet) {
      _alphabet = new_alphabet;
      return *this;
    }

    //! \brief Set the alphabet by const reference.
    //!
    //! Replaces the alphabet by copying \p new_alphabet into the presentation
    //! after checking that the new alphabet is valid. The rules are not
    //! modified.
    //!
    //! \param new_alphabet the replacement alphabet.
    //!
    //! \returns A const reference to \c *this.
    //!
    //! \throws LibsemigroupsException if \p new_alphabet contains duplicate
    //! letters.
    //!
    //! \warning
    //! This function does not verify that the rules in the presentation (if
    //! any) consist of letters belonging to the alphabet.
    //!
    //! \sa
    //! * \ref alphabet_no_checks(Alphabet<Word> const&)
    //! * \ref validate(Presentation<Word> const&)
    Presentation& alphabet(Alphabet<Word> const& new_alphabet) {
      validate(new_alphabet);
      return alphabet_no_checks(new_alphabet);
    }

    //! \brief Access the alphabet of generators.
    //!
    //! Use \ref Alphabet::letters to read the generators in alphabet order.
    //!
    //! \returns A const reference to the presentation's \ref Alphabet.
    //!
    //! \exceptions
    //! \noexcept
    //!
    //! \complexity
    //! Constant.
    [[nodiscard]] Alphabet<native_word_type> const&
    alphabet_v4() const noexcept {
      return _alphabet;
    }

    //! \brief Access the alphabet of generators for modification.
    //!
    //! The alphabet and the rules can be edited independently. Removing a
    //! letter used in a rule makes the presentation invalid. To rename
    //! generators throughout the rules, use \ref presentation::change_alphabet.
    //! For an InversePresentation, the inverse table must also agree with the
    //! new alphabet order.
    //!
    //! \returns A mutable reference to the presentation's \ref Alphabet.
    //!
    //! \exceptions
    //! \noexcept
    //!
    //! \complexity
    //! Constant.
    //!
    //! \sa \ref validate(Presentation<Word> const&)
    [[nodiscard]] Alphabet<native_word_type>& alphabet_v4() noexcept {
      return _alphabet;
    }

    //! \brief Set the alphabet by size.
    //!
    //! Sets the alphabet to the range \f$[0, n)\f$ consisting of values of
    //! type \ref native_letter_type.
    //!
    //! \param n the size of the alphabet.
    //!
    //! \returns A reference to \c *this.
    //!
    //! \throws LibsemigroupsException if the value of \p n is greater than the
    //! maximum number of letters supported by \ref native_letter_type.
    //!
    //! \warning
    //! This function does not verify that the rules in the presentation (if
    //! any) consist of letters belonging to the alphabet.
    //!
    //! \sa \ref validate(Presentation<Word> const&)
    //!
    //! \deprecated_warning{function} Use `alphabet_v4().init(n)` instead.
    [[deprecated("Use alphabet_v4().init(n) instead!")]] Presentation&
    alphabet(size_type n);

    //! \brief Set the alphabet without checking the rules.
    //!
    //! Replaces the alphabet by \p new_alphabet without checking whether the
    //! rules are words over the new alphabet. The rules are not re-written.
    //!
    //! \param new_alphabet the replacement alphabet.
    //!
    //! \returns A reference to \c *this.
    //!
    //! \throws LibsemigroupsException if \p new_alphabet contains duplicate
    //! letters.
    //!
    //! \warning
    //! If \p new_alphabet is passed as an rvalue, it must not refer to an
    //! element of `rules`; such a rule would be left in a moved-from state.
    //!
    //! \sa
    //! * \ref presentation::change_alphabet
    //! * \ref validate(Presentation<Word> const&)
    //!
    //! \deprecated_warning{function} Use `alphabet_v4().init(new_alphabet)`
    //! instead.
    [[deprecated("Use alphabet_v4().init(new_alphabet) instead")]] Presentation&
    alphabet_no_checks(native_word_type const& new_alphabet) {
      _alphabet.init(new_alphabet);
      return *this;
    }

    //! \copydoc alphabet_no_checks(native_word_type const&)
    [[deprecated("Use alphabet_v4().init(new_alphabet) instead")]] Presentation&
    alphabet_no_checks(native_word_type&& new_alphabet) {
      _alphabet.init(std::move(new_alphabet));
      return *this;
    }

    //! \brief Set the alphabet by const reference.
    //!
    //! Sets the alphabet to be the letters in \p lphbt.
    //!
    //! \param lphbt the alphabet.
    //!
    //! \returns A reference to \c *this.
    //!
    //! \throws LibsemigroupsException if there are duplicate letters in
    //! \p lphbt.
    //!
    //! \warning
    //! This function does not verify that the rules in the presentation (if
    //! any) consist of letters belonging to the alphabet.
    //!
    //! \sa \ref validate(Presentation<Word> const&)
    //!
    //! \deprecated_warning{function} Use `alphabet_v4().init(lphbt)` instead.
    [[deprecated("Use alphabet_v4().init() instead!")]] Presentation&
    alphabet(native_word_type const& lphbt);

    //! \brief Set the alphabet from rvalue reference.
    //!
    //! Sets the alphabet to be the letters in \p lphbt.
    //!
    //! \param lphbt the alphabet.
    //!
    //! \returns A reference to \c *this.
    //!
    //! \throws LibsemigroupsException if there are duplicate letters in
    //! \p lphbt.
    //!
    //! \warning
    //! This function does not verify that the rules in the presentation (if
    //! any) consist of letters belonging to the alphabet.
    //!
    //! \sa \ref validate(Presentation<Word> const&)
    //!
    //! \deprecated_warning{function} Use `alphabet_v4().init(lphbt)` instead.
    [[deprecated("Use alphabet_v4().init() instead!")]] Presentation&
    alphabet(native_word_type&& lphbt);

    //! \brief Set the alphabet from string_view.
    //!
    //! This is an overload for \ref alphabet(word_type&&) to allow
    //! std::string_view to be used for the parameter \p lphbt.
    //!
    //! \warning This function is only enabled if \ref word_type is std::string.
    //!
    //! \deprecated_warning{function}
    template <typename Return = Presentation&>
    [[deprecated("There's no alternative, use a std::string instead!")]] auto
    alphabet(std::string_view lphbt)
        -> std::enable_if_t<std::is_same_v<std::string, native_word_type>,
                            Return&> {
      return alphabet(std::string(lphbt));
    }

    //! \brief Set the alphabet from string literal.
    //!
    //! This is an overload for \ref alphabet(word_type&&) to allow
    //! string literals to be used for the parameter \p lphbt.
    //!
    //! \warning This function is only enabled if \ref word_type is std::string.
    //!
    //! \deprecated_warning{function}
    template <typename Return = Presentation&>
    [[deprecated("There's no alternative, use a std::string instead!")]] auto
    alphabet(char const* lphbt)
        -> std::enable_if_t<std::is_same_v<std::string, native_word_type>,
                            Return> {
      return alphabet(std::string(lphbt));
    }

    //! \brief Set the alphabet from std::initializer_list.
    //!
    //! This is an overload for \ref alphabet(word_type&&) to allow
    //! std::initializer_list to be used for the parameter \p lphbt.
    //!
    //! \deprecated_warning{function}
    // There's some weirdness with {0} being interpreted as a string_view, which
    // means that the next overload is required
    [[deprecated("There's no alternative, use a native_word_type "
                 "instead!")]] Presentation&
    alphabet(std::initializer_list<typename native_word_type::value_type> const&
                 lphbt) {
      return alphabet(native_word_type(lphbt));
    }

    //! \brief Set the alphabet to be the letters in the rules.
    //!
    //! Sets the alphabet to be the letters in \ref rules. If the empty word is
    //! a rule, then \ref contains_empty_word is set to \c true.
    //!
    //! \returns A reference to \c *this.
    //!
    //! \throws LibsemigroupsException if the number of distinct letters in the
    //! rules exceeds \ref Alphabet<Word>::max_size.
    //!
    //! \strong_guarantee
    //!
    //! \complexity
    //! At most \f$O(mn)\f$ where \f$m\f$ is the number of rules, and \f$n\f$ is
    //! the length of the longest rule.
    //!
    //! \sa \ref validate(Presentation<Word> const&)
    Presentation& alphabet_from_rules();

    //! \brief Return a letter in the alphabet by index.
    //!
    //! Returns the letter of the alphabet in position \p i.
    //!
    //! \param i the index.
    //!
    //! \returns A value of type \ref native_letter_type.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! This function performs no bound checks on the argument \p i.
    //!
    //! \deprecated_warning{function} Use `alphabet_v4().letter_no_checks(i)`
    //! instead.
    [[deprecated("Use alphabet_v4().letter_no_checks(i) "
                 "instead")]] [[nodiscard]] native_letter_type
    letter_no_checks(size_type i) const {
      return _alphabet.letter_no_checks(i);
    }

    //! \brief Return a letter in the alphabet by index.
    //!
    //! After checking that \p i is in the range \f$[0, n)\f$, where \f$n\f$ is
    //! the length of the alphabet, this function performs the same as
    //! `letter_no_checks(size_type i) const`.
    //!
    //! \throws LibsemigroupsException if \p i is not in the range \f$[0, n)\f$.
    //!
    //! \sa
    //! * \ref letter_no_checks
    //!
    //! \deprecated_warning{function} Use `alphabet_v4().letter(i)` instead.
    [[deprecated("Use alphabet_v4().letter(i) "
                 "instead")]] [[nodiscard]] native_letter_type
    letter(size_type i) const {
      return _alphabet.letter(i);
    }

    //! \brief Return the index of a letter in the alphabet.
    //!
    //! Get the index of a letter in the alphabet.
    //!
    //! \param val the letter.
    //!
    //! \returns A value of type \ref size_type.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \complexity
    //! Constant.
    //!
    //! \warning This function does not verify that its argument belongs to the
    //! alphabet.
    //!
    //! \deprecated_warning{function} Use alphabet_v4().index_no_checks(val)
    //! instead.
    [[deprecated("Use alphabet_v4().index_no_checks(val) "
                 "instead!")]] [[nodiscard]] size_type
    index_no_checks(native_letter_type val) const {
      return _alphabet.index_no_checks(val);
    }

    //! \brief Return the index of a letter in the alphabet.
    //!
    //! After checking that \p val is in the alphabet, this function
    //! performs the same as `index_no_checks(native_letter_type val) const`.
    //!
    //! \throws LibsemigroupsException if \p val does not belong to the
    //! alphabet.
    //!
    //! \sa
    //! * \ref index_no_checks
    //!
    //! \deprecated_warning{function} Use `alphabet_v4().index(val)` instead.
    [[deprecated(
        "Use alphabet_v4().index(val) instead!")]] [[nodiscard]] size_type
    index(native_letter_type val) const {
      return _alphabet.index(val);
    }

    //! \brief Check if a letter belongs to the alphabet or not.
    //!
    //! Check if a letter belongs to the alphabet or not.
    //!
    //! \param val the letter to check.
    //!
    //! \returns A value of type \c bool.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \complexity
    //! Constant on average, worst case linear in the size of the alphabet.
    //!
    //! \deprecated_warning{function} Use `alphabet_v4().contains(val)`
    //! instead.
    [[deprecated(
        "Use alphabet_v4().contains(val) instead!")]] [[nodiscard]] bool
    in_alphabet(native_letter_type val) const {
      return _alphabet.contains(val);
    }

    //! \brief Add a rule to the presentation.
    //!
    //! Adds the rule with left-hand side `[lhs_begin, lhs_end)` and
    //! right-hand side `[rhs_begin, rhs_end)` to the rules. It is possible to
    //! add rules directly via the data member \ref rules, this function just
    //! exists to encourage adding rules with both sides defined at the same
    //! time.
    //!
    //! \tparam Iterator the type of the first two parameters (iterators).
    //!
    //! \param lhs_begin an iterator pointing to the first letter of the
    //! left-hand side of the rule to be added.
    //! \param lhs_end an iterator pointing one past the last letter of the
    //! left-hand side of the rule to be added.
    //! \param rhs_begin an iterator pointing to the first letter of the
    //! right-hand side of the rule to be added.
    //! \param rhs_end an iterator pointing one past the last letter of the
    //! right-hand side of the rule to be added.
    //!
    //! \returns A reference to \c *this.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \complexity
    //! Amortized constant.
    //!
    //! \warning
    //! It is not checked that the arguments describe words over the alphabet
    //! of the presentation.
    //!
    //! \sa
    //! * \ref add_rule
    template <typename Iterator>
    Presentation& add_rule_no_checks(Iterator lhs_begin,
                                     Iterator lhs_end,
                                     Iterator rhs_begin,
                                     Iterator rhs_end) {
      rules.emplace_back(lhs_begin, lhs_end);
      rules.emplace_back(rhs_begin, rhs_end);
      return *this;
    }

    template <typename Iterator1, typename Iterator2>
    [[deprecated("Use the version with a single template parameter Iterator "
                 "instead!")]] Presentation&
    add_rule_no_checks(Iterator1 lhs_begin,
                       Iterator1 lhs_end,
                       Iterator2 rhs_begin,
                       Iterator2 rhs_end) {
      rules.emplace_back(lhs_begin, lhs_end);
      rules.emplace_back(rhs_begin, rhs_end);
      return *this;
    }

    //! \brief Add a rule to the presentation and check it is valid.
    //!
    //! After checking that the left-hand side and right-hand side only contain
    //! letters in \ref alphabet, this function performs the same as
    //! `add_rule_no_checks(lhs_begin, lhs_end, rhs_begin, rhs_end)`.
    //!
    //! \tparam Iterator the type of the arguments.
    //!
    //! \param lhs_begin iterator pointing at the first letter of the left-hand
    //! side of the rule being added.
    //! \param lhs_end iterator pointing one beyond the last letter of the
    //! left-hand side of the rule being added.
    //! \param rhs_begin iterator pointing at the first letter of the right-hand
    //! side of the rule being added.
    //! \param rhs_end iterator pointing one beyond the last letter of the
    //! right-hand side of the rule being added.
    //!
    //! \returns A reference to `*this`.
    //!
    //! \throws LibsemigroupsException if any letter does not belong to the
    //! alphabet.
    //! \throws LibsemigroupsException if \ref contains_empty_word returns
    //! \c false and \p lhs_begin equals \p lhs_end or \p rhs_begin equals
    //! \p rhs_end.
    //!
    //! \sa
    //! * \ref add_rule_no_checks
    template <typename Iterator>
    Presentation& add_rule(Iterator lhs_begin,
                           Iterator lhs_end,
                           Iterator rhs_begin,
                           Iterator rhs_end) {
      throw_if_empty_word_not_allowed(lhs_begin, lhs_end);
      _alphabet.throw_if_letter_not_in_alphabet(lhs_begin, lhs_end);
      throw_if_empty_word_not_allowed(rhs_begin, rhs_end);
      _alphabet.throw_if_letter_not_in_alphabet(rhs_begin, rhs_end);
      return add_rule_no_checks(lhs_begin, lhs_end, rhs_begin, rhs_end);
    }

    template <typename Iterator1, typename Iterator2>
    [[deprecated("Use the version with a single template parameter Iterator "
                 "instead!")]] Presentation&
    add_rule(Iterator1 lhs_begin,
             Iterator1 lhs_end,
             Iterator2 rhs_begin,
             Iterator2 rhs_end) {
      throw_if_empty_word_not_allowed(lhs_begin, lhs_end);
      _alphabet.throw_if_letter_not_in_alphabet(lhs_begin, lhs_end);
      throw_if_empty_word_not_allowed(rhs_begin, rhs_end);
      _alphabet.throw_if_letter_not_in_alphabet(rhs_begin, rhs_end);
      return add_rule_no_checks(lhs_begin, lhs_end, rhs_begin, rhs_end);
    }

    //! \brief Add \p x as a generator.
    //!
    //! Add the letter \p x as a generator.
    //!
    //! \param x the letter to add as a generator.
    //!
    //! \returns A reference to \c *this.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \deprecated_warning{function} Use
    //! `alphabet_v4().add_letter_no_checks(val)` instead.
    [[deprecated(
        "Use alphabet_v4().add_letter_no_checks() instead!")]] Presentation&
    add_generator_no_checks(native_letter_type x) {
      _alphabet.add_letter_no_checks(x);
      return *this;
    }

    //! \brief Add \p x as a generator.
    //!
    //! Add the letter \p x as a generator.
    //!
    //! \param x the letter to add as a generator.
    //!
    //! \returns A reference to \c *this.
    //!
    //! \throws LibsemigroupsException if \p x is in `p.alphabet()`.
    //!
    //! \deprecated_warning{function} Use `alphabet_v4().add_letter(x)`
    //! instead.
    [[deprecated("Use alphabet_v4().add_letter(x) instead!")]] Presentation&
    add_generator(native_letter_type x) {
      _alphabet.add_letter(x);
      return *this;
    }

    //! \brief Add a generator.
    //!
    //! Add the first letter not in the alphabet as a generator and return this
    //! letter.
    //!
    //! \returns A value of type \ref native_letter_type.
    //!
    //! \throws LibsemigroupsException if the alphabet is of the maximum
    //! possible size supported by `native_letter_type`.
    //!
    //! \deprecated_warning{function} Use `alphabet_v4().add_letter()`
    //! instead.
    [[deprecated(
        "Use alphabet::add_letter(alphabet_v4()) instead!")]] native_letter_type
    add_generator() {
      return alphabet::add_letter(_alphabet);
    }

    //! \brief Remove \p x as a generator.
    //!
    //! Remove the letter \p x as a generator.
    //!
    //! \param x the letter to remove as a generator.
    //!
    //! \returns A reference to \c *this.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \complexity
    //! Average case: linear in the length of the alphabet, worst case:
    //! quadratic in the length of the alphabet.
    //!
    //! \warning This function does no checks on its arguments whatsoever. In
    //! particular, if the letter \p x is not a generator, then bad things will
    //! happen.
    //!
    //! \deprecated_warning{function} Use
    //! `alphabet_v4().remove_letter_no_checks(x)` instead.
    [[deprecated(
        "Use alphabet_v4().remove_letter_no_checks() instead!")]] Presentation&
    remove_generator_no_checks(native_letter_type x) {
      _alphabet.remove_letter_no_checks(x);
      return *this;
    }

    //! \brief Remove \p x as a generator.
    //!
    //! Remove the letter \p x as a generator.
    //!
    //! \param x the letter to remove as a generator.
    //!
    //! \returns A reference to \c *this.
    //!
    //! \throws LibsemigroupsException if \p x is not in `p.alphabet()`.
    //!
    //! \complexity
    //! Average case: linear in the length of the alphabet, worst case:
    //! quadratic in the length of the alphabet.
    //!
    //! \deprecated_warning{function} Use `alphabet_v4().remove_letter(x)`
    //! instead.
    [[deprecated("Use alphabet_v4().remove_letter() instead!")]] Presentation&
    remove_generator(native_letter_type x) {
      _alphabet.remove_letter(x);
      return *this;
    }

    //! \brief Return whether the empty word is a valid relation word.
    //!
    //! Returns \c true if the empty word is a valid relation word, and \c false
    //! if the empty word is not a valid relation word.
    //!
    //! If the presentation is not allowed to contain the empty word (according
    //! to this function), the presentation may still be isomorphic to a monoid,
    //! but is not given as a quotient of a free monoid.
    //!
    //! \returns A value of type `bool`.
    //!
    //! \exceptions
    //! \noexcept
    //!
    //! \complexity
    //! Constant.
    [[nodiscard]] bool contains_empty_word() const noexcept {
      return _contains_empty_word;
    }

    //! \brief Set whether whether the empty word is a valid relation word.
    //!
    //! Specify whether the empty word should be a valid relation word
    //! (corresponding to \p val being `true`), or not (corresponding to
    //! \p val being `false`).
    //!
    //! If the presentation is not allowed to contain the empty word (according
    //! to the value specified here), the presentation may still be isomorphic
    //! to a monoid, but is not given as a quotient of a free monoid.
    //!
    //! \param val whether the presentation can contain the empty word.
    //!
    //! \returns A reference to \c *this.
    //!
    //! \exceptions
    //! \noexcept
    //!
    //! \complexity
    //! Constant.
    Presentation& contains_empty_word(bool val) noexcept {
      _contains_empty_word = val;
      return *this;
    }

    //! \brief Check if a range is an allowed empty word.
    //!
    //! Check if the range [\p first, \p last) is empty when
    //! \ref contains_empty_word returns \c false.
    //!
    //! \tparam Iterator the type of the arguments (iterators).
    //!
    //! \param first iterator pointing at the first letter to check.
    //! \param last iterator pointing one beyond the last letter to check.
    //!
    //! \throws LibsemigroupsException if \p first equals \p last and
    //! \ref contains_empty_word returns \c false.
    //!
    //! \complexity
    //! Constant.
    template <typename Iterator>
    void throw_if_empty_word_not_allowed(Iterator first, Iterator last) const;

    //! \brief Check if every word in every rule consists only of letters
    //! belonging to the alphabet.
    //!
    //! Check if every word in every rule consists only of letters belonging to
    //! the alphabet, and that there are an even number of words in
    //! `this->rules`.
    //!
    //! \throws LibsemigroupsException if any word contains a letter not in
    //! the alphabet.
    //! \throws LibsemigroupsException if the number of words in `this->rules`
    //! is odd.
    //!
    //! \complexity
    //! Worst case \f$O(mnt)\f$ where \f$m\f$ is the length of the longest
    //! word, \f$n\f$ is the size of the alphabet and \f$t\f$ is the number of
    //! rules.
    //!
    //! \deprecated_warning{function} Use `validate(*this)` instead.
    [[deprecated("Use validate(*this) instead!")]] void
    throw_if_bad_rules() const;

    //! \brief Check if the alphabet and rules are valid.
    //!
    //! Check if the alphabet and rules are valid.
    //!
    //! \throws LibsemigroupsException if
    //! \ref validate(Presentation<Word> const&) throws.
    //!
    //! \complexity
    //! Worst case \f$O(mnp)\f$ where \f$m\f$ is the length of length of the
    //! word, \f$n\f$ is the size of the alphabet and \f$p\f$ is the number of
    //! rules.
    //!
    //! \deprecated_warning{function} Use `validate(*this)` instead.
    [[deprecated("Use validate(*this) instead")]] void
    throw_if_bad_alphabet_or_rules() const {
      _alphabet.throw_if_duplicate_letters();
      throw_if_bad_rules();
    }

    //! \brief Check if every letter in a range belongs to the alphabet.
    //!
    //! Check if every letter in a range belongs to the alphabet.
    //!
    //! \tparam Iterator1 the type of the first argument (an iterator).
    //! \tparam Iterator2 the type of the second argument (an iterator).
    //! \param first iterator pointing at the first letter to check.
    //! \param last iterator pointing one beyond the last letter to check.
    //!
    //! \throws LibsemigroupsException if there is a letter not in the
    //! alphabet between \p first and \p last
    //!
    //! \complexity
    //! Worst case \f$O(mn)\f$ where \f$m\f$ is the length of the longest
    //! word, and \f$n\f$ is the size of the alphabet.
    //!
    //! \deprecated_warning{function} Use
    //! \ref throw_if_empty_word_not_allowed and
    //! `alphabet_v4().throw_if_letter_not_in_alphabet(first, last)` instead.
    template <typename Iterator1, typename Iterator2>
    [[deprecated(
        "Use throw_if_empty_word_not_allowed(first, last) and "
        "p.alphabet_v4().throw_if_letter_not_in_alphabet() instead!)")]] void
    throw_if_letter_not_in_alphabet(Iterator1 first, Iterator2 last) const;

    //! \brief Check if the alphabet is valid.
    //!
    //! Check if the alphabet is valid.
    //!
    //! \throws LibsemigroupsException if there are duplicate letters in the
    //! alphabet.
    //!
    //! \complexity
    //! Linear in the length of the alphabet.
    //!
    //! \deprecated_warning{function} Use
    //! `alphabet_v4().throw_if_duplicate_letters()` instead.
    [[deprecated(
        "Use alphabet_v4().throw_if_duplicate_letters() instead!")]] void
    throw_if_alphabet_has_duplicates() const {
      _alphabet.throw_if_duplicate_letters();
    }
    //! \brief Check if a letter belongs to the alphabet or not.
    //!
    //! Check if a letter belongs to the alphabet or not.
    //!
    //! \param c the letter to check.
    //!
    //! \throws LibsemigroupsException if \p c does not belong to the alphabet.
    //!
    //! \complexity
    //! Constant on average, worst case linear in the size of the alphabet.
    //!
    //! \deprecated_warning{function} Use
    //! `alphabet_v4().throw_if_letter_not_in_alphabet(c)` instead.
    [[deprecated(
        "Use alphabet_v4().throw_if_letter_not_in_alphabet(c) instead!")]] void
    throw_if_letter_not_in_alphabet(native_letter_type c) const {
      _alphabet.throw_if_letter_not_in_alphabet(c);
    }
  };  // class Presentation

  //! \ingroup presentations_group
  //!
  //! \brief Check if a Presentation is valid.
  //!
  //! This function checks whether if the Presentation object \p p is valid,
  //! meaning that the alphabet is valid, there are an even number of rules in
  //! `p.rules`, and no rule contains a letter that doesn't belong to the
  //! alphabet.
  //!
  //! \tparam Word the type of the words in \p p.
  //!
  //! \param p the presentation to validate.
  //!
  //! \throws LibsemigroupsException if:
  //! * `validate(p.alphabet_v4())` throws;
  //! * `p.rules.size()` is odd;
  //! * any rule in `p.rules` contains a letter not in `p.alphabet_v4()`; or
  //! * any rule is empty and `p.contains_empty_word()` is \c false.
  template <typename Word>
  void validate(Presentation<Word> const& p);

}  // namespace libsemigroups

#include "presentation-class.tpp"

#endif  // LIBSEMIGROUPS_PRESENTATION_CLASS_HPP_
