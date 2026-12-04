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

namespace libsemigroups::presentation {

  template <typename Word>
  typename Presentation<Word>::native_letter_type
  first_unused_letter(Presentation<Word> const& p) {
    return alphabet::first_unused_letter(p.alphabet_v4());
  }

  template <typename Word>
  bool is_normalized(Presentation<Word> const& p) {
    return alphabet::is_normalized(p.alphabet_v4());
  }

  template <typename Word, typename Iterator1, typename Iterator2>
  void replace_subword(Presentation<Word>& p,
                       Iterator1           first_existing,
                       Iterator1           last_existing,
                       Iterator2           first_replacement,
                       Iterator2           last_replacement) {
    if (first_existing == last_existing) {
      LIBSEMIGROUPS_EXCEPTION(
          "cannot replace the empty word with a new subword, but the 2nd "
          "and 3rd arguments (iterators) are equal and represent the empty "
          "word");
    }
    size_t const M = std::distance(first_existing, last_existing);
    size_t const N = std::distance(first_replacement, last_replacement);

    for (auto& word : p.rules) {
      auto it = std::search(
          word.begin(), word.end(), first_existing, last_existing);
      if (it == word.end()) {
        continue;
      }
      if (M == N) {
        while (it != word.end()) {
          std::copy(first_replacement, last_replacement, it);
          it = std::search(it + M, word.end(), first_existing, last_existing);
        }
      } else if (N < M) {
        // Compact behind the search position, then erase the tail once.
        auto out = it;
        while (it != word.end()) {
          out        = std::copy(first_replacement, last_replacement, out);
          auto first = it + M;
          it  = std::search(first, word.end(), first_existing, last_existing);
          out = std::move(first, it, out);
        }
        word.erase(out, word.end());
      } else {
        // Append to a new word so that each suffix is copied only once.
        Word result(word.begin(), it);
        while (it != word.end()) {
          result.insert(result.end(), first_replacement, last_replacement);
          auto first = it + M;
          it = std::search(first, word.end(), first_existing, last_existing);
          result.insert(result.end(), first, it);
        }
        word = std::move(result);
      }
    }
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

  template <typename Word>
  void throw_if_contains_duplicates(Word const& word, std::string_view where) {
    detail::throw_if_duplicates(word.begin(), word.end(), where);
  }

  template <typename Word>
  void throw_if_not_normalized(Presentation<Word> const& p,
                               std::string_view          arg) {
    alphabet::throw_if_not_normalized(p.alphabet_v4(), arg);
  }

  template <typename Word>
  void throw_if_word_not_over_alphabet(Word const& alphabet, Word const& word) {
    Alphabet<Word>(alphabet).throw_if_letter_not_in_alphabet(word.cbegin(),
                                                             word.cend());
  }
}  // namespace libsemigroups::presentation
