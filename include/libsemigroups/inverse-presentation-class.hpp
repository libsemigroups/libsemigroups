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

#ifndef LIBSEMIGROUPS_INVERSE_PRESENTATION_CLASS_HPP_
#define LIBSEMIGROUPS_INVERSE_PRESENTATION_CLASS_HPP_

#include <utility>  // for move

#include "exception.hpp"             // for LIBSEMIGROUPS_EXCEPTION
#include "presentation-class.hpp"    // for Presentation
#include "presentation-helpers.hpp"  // for throw_if_bad_inverses

namespace libsemigroups {

  //! \ingroup presentations_group
  //!
  //! \brief For an implementation of inverse presentations for semigroups or
  //! monoids.
  //!
  //! Defined in `presentation.hpp`.
  //!
  //! This class template can be used to construction inverse presentations for
  //! semigroups or monoids and is intended to be used as the input to other
  //! algorithms in `libsemigroups`. This class inherits from
  //! \ref Presentation<Word>.
  //!
  //! \tparam Word the type of the underlying words.
  template <typename Word>
  class InversePresentation : public Presentation<Word> {
   public:
    //! \brief Type of the words in the rules of an InversePresentation
    //! object.
    using native_word_type = typename Presentation<Word>::native_word_type;

    //! \brief Type of the letters in the words that constitute the rules of
    //! an InversePresentation object.
    using native_letter_type = typename Presentation<Word>::native_letter_type;

    //! \brief Type of a const iterator to either side of a rule.
    using const_iterator = typename Presentation<Word>::const_iterator;

    //! \brief Type of an iterator to either side of a rule.
    using iterator = typename Presentation<Word>::iterator;

    //! \brief Size type for rules.
    using size_type = typename Presentation<Word>::size_type;

    using word_type [[deprecated("Use native_word_type instead!")]] =
        typename Presentation<Word>::native_word_type;

    using letter_type [[deprecated("Use native_letter_type instead!")]] =
        typename Presentation<Word>::native_letter_type;

   private:
    Alphabet<Word> _inverses;

   public:
    ////////////////////////////////////////////////////////////////////////
    // Constructors + initializers
    ////////////////////////////////////////////////////////////////////////

    //! \brief Default constructor.
    //!
    //! Constructs an empty inverse presentation with no rules, no alphabet,
    //! and no inverses.
    InversePresentation() = default;

    //! \brief Construct a presentation by size of alphabet.
    //!
    //! This function constructs a InversePresentation object where with
    //! alphabet `Alphabet<Word>(n)`, and no inverses.
    //!
    //! \param n the size of the alphabet.
    //!
    //! \throws LibsemigroupsException if the value of \p n is greater than
    //! Alphabet<Word>::max_size.
    explicit InversePresentation(size_type n)
        : Presentation<Word>(n), _inverses() {}

    //! \brief Re-initialize the presentation by size of alphabet.
    //!
    //! This function replaces re-initializes a InversePresentation object so
    //! that it is in the same state as if it had been freshly constructed with
    //! the same arguments.
    //!
    //! \param n the size of the alphabet.
    //!
    //! \returns A reference to \c *this.
    //!
    //! \throws LibsemigroupsException if the value of \p n is greater than
    //! Alphabet<Word>::max_size.
    InversePresentation& init(size_type n) {
      Presentation<Word>::init(n);
      _inverses.init();
      return *this;
    }

    //! \brief Remove the alphabet, rules, and inverses.
    //!
    //! This function clears the alphabet, rules, and inverses, putting the
    //! presentation back into the state it would be in if it was newly
    //! default constructed.
    //!
    //! \returns A reference to `this`.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    InversePresentation& init() {
      Presentation<Word>::init();
      _inverses.init();
      return *this;
    }

    //! \brief Default copy constructor.
    //!
    //! Default copy constructor.
    InversePresentation(InversePresentation const&) = default;

    //! \brief Default move constructor.
    //!
    //! Default move constructor.
    InversePresentation(InversePresentation&&) = default;

