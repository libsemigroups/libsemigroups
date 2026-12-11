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

namespace libsemigroups::alphabet {

  template <typename Word>
  [[nodiscard]] bool can_be_normalized(Alphabet<Word> const& alphabet) {
    using Letter = typename Alphabet<Word>::native_letter_type;
    return alphabet.empty()
           || alphabet.size() - 1 <= std::numeric_limits<Letter>::max();
  }

  // TODO(later) it'd be better if this returned a std::optional, in case there
  // is not unused letter, rather than assuming that there's an unused letter.
  template <typename Word>
  typename Alphabet<Word>::native_letter_type
  first_unused_letter_no_checks(Alphabet<Word> const& alphabet) {
    using native_letter_type = typename Alphabet<Word>::native_letter_type;
    using size_type          = typename Word::size_type;

    native_letter_type x;
    for (size_type i = 0;; ++i) {
      x = words::human_readable_letter<Word>(i);
      if (!alphabet.contains(x)) {
        // We assume that there is an unused letter here, so must reach this
        // bit of code.
        return x;
      }
    }
  }

  template <typename Word>
  typename Alphabet<Word>::native_letter_type
  first_unused_letter(Alphabet<Word> const& alphabet) {
    constexpr size_t count = detail::number_of_letter_values<Word>();
    if constexpr (count != std::numeric_limits<size_t>::max()) {
      if (alphabet.size() >= count) {
        LIBSEMIGROUPS_EXCEPTION(
            "the argument (Alphabet) already has the maximum size of "
            "{}, there are no unused letters",
            alphabet.number_of_letter_values());
      }
    }
    return first_unused_letter_no_checks(alphabet);
  }

  template <typename Word>
  typename Alphabet<Word>::native_letter_type
  add_letter_no_checks(Alphabet<Word>& alphabet) {
    auto result = first_unused_letter_no_checks(alphabet);
    alphabet.add_letter_no_checks(result);
    return result;
  }

  template <typename Word>
  typename Alphabet<Word>::native_letter_type
  add_letter(Alphabet<Word>& alphabet) {
    alphabet.throw_if_cannot_add_letters(1);
    return add_letter_no_checks(alphabet);
  }

  template <typename Word>
  bool is_normalized(Alphabet<Word> const& alphabet) {
    using native_letter_type = typename Alphabet<Word>::native_letter_type;
    auto first               = std::begin(alphabet.letters()),
         last                = std::end(alphabet.letters());
    if (!std::is_sorted(first, last)) {
      return false;
    }
    return alphabet.empty()
           || *(last - 1)
                  == static_cast<native_letter_type>(alphabet.size() - 1);
  }

  template <typename Word>
  void throw_if_not_normalized(Alphabet<Word> const& alphabet,
                               std::string_view      arg) {
    using native_letter_type = typename Alphabet<Word>::native_letter_type;
    auto first               = std::begin(alphabet.letters()),
         last                = std::end(alphabet.letters());
    if (!std::is_sorted(first, last)) {
      LIBSEMIGROUPS_EXCEPTION("the {} argument (presentation) must have "
                              "sorted alphabet, found {}",
                              arg,
                              detail::to_printable(alphabet.letters()));
    }

    auto it = std::max_element(first, last);

    if (it != last
        && *it != static_cast<native_letter_type>(alphabet.size() - 1)) {
      LIBSEMIGROUPS_EXCEPTION("the {} argument (presentation) has invalid "
                              "alphabet, expected [0, ..., {}] found {}",
                              arg,
                              alphabet.size() - 1,
                              detail::to_printable(alphabet.letters()));
    }
  }
}  // namespace libsemigroups::alphabet
