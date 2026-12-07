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

  namespace presentation {

    template <typename Word>
    void change_alphabet(InversePresentation<Word>& p, Word&& new_alphabet) {
      validate(p);

      if (new_alphabet.size() != p.alphabet_v4().size()) {
        LIBSEMIGROUPS_EXCEPTION("expected an alphabet of size {}, found {}",
                                p.alphabet_v4().size(),
                                new_alphabet.size());
      }
      detail::throw_if_duplicates(
          new_alphabet.begin(), new_alphabet.end(), "letter in alphabet");
      detail::throw_if_alphabet_is_rule(p, new_alphabet);

      change_alphabet_no_checks(p, std::move(new_alphabet));
    }

    template <typename Word>
    void change_alphabet_no_checks(InversePresentation<Word>& p,
                                   Word&&                     new_alphabet) {
      LIBSEMIGROUPS_ASSERT(new_alphabet.size() == p.alphabet_v4().size());
      if (p.alphabet_v4().letters() == new_alphabet) {
        return;
      }

      Word new_inverses(p.inverses_v4().letters());
      std::for_each(
          new_inverses.begin(),
          new_inverses.end(),
          [&p, &new_alphabet](auto& letter) {
            letter = new_alphabet[p.alphabet_v4().index_no_checks(letter)];
          });
      // Create new alphabet first, in case it throws, so that we haven't
      // changed the alphabet or rules in this case. Strong guarantee.
      Alphabet<Word> new_inverse_alphabet(std::move(new_inverses));
      change_alphabet_no_checks(static_cast<Presentation<Word>&>(p),
                                std::move(new_alphabet));
      p.inverses_v4() = std::move(new_inverse_alphabet);
    }

    template <typename Word>
    Word inverse_alphabet(InversePresentation<Word> const& p) {
      validate(p);
      return inverse_alphabet_no_checks(p);
    }

    template <typename Word>
    Word inverse_alphabet_no_checks(InversePresentation<Word> const& p) {
      std::unordered_set<typename InversePresentation<Word>::native_letter_type>
          _seen;

      Word result;

      size_t const n           = p.alphabet_v4().size();
      auto const&  inv_letters = p.inverses_v4().letters();
      auto const&  letters     = p.alphabet_v4().letters();

      for (size_t i = 0; i != n; ++i) {
        if (_seen.emplace(letters[i]).second) {
          _seen.emplace(inv_letters[i]);
          result.push_back(letters[i]);
        }
      }
      return result;
    }

    template <typename Word>
    void invert_inplace_no_checks(InversePresentation<Word> const& p,
                                  Word&                            word) {
      std::reverse(word.begin(), word.end());
      std::for_each(word.begin(), word.end(), [&p](auto& letter) {
        // There's no inverse_no_checks, because we need to know the index of
        // "letter" to know its inverse.
        letter = p.inverse(letter);
      });
    }

    template <typename Word>
    void invert_inplace(InversePresentation<Word> const& p, Word& word) {
      validate(p);
      p.alphabet_v4().throw_if_letter_not_in_alphabet(word.cbegin(),
                                                      word.cend());
      p.throw_if_empty_word_not_allowed(word.cbegin(), word.cend());
      invert_inplace_no_checks(p, word);
    }

    template <typename Word>
    Word invert(InversePresentation<Word> const& p, Word const& word) {
      validate(p);
      p.alphabet_v4().throw_if_letter_not_in_alphabet(word.cbegin(),
                                                      word.cend());
      p.throw_if_empty_word_not_allowed(word.cbegin(), word.cend());
      return invert_no_checks(p, word);
    }

    template <typename Word>
    typename InversePresentation<Word>::native_letter_type
    make_semigroup(InversePresentation<Word>& p) {
      if (!p.contains_empty_word()) {
        return UNDEFINED;
      }

      validate(p);
      auto const id = make_semigroup(static_cast<Presentation<Word>&>(p));
      p.inverses_v4().add_letter_no_checks(id);
      return id;
    }

    template <typename Word>
    void normalize_alphabet(InversePresentation<Word>& p) {
      using Letter = typename Word::value_type;

      auto const     n = p.alphabet_v4().size();
      constexpr auto max_letter
          = static_cast<size_t>(std::numeric_limits<Letter>::max());

      if (n != 0 && n - 1 > max_letter) {
        LIBSEMIGROUPS_EXCEPTION("cannot normalize an alphabet of size {}, the "
                                "largest representable letter is {}",
                                n,
                                max_letter);
      }

      validate(p);
      Word new_alphabet(p.alphabet_v4().size(), 0);
      std::iota(new_alphabet.begin(), new_alphabet.end(), size_t(0));
      change_alphabet_no_checks(p, std::move(new_alphabet));

#ifdef LIBSEMIGROUPS_DEBUG
      validate(p);
#endif
    }

    template <typename Word>
    void remove_redundant_generators(InversePresentation<Word>& p) {
      validate(p);
      remove_trivial_rules(p);

      for (size_t i = 0; i != p.rules.size(); i += 2) {
        auto lhs = p.rules[i], rhs = p.rules[i + 1];
        if (lhs.size() != 1 && rhs.size() != 1) {
          continue;
        }

        if (rhs.size() == 1 && lenlex_cmp(rhs, lhs)) {
          std::swap(lhs, rhs);
        }

        auto gen = lhs[0];
        if (std::none_of(rhs.cbegin(), rhs.cend(), [&gen](auto a) {
              return a == gen;
            })) {
          replace_subword(p, lhs, rhs);

          auto inv_gen = p.inverse(gen);
          Word inv_lhs = {inv_gen};
          // Can't change rhs in-place because we need it to remain equal to
          // lhs for removal later.
          auto inv_rhs = invert_no_checks(p, rhs);

          replace_subword(p, inv_lhs, inv_rhs);
          p.alphabet_v4().remove_letter_no_checks(gen);
          p.inverses_v4().remove_letter_no_checks(gen);
          if (lhs != inv_lhs) {
            p.alphabet_v4().remove_letter_no_checks(inv_gen);
            p.inverses_v4().remove_letter_no_checks(inv_gen);
          }
        }
      }
      remove_trivial_rules(p);
    }

    // TODO this is a mix of checks (first == last, the alphabet size) and
    // no_checks (the letters in [first, last)).
    template <typename Word, typename Iterator>
    auto replace_word_with_new_generator(InversePresentation<Word>& p,
                                         Iterator                   first,
                                         Iterator                   last) {
      size_t max_alphabet = p.alphabet_v4().max_size();

      if (p.alphabet_v4().size() + 2 > max_alphabet) {
        LIBSEMIGROUPS_EXCEPTION(
            "there are currently {} letters in the alphabet, adding a new "
            "letter and its inverse would exceed the "
            "capacity of Presentation<Word>::native_letter_type, which is {}",
            p.alphabet_v4().size(),
            max_alphabet);
      }
      // replace_word_with_new_generator(Presentation&) throws if first == last
      // But really we should call the _no_checks version of
      // replace_word_with_new_generator, when it exists TODO
      auto x = replace_word_with_new_generator(
          static_cast<Presentation<Word>&>(p), first, last);
      auto inv_x = alphabet::add_letter(p.alphabet_v4());
      p.inverses_v4().add_letter_no_checks(inv_x);
      p.inverses_v4().add_letter_no_checks(x);
      return std::pair(x, inv_x);
    }

    template <typename Word>
    auto replace_word_with_new_generator(InversePresentation<Word>& p,
                                         Word const&                w) {
      return replace_word_with_new_generator(p, w.cbegin(), w.cend());
    }
  }  // namespace presentation

  template <typename Word>
  std::string to_human_readable_repr(InversePresentation<Word> const& p) {
    std::string out
        = to_human_readable_repr(static_cast<Presentation<Word> const&>(p));
    out.insert(1, "inverse ");
    return out;
  }

  namespace v4 {
    ////////////////////////////////////////////////////////////////////////
    // InversePresentation + function -> InversePresentation
    ////////////////////////////////////////////////////////////////////////

    template <typename Result, typename Word, typename Func>
    auto to(InversePresentation<Word> const& ip, Func&& f) -> std::enable_if_t<
        std::is_same_v<InversePresentation<typename Result::native_word_type>,
                       Result>,
        Result> {
      static_assert(std::is_invocable_v<
                    std::decay_t<Func>,
                    typename InversePresentation<Word>::native_letter_type>);
      using WordOutput = typename Result::native_word_type;

      if (!ip.inverses_v4().empty()) {
        // If ip.contains_empty_word() is false, and the inverses are not set
        // (i.e. empty), then the next line throws, and the message is hard to
        // understand (as it is completely out of context).
        //
        // We could "throw_if_bad_inverses" here instead, but there's no need
        // because nothing actually goes wrong below if there are no inverses.
        // TODO remove the next line?
        ip.throw_if_empty_word_not_allowed(ip.inverses_v4().begin(),
                                           ip.inverses_v4().end());
        ip.alphabet_v4().throw_if_letter_not_in_alphabet(
            ip.inverses_v4().begin(), ip.inverses_v4().end());
      }
      InversePresentation<WordOutput> result(
          std::move(v4::to<Presentation<WordOutput>>(ip, f)));

      WordOutput new_inverses;
      new_inverses.resize(ip.inverses_v4().size());
      std::transform(ip.inverses_v4().cbegin(),
                     ip.inverses_v4().cend(),
                     new_inverses.begin(),
                     f);
      result.inverses_v4().init(std::move(new_inverses));
      return result;
    }
    ////////////////////////////////////////////////////////////////////////
    // InversePresentation -> InversePresentation
    ////////////////////////////////////////////////////////////////////////

    // Implemented in hpp file because very short

    ////////////////////////////////////////////////////////////////////////
    // Presentation -> InversePresentation
    ////////////////////////////////////////////////////////////////////////

    template <template <typename...> typename Thing, typename Word>
    auto to(Presentation<Word> const& p) -> std::enable_if_t<
        std::is_same_v<InversePresentation<Word>, Thing<Word>>,
        InversePresentation<Word>> {
      using Letter = typename Word::value_type;

      size_t const   n = p.alphabet_v4().size();
      constexpr auto max_letter
          = static_cast<size_t>(std::numeric_limits<Letter>::max() / 2 + 1);

      if (n > max_letter) {
        // If we have signed chars, for example, then we cannot do {0, ...,
        // 128}, since 128 cannot be represented, it equals -128
        // This is required because the doc promises that the output is
        // normalized.
        LIBSEMIGROUPS_EXCEPTION(
            "the alphabet of the argument (a presentation) is too large to "
            "permit the returned presentation to have a normalized alphabet, "
            "expected size at most {}, but found {}",
            max_letter,
            p.alphabet_v4().size());
      }

      size_t const max_size = p.alphabet_v4().max_size() / 2;
      if (n > max_size) {
        LIBSEMIGROUPS_EXCEPTION("the size of the alphabet of the argument is "
                                "too large for the Result type, expected a "
                                "value in the range [0, {}), but found {}",
                                max_size + 1,
                                n);
      }

      InversePresentation<Word> result(p);
      presentation::normalize_alphabet(
          static_cast<Presentation<Word>&>(result));  // calls validate(p)

      Word new_alphabet(2 * n, 0);
      std::iota(new_alphabet.begin(),
                new_alphabet.end(),
                typename Word::value_type(0));

      auto invs = new_alphabet;
      result.alphabet_v4().init(std::move(new_alphabet));

      // The below pragma exists to suppress the false-positive warnings
      // produced by g++ 13.2.0
#pragma GCC diagnostic push
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic ignored "-Wstringop-overflow"
#endif
      std::rotate(invs.begin(), invs.begin() + invs.size() / 2, invs.end());
#pragma GCC diagnostic pop
      result.inverses_v4().init(std::move(invs));
      return result;
    }
  }  // namespace v4
}  // namespace libsemigroups
