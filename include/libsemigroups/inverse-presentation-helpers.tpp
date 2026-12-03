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
  std::string to_human_readable_repr(InversePresentation<Word> const& p) {
    std::string out
        = to_human_readable_repr(static_cast<Presentation<Word> const&>(p));
    out.insert(1, "inverse ");
    return out;
  }

  namespace presentation {
    template <typename Word>
    Word inverse_alphabet_no_checks(InversePresentation<Word> const& p) {
      std::unordered_set<typename InversePresentation<Word>::letter_type> _seen;

      Word result;
      for (auto a : p.alphabet_v4().letters()) {
        if (_seen.emplace(a).second) {
          _seen.emplace(p.inverse(a));
          result.push_back(a);
        }
      }
      return result;
    }

    template <typename Word>
    void normalize_alphabet(InversePresentation<Word>& p) {
      using letter_type = typename InversePresentation<Word>::letter_type;

      p.throw_if_bad_alphabet_rules_or_inverses();

      for (auto& rule : p.rules) {
        std::for_each(rule.begin(), rule.end(), [&p](letter_type& x) {
          x = words::human_readable_letter<Word>(
              p.alphabet_v4().index_no_checks(x));
        });
      }

      Alphabet<Word> new_alphabet(p.alphabet_v4().size());
      Word           new_inverses(p.inverses());

      std::for_each(new_inverses.begin(),
                    new_inverses.end(),
                    [&p, &new_alphabet](auto& letter) {
                      letter = new_alphabet.letter(
                          p.alphabet_v4().index_no_checks(letter));
                    });

      p.alphabet_no_checks(std::move(new_alphabet));
      p.inverses_no_checks(new_inverses);

#ifdef LIBSEMIGROUPS_DEBUG
      p.throw_if_bad_alphabet_rules_or_inverses();
#endif
    }

    template <typename Word>
    void change_alphabet_no_checks(InversePresentation<Word>& p,
                                   Word&&                     new_alphabet) {
      LIBSEMIGROUPS_ASSERT(new_alphabet.size() == p.alphabet_v4().size());
      if (p.alphabet_v4().letters() == new_alphabet) {
        return;
      }

      Word new_inverses(p.inverses());
      std::for_each(
          new_inverses.begin(),
          new_inverses.end(),
          [&p, &new_alphabet](auto& letter) {
            letter = new_alphabet[p.alphabet_v4().index_no_checks(letter)];
          });

      change_alphabet_no_checks(static_cast<Presentation<Word>&>(p),
                                std::move(new_alphabet));
      p.inverses_no_checks(std::move(new_inverses));
    }

    template <typename Word>
    void change_alphabet(InversePresentation<Word>& p, Word&& new_alphabet) {
      p.throw_if_bad_alphabet_rules_or_inverses();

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
  }  // namespace presentation

  namespace v4 {
    ////////////////////////////////////////////////////////////////////////
    // InversePresentation + function -> InversePresentation
    ////////////////////////////////////////////////////////////////////////

    template <typename Result, typename Word, typename Func>
    auto to(InversePresentation<Word> const& ip, Func&& f) -> std::enable_if_t<
        std::is_same_v<InversePresentation<typename Result::native_word_type>,
                       Result>,
        Result> {
      static_assert(
          std::is_invocable_v<std::decay_t<Func>,
                              typename InversePresentation<Word>::letter_type>);
      using WordOutput = typename Result::native_word_type;

      if (!ip.inverses().empty()) {
        // If ip.contains_empty_word() is false, and the inverses are not set
        // (i.e. empty), then the next line throws, and the message is hard to
        // understand (as it is completely out of context).
        //
        // We could "throw_if_bad_inverses" here instead, but there's no need
        // because nothing actually goes wrong below if there are no inverses.
        ip.throw_if_empty_word_not_allowed(ip.inverses().begin(),
                                           ip.inverses().end());
        ip.alphabet_v4().throw_if_letter_not_in_alphabet(ip.inverses().begin(),
                                                         ip.inverses().end());
      }
      InversePresentation<WordOutput> result(
          std::move(v4::to<Presentation<WordOutput>>(ip, f)));

      WordOutput new_inverses;
      new_inverses.resize(ip.inverses().size());
      std::transform(ip.inverses().cbegin(),
                     ip.inverses().cend(),
                     new_inverses.begin(),
                     f);
      // TODO(1) should move new_inverses into result
      result.inverses_no_checks(new_inverses);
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

      if (p.alphabet_v4().size() > std::numeric_limits<Letter>::max() / 2 + 1) {
        // If we have signed chars, for example, then we cannot do {0, ...,
        // 128}, since 128 cannot be represented, it equals -128
        LIBSEMIGROUPS_EXCEPTION(
            "the alphabet of the argument (a presentation) is too large, "
            "expected at most {}, but found {}",
            std::numeric_limits<Letter>::max() / 2 + 1,
            p.alphabet_v4().size());
      }

      InversePresentation<Word> result(p);
      presentation::normalize_alphabet(
          static_cast<Presentation<Word>&>(result));  // calls validate(p)

      Word new_alphabet(2 * result.alphabet_v4().size(), 0);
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
      result.inverses_no_checks(std::move(invs));
      return result;
    }
  }  // namespace v4
}  // namespace libsemigroups
