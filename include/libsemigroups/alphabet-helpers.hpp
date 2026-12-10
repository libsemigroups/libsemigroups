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

// TODO:
// * IWYU

#ifndef LIBSEMIGROUPS_ALPHABET_HELPERS_HPP_
#define LIBSEMIGROUPS_ALPHABET_HELPERS_HPP_

#include <limits>  // for numeric_limits

#include "alphabet-class.hpp"  // for Alphabet

#include "exception.hpp"      // for LIBSEMIGROUPS_EXCEPTION
#include "words-helpers.hpp"  // for human_readable_letter

namespace libsemigroups {

  //! \ingroup presentations_group
  //!
  //! \brief Namespace for Alphabet helper functions.
  //!
  //! Defined in `alphabet-helpers.hpp`.
  //!
  //! This namespace contains various helper functions for the class
  //! \ref Alphabet. These functions could be functions of \ref Alphabet
  //! but they only use public member functions of \ref Alphabet, and so
  //! they are declared as free functions instead.
  namespace alphabet {

    //! \brief Check if an alphabet can be normalized.
    //!
    //! This function returns `true` if \p alphabet can be normalized (i.e.
    //! that it's alphabet can be converted to `0` to `alphabet.size() - 1`) and
    //! `false` otherwise. An alphabet fails to be normalizable if its size
    //! exceeds `std::numeric_limits<native_letter_type>::max()`.
    //!
    //! \param alphabet the alphabet to check.
    //!
    //! \returns Whether or not \p alphabet can be normalized.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \sa \ref throw_if_not_normalized.
    //! \sa \ref is_normalized.
    template <typename Word>
    [[nodiscard]] bool can_be_normalized(Alphabet<Word> const& alphabet);

    //! \brief Return the first letter **not** in the alphabet.
    //!
    //! This function returns `words::human_readable_letter<Word>(i)`, where
    //! \c i is the least possible value such that the returned letter does not
    //! belong to \p alphabet.
    //!
    //! \tparam Word the word type of the alphabet.
    //!
    //! \param alphabet the alphabet.
    //!
    //! \returns A value of type `Alphabet<Word>::native_letter_type`.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! This function does not check that an unused letter exists. Use
    //! \ref first_unused_letter if the alphabet might already contain every
    //! supported letter.
    template <typename Word>
    typename Alphabet<Word>::native_letter_type
    first_unused_letter_no_checks(Alphabet<Word> const& alphabet);

    //! \brief Return the first letter **not** in the alphabet.
    //!
    //! This function returns `words::human_readable_letter<Word>(i)`, where
    //! \c i is the least possible value such that the returned letter does not
    //! belong to \p alphabet.
    //!
    //! \tparam Word the word type of the alphabet.
    //!
    //! \param alphabet the alphabet.
    //!
    //! \returns A value of type `Alphabet<Word>::native_letter_type`.
    //!
    //! \throws LibsemigroupsException if \p alphabet already contains the
    //! maximum possible number of letters supported by
    //! `Alphabet<Word>::native_letter_type`.
    template <typename Word>
    typename Alphabet<Word>::native_letter_type
    first_unused_letter(Alphabet<Word> const& alphabet);

    //! \brief Add a letter.
    //!
    //! Adds the first letter not in \p alphabet and returns the added letter.
    //! The added letter is the value returned by
    //! \ref first_unused_letter_no_checks before the alphabet is modified.
    //!
    //! \param alphabet the alphabet.
    //!
    //! \returns A value of type `Alphabet<Word>::native_letter_type`.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \warning
    //! This function does not check that an unused letter exists.
    template <typename Word>
    typename Alphabet<Word>::native_letter_type
    add_letter_no_checks(Alphabet<Word>& alphabet);

    //! \brief Add a letter.
    //!
    //! Adds the first letter not in \p alphabet and returns the added letter.
    //! The added letter is the value returned by
    //! \ref first_unused_letter before the alphabet is modified.
    //!
    //! \param alphabet the alphabet.
    //!
    //! \returns A value of type `Alphabet<Word>::native_letter_type`.
    //!
    //! \throws LibsemigroupsException if \p alphabet already has size
    //! Alphabet::max_size.
    template <typename Word>
    typename Alphabet<Word>::native_letter_type
    add_letter(Alphabet<Word>& alphabet);

    //! \brief Check if an alphabet is normalized.
    //!
    //! This function returns `true` if \p alphabet is `0` to
    //! `alphabet.size() - 1` and `false` otherwise.
    //!
    //! \param alphabet the alphabet to check.
    //!
    //! \returns Whether or not \p alphabet is normalized.
    //!
    //! \exceptions
    //! \no_libsemigroups_except
    //!
    //! \sa \ref throw_if_not_normalized.
    template <typename Word>
    [[nodiscard]] bool is_normalized(Alphabet<Word> const& alphabet);

    //! \brief Throws if the alphabet isn't normalized.
    //!
    //! This function throws a LibsemigroupsException if the letters of the
    //! alphabet \p alphabet are not `0` to `alphabet().size() - 1`.
    //!
    //! The second parameter \p arg is used in the formatting of the exception
    //! message to specify which parameter the alphabet corresponds to
    //! in the calling function.
    //!
    //! \param alphabet the presentation to check.
    //! \param arg the position of \p alphabet in calling function's argument
    //! list (defaults to `"1st"`).
    //!
    //! \throws LibsemigroupsException if the letters of \p alphabet aren't
    //! `0` to `alphabet.size() - 1`.
    //!
    //! \sa \ref is_normalized.
    template <typename Word>
    void throw_if_not_normalized(Alphabet<Word> const& alphabet,
                                 std::string_view      arg = "1st");

  }  // namespace alphabet

  //! \relates Alphabet
  //!
  //! \brief Variable used to indicate whether or not a type has an `alphabet`
  //! member function.
  template <typename, typename = void>
  constexpr bool has_alphabet = false;

  //! \relates Alphabet
  //!
  //! \brief Variable used to indicate whether or not a type has an `alphabet`
  //! member function.
  template <typename T>
  constexpr bool
      has_alphabet<T, std::void_t<decltype(std::declval<T>().alphabet())>>
      = true;

}  // namespace libsemigroups
#include "alphabet-helpers.tpp"

#endif  // LIBSEMIGROUPS_ALPHABET_HELPERS_HPP_