    //! \brief Default copy assignment operator.
    //!
    //! Default copy assignment operator.
    InversePresentation& operator=(InversePresentation const&) = default;

    //! \brief Default move assignment operator.
    //!
    //! Default move assignment operator.
    InversePresentation& operator=(InversePresentation&&) = default;

    //! \brief Construct from an alphabet.
    //!
    //! This function constructs a InversePresentation object from an
    //! \ref Alphabet.
    //!
    //! \param alphabet the alphabet
    //!
    //! \warning This function does no checks on its argument whatsoever. In
    //! particular, it does not check whether or not \p alphabet is itself
    //! valid.
    [[deprecated("Use the two argument constructor "
                 "instead")]] explicit InversePresentation(Alphabet<Word> const&
                                                               alphabet)
        : Presentation<Word>(alphabet) {}

    //! \copydoc InversePresentation(Alphabet<Word> const&)
    [[deprecated(
        "Use the two argument constructor "
        "instead")]] explicit InversePresentation(Alphabet<Word>&& alphabet)
        : Presentation<Word>(std::move(alphabet)) {}

    //! \brief Construct from alphabet and inverses.
    //!
    //! This function constructs an InversePresentation object from two
    //! \ref Alphabet objects \p alphabet and \p inverses, where \p alphabet
    //! defines the generators and \p inverses their inverses.
    //!
    //! \param alphabet the alphabet
    //! \param inverses the inverses
    //!
    //! \warning This function does no checks on its argument whatsoever. In
    //! particular, it does not check whether or not \p alphabet or \p inverses
    //! are themselves valid or that they are compatible with each other.
    InversePresentation(Alphabet<Word> const& alphabet,
                        Alphabet<Word> const& inverses)
        : Presentation<Word>(alphabet), _inverses(inverses) {}

    //! \brief Re-initialize from alphabet and inverses.
    //!
    //! This function puts an InversePresentation object back into the same
    //! state as if it had been freshly constructed with the same arguments.
    //!
    //! \param alphabet the alphabet
    //! \param inverses the inverses
    //!
    //! \warning This function does no checks on its argument whatsoever. In
    //! particular, it does not check whether or not \p alphabet or \p inverses
    //! are themselves valid or that they are compatible with each other.
    InversePresentation& init(Alphabet<Word> const& alphabet,
                              Alphabet<Word> const& inverses) {
      // It's okay if alphabet and inverses are the same object here because
      // it'd be copied twice.
      Presentation<Word>::init(alphabet);
      _inverses = inverses;
      return *this;
    }

    //! \copydoc InversePresentation(Alphabet<Word> const&, Alphabet<Word>
    //! const&)
    InversePresentation(Alphabet<Word>&& alphabet, Alphabet<Word>&& inverses)
        : Presentation<Word>(std::move(alphabet)),
          _inverses(std::move(inverses)) {}

    //! \copydoc init(Alphabet<Word> const&, Alphabet<Word> const&)
    InversePresentation& init(Alphabet<Word>&& alphabet,
                              Alphabet<Word>&& inverses) {
      // I don't think it'd be possible for alphabet and inverses to be the
      // same object
      Presentation<Word>::init(std::move(alphabet));
      _inverses = std::move(inverses);
      return *this;
    }

    //! \brief Construct from letters.
    //!
    //! This function constructs a InversePresentation object from a
    //! \ref Word. The argument \p letters is used to construct an
    //! Alphabet object, and then constructs a InversePresentation from that.
    //!
    //! \param letters the letters of the alphabet.
    //!
    //! \throws LibsemigroupsException if the constructor of Alphabet with
    //! argument \p letters throws.
    [[deprecated("Use the two argument constructor "
                 "instead")]] explicit InversePresentation(Word const& letters)
        : InversePresentation(Alphabet(letters)) {}

    //! \copydoc InversePresentation(Word const&)
    [[deprecated("Use the two argument constructor "
                 "instead")]] explicit InversePresentation(Word&& letters)
        : InversePresentation(Alphabet(std::move(letters))) {}

