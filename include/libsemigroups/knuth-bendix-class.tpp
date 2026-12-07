//
// libsemigroups - C++ library for semigroups and monoids
// Copyright (C) 2025-2026 James D. Mitchell + Joseph Edwards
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

#include "libsemigroups/detail/cong-common-class.hpp"
#include <limits>
namespace libsemigroups {
  template <typename Word,
            typename RewritingSystem,
            template <typename, bool>
            typename ReductionOrder>
  KnuthBendix<Word, RewritingSystem, ReductionOrder>::KnuthBendix()
      : KnuthBendixImpl_(),
        _extra_letter_added(false),
        _generating_pairs(),
        _presentation() {}

  template <typename Word,
            typename RewritingSystem,
            template <typename, bool>
            typename ReductionOrder>
  KnuthBendix<Word, RewritingSystem, ReductionOrder>::KnuthBendix(
      KnuthBendix const& that)
      = default;

  template <typename Word,
            typename RewritingSystem,
            template <typename, bool>
            typename ReductionOrder>
  KnuthBendix<Word, RewritingSystem, ReductionOrder>::KnuthBendix(KnuthBendix&&)
      = default;

  template <typename Word,
            typename RewritingSystem,
            template <typename, bool>
            typename ReductionOrder>
  KnuthBendix<Word, RewritingSystem, ReductionOrder>&
  KnuthBendix<Word, RewritingSystem, ReductionOrder>::operator=(
      KnuthBendix const&)
      = default;

  template <typename Word,
            typename RewritingSystem,
            template <typename, bool>
            typename ReductionOrder>
  KnuthBendix<Word, RewritingSystem, ReductionOrder>&
  KnuthBendix<Word, RewritingSystem, ReductionOrder>::operator=(KnuthBendix&&)
      = default;

  template <typename Word,
            typename RewritingSystem,
            template <typename, bool>
            typename ReductionOrder>
  KnuthBendix<Word, RewritingSystem, ReductionOrder>::~KnuthBendix() = default;

  template <typename Word,
            typename RewritingSystem,
            template <typename, bool>
            typename ReductionOrder>
  template <typename... Args>
  KnuthBendix<Word, RewritingSystem, ReductionOrder>&
  KnuthBendix<Word, RewritingSystem, ReductionOrder>::init(
      congruence_kind      knd,
      Presentation<Word>&& p,
      Args&&... args) {
    using string_type = typename KnuthBendixImpl_::native_word_type;

    if constexpr (std::is_signed_v<char>) {
      // if std::is_signed_v<char>, and p.alphabet_v4().size() > 128,
      // then in the next lines if <x> is the 129th letter in the alphabet, then
      // p.alphabet_v4().index_no_checks(x) == size_type 128, and (int)(char)128
      // == -128, so the alphabet of the return presentation will be of the form
      // [0, ... , 127, -128 ...], which is never normalised, and so can't be
      // used in KnuthBendix. This could be fixed by using [-128, ..., -128 +
      // size of alphabet] always inside KnuthBendixImpl (instead of [0, ...,
      // size of alphabet] as we currently do) and then instead of using a
      // letter "a" in the alphabet when accessing (for example) the trie, we
      // use "a + 128" so that the values are always in [0, ..., size of
      // alphabet].
      if (p.alphabet_v4().size() > 128) {
        LIBSEMIGROUPS_EXCEPTION(
            "expected the 2nd argument (presentation) to have alphabet of size "
            "at most 128, but found {}",
            p.alphabet_v4().size());
      }
    }
    KnuthBendixImpl_::init(
        knd,
        v4::to<Presentation<string_type>>(
            p, [&p](auto x) { return p.alphabet_v4().index_no_checks(x); }),
        std::forward<Args>(args)...);
    _extra_letter_added = false;
    _generating_pairs.clear();
    _presentation = std::move(p);

    return *this;
  }

  template <typename Word,
            typename RewritingSystem,
            template <typename, bool>
            typename ReductionOrder>
  template <typename Iterator1, typename Iterator2>
  void KnuthBendix<Word, RewritingSystem, ReductionOrder>::
      throw_if_letter_not_in_alphabet(Iterator1 first, Iterator2 last) const {
    presentation().throw_if_empty_word_not_allowed(first, last);
    presentation().alphabet_v4().throw_if_letter_not_in_alphabet(first, last);
    throw_if_extra_letter(first, last);
  }

