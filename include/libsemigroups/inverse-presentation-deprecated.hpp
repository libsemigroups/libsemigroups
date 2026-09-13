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

#ifndef LIBSEMIGROUPS_INVERSE_PRESENTATION_DEPRECATED_HPP_
#define LIBSEMIGROUPS_INVERSE_PRESENTATION_DEPRECATED_HPP_

#include "inverse-presentation-class.hpp"
#include "is_specialization_of.hpp"

namespace libsemigroups {

  //! \ingroup presentations_group
  //!
  //! \brief Helper variable template.
  //!
  //! Helper variable template.
  //!
  //! The value of this variable is \c true if the template parameter \p Thing
  //! is \ref InversePresentation.
  //!
  //! \tparam Thing a type.
  // clang-format off
  // NOLINTNEXTLINE(whitespace/line_length)
  //! \deprecated_alias_warning{is_specialization_of_v<Thing, InversePresentation>}
  // clang-format on
  template <typename Thing>
  static constexpr bool IsInversePresentation [[deprecated]]
  = is_specialization_of_v<Thing, InversePresentation>;

}  // namespace libsemigroups

#endif  // LIBSEMIGROUPS_INVERSE_PRESENTATION_DEPRECATED_HPP_
