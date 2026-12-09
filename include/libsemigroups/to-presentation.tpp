//
// libsemigroups - C++ library for semigroups and monoids
// Copyright (C) 2024-2026 Joseph Edwards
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
    template <typename WordOut, typename Word>
    void throw_if_rule_too_big(size_t                       index,
                               std::pair<Word, Word> const& rule,
                               std::string_view             msg) {
      std::string_view side = "left";
      for (auto word : {rule.first, rule.second}) {
        if (word.size() > WordOut{}.max_size()) {
          LIBSEMIGROUPS_EXCEPTION(
              "{} rule with index {} has {}-hand side of "
              "size {} which exceeds the maximum size {} of "
              "Result::native_word_type",
              msg,
              index,
              side,
              word.size(),
              WordOut{}.max_size());
        }
        side = "right";
      }
    }
  }  // namespace detail

  ////////////////////////////////////////////////////////////////////////
  // FroidurePin -> Presentation
  ////////////////////////////////////////////////////////////////////////

  template <typename Result>
  auto to(FroidurePinBase& fp) -> std::enable_if_t<
      std::is_same_v<Presentation<typename Result::native_word_type>, Result>,
      Result> {
    using WordOut = typename Result::native_word_type;

    Result  p(fp.number_of_generators());
    WordOut lhs, rhs;
    auto    f
        = [](auto val) { return words::human_readable_letter<WordOut>(val); };
    size_t index = 0;

    for (auto it = fp.cbegin_rules(); it != fp.cend_rules(); ++it, ++index) {
      detail::throw_if_rule_too_big<WordOut>(index, *it, "the FroidurePin");
      lhs.resize(it->first.size());
      rhs.resize(it->second.size());
      std::transform(it->first.cbegin(), it->first.cend(), lhs.begin(), f);
      std::transform(it->second.cbegin(), it->second.cend(), rhs.begin(), f);
      p.rules.push_back(std::move(lhs));
      p.rules.push_back(std::move(rhs));
      lhs.clear();
      rhs.clear();
    }

    return p;
  }

  ////////////////////////////////////////////////////////////////////////
  // KnuthBendix -> Presentation
  ////////////////////////////////////////////////////////////////////////

  template <typename Result,
            typename WordIn,
            typename RewritingSystem,
            template <typename, bool>
            typename ReductionOrder>
  auto to(KnuthBendix<WordIn, RewritingSystem, ReductionOrder>& kb)
      -> std::enable_if_t<
          std::is_same_v<Presentation<typename Result::native_word_type>,
                         Result>,
          Result> {
    using WordOut                      = typename Result::native_word_type;
    Presentation<WordIn> const& p_orig = kb.presentation();
    Presentation<WordIn>        p;
    p.alphabet_v4() = p_orig.alphabet_v4();
    p.contains_empty_word(p_orig.contains_empty_word());

    for (auto const& [index, rule] : rx::enumerate(kb.active_rules())) {
      detail::throw_if_rule_too_big<WordOut>(
          index, rule, "the KnuthBendix active");
      presentation::add_rule(p, rule.first, rule.second);
    }

    if constexpr (std::is_same_v<WordIn, WordOut>) {
      return p;
    } else {
      // TODO(1) avoid double copy here
      return v4::to<Presentation<WordOut>>(p);
    }
  }
}  // namespace libsemigroups