    //! \brief Construct from letters and inverses.
    //!
    //! This function constructs a InversePresentation object from two
    //! \ref Word objects describing the alphabet and the inverses. The
    //! arguments \p letters are used to construct Alphabet objects, and then
    //! constructs a InversePresentation from that.
    //!
    //! \param letters the letters of the alphabet.
    //!
    //! \throws LibsemigroupsException if the constructor of Alphabet with
    //! argument \p letters throws, i.e. if there are duplicates in \p letters
    //! or \p inverses.
    explicit InversePresentation(Word const& letters, Word const& inverses)
        : InversePresentation(Alphabet(letters), Alphabet(inverses)) {}

    //! \brief Re-initialize from letters and inverses.
    //!
    //! This function puts an InversePresentation object back into the same
    //! state as if it had been freshly constructed with the same arguments.
    //!
    //! \param alphabet the letters of the alphabet
    //! \param inverses the inverses
    //!
    //! \throws LibsemigroupsException if the constructor of Alphabet with
    //! argument \p letters throws, i.e. if there are duplicates in \p letters
    //! or \p inverses.
    InversePresentation& init(Word const& letters, Word const& inverses) {
      Presentation<Word>::init(letters);
      _inverses.init(inverses);
      return *this;
    }

    //! \copydoc InversePresentation(Word const&, Word const&)
    explicit InversePresentation(Word&& letters, Word&& inverses)
        : InversePresentation(Alphabet(std::move(letters)),
                              Alphabet(std::move(inverses))) {}

    //! \copydoc init(Word const&, Word const&)
    InversePresentation& init(Word&& alphabet, Word&& inverses) {
      Presentation<Word>::init(std::move(alphabet));
      _inverses.init(std::move(inverses));
      return *this;
    }

    //! \brief Construct an InversePresentation from a Presentation reference.
    //!
    //! Construct an InversePresentation, initially with empty inverses, from a
    //! reference to a Presentation.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p a reference to the Presentation to construct from.
    explicit InversePresentation(Presentation<Word> const& p)
        : Presentation<Word>(p), _inverses() {}

    //! \brief Construct an InversePresentation from a Presentation rvalue
    //! reference.
    //!
    //! Construct an InversePresentation, initially with empty inverses, from a
    //! Presentation rvalue reference.
    //!
    //! \tparam Word the type of the words in the presentation.
    //! \param p an rvalue reference to the Presentation to construct from.
    explicit InversePresentation(Presentation<Word>&& p)
        : Presentation<Word>(std::move(p)), _inverses() {}

    ~InversePresentation() = default;

    ////////////////////////////////////////////////////////////////////////
    // Overrides of Presentation mem fns
    ////////////////////////////////////////////////////////////////////////

    // The following exist so that the return type of the mem fns is
    // correct, even though they do nothing special here. Since these new
    // functions hide the Presentation version versions, we must also explicitly
    // include an alias for every function declared here; if it has more than
    // one overload and there's no analogue here.
    //
    // Functions deprecated in Presentation should also be marked deprecated
    // here, to facilitate their removal in v4.

    using Presentation<Word>::alphabet;
    using Presentation<Word>::add_generator;
    using Presentation<Word>::contains_empty_word;

    //! \copydoc Presentation<Word>::alphabet_no_checks(Alphabet<Word>&&)
    InversePresentation& alphabet_no_checks(Alphabet<Word>&& new_alphabet) {
      Presentation<Word>::alphabet_no_checks(std::move(new_alphabet));
      return *this;
    }

    //! \copydoc Presentation<Word>::alphabet(Alphabet<Word>&&)
    InversePresentation& alphabet(Alphabet<Word>&& new_alphabet) {
      Presentation<Word>::alphabet(std::move(new_alphabet));
      return *this;
    }

    //! \copydoc Presentation<Word>::alphabet_no_checks(Alphabet<Word> const&)
    InversePresentation&
    alphabet_no_checks(Alphabet<Word> const& new_alphabet) {
      Presentation<Word>::alphabet_no_checks(new_alphabet);
      return *this;
    }

