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

#ifndef LIBSEMIGROUPS_INVERSE_PRESENTATION_CLASS_TPP_
#define LIBSEMIGROUPS_INVERSE_PRESENTATION_CLASS_TPP_

namespace libsemigroups {

  template <typename Word>
  InversePresentation<Word>&
  InversePresentation<Word>::inverses_no_checks(word_type const& w) {
    _inverses = w;
    return *this;
  }

  template <typename Word>
  InversePresentation<Word>&
  InversePresentation<Word>::inverses_no_checks(word_type&& w) {
    _inverses = std::move(w);
    return *this;
  }

  template <typename Word>
  typename InversePresentation<Word>::letter_type
  InversePresentation<Word>::inverse(letter_type x) const {
    if (_inverses.empty()) {
      LIBSEMIGROUPS_EXCEPTION("no inverses have been defined")
    }
    // TODO should throw if index is out of bounds, or should it, index(x) will
    // through it x is not in the alphabet
    return _inverses[Presentation<Word>::alphabet_v4().index(x)];
  }

  template <typename Word>
  void validate(InversePresentation<Word> const& p) {
    validate(static_cast<Presentation<Word> const&>(p));
    presentation::throw_if_bad_inverses(p, p.inverses());
  }

#endif  // LIBSEMIGROUPS_INVERSE_PRESENTATION_CLASS_TPP_
