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
  // TODO split everything at the top of this file (in detail etc into a
  // separate file)
  ////////////////////////////////////////////////////////////////////////
  // Forward decls begin
  ////////////////////////////////////////////////////////////////////////

  // NOTE: The following forward decls are required to allow the completely
  // generic:
  // * greedy_reduce_length
  // * greedy_reduce_length_and_number_of_gens
  // * normalize_alphabet_no_checks
  // * normalize_alphabet
  // in detail to work. The issue being that the correct overloads (i.e. those
  // for InversePresentation) of these functions need to be selected so they
  // have to be visible to the compiler here.

  template <typename Word>
  class InversePresentation;

  namespace presentation {
    template <typename Word>
    auto replace_word_with_new_generator(InversePresentation<Word>& p,
                                         Word const&                w);
    template <typename Word>
    void change_alphabet_no_checks(InversePresentation<Word>& p, Word&& w);
  }  // namespace presentation

  template <typename Word>
  void validate(InversePresentation<Word> const& p);

  ////////////////////////////////////////////////////////////////////////
  // Forward decls end
  ////////////////////////////////////////////////////////////////////////

  namespace detail {

    template <typename Word>
    void throw_if_cannot_normalize(Presentation<Word> const& p,
                                   size_t                    max_letter);

    // The next two functions are declared here so that we can use them in
    // inverse-presentation-helpers.hpp too, where
    // replace_word_with_new_generator and "auto copy(p);" do different things.
    template <typename P>
    void greedy_reduce_length(P& p) {
      validate(p);
      auto w = presentation::longest_subword_reducing_length(p);
      while (!w.empty()) {
        // Don't use replace_word_with_new_generator_no_checks because we want
        // to make sure it's really possible to add a new generator each time
        // here (i.e. that the word types are wide enough to accommodate these).
        presentation::replace_word_with_new_generator(p, w);
        w = presentation::longest_subword_reducing_length(p);
      }
    }

    template <typename P>
    void greedy_reduce_length_and_number_of_gens(P& p) {
      validate(p);
      auto w = presentation::longest_subword_reducing_length(p);
      while (!w.empty()) {
        P copy(p);
        // Don't use replace_word_with_new_generator_no_checks because we want
        // to make sure it's really possible to add a new generator each time
        // here (i.e. that the word types are wide enough to accommodate these).
        presentation::replace_word_with_new_generator(p, w);
        w = presentation::longest_subword_reducing_length(p);
        if (presentation::length(p) + p.alphabet_v4().size()
            >= presentation::length(copy) + copy.alphabet_v4().size()) {
          std::swap(copy, p);
          break;
        }
      }
    }

    template <typename P>
    void normalize_alphabet_no_checks(P& p) {
      typename P::native_word_type new_alphabet(p.alphabet_v4().size(), 0);
      std::iota(new_alphabet.begin(), new_alphabet.end(), size_t(0));
      presentation::change_alphabet_no_checks(p, std::move(new_alphabet));
    }

    template <typename P>
    void normalize_alphabet(P& p) {
      using Letter = typename P::native_letter_type;
      detail::throw_if_cannot_normalize(
          p, static_cast<size_t>(std::numeric_limits<Letter>::max()));
      validate(p);
      detail::normalize_alphabet_no_checks(p);
#ifdef LIBSEMIGROUPS_DEBUG
      validate(p);
#endif
    }

    template <typename Word>
    void throw_if_alphabet_is_rule(Presentation<Word> const& p,
                                   Word const&               alphabet) {
      for (auto it = p.rules.begin(); it != p.rules.end(); ++it) {
        if (&*it == &alphabet) {
          LIBSEMIGROUPS_EXCEPTION(
              "the new alphabet {} cannot be one of the rules of the "
              "presentation, but it is item {} in the rules",
              detail::to_printable(alphabet),
              std::distance(p.rules.begin(), it));
        }
      }
    }

    // NOTE: this is only used in a single place, maybe not required as a
    // separate function
    template <typename WordOutput, typename Word>
    void throw_if_any_rule_too_big(Presentation<Word> const& p) {
      if constexpr (!std::is_same_v<WordOutput, Word>) {
        for (auto it = p.rules.begin(); it != p.rules.end(); ++it) {
          if (it->size() > WordOutput{}.max_size()) {
            LIBSEMIGROUPS_EXCEPTION(
                "the rule with index {} has size {} which exceeds the maximum "
                "size {} of Result::native_word_type",
                std::distance(p.rules.begin(), it),
                it->size(),
                WordOutput{}.max_size());
          }
        }
      }
    }

    template <typename Word>
    void throw_if_bad_args_for_add_commutator(Presentation<Word> const& p,
                                              Alphabet<Word> const& alphabet,
                                              Word const&           x,
                                              Word const&           y,
                                              typename Word::value_type id) {
      alphabet.throw_if_letter_not_in_alphabet(std::begin(x), std::end(x));
      alphabet.throw_if_letter_not_in_alphabet(std::begin(y), std::end(y));

      if (!p.contains_empty_word() && x.empty() && y.empty()) {
        LIBSEMIGROUPS_EXCEPTION(
            "the 2nd and 3rd arguments must not both be empty, since "
            "contains_empty_word() returns false the added commutator would "
            "have empty left-hand side");
      }
      if (id != UNDEFINED) {
        p.alphabet_v4().throw_if_letter_not_in_alphabet(id);
      } else if (!p.contains_empty_word()) {
        LIBSEMIGROUPS_EXCEPTION(
            "the identity was not specified as an argument, "
            "so the empty word is used by default, but contains_empty_word() "
            "returns false!")
      }
      if (2 * (x.size() + y.size()) > Word{}.max_size()) {
        LIBSEMIGROUPS_EXCEPTION(
            "adding the commutator would result in a rule of length {} "
            "which exceeds the maximum size {} of Result::native_word_type",
            2 * (x.size() + y.size()),
            Word{}.max_size());
      }
    }

    // Checks involution, and for lack of duplicates, doesn't check that
    // everything in alphabet is also in inverses!!
    template <typename Word>
    void throw_if_bad_inverses(Word const& alphabet, Word const& inverses) {
      if (alphabet.size() != inverses.size()) {
        LIBSEMIGROUPS_EXCEPTION(
            "invalid number of inverses, expected {} but found {}",
            alphabet.size(),
            inverses.size());
      }

      throw_if_duplicates(inverses.begin(), inverses.end(), "inverse");

      // Check that (x ^ - 1) ^ -1 = x
      for (size_t i = 0; i < alphabet.size(); ++i) {
        for (size_t j = 0; j < alphabet.size(); ++j) {
          if (alphabet[j] == inverses[i]) {
            if (inverses[j] != alphabet[i]) {
              LIBSEMIGROUPS_EXCEPTION(
                  "invalid inverses, {} ^ -1 = {} but {} ^ -1 = {}",
                  to_printable(alphabet[i]),
                  to_printable(inverses[i]),
                  to_printable(alphabet[j]),
                  to_printable(inverses[j]));
            }
            break;
          }
        }
      }
    }

    template <typename Word>
    void throw_if_cannot_normalize(Presentation<Word> const& p,
                                   size_t                    max_letter) {
      auto const n = p.alphabet_v4().size();
      if (n != 0 && n - 1 > max_letter) {
        LIBSEMIGROUPS_EXCEPTION("cannot normalize an alphabet of size {}, the "
                                "largest representable letter is {}",
                                n,
                                max_letter);
      }
    }

    template <typename Iterator>
    void throw_if_empty(Iterator         first,
                        Iterator         last,
                        std::string_view msg = "") {
      if (first == last) {
        LIBSEMIGROUPS_EXCEPTION(
            "the {}arguments must not describe the empty word", msg);
      }
    }

    class GreedyReduceHelper {
     private:
      size_t              _best;
      int                 _best_goodness;
      std::vector<size_t> _distance_from_root;
      std::vector<size_t> _num_leafs;
      std::vector<size_t> _scratch;
      std::vector<size_t> _suffix_index;

     public:
      using const_iterator = typename Ukkonen::const_iterator;

      explicit GreedyReduceHelper(Ukkonen const& u);

      GreedyReduceHelper()                                     = delete;
      GreedyReduceHelper(GreedyReduceHelper const&)            = delete;
      GreedyReduceHelper(GreedyReduceHelper&&)                 = delete;
      GreedyReduceHelper& operator=(GreedyReduceHelper const&) = delete;
      GreedyReduceHelper& operator=(GreedyReduceHelper&&)      = delete;
      ~GreedyReduceHelper();

      void pre_order(Ukkonen const& u, size_t v);
      void post_order(Ukkonen const& u, size_t v);
      std::pair<const_iterator, const_iterator> yield(Ukkonen const& u);
    };
  }  // namespace detail

  namespace presentation {
    template <typename Word>
    void
    add_commutator_rule(Presentation<Word>& p,
                        Word const&         x,
                        Word const&         y,
                        Word const&         alphabet,
                        Word const&         inverses,
                        typename Presentation<Word>::native_letter_type id) {
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::begin(alphabet),
                                                      std::end(alphabet));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::begin(inverses),
                                                      std::end(inverses));
      detail::throw_if_duplicates(
          alphabet.begin(), alphabet.end(), "letter in alphabet");
      detail::throw_if_bad_inverses(alphabet, inverses);

      Alphabet<Word> lphbt(alphabet);
      detail::throw_if_bad_args_for_add_commutator(p, lphbt, x, y, id);

      add_commutator_rule_no_checks(p, x, y, alphabet, inverses, id);
    }

    template <typename Word>
    void
    add_commutator_rule(Presentation<Word>& p,
                        Word const&         x,
                        Word const&         y,
                        Word const&         inverses,
                        typename Presentation<Word>::native_letter_type id) {
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::begin(inverses),
                                                      std::end(inverses));
      throw_if_bad_inverses(p, inverses);

      detail::throw_if_bad_args_for_add_commutator(
          p, p.alphabet_v4(), x, y, id);

      add_commutator_rule_no_checks(p, x, y, inverses, id);
    }

    template <typename Word>
    void
    add_commutator_rule(Presentation<Word>&                             p,
                        Word const&                                     x,
                        Word const&                                     y,
                        typename Presentation<Word>::native_letter_type id) {
      detail::throw_if_bad_args_for_add_commutator(
          p, p.alphabet_v4(), x, y, id);

      auto [alphabet, inverses] = try_detect_group_inverses(p);
      Alphabet<Word> lphbt(alphabet);
      lphbt.throw_if_letter_not_in_alphabet(x.cbegin(), x.cend());
      lphbt.throw_if_letter_not_in_alphabet(y.cbegin(), y.cend());

      add_commutator_rule_no_checks(p, x, y, alphabet, inverses, id);
    }

    template <typename Word>
    void add_commutator_rule_no_checks(
        Presentation<Word>&                             p,
        Word const&                                     x,
        Word const&                                     y,
        Word const&                                     alphabet,
        Word const&                                     inverses,
        typename Presentation<Word>::native_letter_type id) {
      Word lhs = commutator_no_checks(x, y, alphabet, inverses);
      Word rhs = (id == UNDEFINED ? Word({}) : Word({id}));
      add_rule_no_checks(p, lhs, rhs);
    }

    template <typename Word>
    void add_commutator_rule_no_checks(
        Presentation<Word>&                             p,
        Word const&                                     x,
        Word const&                                     y,
        typename Presentation<Word>::native_letter_type id) {
      auto [alphabet, inverses] = try_detect_group_inverses(p);
      add_commutator_rule_no_checks(p, x, y, alphabet, inverses, id);
    }

    template <typename Word>
    void add_commutes_rules(Presentation<Word>& p,
                            Word const&         letters1,
                            Word const&         letters2) {
      p.throw_if_empty_word_not_allowed(std::cbegin(letters1),
                                        std::cend(letters1));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::cbegin(letters1),
                                                      std::cend(letters1));
      p.throw_if_empty_word_not_allowed(std::cbegin(letters2),
                                        std::cend(letters2));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::cbegin(letters2),
                                                      std::cend(letters2));
      add_commutes_rules_no_checks(p, letters1, letters2);
    }

    template <typename Word>
    void add_commutes_rules(Presentation<Word>& p, Word const& letters) {
      p.throw_if_empty_word_not_allowed(std::cbegin(letters),
                                        std::cend(letters));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::cbegin(letters),
                                                      std::cend(letters));
      add_commutes_rules_no_checks(p, letters);
    }

    template <typename Word>
    void add_commutes_rules(Presentation<Word>&      p,
                            Word const&              letters,
                            std::vector<Word> const& words) {
      p.throw_if_empty_word_not_allowed(std::cbegin(letters),
                                        std::cend(letters));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::cbegin(letters),
                                                      std::cend(letters));
      for (Word const& word : words) {
        p.throw_if_empty_word_not_allowed(std::cbegin(word), std::cend(word));
        p.alphabet_v4().throw_if_letter_not_in_alphabet(std::cbegin(word),
                                                        std::cend(word));
      }
      add_commutes_rules_no_checks(p, letters, words);
    }

    template <typename Word>
    void add_commutes_rules_no_checks(Presentation<Word>& p,
                                      Word const&         letters1,
                                      Word const&         letters2) {
      using words::operator+;
      using Letter = typename Word::value_type;
      using Pair   = std::pair<Letter, Letter>;

      size_t      m = letters1.size(), n = letters2.size();
      Word const *shorter = &letters1, *longer = &letters2;
      if (m > n) {
        std::swap(shorter, longer);
        std::swap(m, n);
      }
      // Use an independent copy here in case letters or words belongs to p
      // (as a rule or the alphabet).
      Presentation<Word>                   q;
      std::unordered_set<Pair, Hash<Pair>> seen;

      for (auto a : *shorter) {
        for (auto b : *longer) {
          if (a != b && seen.emplace(std::min(a, b), std::max(a, b)).second) {
            add_rule_no_checks(q, Word{a, b}, Word{b, a});
          }
        }
      }
      add_rules_no_checks(p, q);
    }

    template <typename Word>
    void add_commutes_rules_no_checks(Presentation<Word>&      p,
                                      Word const&              letters,
                                      std::vector<Word> const& words) {
      using words::operator+;
      // Use an independent copy here in case letters or words belongs to p
      // (as a rule or the alphabet).
      Presentation<Word> q;
      for (auto a : letters) {
        Word u = {a};
        for (auto const& v : words) {
          if (u != v) {
            add_rule_no_checks(q, u + v, v + u);
          }
        }
      }
      add_rules_no_checks(p, q);
    }

    template <typename Word>
    void add_cyclic_conjugates(Presentation<Word>& p, Word const& relator) {
      if (relator.empty()) {
        LIBSEMIGROUPS_EXCEPTION(
            "the 2nd argument <relator> (a Word const reference) must not be "
            "empty, the empty relator would only add the trivial rule ε = ε");
      }
      p.alphabet_v4().throw_if_letter_not_in_alphabet(relator.begin(),
                                                      relator.end());
      if (!p.contains_empty_word()) {
        LIBSEMIGROUPS_EXCEPTION("this function requires the presentation to "
                                "contain the empty word, did you mean to "
                                "call contains_empty_word(true) first?");
      }
      add_cyclic_conjugates_no_checks(p, relator);
    }

    template <typename Word>
    void add_cyclic_conjugates_no_checks(Presentation<Word>& p,
                                         Word const&         relator) {
      for (size_t i = 0; i <= relator.size(); ++i) {
        Word copy(relator);
        std::rotate(copy.begin(), copy.begin() + i, copy.end());
        add_rule_no_checks(p, copy, Word());
      }
    }

    template <typename Word>
    void add_idempotent_rules(Presentation<Word>& p, Word const& letters) {
      p.throw_if_empty_word_not_allowed(std::cbegin(letters),
                                        std::cend(letters));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::cbegin(letters),
                                                      std::cend(letters));
      add_idempotent_rules_no_checks(p, letters);
    }

    template <typename Word>
    void add_idempotent_rules_no_checks(Presentation<Word>& p,
                                        Word const&         letters) {
      for (auto x : letters) {
        add_rule_no_checks(p, Word({x, x}), Word({x}));
      }
    }

    template <typename Word>
    void add_identity_rules_no_checks(
        Presentation<Word>&                             p,
        typename Presentation<Word>::native_letter_type id) {
      if (!p.alphabet_v4().contains(id)) {
        p.rules.push_back({id, id});
        p.rules.push_back({id});
      }
      for (auto letter : p.alphabet_v4()) {
        p.rules.push_back({letter, id});
        p.rules.push_back({letter});
        if (letter != id) {
          p.rules.push_back({id, letter});
          p.rules.push_back({letter});
        }
      }
    }

    template <typename Word>
    void
    add_identity_rules(Presentation<Word>&                             p,
                       typename Presentation<Word>::native_letter_type id) {
      p.alphabet_v4().throw_if_letter_not_in_alphabet(id);
      add_identity_rules_no_checks(p, id);
    }

    template <typename Word>
    void add_inverse_rules_no_checks(
        Presentation<Word>&                             p,
        Word const&                                     vals,
        typename Presentation<Word>::native_letter_type id) {
      Word rhs = (id == UNDEFINED ? Word({}) : Word({id}));

      for (size_t i = 0; i < p.alphabet_v4().size(); ++i) {
        Word lhs = {p.alphabet_v4().letter_no_checks(i), vals[i]};
        if (p.alphabet_v4().letter_no_checks(i) != id) {
          add_rule_no_checks(p, lhs, rhs);
        }
      }
    }

    template <typename Word>
    void add_inverse_rules(Presentation<Word>&                             p,
                           Word const&                                     vals,
                           typename Presentation<Word>::native_letter_type id) {
      throw_if_bad_inverses(p, vals);
      if (id != UNDEFINED) {
        p.alphabet_v4().throw_if_letter_not_in_alphabet(id);
        auto const i = p.alphabet_v4().index_no_checks(id);
        if (vals[i] != id) {
          LIBSEMIGROUPS_EXCEPTION(
              "invalid inverses, the identity is {}, but {} ^ -1 = {}",
              detail::to_printable(id),
              detail::to_printable(id),
              detail::to_printable(vals[i]));
        }
      } else if (!p.contains_empty_word()) {
        // The identity will be the empty word
        LIBSEMIGROUPS_EXCEPTION(
            "when no identity element is specified the presentation must "
            "contain the empty word, did you mean to call "
            "contains_empty_word(true) first?");
      }
      add_inverse_rules_no_checks(p, vals, id);
    }

    template <typename Word>
    void add_involution_rules(Presentation<Word>& p, Word const& letters) {
      p.throw_if_empty_word_not_allowed(std::begin(letters), std::end(letters));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::begin(letters),
                                                      std::end(letters));
      if (!p.contains_empty_word()) {
        LIBSEMIGROUPS_EXCEPTION("this function requires the presentation to "
                                "contain the empty word, did you mean to "
                                "call contains_empty_word(true) first?");
      }
      add_involution_rules_no_checks(p, letters);
    }

    template <typename Word>
    void add_involution_rules_no_checks(Presentation<Word>& p,
                                        Word const&         letters) {
      for (auto x : letters) {
        add_rule_no_checks(p, Word({x, x}), Word({}));
      }
    }

    template <typename Word>
    void add_rules(Presentation<Word>& p, Presentation<Word> const& q) {
      if (&p == &q) {
        LIBSEMIGROUPS_EXCEPTION(
            "cannot add the rules of the presentation to itself, expected "
            "distinct presentations as arguments");
      }
      add_rules(p, q.rules.cbegin(), q.rules.cend());
    }

    template <typename Word>
    void add_zero_rules_no_checks(
        Presentation<Word>&                             p,
        typename Presentation<Word>::native_letter_type z) {
      if (!p.alphabet_v4().contains(z)) {
        p.rules.push_back({z, z});
        p.rules.push_back({z});
      }
      for (auto letter : p.alphabet_v4()) {
        p.rules.push_back({letter, z});
        p.rules.push_back({z});
        if (letter != z) {
          p.rules.push_back({z, letter});
          p.rules.push_back({z});
        }
      }
    }

    template <typename Word>
    void add_zero_rules(Presentation<Word>&                             p,
                        typename Presentation<Word>::native_letter_type z) {
      p.alphabet_v4().throw_if_letter_not_in_alphabet(z);
      add_zero_rules_no_checks(p, z);
    }

    template <typename Word, typename Compare>
    bool are_rules_sorted(Presentation<Word> const& p, Compare cmp) {
      using namespace rx;  // NOLINT(build/namespaces)
      detail::throw_if_odd_number_of_rules(p.rules.begin(), p.rules.end());
      auto const&  rules = p.rules;
      size_t const n     = rules.size() / 2;
      return is_sorted((seq<size_t>() | take(n)),
                       [&rules, &cmp](auto i, auto j) {
                         return cmp(chain(rules[2 * i], rules[2 * i + 1]),
                                    chain(rules[2 * j], rules[2 * j + 1]));
                       });
    }

    template <typename Word>
    void balance(Presentation<Word>& p,
                 Word const&         letters,
                 Word const&         inverses) {
      // validate(p); is checked by throw_if_bad_inverses
      throw_if_bad_inverses(p, letters, inverses);

      balance_no_checks(p, letters, inverses);
    }

    template <typename Word>
    void balance(Presentation<Word>& p, Word const& inverses) {
      // validate(p); is checked by throw_if_bad_inverses
      throw_if_bad_inverses(p, p.alphabet_v4().letters(), inverses);
      balance_no_checks(p, p.alphabet_v4().letters(), inverses);
    }

    template <typename Word>
    void balance(Presentation<Word>& p) {
      if (!p.contains_empty_word()) {
        validate(p);
        return;
      }
      // validate(p) is called by try_detect_inverses
      auto [letters, inverses] = try_detect_group_inverses(p);
      balance_no_checks(p, letters, inverses);
    }

    template <typename Word>
    void balance_no_checks(Presentation<Word>& p,
                           Word const&         letters,
                           Word const&         inverses) {
      // TODO(later) check args (including that p.contains_empty_word)
      // So that longer relations are on the lhs
      sort_each_rule(p);

      std::unordered_map<typename Word::value_type, size_t> map;

      for (auto [i, x] : rx::enumerate(letters)) {
        map.emplace(x, i);
      }

      for (auto it = p.rules.begin(); it != p.rules.end(); it += 2) {
        auto& l = *it;
        auto& r = *(it + 1);
        // Check that we aren't actually about to remove one of the inverse
        // relations itself
        if (l.size() == 2 && r.empty()) {
          auto mit = map.find(l.front());
          if (mit != map.cend() && l.back() == inverses[mit->second]) {
            continue;
          }
        }

        size_t const min = (l.size() + r.size()) % 2;
        while (l.size() - r.size() > min) {
          auto mit = map.find(l.back());
          if (mit != map.cend()) {
            r.insert(r.end(), inverses[mit->second]);
            l.erase(l.end() - 1);
          } else {
            break;
          }
        }
        while (l.size() - r.size() > min) {
          auto mit = map.find(l.front());
          if (mit != map.cend()) {
            r.insert(r.begin(), inverses[mit->second]);
            l.erase(l.begin());
          } else {
            break;
          }
        }
      }
    }

    template <typename Word>
    void change_alphabet(Presentation<Word>& p, Word&& new_alphabet) {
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
    void change_alphabet_no_checks(Presentation<Word>& p, Word&& new_alphabet) {
      if (p.alphabet_v4().letters() == new_alphabet) {
        return;
      }

      LIBSEMIGROUPS_ASSERT(new_alphabet.size() == p.alphabet_v4().size());

      Alphabet actual_new_alphabet(std::move(new_alphabet));

      for (auto& rule : p.rules) {
        std::for_each(
            rule.begin(), rule.end(), [&p, &actual_new_alphabet](auto& letter) {
              letter = actual_new_alphabet.letter_no_checks(
                  p.alphabet_v4().index_no_checks(letter));
            });
      }
      p.alphabet_no_checks(std::move(actual_new_alphabet));
    }

    template <typename Word>
    Word commutator(Word const& x,
                    Word const& y,
                    Word const& alphabet,
                    Word const& inverses) {
      detail::throw_if_duplicates(
          alphabet.begin(), alphabet.end(), "letter in alphabet");
      detail::throw_if_bad_inverses(alphabet, inverses);
      Alphabet<Word> lphbt(alphabet);
      lphbt.throw_if_letter_not_in_alphabet(x.cbegin(), x.cend());
      lphbt.throw_if_letter_not_in_alphabet(y.cbegin(), y.cend());

      return commutator_no_checks(x, y, alphabet, inverses);
    }

    template <typename Word>
    Word commutator(Presentation<Word> const& p,
                    Word const&               x,
                    Word const&               y,
                    Word const&               inverses) {
      throw_if_bad_inverses(p, inverses);
      p.throw_if_empty_word_not_allowed(std::cbegin(x), std::cend(x));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::cbegin(x),
                                                      std::cend(x));
      p.throw_if_empty_word_not_allowed(std::cbegin(y), std::cend(y));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::cbegin(y),
                                                      std::cend(y));

      return commutator_no_checks(p, x, y, inverses);
    }

    template <typename Word>
    Word commutator(Presentation<Word> const& p, Word const& x, Word const& y) {
      p.throw_if_empty_word_not_allowed(std::cbegin(x), std::cend(x));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::cbegin(x),
                                                      std::cend(x));
      p.throw_if_empty_word_not_allowed(std::cbegin(y), std::cend(y));
      p.alphabet_v4().throw_if_letter_not_in_alphabet(std::cbegin(y),
                                                      std::cend(y));

      auto [alphabet, inverses] = try_detect_group_inverses(p);
      Alphabet<Word> lphbt(alphabet);
      lphbt.throw_if_letter_not_in_alphabet(x.cbegin(), x.cend());
      lphbt.throw_if_letter_not_in_alphabet(y.cbegin(), y.cend());
      return commutator_no_checks(x, y, alphabet, inverses);
    }

    template <typename Word>
    Word commutator_no_checks(Word const& x,
                              Word const& y,
                              Word const& alphabet,
                              Word const& inverses) {
      Word commutator;
      for (Word const& word : {x, y}) {
        for (auto letter_it = std::cend(word);
             letter_it != std::cbegin(word);) {
          --letter_it;
          // Get position of letter in <alphabet>, and push the corresponding
          // inverse
          auto it = std::find(
              std::cbegin(alphabet), std::cend(alphabet), *letter_it);
          LIBSEMIGROUPS_ASSERT(it != std::cend(alphabet));
          commutator.push_back(inverses[std::distance(alphabet.cbegin(), it)]);
        }
      }
      commutator.insert(std::end(commutator), std::cbegin(x), std::cend(x));
      commutator.insert(std::end(commutator), std::cbegin(y), std::cend(y));
      return commutator;
    }

    template <typename Word>
    Word commutator_no_checks(Presentation<Word> const& p,
                              Word const&               x,
                              Word const&               y) {
      auto [alphabet, inverses] = try_detect_group_inverses(p);
      return commutator_no_checks(x, y, alphabet, inverses);
    }

    template <typename Word>
    bool contains_rule(Presentation<Word> const& p,
                       Word const&               lhs,
                       Word const&               rhs) {
      detail::throw_if_odd_number_of_rules(p.rules.begin(), p.rules.end());
      for (auto it = p.rules.cbegin(); it != p.rules.cend(); it += 2) {
        if ((*it == lhs && *(it + 1) == rhs)
            || (*it == rhs && *(it + 1) == lhs)) {
          return true;
        }
      }
      return false;
    }

    template <typename Word>
    [[nodiscard]] typename std::vector<Word>::iterator
    find_rule(Presentation<Word>& p, Word const& lhs, Word const& rhs) {
      validate(p);
      return find_rule_no_checks(p, lhs, rhs);
    }

    template <typename Word>
    typename std::vector<Word>::iterator
    find_rule_no_checks(Presentation<Word>& p,
                        Word const&         lhs,
                        Word const&         rhs) {
      for (auto it = p.rules.begin(); it != p.rules.end(); it += 2) {
        if (*it == lhs && *(it + 1) == rhs) {
          return it;
        }
      }
      return p.rules.end();
    }

    template <typename Word>
    void greedy_reduce_length(Presentation<Word>& p) {
      detail::greedy_reduce_length(p);
    }

    template <typename Word>
    void greedy_reduce_length_and_number_of_gens(Presentation<Word>& p) {
      detail::greedy_reduce_length_and_number_of_gens(p);
    }

    template <typename Word>
    [[nodiscard]] size_t index_rule(Presentation<Word> const& p,
                                    Word const&               lhs,
                                    Word const&               rhs) {
      validate(p);
      return index_rule_no_checks(p, lhs, rhs);
    }

    template <typename Word>
    size_t index_rule_no_checks(Presentation<Word> const& p,
                                Word const&               lhs,
                                Word const&               rhs) {
      auto it = find_rule_no_checks(p, lhs, rhs);
      if (it != p.rules.cend()) {
        return std::distance(p.rules.begin(), it);
      }
      return UNDEFINED;
    }

    template <typename Word>
    bool is_strongly_compressible(Presentation<Word> const& p) {
      if (p.rules.size() != 2) {
        return false;
      }
      auto const& u = p.rules[0];
      auto const& v = p.rules[1];
      return !(u.empty() || v.empty() || u.front() != v.front()
               || u.back() != v.back());
    }

    template <typename Iterator>
    size_t length(Iterator first, Iterator last) {
      auto op = [](size_t val, auto const& x) { return val + x.size(); };
      return std::accumulate(first, last, size_t(0), op);
    }

    template <typename Iterator>
    Iterator longest_rule(Iterator first, Iterator last) {
      detail::throw_if_odd_number_of_rules(first, last);

      auto   result = first;
      size_t max    = 0;
      for (auto it = first; it != last; it += 2) {
        size_t val = it->size() + (it + 1)->size();
        if (val > max) {
          max    = val;
          result = it;
        }
      }
      return result;
    }

    template <typename Iterator>
    typename Iterator::value_type::size_type
    longest_rule_length(Iterator first, Iterator last) {
      auto it = longest_rule(first, last);
      if (it != last) {
        return it->size() + (it + 1)->size();
      } else {
        return 0;
      }
    }

    template <typename Word>
    Word longest_subword_reducing_length(Presentation<Word>& p) {
      Ukkonen u;
      ukkonen::add_words(u, p.rules.cbegin(), p.rules.cend());
      detail::GreedyReduceHelper helper(u);
      // Get the best word [first, last) so that replacing every
      // non-overlapping occurrence of [first, last) in p.rules with a new
      // generator "x", and adding "x = [first, last)" as a relation reduces
      // the length of the presentation as much as possible.
      word_type::const_iterator first, last;
      std::tie(first, last) = ukkonen::dfs(u, helper);
      // It'd be more pleasing to return first and last here, but they point
      // at the word contained in the Ukkonen u, which is destroyed after we
      // exit this function.
      return Word(first, last);
    }

    template <typename Word>
    typename Presentation<Word>::native_letter_type
    make_semigroup(Presentation<Word>& p) {
      if (!p.contains_empty_word()) {
        return UNDEFINED;
      }

      p.alphabet_v4().throw_if_cannot_add_letters(1);

      auto e = alphabet::first_unused_letter(p.alphabet_v4());
      if (e == UNDEFINED) {
        auto occupied = p.alphabet_v4();
        occupied.add_letter_no_checks(e);
        // Throws if there are no more unused letters
        e = alphabet::first_unused_letter(occupied);
      }

      p.alphabet_v4().add_letter_no_checks(e);
      replace_word(p, {}, {e});
      add_identity_rules(p, e);
      p.contains_empty_word(false);
      return e;
    }

    template <typename Word>
    void normalize_alphabet_no_checks(Presentation<Word>& p) {
      detail::normalize_alphabet_no_checks(p);
    }

    template <typename Word>
    void normalize_alphabet(Presentation<Word>& p) {
      detail::normalize_alphabet(p);
    }

    // This appears to be non-deterministic (different results with
    // g++-11 than with clang++). This is reflected in the docs
    template <typename Word>
    void reduce_complements(Presentation<Word>& p) {
      // the first loop below depends on p.rules being of even length
      detail::throw_if_odd_number_of_rules(p.rules.begin(), p.rules.end());

      libsemigroups::detail::Duf<> duf;
      duf.resize(p.rules.size());
      std::unordered_map<Word, size_t, Hash<Word>, EqualTo<Word>> map;

      // Create equivalence relation of the equal relations
      for (size_t i = 0; i < p.rules.size(); ++i) {
        if (i % 2 == 0) {
          duf.unite(i, i + 1);
        }
        auto const&                      current_word = p.rules[i];
        typename decltype(map)::iterator it;
        bool                             inserted;
        std::tie(it, inserted) = map.emplace(current_word, i);
        if (!inserted) {
          duf.unite(it->second, i);
        }
      }

      // Class index -> index of min. length words in wrt + words
      std::unordered_map<size_t, Word> mins;

      // Find index of minimum length word in every class
      for (auto const& word : p.rules) {
        auto                              i = map.find(word)->second;
        auto                              j = duf.find(i);
        typename decltype(mins)::iterator it;
        bool                              inserted;
        std::tie(it, inserted) = mins.emplace(j, word);
        auto const& min_word   = it->second;
        if (!inserted && lenlex_cmp(word, min_word)) {
          it->second = word;
        }
      }

      p.rules.clear();
      for (auto it = map.cbegin(); it != map.cend(); ++it) {
        auto const& word     = it->first;
        auto const& index    = it->second;
        auto const& min_word = mins.find(duf.find(index))->second;
        if (!std::equal(word.cbegin(),
                        word.cend(),
                        min_word.cbegin(),
                        min_word.cend())) {
          add_rule(p, min_word, word);
        }
      }
    }

    template <typename Word>
    bool reduce_to_2_generators(Presentation<Word>& p, size_t index) {
      if (index > 1) {
        LIBSEMIGROUPS_EXCEPTION("the 2nd argument must be 0 or 1, found {}",
                                index);
      } else if (p.rules.size() != 2) {
        return false;
      }
      auto const& u = p.rules[0];
      auto const& v = p.rules[1];
      if (u.empty() || v.empty() || u.front() == v.front()) {
        return false;
      }

      std::vector<typename Presentation<Word>::native_letter_type>
          non_trivial_scc = {u.front(), v.front()};

      auto const other   = non_trivial_scc[(index + 1) % 2];
      bool       changed = false;
      for (auto const& x : p.alphabet_v4().letters()) {
        if (x != other && x != non_trivial_scc[index]) {
          changed = true;
          replace_subword(p, {x}, {non_trivial_scc[index]});
        }
      }
      if (!changed) {
        return false;
      }
      p.alphabet_from_rules();
      normalize_alphabet(p);
      return true;
    }

    template <typename Word>
    void remove_duplicate_rules(Presentation<Word>& p) {
      detail::throw_if_odd_number_of_rules(p.rules.begin(), p.rules.end());

      std::unordered_set<std::pair<Word, Word>, Hash<std::pair<Word, Word>>>
          relations_set;

      for (auto it = p.rules.begin(); it != p.rules.end(); it += 2) {
        if (lenlex_cmp(*it, *(it + 1))) {
          relations_set.emplace(*it, *(it + 1));
        } else {
          relations_set.emplace(*(it + 1), *it);
        }
      }
      p.rules.clear();
      for (auto const& rel : relations_set) {
        add_rule(p, rel.first, rel.second);
      }
    }

    template <typename Word>
    void remove_redundant_generators(Presentation<Word>& p) {
      using Letter = typename Presentation<Word>::native_letter_type;
      // We must validate "p" so that we can use remove_letter_no_checks below.
      // We could just use remove_letter instead, but then we'd have to worry
      // about the exception guarantee.
      validate(p);
      remove_trivial_rules(p);

      auto not_in = [](Letter a, Word const& w) {
        return std::none_of(w.begin(), w.end(), [a](auto b) { return a == b; });
      };

      for (size_t i = 0; i != p.rules.size(); i += 2) {
        auto lhs = p.rules[i];
        auto rhs = p.rules[i + 1];
        if (lhs.size() == 1 && not_in(lhs[0], rhs)) {
          if (rhs.size() == 1 && lhs[0] < rhs[0]) {
            std::swap(lhs, rhs);
          }
          replace_subword_no_checks(p, lhs, rhs);
          p.alphabet_v4().remove_letter_no_checks(lhs[0]);
        } else if (rhs.size() == 1 && not_in(rhs[0], lhs)) {
          replace_subword_no_checks(p, rhs, lhs);
          p.alphabet_v4().remove_letter_no_checks(rhs[0]);
        }
      }
      remove_trivial_rules(p);
    }

    template <typename Word>
    void remove_trivial_rules(Presentation<Word>& p) {
      detail::throw_if_odd_number_of_rules(p.rules.begin(), p.rules.end());

      size_t read  = 0;
      size_t write = 0;

      while (read + 1 < p.rules.size()) {
        if (p.rules[read] == p.rules[read + 1]) {
          read += 2;  // Remove both
        } else {
          if (write != read) {
            p.rules[write]     = std::move(p.rules[read]);
            p.rules[write + 1] = std::move(p.rules[read + 1]);
          }
          write += 2;
          read += 2;
        }
      }
      p.rules.resize(write);
    }

    template <typename Word, typename Iterator>
    void replace_subword_no_checks(Presentation<Word>& p,
                                   Iterator            first_existing,
                                   Iterator            last_existing,
                                   Iterator            first_replacement,
                                   Iterator            last_replacement) {
      size_t const M = std::distance(first_existing, last_existing);
      LIBSEMIGROUPS_ASSERT(M != 0);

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

    template <typename Word, typename Iterator>
    void replace_subword(Presentation<Word>& p,
                         Iterator            first_existing,
                         Iterator            last_existing,
                         Iterator            first_replacement,
                         Iterator            last_replacement) {
      detail::throw_if_empty(first_existing, last_existing);
      // TODO(later) check that the word we would obtain by making this
      // replacement can fit inside a Word, using Word::max_size().
      replace_subword_no_checks(p,
                                first_existing,
                                last_existing,
                                first_replacement,
                                last_replacement);
    }

    template <typename Word>
    void replace_subword_no_checks(Presentation<Word>& p,
                                   Word const&         existing,
                                   Word const&         replacement) {
      replace_subword_no_checks(p,
                                existing.cbegin(),
                                existing.cend(),
                                replacement.cbegin(),
                                replacement.cend());
    }

    template <typename Word>
    void replace_subword(Presentation<Word>& p,
                         Word const&         existing,
                         Word const&         replacement) {
      replace_subword(p,
                      existing.cbegin(),
                      existing.cend(),
                      replacement.cbegin(),
                      replacement.cend());
    }

    template <typename Word>
    void replace_word(Presentation<Word>& p,
                      Word const&         existing,
                      Word const&         replacement) {
      auto rplc_wrd = [&existing, &replacement](Word& word) {
        if (word == existing) {
          word = replacement;
        }
      };
      std::for_each(p.rules.begin(), p.rules.end(), rplc_wrd);
    }

    template <typename Word, typename Iterator>
    typename Presentation<Word>::native_letter_type
    replace_word_with_new_generator_no_checks(Presentation<Word>& p,
                                              Iterator            first,
                                              Iterator            last) {
      // We take a copy here to avoid the situation where we pass in iterators
      // pointing at one of the rules, which then messes everything up below.
      // AND:
      // copy before add_letter, in case, first and last point into
      // p.alphabet_v4(), sigh
      Word copy(first, last);

      auto x = alphabet::add_letter_no_checks(p.alphabet_v4());
      LIBSEMIGROUPS_ASSERT(p.alphabet_v4().letters().back() == x);

      // Take iterators here so that the last 4 params of replace_subword have
      // the same type.
      auto x_first = p.alphabet_v4().letters().end() - 1;
      auto x_last  = x_first + 1;

      replace_subword_no_checks(p, copy.cbegin(), copy.cend(), x_first, x_last);
      p.rules.push_back(Word({x}));
      p.rules.push_back(std::move(copy));
      return x;
    }

    template <typename Word, typename Iterator>
    typename Presentation<Word>::native_letter_type
    replace_word_with_new_generator(Presentation<Word>& p,
                                    Iterator            first,
                                    Iterator            last) {
      detail::throw_if_empty(first, last);
      p.alphabet_v4().throw_if_cannot_add_letters(1);
      p.alphabet_v4().throw_if_letter_not_in_alphabet(first, last);
      return replace_word_with_new_generator_no_checks(p, first, last);
    }

    template <typename Iterator>
    Iterator shortest_rule(Iterator first, Iterator last) {
      detail::throw_if_odd_number_of_rules(first, last);

      auto   result = last;
      size_t min    = std::numeric_limits<size_t>::max();

      for (auto it = first; it != last; it += 2) {
        size_t val = it->size() + (it + 1)->size();
        if (val < min) {
          min    = val;
          result = it;
        }
      }
      return result;
    }

    template <typename Iterator>
    typename Iterator::value_type::size_type
    shortest_rule_length(Iterator first, Iterator last) {
      auto it = shortest_rule(first, last);
      if (it != last) {
        return it->size() + (it + 1)->size();
      } else {
        return 0;
      }
    }

    template <typename Word>
    bool sort_each_rule(Presentation<Word>& p) {
      return sort_each_rule(p, LenLexCmp());
    }

    template <typename Word, typename Compare>
    bool sort_each_rule(Presentation<Word>& p, Compare cmp) {
      bool result = false;
      detail::throw_if_odd_number_of_rules(p.rules.begin(), p.rules.end());
      // Sort each relation so that the lhs is greater than the rhs
      // according to func.
      for (auto it = p.rules.begin(); it < p.rules.end(); it += 2) {
        if (cmp(*it, *(it + 1))) {
          std::swap(*it, *(it + 1));
          result = true;
        }
      }
      return result;
    }

    template <typename Word, typename Compare>
    void sort_rules(Presentation<Word>& p, Compare cmp) {
      using rx::chain;
      using rx::seq;
      using rx::sort;
      using rx::take;
      using rx::to_vector;
      detail::throw_if_odd_number_of_rules(p.rules.begin(), p.rules.end());

      auto&        rules = p.rules;
      size_t const n     = rules.size() / 2;

      // Create a permutation of the even indexed entries in vec
      // TODO(2) be nice to not have to create perm here but I couldn't quite
      // figure out how to remove it.
      auto perm
          = (seq<size_t>() | take(n) | sort([&rules, &cmp](auto i, auto j) {
               return cmp(chain(rules[2 * i], rules[2 * i + 1]),
                          chain(rules[2 * j], rules[2 * j + 1]));
             })
             | to_vector());
      // Apply the permutation (adapted from
      // detail/stl.hpp:apply_permutation)
      for (size_t i = 0; i < n; ++i) {
        size_t current = i;
        while (i != perm[current]) {
          size_t next = perm[current];
          std::swap(p.rules[2 * current], p.rules[2 * next]);
          std::swap(p.rules[2 * current + 1], p.rules[2 * next + 1]);
          perm[current] = current;
          current       = next;
        }
        perm[current] = current;
      }
    }

    template <typename Word>
    bool strongly_compress(Presentation<Word>& p) {
      using Letter = typename Presentation<Word>::native_letter_type;

      if (!is_strongly_compressible(p)) {
        return false;
      }

      auto const orig_num_gens = p.alphabet_v4().size();
      // TODO(v4) make constexpr when Alphabet::max_size is constexpr
      auto const alphabet_max_size = p.alphabet_v4().max_size();

      auto const& u = p.rules[0];
      auto const& v = p.rules[1];

      size_t k = std::min(static_cast<size_t>(
                              detail::maximum_common_prefix(u, v).first
                              - u.cbegin()),
                          detail::maximum_common_suffix(u, v).size())
                 // TODO(v3): ensure maximum_common_prefix/suffix have
                 // same return type
                 + 1;

      std::unordered_map<Word, size_t, Hash<Word>, EqualTo<Word>> map;
      auto word_to_num = [&](auto first, auto last) {
        auto const& [word, num]
            = *map.try_emplace(Word(first, last), map.size()).first;
        if (num > std::numeric_limits<Letter>::max()) {
          LIBSEMIGROUPS_EXCEPTION(
              "exceeded the capacity of "
              "Presentation<Word>::native_letter_type, which is {}, convert "
              "your presentation using the \"to\" function with a wider "
              "letter "
              "type, and try again!",
              std::numeric_limits<Letter>::max());
        } else if (map.size() > alphabet_max_size) {
          auto const gens_added = map.size() - orig_num_gens;
          LIBSEMIGROUPS_EXCEPTION(
              "there are currently {} letters in the alphabet, strong "
              "compression would add at least {} new letter{} which would "
              "exceed the max_size() (== {}) of the alphabet",
              orig_num_gens,
              gens_added,
              gens_added == 1 ? "" : "s",
              alphabet_max_size);
        }
        return num;
      };

      auto compress_word = [&k, &word_to_num](Word const& word) {
        Word result;
        if (k > word.size()) {
          return result;
        }
        for (auto it = word.cbegin(); it <= word.cend() - k; ++it) {
          result.push_back(word_to_num(it, it + k));
        }
        return result;
      };

      // Create these rules first in case the exception above throws, for
      // strong exception guarantee
      std::vector<Word> new_rules
          = {compress_word(p.rules[0]), compress_word(p.rules[1])};
      p.rules = std::move(new_rules);

      p.alphabet_from_rules();
      normalize_alphabet(p);
      return true;
    }

    template <typename Word>
    void throw_if_bad_inverses(Presentation<Word> const& p,
                               Word const&               letters,
                               Word const&               inverses) {
      validate(p);

      if (&letters != &p.alphabet_v4().letters()
          && letters != p.alphabet_v4().letters()) {
        p.throw_if_empty_word_not_allowed(letters.begin(), letters.end());
        p.alphabet_v4().throw_if_letter_not_in_alphabet(letters.begin(),
                                                        letters.end());
        Alphabet subset(letters);
        subset.throw_if_letter_not_in_alphabet(inverses.begin(),
                                               inverses.end());

      } else {
        p.alphabet_v4().throw_if_letter_not_in_alphabet(inverses.begin(),
                                                        inverses.end());
      }
      detail::throw_if_bad_inverses(letters, inverses);
    }

    template <typename Word>
    void throw_if_bad_inverses(Presentation<Word> const& p,
                               Word const&               inverses) {
      throw_if_bad_inverses(p, p.alphabet_v4().letters(), inverses);
    }

    template <typename Word>
    std::string to_report_string(Presentation<Word> const& p) {
      using detail::group_digits;
      return fmt::format("|A| = {}, |R| = {}, "
                         "|u| + |v| \u2208 [{}, {}], \u2211(|u| + |v|) = {}\n",
                         group_digits(p.alphabet_v4().size()),
                         group_digits(p.rules.size() / 2),
                         group_digits(shortest_rule_length(p)),
                         group_digits(longest_rule_length(p)),
                         group_digits(length(p)));
    }

    template <typename Word>
    void try_detect_group_inverses(Presentation<Word> const& p,
                                   Word&                     letters,
                                   Word&                     inverses) {
      validate(p);
      using value_type = typename Word::value_type;
      // values in this map are pairs <p> such that <p.first> is a found
      // inverse for the key, and <p.second> is the index of the rule showing
      // this.
      std::unordered_map<value_type, std::pair<value_type, size_t>> map;

      for (size_t pos = 0; pos != p.rules.size(); pos += 2) {
        // We use pointers here so that they can be swapped without changing
        // <p>
        Word const* lhs = &p.rules[pos];
        Word const* rhs = &p.rules[pos + 1];
        if (lhs->empty() && rhs->size() == 2) {
          std::swap(lhs, rhs);
        }
        if (lhs->size() == 2 && rhs->empty()) {
          auto letter = (*lhs)[0], inverse = (*lhs)[1];
          auto [it, inserted] = map.emplace(letter, std::pair{inverse, pos});

          if (!inserted && it->second.first != inverse) {
            value_type alt_inverse = it->second.first;
            size_t     alt_pos     = it->second.second;
            LIBSEMIGROUPS_EXCEPTION(
                "the rules {} = {} (rule {}) and {} = {} (rule {}) yield "
                "the conflicting values {} != {} for the inverse of {}, "
                "please use the 2- or 3-argument version of this function "
                "to explicitly specify the inverses",
                detail::to_printable(*lhs),
                detail::to_printable(*rhs),
                pos / 2,
                detail::to_printable(p.rules[alt_pos]),
                detail::to_printable(p.rules[alt_pos + 1]),
                alt_pos / 2,
                detail::to_printable(inverse),
                detail::to_printable(alt_inverse),
                detail::to_printable(letter));
          }
        }
      }
      for (auto const& [key, val] : map) {
        auto it = map.find(val.first);
        if (it != map.end() && it->second.first == key) {
          letters.push_back(key);
          inverses.push_back(val.first);
        }
      }
    }

    template <typename Word>
    std::pair<Word, Word>
    try_detect_group_inverses(Presentation<Word> const& p) {
      Word letters;
      Word inverses;
      try_detect_group_inverses(p, letters, inverses);
      return {letters, inverses};
    }
  }  // namespace presentation

  ////////////////////////////////////////////////////////////////////////
  // Helpers in the global libsemigroups namespace
  ////////////////////////////////////////////////////////////////////////

  template <typename Word>
  std::string to_human_readable_repr(Presentation<Word> const& p) {
    using detail::group_digits;
    size_t alphabet_size = p.alphabet_v4().size();
    size_t n_rules       = p.rules.size() / 2;
    return fmt::format(
        "<{} presentation with {} letter{}, {} rule{}, and length {}>",
        (p.contains_empty_word() ? "monoid" : "semigroup"),
        group_digits(alphabet_size),
        (alphabet_size == 1 ? "" : "s"),
        group_digits(n_rules),
        (n_rules == 1 ? "" : "s"),
        group_digits(presentation::length(p)));
  }

  namespace v4 {
    ////////////////////////////////////////////////////////////////////////
    // Presentation + function -> Presentation
    ////////////////////////////////////////////////////////////////////////

    template <typename Result, typename Word, typename Func>
    auto to(Presentation<Word> const& p, Func&& f) -> std::enable_if_t<
        std::is_same_v<Presentation<typename Result::native_word_type>, Result>,
        Result> {
      using WordOutput = typename Result::native_word_type;

      static_assert(
          std::is_invocable_v<std::decay_t<Func>,
                              typename Presentation<Word>::native_letter_type>);

      // Must call validate(p) otherwise f(val) may segfault if val is not in
      // the alphabet
      validate(p);
      // TODO(v4) move this further done, and use Result::max_size()
      Result result;

      if (p.alphabet_v4().size() > result.alphabet_v4().max_size()) {
        LIBSEMIGROUPS_EXCEPTION("the size of the alphabet of the argument is "
                                "too large for the Result type, expected a "
                                "value in the range [0, {}), but found {}",
                                result.alphabet_v4().max_size(),
                                p.alphabet_v4().size());
      }

      detail::throw_if_any_rule_too_big<WordOutput>(p);

      WordOutput new_alphabet;
      new_alphabet.resize(p.alphabet_v4().size());
      std::transform(p.alphabet_v4().letters().cbegin(),
                     p.alphabet_v4().letters().cend(),
                     new_alphabet.begin(),
                     f);
      result.alphabet_v4().init(std::move(new_alphabet));
      result.contains_empty_word(p.contains_empty_word());

      WordOutput rel;
      for (auto it = p.rules.cbegin(); it != p.rules.cend(); ++it) {
        rel.resize(it->size());
        std::transform(it->cbegin(), it->cend(), rel.begin(), f);
        result.rules.push_back(std::move(rel));
        rel.clear();
      }
      return result;
    }

    ////////////////////////////////////////////////////////////////////////
    // Presentation -> Presentation
    ////////////////////////////////////////////////////////////////////////

    template <typename Result, typename Word>
    auto to(Presentation<Word> const& p) -> std::enable_if_t<
        std::is_same_v<Presentation<typename Result::native_word_type>, Result>
            && !std::is_same_v<typename Result::native_word_type, Word>,
        Result> {
      using WordOutput = typename Result::native_word_type;
      return v4::to<Result>(p, [&p](auto val) {
        return words::human_readable_letter<WordOutput>(
            p.alphabet_v4().index(val));
      });
    }

  }  // namespace v4

}  // namespace libsemigroups