    //! \copydoc Presentation<Word>::alphabet(Alphabet<Word> const&)
    InversePresentation& alphabet(Alphabet<Word> const& new_alphabet) {
      Presentation<Word>::alphabet(new_alphabet);
      return *this;
    }

    //! \copydoc Presentation::alphabet(size_type)
    [[deprecated("Use alphabet_v4().init(n) instead!")]] InversePresentation&
    alphabet(size_type n) {
      Presentation<Word>::alphabet(n);
      return *this;
    }

    //! \copydoc Presentation::alphabet_no_checks(native_word_type const&)
    [[deprecated(
        "Use alphabet_v4().init(new_alphabet) instead")]] InversePresentation&
    alphabet_no_checks(native_word_type const& new_alphabet) {
      Presentation<Word>::alphabet_no_checks(new_alphabet);
      return *this;
    }

    //! \copydoc Presentation::alphabet_no_checks(native_word_type const&)
    [[deprecated(
        "Use alphabet_v4().init(new_alphabet) instead")]] InversePresentation&
    alphabet_no_checks(native_word_type&& new_alphabet) {
      Presentation<Word>::alphabet_no_checks(std::move(new_alphabet));
      return *this;
    }

    //! \copydoc Presentation::alphabet(native_word_type const&)
    [[deprecated(
        "Use alphabet_v4().init(new_alphabet) instead")]] InversePresentation&
    alphabet(native_word_type const& new_alphabet) {
      Presentation<Word>::alphabet(new_alphabet);
      return *this;
    }

    //! \copydoc Presentation<Word>::alphabet(native_word_type&&)
    [[deprecated(
        "Use alphabet_v4().init(new_alphabet) instead")]] InversePresentation&
    alphabet(native_word_type&& new_alphabet) {
      Presentation<Word>::alphabet(std::move(new_alphabet));
      return *this;
    }

    //! \copydoc Presentation<Word>::alphabet_from_rules
    //!
    //! \throws LibsemigroupsException if \ref inverses_v4 is not empty.
    InversePresentation& alphabet_from_rules();

    //! \copydoc Presentation<Word>::add_rule_no_checks
    template <typename Iterator>
    InversePresentation& add_rule_no_checks(Iterator lhs_begin,
                                            Iterator lhs_end,
                                            Iterator rhs_begin,
                                            Iterator rhs_end) {
      Presentation<Word>::add_rule_no_checks(
          lhs_begin, lhs_end, rhs_begin, rhs_end);
      return *this;
    }

    template <typename Iterator1, typename Iterator2>
    [[deprecated("Use the version with a single template parameter Iterator "
                 "instead!")]] InversePresentation&
    add_rule_no_checks(Iterator1 lhs_begin,
                       Iterator1 lhs_end,
                       Iterator2 rhs_begin,
                       Iterator2 rhs_end) {
      Presentation<Word>::add_rule_no_checks(
          lhs_begin, lhs_end, rhs_begin, rhs_end);
      return *this;
    }

    //! \copydoc Presentation<Word>::add_rule
    template <typename Iterator>
    InversePresentation& add_rule(Iterator lhs_begin,
                                  Iterator lhs_end,
                                  Iterator rhs_begin,
                                  Iterator rhs_end) {
      Presentation<Word>::add_rule(lhs_begin, lhs_end, rhs_begin, rhs_end);
      return *this;
    }

    template <typename Iterator1, typename Iterator2>
    [[deprecated("Use the version with a single template parameter Iterator "
                 "instead!")]] InversePresentation&
    add_rule(Iterator1 lhs_begin,
             Iterator1 lhs_end,
             Iterator2 rhs_begin,
             Iterator2 rhs_end) {
      Presentation<Word>::add_rule(lhs_begin, lhs_end, rhs_begin, rhs_end);
      return *this;
    }

