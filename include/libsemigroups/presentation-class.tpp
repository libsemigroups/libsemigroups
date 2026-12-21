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

  namespace detail {
    // TODO(v4) rename to throw_if_odd_distance, move to exception.hpp, and also
    // use it in place of pbr::throw_if_not_even_length
    template <typename Iterator>
    void throw_if_odd_number_of_rules(Iterator first, Iterator last) {
      if ((std::distance(first, last) % 2) == 1) {
        LIBSEMIGROUPS_EXCEPTION(
            "expected even number of words in \"rules\", found {}",
            std::distance(first, last));
      }
    }

    template <typename Word, typename Iterator>
    void throw_if_bad_rules(Presentation<Word> const& p,
                            Iterator                  first,
                            Iterator                  last) {
      for (auto it = first; it != last; ++it) {
        p.throw_if_empty_word_not_allowed(it->cbegin(), it->cend());
        p.alphabet_v4().throw_if_letter_not_in_alphabet(it->cbegin(),
                                                        it->cend());
      }
    }
  }  // namespace detail

  template <typename Word>
  Presentation<Word>::Presentation()
      : _alphabet(), _contains_empty_word(false), rules() {}

  template <typename Word>
  Presentation<Word>& Presentation<Word>::init() {
    _alphabet.init();
    _contains_empty_word = false;
    rules.clear();
    return *this;
  }

  template <typename Word>
  Presentation<Word>::Presentation(Presentation const&) = default;

  template <typename Word>
  Presentation<Word>::Presentation(Presentation&&) = default;

  template <typename Word>
  Presentation<Word>& Presentation<Word>::operator=(Presentation const&)
      = default;

  template <typename Word>
  Presentation<Word>& Presentation<Word>::operator=(Presentation&&) = default;

  template <typename Word>
  Presentation<Word>::~Presentation() = default;

  template <typename Word>
  Presentation<Word>& Presentation<Word>::init(size_type n) {
    // Do the following so that if constructing the Alphabet throws we
    // haven't modified this.
    Alphabet<Word> new_alphabet(n);
    init();
    _alphabet = std::move(new_alphabet);
    return *this;
  }

  template <typename Word>
  Presentation<Word>&
  Presentation<Word>::init(Alphabet<native_word_type> const& alphabet) {
    // Copy first for strong guarantee, also so self-init is okay
    Alphabet new_alphabet(alphabet);
    init();
    _alphabet = std::move(alphabet);
    return *this;
  }

  template <typename Word>
  Presentation<Word>&
  Presentation<Word>::init(native_word_type const& alphabet) {
    // Do the following so that if constructing the Alphabet throws we
    // haven't modified this. Also makes self-init okay.
    Alphabet<Word> new_alphabet(alphabet);
    init();
    _alphabet = std::move(new_alphabet);
    return *this;
  }

  template <typename Word>
  Presentation<Word>& Presentation<Word>::init(native_word_type&& alphabet) {
    // This cannot be used as:
    // init(std::move(p.alphabet_v4().letters())))
    // since letters() only provides const access, and so self-init is okay.
    // Do the following so that if constructing the Alphabet throws we
    // haven't modified this.
    Alphabet<Word> new_alphabet(std::move(alphabet));
    init();
    _alphabet = std::move(new_alphabet);
    return *this;
  }

  // TODO(v4) deprecated
  template <typename Word>
  Presentation<Word>& Presentation<Word>::alphabet(size_type n) {
    _alphabet.init(n);
    return *this;
  }

  // TODO(v4) deprecated
  template <typename Word>
  Presentation<Word>&
  Presentation<Word>::alphabet(native_word_type const& lphbt) {
    _alphabet.init(lphbt);
    return *this;
  }

  // TODO(v4) deprecated
  template <typename Word>
  Presentation<Word>& Presentation<Word>::alphabet(native_word_type&& lphbt) {
    _alphabet.init(std::move(lphbt));
    return *this;
  }

  template <typename Word>
  Presentation<Word>& Presentation<Word>::alphabet_from_rules() {
    // Must make a new alphabet here in case the code below throws.
    Alphabet<Word> new_alphabet;

    new_alphabet.init();
    for (auto const& rel : rules) {
      if (rel.empty()) {
        contains_empty_word(true);
      } else {
        for (auto letter : rel) {
          if (!new_alphabet.contains(letter)) {
            // The next line will throw if there are too many letters
            new_alphabet.add_letter(letter);
          }
        }
      }
    }
    _alphabet = std::move(new_alphabet);
    return *this;
  }

  template <typename Word>
  template <typename Iterator>
  void
  Presentation<Word>::throw_if_empty_word_not_allowed(Iterator first,
                                                      Iterator last) const {
    if (first == last && !contains_empty_word()) {
      LIBSEMIGROUPS_EXCEPTION(
          "the presentation does not contain the empty word, did you mean to "
          "call contains_empty_word(true) first?");
    }
  }

  // TODO(v4) deprecated
  template <typename Word>
  template <typename Iterator1, typename Iterator2>
  void
  Presentation<Word>::throw_if_letter_not_in_alphabet(Iterator1 first,
                                                      Iterator2 last) const {
    throw_if_empty_word_not_allowed(first, last);
    _alphabet.throw_if_letter_not_in_alphabet(first, last);
  }

  // TODO(v4) deprecated
  template <typename Word>
  void Presentation<Word>::throw_if_bad_rules() const {
    detail::throw_if_odd_number_of_rules(rules.cbegin(), rules.cend());
    detail::throw_if_bad_rules(*this, rules.cbegin(), rules.cend());
  }

  template <typename Word>
  void validate(Presentation<Word> const& p) {
    validate(p.alphabet_v4());
    detail::throw_if_odd_number_of_rules(p.rules.cbegin(), p.rules.cend());
    if (!alphabet::is_normalized(p.alphabet_v4())) {
      detail::throw_if_bad_rules(p, p.rules.cbegin(), p.rules.cend());
      return;
    }
    auto const n = p.alphabet_v4().size();
    for (auto const& w : p.rules) {
      p.throw_if_empty_word_not_allowed(w.cbegin(), w.cend());
      // The letters of a normalized alphabet are 0, ..., n - 1.
      // Use &= so the compiler can check several letters at a time.
      bool valid = true;
      for (auto x : w) {
        valid &= static_cast<size_t>(x) < n;
      }
      if (!valid) {
        // Report the first invalid letter as usual.
        p.alphabet_v4().throw_if_letter_not_in_alphabet(w.cbegin(), w.cend());
      }
    }
  }

}  // namespace libsemigroups