  template <typename Word,
            typename RewritingSystem,
            template <typename, bool>
            typename ReductionOrder>
  template <typename Iterator1, typename Iterator2>
  void
  KnuthBendix<Word, RewritingSystem, ReductionOrder>::throw_if_extra_letter(
      Iterator1 first,
      Iterator2 last) const {
    if (_extra_letter_added) {
      // It is necessary to represent the "extra" letter in the alphabet here
      // because o/w the output of (for example) active_rules inexplicably
      // includes an extra letter.
      auto const& alpha = presentation().alphabet_v4().letters();
      LIBSEMIGROUPS_ASSERT(!alpha.empty());  // If alpha.empty(), then
                                             // alpha.back() etc below BOOM!
      auto it = std::find_if(first, last, [&alpha](auto val) {
        return static_cast<typename native_word_type::value_type>(val)
               == alpha.back();
      });
      if (it != last) {
        LIBSEMIGROUPS_ASSERT(!alpha.empty());
        std::decay_t<decltype(alpha)> alpha_to_print(alpha.begin(),
                                                     alpha.end() - 1);

        LIBSEMIGROUPS_EXCEPTION(
            "invalid letter {}, valid letters are {} (for 1-sided "
            "congruences KnuthBendix requires an additional letter in "
            "the alphabet of its presentation, in this case {}, which "
            "belongs to presentation().alphabet_v4().letters() but cannot "
            "belong to the input for any of its member functions)",
            detail::to_printable(*it),
            detail::to_printable(alpha_to_print),
            detail::to_printable(alpha.back()));
      }
    }
  }

  template <typename Word,
            typename RewritingSystem,
            template <typename, bool>
            typename ReductionOrder>
  template <typename Iterator1,
            typename Iterator2,
            typename Iterator3,
            typename Iterator4>
  KnuthBendix<Word, RewritingSystem, ReductionOrder>&
  KnuthBendix<Word, RewritingSystem, ReductionOrder>::
      add_generating_pair_no_checks(Iterator1 first1,
                                    Iterator2 last1,
                                    Iterator3 first2,
                                    Iterator4 last2) {
    // Add the input iterators to _generating_pairs
    _generating_pairs.emplace_back(first1, last1);
    _generating_pairs.emplace_back(first2, last2);
    // Although this looks like it does nothing, remember the type of words in
    // *this and KnuthBendixImpl_ may not be the same
    KnuthBendixImpl_::add_generating_pair_no_checks(detail::citow(this, first1),
                                                    detail::citow(this, last1),
                                                    detail::citow(this, first2),
                                                    detail::citow(this, last2));
    return *this;
  }

  template <typename Word,
            typename RewritingSystem,
            template <typename, bool>
            typename ReductionOrder>
  template <typename Iterator1,
            typename Iterator2,
            typename Iterator3,
            typename Iterator4>
  KnuthBendix<Word, RewritingSystem, ReductionOrder>&
  KnuthBendix<Word, RewritingSystem, ReductionOrder>::add_generating_pair(
      Iterator1 first1,
      Iterator2 last1,
      Iterator3 first2,
      Iterator4 last2) {
    if (detail::CongruenceCommon::kind() == congruence_kind::onesided) {
      size_t const num_gens        = _presentation.alphabet_v4().size();
      size_t const max_size_public = _presentation.alphabet_v4().max_size();
      using InternalLetter = typename KnuthBendixImpl_::native_letter_type;

      if (num_gens >= max_size_public) {
        LIBSEMIGROUPS_EXCEPTION(
            "it is not possible to add generating pairs to a 1-sided "
            "KnuthBendix over a presentation with {} generators because an "
            "additional generator is required, making the number of generators "
            "exceed the max_size() (== {}) of the alphabet in presentation()",
            num_gens,
            max_size_public);
      }

      size_t const max_size_internal
          = KnuthBendixImpl_::internal_presentation().alphabet_v4().max_size();
      if (num_gens >= max_size_internal) {
        LIBSEMIGROUPS_EXCEPTION(
            "it is not possible to add generating pairs to a 1-sided "
            "KnuthBendix over a presentation with {} generators because an "
            "additional generator is required, making the number of "
            "generators exceed the max_size() (== {}) of the alphabet in "
            "internal_presentation()",
            num_gens,
            max_size_internal);
      }

      // The next check is necessary because KnuthBendixImpl requires a
      // normalized alphabet, and if the new letter is greater than the max.
      // then the alphabet cannot be normalized.
      constexpr size_t max_gen = std::numeric_limits<InternalLetter>::max();
      if (num_gens > max_gen) {
        LIBSEMIGROUPS_EXCEPTION(
            "it is not possible to add generating pairs to a 1-sided "
            "KnuthBendix over a presentation with {} generators because an "
            "additional generator is required, in internal_presentation() this "
            "generator would have index {}, but the largest representable "
            "internal letter is {}",
            num_gens,
            num_gens,
            max_gen);
      }
    }
    // Call detail::CongruenceCommon version so that we perform bound checks
    // in KnuthBendix and not KnuthBendixImpl
    throw_if_extra_letter(first1, last1);
    throw_if_extra_letter(first2, last2);
    return detail::CongruenceCommon::add_generating_pair<KnuthBendix>(
        first1, last1, first2, last2);
  }

