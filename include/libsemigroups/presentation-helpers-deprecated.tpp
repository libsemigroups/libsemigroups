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

// TODO sort

namespace libsemigroups::presentation {

  template <typename Word>
  void throw_if_contains_duplicates(Word const& word, std::string_view where) {
    detail::throw_if_duplicates(word.begin(), word.end(), where);
  }

  template <typename Word>
  void throw_if_word_not_over_alphabet(Word const& alphabet, Word const& word) {
    Alphabet<Word>(alphabet).throw_if_letter_not_in_alphabet(word.cbegin(),
                                                             word.cend());
  }

  template <typename Word>
  typename Presentation<Word>::native_letter_type
  first_unused_letter(Presentation<Word> const& p) {
    return alphabet::first_unused_letter(p.alphabet_v4());
  }

  template <typename Word>
  bool is_normalized(Presentation<Word> const& p) {
    return alphabet::is_normalized(p.alphabet_v4());
  }

  template <typename Word>
  void throw_if_not_normalized(Presentation<Word> const& p,
                               std::string_view          arg) {
    alphabet::throw_if_not_normalized(p.alphabet_v4(), arg);
  }

  template <typename Word>
  void throw_if_bad_inverses(Word const& letters, Word const& inverses) {
    detail::throw_if_bad_inverses(letters, inverses);
  }

  template <typename Word1, typename Word2>
  void throw_if_bad_inverses(Presentation<Word1> const& p,
                             Word2 const&               letters,
                             Word2 const&               inverses) {
    throw_if_bad_inverses(p, Word1(letters), Word1(inverses));
  }
}  // namespace libsemigroups::presentation