    //! \copydoc Presentation<Word>::add_generator_no_checks
    [[deprecated("Use alphabet_v4().add_letter_no_checks() "
                 "instead!")]] InversePresentation&
    add_generator_no_checks(native_letter_type x) {
      Presentation<Word>::add_generator_no_checks(x);
      return *this;
    }

    //! \copydoc Presentation<Word>::add_generator(native_letter_type)
    [[deprecated(
        "Use alphabet_v4().add_letter() instead!")]] InversePresentation&
    add_generator(native_letter_type x) {
      Presentation<Word>::add_generator(x);
      return *this;
    }

    //! \copydoc Presentation<Word>::remove_generator_no_checks
    [[deprecated("Use alphabet_v4().remove_letter_no_checks() "
                 "instead!")]] InversePresentation&
    remove_generator_no_checks(native_letter_type x) {
      Presentation<Word>::remove_generator_no_checks(x);
      return *this;
    }

    //! \copydoc Presentation<Word>::remove_generator
    [[deprecated(
        "Use alphabet_v4().remove_letter() instead!")]] InversePresentation&
    remove_generator(native_letter_type x) {
      Presentation<Word>::remove_generator(x);
      return *this;
    }

    //! \copydoc Presentation<Word>::contains_empty_word(bool)
    InversePresentation& contains_empty_word(bool val) noexcept {
      Presentation<Word>::contains_empty_word(val);
      return *this;
    }

    ////////////////////////////////////////////////////////////////////////
    // InversePresentation specific mem fns
    ////////////////////////////////////////////////////////////////////////

    //! \brief Set the inverse of each letter in the alphabet.
    //!
    //! This function sets the inverse of each letter in the alphabet.
    //!
    //! \param w a word containing the inverses.
    //!
    //! \returns A reference to `this`.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! This function does no checks on its argument. In particular, it does not
    //! check that the letters in \p w belong to the alphabet, nor does it add
    //! new letters to the alphabet.
    [[deprecated("Use inverses_v4().init(w) instead!")]] InversePresentation&
    inverses_no_checks(native_word_type const& w);

    //! \copydoc inverses_no_checks(native_word_type const&)
    [[deprecated("Use inverses_v4().init(w) instead!")]] InversePresentation&
    inverses_no_checks(native_word_type&& w);

    //! \brief Set the inverse of each letter in the alphabet.
    //!
    //! Set the inverse of each letter in the alphabet.
    //!
    //! \param w a word containing the inverses.
    //!
    //! \returns A reference to `this`.
    //!
    //! \throw LibsemigroupsException if:
    //! * the alphabet contains duplicate letters
    //! * the inverses do not act as semigroup inverses
    //!
    //! \note
    //! Whilst the alphabet is not specified as an argument to this function, it
    //! is necessary to validate the alphabet here; a
    //! specification of inverses cannot make sense if the alphabet contains
    //! duplicate letters.
    //!
    //! \sa
    //! * \ref Alphabet::throw_if_duplicate_letters
    //! * \ref presentation::throw_if_bad_inverses
    [[deprecated("Use presentation::throw_if_bad_inverses(p, w); "
                 "inverses_v4().init(w); instead!")]] InversePresentation&
    inverses(native_word_type&& w) {
      validate(Presentation<Word>::alphabet_v4());
      presentation::throw_if_bad_inverses(*this, w);
      return inverses_no_checks(std::move(w));
    }

    //! \copydoc inverses(native_word_type&&)
    [[deprecated("Use inverses_v4().init(w) instead!")]] InversePresentation&
    inverses(native_word_type const& w) {
      return inverses(native_word_type(w));
    }

    //! \brief Return the inverse of each letter in the alphabet.
    //!
    //! Returns the inverse of each letter in the alphabet.
    //!
    //! \returns A value of type \ref native_word_type.
    //!
    //! \exceptions
    //! \noexcept
    [[deprecated(
        "Use inverses_v4().letters() instead!")]] native_word_type const&
    inverses() const noexcept {
      return _inverses.letters();
    }