  template <typename Word,
            typename RewritingSystem,
            template <typename, bool>
            typename ReductionOrder>
  template <typename Iterator1,
            typename Iterator2,
            typename Iterator3,
            typename Iterator4>
  bool KnuthBendix<Word, RewritingSystem, ReductionOrder>::contains(
      Iterator1 first1,
      Iterator2 last1,
      Iterator3 first2,
      Iterator4 last2) {
    // TODO(1) remove when is_free is implemented
    if (presentation().rules.empty() && generating_pairs().empty()) {
      return std::equal(first1, last1, first2, last2);
    }
    // Call CongruenceCommon version so that we perform bound checks in
    // KnuthBendix and not KnuthBendixImpl_
    throw_if_extra_letter(first1, last1);
    throw_if_extra_letter(first2, last2);
    return detail::CongruenceCommon::contains<KnuthBendix>(
        first1, last1, first2, last2);
  }

  template <typename Word,
            typename RewritingSystem,
            template <typename, bool>
            typename ReductionOrder>
  auto KnuthBendix<Word, RewritingSystem, ReductionOrder>::active_rules() {
    // TODO(1) remove allocations here somehow (probably by making a custom
    // range object holding memory to put the incoming rules into)
    KnuthBendixImpl_::rewriting_system().reduce();
    auto        result = KnuthBendixImpl_::rewriting_system().rules();
    auto const& p      = presentation();
    return result | rx::transform([&p](auto const& rule) {
             auto pair
                 = std::make_pair(Word(rule.first.begin(), rule.first.end()),
                                  Word(rule.second.begin(), rule.second.end()));
             auto convert = [&p](auto& val) {
               val = p.alphabet_v4().letter_no_checks(val);
             };
             std::for_each(pair.first.begin(), pair.first.end(), convert);
             std::for_each(pair.second.begin(), pair.second.end(), convert);
             return pair;
           });
  }

  template <typename Word,
            typename RewritingSystem,
            template <typename, bool>
            typename ReductionOrder>
  std::vector<Word> KnuthBendix<Word, RewritingSystem, ReductionOrder>::
      gilman_graph_node_labels() {
    auto base_result = KnuthBendixImpl_::gilman_graph_node_labels();
    std::vector<Word> result;
    auto const&       p = presentation();
    for (auto& label : base_result) {
      result.emplace_back(label.begin(), label.end());
      std::for_each(
          result.back().begin(), result.back().end(), [&p](auto& val) {
            val = p.alphabet_v4().letter_no_checks(val);
          });
    }
    return result;
  }

  template <typename Word,
            typename RewritingSystem,
            template <typename, bool>
            typename ReductionOrder>
  void KnuthBendix<Word, RewritingSystem, ReductionOrder>::run_impl() {
    if (requires_extra_letter() && !_extra_letter_added) {
      // It is necessary to represent the "extra" letter in the alphabet here
      // because o/w the output of (for example) active_rules inexplicably
      // includes an extra letter.
      alphabet::add_letter(_presentation.alphabet_v4());
      _extra_letter_added = true;
    }
    KnuthBendixImpl_::run_impl();
  }

}  // namespace libsemigroups
