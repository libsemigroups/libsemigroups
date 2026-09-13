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

#ifndef LIBSEMIGROUPS_PRESENTATION_DEPRECATED_HPP_
#define LIBSEMIGROUPS_PRESENTATION_DEPRECATED_HPP_

#include "is_specialization_of.hpp"

namespace libsemigroups {

  template <typename Word>
  class Presentation;

  struct [[deprecated("Use is_specialization_of_v<Thing, Presentation> "
                      "instead")]] PresentationBase{};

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
  //!
  //! \deprecated_alias_warning{is_specialization_of_v<Thing, Presentation>}
  template <typename Thing>
  static constexpr bool IsPresentation [[deprecated]]
  = is_specialization_of_v<Thing, Presentation>;
}  // namespace libsemigroups

#endif  // LIBSEMIGROUPS_PRESENTATION_DEPRECATED_HPP_
