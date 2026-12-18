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

namespace libsemigroups {

  template <typename Word>
  InversePresentation<Word>& InversePresentation<Word>::alphabet_from_rules() {
    if (!inverses_v4().empty()) {
      LIBSEMIGROUPS_EXCEPTION(
          "some inverses have been specified explicitly, please "
          "explicitly set the alphabet too");
    }
    return *this;
  }

  // TODO(v4) rm
  template <typename Word>
  InversePresentation<Word>&
  InversePresentation<Word>::inverses_no_checks(native_word_type const& w) {
    // This is now stupid, but will be deprecated so don't care.
    _inverses.init();
    for (auto letter : w) {
      _inverses.add_letter_no_checks(letter);
    }
    return *this;
  }

  // TODO(v4) rm
  template <typename Word>
  InversePresentation<Word>&
  InversePresentation<Word>::inverses_no_checks(native_word_type&& w) {
    // This is now stupid, but will be deprecated so don't care.
    return inverses_no_checks(w);
  }

  template <typename Word>
  typename InversePresentation<Word>::native_letter_type
  InversePresentation<Word>::inverse_no_checks(native_letter_type x) const {
    return _inverses.letter_no_checks(
        Presentation<Word>::alphabet_v4().index_no_checks(x));
  }

  template <typename Word>
  typename InversePresentation<Word>::native_letter_type
  InversePresentation<Word>::inverse(native_letter_type x) const {
    if (_inverses.empty()) {
      LIBSEMIGROUPS_EXCEPTION("no inverses have been defined")
    }
    return _inverses.letter(Presentation<Word>::alphabet_v4().index(x));
  }

  template <typename Word>
  void validate(InversePresentation<Word> const& p) {
    // throw_if_bad_inverses also validates the underlying presentation.
    presentation::throw_if_bad_inverses(p, p.inverses_v4().letters());
  }

}  // namespace libsemigroups
