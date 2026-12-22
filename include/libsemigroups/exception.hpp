//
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

#ifndef LIBSEMIGROUPS_EXCEPTION_HPP_
#define LIBSEMIGROUPS_EXCEPTION_HPP_

#include <cstddef>        // for size_t
#include <cstdint>        // for uint64_t
#include <iterator>       // for distance
#include <stdexcept>      // for runtime_error
#include <string>         // for string
#include <string_view>    // for basic_string_view, string_view
#include <type_traits>    // for decay_t, is_same_v
#include <unordered_map>  // for unordered_map
#include <utility>        // for pair, forward

#include "adapters.hpp"  // for ReturnFalse
#include "ranges.hpp"    // for rx::input_range_iterator_end

#include "detail/fmt.hpp"    // format
#include "detail/print.hpp"  // for to_printable

// This macro doesn't really need to exist, it does because o/w doxygen fails
// to produce the doc for LibsemigroupsException
#define VISIBILITY __attribute__((visibility("default")))

namespace libsemigroups {
  //! \defgroup exception_group Exceptions
  //!
  //! \brief Documentation for exceptions.
  //!
  //! This file contains functionality for the exceptions used in
  //! `libsemigroups`.

  //! \ingroup exception_group
  //!
  //! \brief Exception class deriving from std::runtime_error.
  //!
  //! Defined in `exception.hpp`.
  //!
  //! This page contains the documentation for the class LibsemigroupsException.
  //! All exceptions thrown by `libsemigroups` are LibsemigroupsException
  //! instances.
  // We need to explicitly set the visibility to default here so that
  // LibsemigroupsExceptions can be caught within other binaries (e.g. in the
  // python bindings). See https://gcc.gnu.org/wiki/Visibility for more info.
  struct VISIBILITY LibsemigroupsException : public std::runtime_error {
    //! \brief Create an exception.
    //!
    //! Create an exception with filename, line number, function name, and
    //! message.
    //!
    //! \param fname the name of the file throwing the exception.
    //! \param linenum the line number where the exception is thrown.
    //! \param funcname the name of the function where the exception is thrown.
    //! \param msg the message of the exception being thrown.
    LibsemigroupsException(std::string const& fname,
                           int                linenum,
                           std::string const& funcname,
                           std::string const& msg);

    //! \brief Default copy constructor.
    //!
    //! Default copy constructor.
    LibsemigroupsException(LibsemigroupsException const&) = default;

    //! \brief Default move constructor.
    //!
    //! Default move constructor.
    LibsemigroupsException(LibsemigroupsException&&) = default;

    //! \brief Default copy assignment operator.
    //!
    //! Default copy assignment operator.
    LibsemigroupsException& operator=(LibsemigroupsException const&) = default;

    //! \brief Default move assignment operator.
    //!
    //! Default move assignment operator.
    LibsemigroupsException& operator=(LibsemigroupsException&&) = default;

    ~LibsemigroupsException() = default;
  };

  namespace detail {
    template <typename Iterator, typename Map, typename Ignore = ReturnFalse>
    [[nodiscard]] std::pair<Iterator, size_t> find_duplicates(Iterator first,
                                                              Iterator last,
                                                              Map&     seen,
                                                              Ignore&& ignore
                                                              = Ignore{});

    template <typename Iterator>
    [[nodiscard]] std::pair<Iterator, size_t> find_duplicates(Iterator first,
                                                              Iterator last);

    template <typename Iterator, typename Ignore = ReturnFalse>
    [[nodiscard]] bool has_duplicates(Iterator first,
                                      Iterator last,
                                      Ignore&& ignore = Ignore{});

    template <typename Iterator, typename Ignore = ReturnFalse>
    void throw_if_duplicates(Iterator         first,
                             Iterator         last,
                             std::string_view where,
                             Ignore&&         ignore = Ignore{});

    // TODO(later) if needed add Ignore as above
    void throw_if_not_in_range(uint64_t         val,
                               uint64_t         lower,
                               uint64_t         upper,
                               std::string_view prefix = "");

    // NOTE: Iterator and Sentinel must either be the same or Sentinel must be
    // rx::input_range_iterator_end
    template <typename Iterator, typename Sentinel>
    void throw_if_any_not_in_range(Iterator         first,
                                   Sentinel         last,
                                   uint64_t         lower,
                                   uint64_t         upper,
                                   std::string_view prefix = "");

    // Seems to be important that this is inlined!
    inline void throw_if_not_less(uint64_t         val,
                                  uint64_t         upper,
                                  std::string_view prefix = "") {
      if (val >= upper) {
        throw_if_not_in_range(val, 0, upper, prefix);
      }
    }

    // NOTE: Iterator and Sentinel must either be the same or Sentinel must be
    // rx::input_range_iterator_end
    template <typename Iterator, typename Sentinel>
    void throw_if_any_not_less(Iterator         first,
                               Sentinel         last,
                               uint64_t         upper,
                               std::string_view prefix) {
      throw_if_any_not_in_range(first, last, 0, upper, prefix);
    }

    // This is required here so that we can use it in alphabet-class.hpp and in
    // words-helpers.hpp where the latter includes the former.
    template <typename Word>
    [[nodiscard]] constexpr size_t number_of_letter_values() noexcept;

  }  // namespace detail
}  // namespace libsemigroups

//! \ingroup exception_group
//!
//! \brief Throw a LibsemigroupsException
//!
//! Throw a `LibsemigroupsException` that reports the file name, line number and
//! function that this macro is contained within, and any additional reporting
//! information passed to the macro.
#define LIBSEMIGROUPS_EXCEPTION(...)                             \
  {                                                              \
    throw LibsemigroupsException(                                \
        __FILE__, __LINE__, __func__, fmt::format(__VA_ARGS__)); \
  }

#include "exception.tpp"

#endif  // LIBSEMIGROUPS_EXCEPTION_HPP_