    //! \brief Access the inverse letters in alphabet order.
    //!
    //! In a valid inverse presentation, `inverses_v4().letter(i)` is the
    //! inverse of `alphabet_v4().letter(i)`.
    //!
    //! \returns A const reference to the \ref Alphabet storing the inverses.
    //!
    //! \exceptions
    //! \noexcept
    //!
    //! \complexity
    //! Constant.
    //!
    //! \sa \ref inverse
    Alphabet<Word> const& inverses_v4() const noexcept {
      return _inverses;
    }

    //! \brief Access the inverse letters for modification.
    //!
    //! Use `inverses_v4().init(w)` to assign the inverses in alphabet order.
    //! For a valid inverse presentation, the inverse letters must form a
    //! permutation of the alphabet letters, and taking the inverse twice must
    //! return the original letter.
    //!
    //! \returns A mutable reference to the \ref Alphabet storing the inverses.
    //!
    //! \exceptions
    //! \noexcept
    //!
    //! \complexity
    //! Constant.
    //!
    //! \sa \ref validate(InversePresentation<Word> const&)
    Alphabet<Word>& inverses_v4() noexcept {
      return _inverses;
    }

    //! \brief Return the inverse of a letter in the alphabet.
    //!
    //! Returns the inverse of the letter \p x.
    //!
    //! \param x the letter whose index is sought.
    //!
    //! \returns A value of type \ref native_letter_type.
    //!
    //! \throws LibsemigroupsException if no inverses have been set, or if
    //! `index(x)` throws.
    // TODO(v4) make a helper
    native_letter_type inverse(native_letter_type x) const;

    //! \brief Return the inverse of a letter in the alphabet.
    //!
    //! Returns the inverse of the letter \p x.
    //!
    //! \param x the letter whose index is sought.
    //!
    //! \returns A value of type \ref native_letter_type.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning This function does no checks on its argument whatsoever. In
    //! particular, it does not check whether or not \p x belongs to the
    //! alphabet; or that an inverse for \p x has been defined.
    // TODO(v4) make a helper
    native_letter_type inverse_no_checks(native_letter_type x) const;

    //! \brief Check if the InversePresentation is valid.
    //!
    //! Check if the InversePresentation is valid. Specifically, check that the
    //! alphabet does not contain duplicate letters, that all rules only contain
    //! letters defined in the alphabet, and that the inverses act as semigroup
    //! inverses.
    //!
    //! \throw LibsemigroupsException if:
    //! * the alphabet contains duplicate letters
    //! * the rules contain letters not defined in the alphabet
    //! * the inverses do not act as semigroup inverses
    //!
    //! \sa
    //! * \ref validate(Presentation<Word> const&)
    //! * \ref presentation::throw_if_bad_inverses
    [[deprecated("Use validate(*this) instead!")]] void
    throw_if_bad_alphabet_rules_or_inverses() const {
      validate(static_cast<Presentation<Word> const&>(*this));
      presentation::throw_if_bad_inverses(*this, inverses_v4().letters());
    }
  };  // class InversePresentation

  //! \ingroup presentations_group
  //!
  //! \brief Check if an InversePresentation is valid.
  //!
  //! This function checks whether if the InversePresentation object \p p is
  //! valid, meaning that the alphabet is valid, the inverses are valid, there
  //! are an even number of rules in `p.rules`, no rule contains a letter that
  //! doesn't belong to the alphabet.
  //!
  //! \tparam Word the type of the words in \p p.
  //!
  //! \param p the presentation to validate.
  //!
  //! \throws LibsemigroupsException if:
  //! * `validate(p.alphabet_v4())` throws;
  //! * the inverses are invalid;
  //! * `p.rules.size()` is odd;
  //! * any rule in `p.rules` contains a letter not in `p.alphabet_v4()`; or
  //! * any rule is empty and `p.contains_empty_word()` is \c false.
  template <typename Word>
  void validate(InversePresentation<Word> const& p);

}  // namespace libsemigroups

#include "inverse-presentation-class.tpp"

#endif  // LIBSEMIGROUPS_INVERSE_PRESENTATION_CLASS_HPP_
