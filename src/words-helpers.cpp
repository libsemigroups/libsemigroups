//
// libsemigroups - C++ library for semigroups and monoids
// Copyright (C) 2019-2026 James Mitchell + Joseph Edwards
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

// This file contains the implementations of the functionality declared in
// words-helpers.hpp

#include "libsemigroups/words-helpers.hpp"

#include <cctype>         // for isalpha, isdigit, isspace
#include <cmath>          // for pow, log2
#include <cstring>        // for strlen
#include <numeric>        // for iota
#include <random>         // for std::mt19937
#include <stack>          // for stack
#include <unordered_map>  // for unordered_map, operator==
#include <utility>        // for move
#include <vector>         // for vector

#include "libsemigroups/config.hpp"        // for LIBSEMIGROUPS_DEBUG
#include "libsemigroups/presentation.hpp"  // for index

#include "libsemigroups/detail/formatters.hpp"  // for magic_enum formatting

namespace libsemigroups {
  namespace {
    uint64_t geometric_progression(size_t n, size_t a, size_t r) {
      LIBSEMIGROUPS_ASSERT(r != 1);  // to avoid division by 0
      return a * ((1 - std::pow(r, n)) / (1 - static_cast<float>(r)));
    }

    bool is_op(const char val) {
      return std::string_view{",*^"}.find(val) != std::string_view::npos;
    }

    // Check op1 < op2 with respect to the order , < * < ^
    bool compare_ops(const char op1, const char op2) {
      LIBSEMIGROUPS_ASSERT(is_op(op1));
      LIBSEMIGROUPS_ASSERT(is_op(op2));
      std::string_view ops{",*^"};
      return ops.find(op1) < ops.find(op2);
    }

    // The next function implements the Shunting Yard Algorithm to convert
    // the expression in input to reverse Polish notation, as described
    // here: https://en.wikipedia.org/wiki/Shunting_yard_algorithm
    std::string shunting_yard(char const* input, size_t len) {
      std::string input_copy;
      if (len == 0) {
        return input_copy;
      }

      for (size_t i = 0; i < len - 1; ++i) {
        if (input[i] == '*') {
          LIBSEMIGROUPS_EXCEPTION(
              "Illegal character \'*\' in position {} of \"{}\"", i, input);
        }
        input_copy += input[i];
        // Add a <*> after input[i] if input[i] is:
        //  - a digit or letter followed by a letter or an open bracket; or
        //  - a close bracket followed by a letter
        if (((std::isdigit(input[i]) || std::isalpha(input[i]))
             && (std::isalpha(input[i + 1]) || input[i + 1] == '('))

            || (input[i] == ')' && std::isalpha(input[i + 1]))) {
          input_copy += "*";
        }
      }
      input_copy += input[len - 1];

      std::string      output;
      std::stack<char> ops;

      for (size_t i = 0; i < input_copy.size(); ++i) {
        if (std::isalpha(input_copy[i]) || (std::isdigit(input_copy[i]))) {
          output += input_copy[i];
        } else if (input_copy[i] == '(') {
          ops.push(input_copy[i]);
        } else if (is_op(input_copy[i])) {
          while (!ops.empty() && ops.top() != '('
                 && compare_ops(input_copy[i], ops.top())) {
            output += ops.top();
            ops.pop();
          }
          ops.push(input_copy[i]);
        } else if (input_copy[i] == ')') {
          if (ops.empty()) {
            LIBSEMIGROUPS_EXCEPTION(
                "Unmatched closing \')\' in position {} of \"{}\"",
                i - std::count(input_copy.begin(), input_copy.end(), '*'),
                input);
          }
          while (!ops.empty() && ops.top() != '(') {
            output += ops.top();
            ops.pop();
          }
          if (ops.empty()) {
            LIBSEMIGROUPS_EXCEPTION(
                "Unmatched closing \')\' in position {} of \"{}\"",
                i - std::count(input_copy.begin(), input_copy.end(), '*'),
                input);
          }
          ops.pop();  // pop the '(' from the stack and discard
        } else if (input_copy[i] != ' ') {
          LIBSEMIGROUPS_EXCEPTION(
              "Illegal character \'{}\' in position {} of \"{}\"",
              input_copy[i],
              i - std::count(input_copy.begin(), input_copy.end(), '*'),
              input);
        }
      }
      while (!ops.empty()) {
        if (ops.top() == '(' || ops.top() == ')') {
          LIBSEMIGROUPS_EXCEPTION("Unmatched opening \'(\' in {}", input);
        }
        output += ops.top();
        ops.pop();
      }
      return output;
    }

    bool try_pop_two(std::stack<std::string>&             stck,
                     std::pair<std::string, std::string>& pr) {
      if (stck.size() < 2) {
        return false;
      }
      pr.first = std::move(stck.top());
      stck.pop();
      pr.second = std::move(stck.top());
      stck.pop();
      return true;
    }

    std::string get_unique_letters(std::string const& x) {
      std::unordered_set<char> seen(x.begin(), x.end());
      return std::string(seen.begin(), seen.end());
    }

    std::string swap_case(std::string s) {
      std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
        if (std::isupper(c)) {
          return std::tolower(c);
        }
        return std::toupper(c);
      });
      return s;
    }

    std::string evaluate_rpn(std::string const& rpn, std::string const& orig) {
      using namespace words;  // NOLINT(build/namespaces)
      std::stack<std::string>             stck;
      bool                                in_digits = false;
      std::pair<std::string, std::string> pr;

      for (auto const& term : rpn) {
        if (term == '^') {
          in_digits = false;
          if (try_pop_two(stck, pr)) {
            auto it = std::find_if_not(
                pr.first.begin(), pr.first.end(), [](auto const& c) {
                  return std::isdigit(c);
                });
            if (it != pr.first.end()) {
              LIBSEMIGROUPS_EXCEPTION(
                  "Incorrect arguments for operator \'^\', expected only "
                  "digits, found \"^{}\"  in \"{}\"",
                  *it,
                  orig);
            }
            stck.push(pow(pr.second, std::stol(pr.first)));
          } else {
            LIBSEMIGROUPS_EXCEPTION(
                "Missing argument(s) for operator \'^\', "
                "expected 2 arguments found {} in \"{}\"",
                stck.empty() ? "0" : fmt::format("\"{}\"", stck.top()),
                orig);
          }
        } else if (term == '*') {
          in_digits = false;
          if (try_pop_two(stck, pr)) {
            stck.push(pr.second + pr.first);
          } else {
            LIBSEMIGROUPS_EXCEPTION(
                "Missing argument(s) for operator \'*\', "
                "expected 2 arguments found {} in \"{}\"",
                stck.empty() ? "0" : fmt::format("\"{}\"", stck.top()),
                orig);
          }
        } else if (term == ',') {
          in_digits = false;
          if (try_pop_two(stck, pr)) {
            for (std::string word : {pr.first, pr.second}) {
              auto it = std::find_if_not(
                  word.begin(), word.end(), [](auto const& c) {
                    return std::isalpha(c);
                  });
              if (it != word.end()) {
                LIBSEMIGROUPS_EXCEPTION(
                    "Incorrect arguments for operator \',\', expected only "
                    "letters, found \"^{}\"  in \"{}\"",
                    *it,
                    orig);
              }
            }
            std::string alphabet = get_unique_letters(pr.second + pr.first);
            stck.push(presentation::commutator_no_checks(
                pr.second, pr.first, alphabet, swap_case(alphabet)));
          } else {
            LIBSEMIGROUPS_EXCEPTION(
                "Missing argument(s) for operator \',\', "
                "expected 2 arguments found {} in \"{}\"",
                stck.empty() ? "0" : fmt::format("\"{}\"", stck.top()),
                orig);
          }
        } else if (std::isdigit(term)) {
          if (in_digits) {
            LIBSEMIGROUPS_ASSERT(!stck.empty());
            stck.top() += term;
          } else {
            in_digits = true;
            stck.emplace(&term, 1);
          }
        } else {
          in_digits = false;
          stck.emplace(&term, 1);
        }
      }
      std::string result;
      while (!stck.empty()) {
        result = stck.top() + result;
        stck.pop();
      }
      return result;
    }

    ////////////////////////////////////////////////////////////////////////
    // Suffix Array and Bidirectional Suffix Array Classes
    ////////////////////////////////////////////////////////////////////////

    // The suffix array models the lexicographically ordered leaves of a suffix
    // tree as a 1D array. We expose the greater tree structure in derivation of
    // the "height" array, which captures the depth of the lowest common
    // ancestor of adjacent leaves. With range minimum querying (RMQ), "height"
    // allows us to evaluate the longest common prefix (LCP) of arbitrary
    // suffixes within the string.
    //
    // Suffix array construction follows from Nong, Zhang, Chan: "Linear Suﬃx
    // Array Construction by Almost Pure Induced-Sorting" Height array
    // construction and LCP follows from Kasai et al.: "Linear-Time
    // Longest-Common-Prefix Computation in Suﬃx Arrays and Its Applications"
    class SuffixArray {
     public:
      explicit SuffixArray(std::string const& w);

      std::vector<int> const& get_sa() const {
        return sa_;
      }
      std::vector<int> const& get_isa() const {
        return isa_;
      }
      int size() const {
        return static_cast<int>(sa_.size());
      }

      int lcp(int x, int z) const;  // longest common prefix

     private:
      std::vector<int> sa_;   // suffix array
      std::vector<int> isa_;  // inverse suffix array
      std::vector<int> sparse_table_;

      void             build_sa(std::vector<int> const& mapped, int k);
      void             build_isa();
      std::vector<int> build_height(std::vector<int> const& mapped);

      void build_sparse_table(std::vector<int> const& height);  // O(nlogn)
      int  rmq(int l, int r) const;  // O(1) range minimum query
    };

    // Made specifically to encapsulate LCS, which utilises reverse suffix array
    // structures. LCP + LCS finds matching substring extensions, applied here
    // as left and right periodic extensions.
    class BidirectionalSuffixArray {
     public:
      explicit BidirectionalSuffixArray(std::string const& w)
          : fwd_(w), rev_(std::string(w.rbegin(), w.rend())) {}

      int lcp(int x, int z) const {
        return fwd_.lcp(x, z);
      }  // longest common prefix

      int lcs(int x, int z) const {  // longest common suffix
        int const n = (fwd_.size());
        return rev_.lcp(n - 1 - x, n - 1 - z);
      }

      SuffixArray const& get_fwd() const {
        return fwd_;
      }
      SuffixArray const& get_rev() const {
        return rev_;
      }

     private:
      SuffixArray fwd_;  // suffix array structures on forward string
      SuffixArray rev_;  // suffix array structures on reverse string
    };

    // SA-IS construction
    void sa_is(std::vector<int> const& mapped, std::vector<int>& sa, int k) {
      int const         n      = static_cast<int>(mapped.size());
      constexpr bool    S_TYPE = false;
      constexpr bool    L_TYPE = true;
      std::vector<bool> t(n, S_TYPE);  // S_TYPE/L_TYPE labeled array
      std::vector<int>  lms;           // lms characters
      std::vector<int>  b(k + 1, 0);   // buckets

      // lambda for bucket boundaries for each unique character in string
      // returns indices into "sa" for bucket left to right pointer (L-type,
      // tail=false)
      //                                  and right to left pointer (LMS/S-type,
      //                                  tail=true)
      auto get_bound = [&](bool tail) {
        std::fill(b.begin(), b.end(), 0);
        for (int i = 0; i < n; i++) {
          b[mapped[i]]++;
        }
        for (int i = 0, sum = 0; i <= k; i++) {
          sum += b[i];
          b[i] = tail ? sum : sum - b[i];
        }
      };

      // lambda applying induced sort
      auto induced_sort = [&]() {
        // l-type, insert at head
        get_bound(false);
        for (int i = 0; i < n; i++) {
          int prev = sa[i] - 1;
          if (prev >= 0 && t[prev] == 1) {
            sa[b[mapped[prev]]++] = prev;
          }
        }
        // s-type, insert at tail
        get_bound(true);
        for (int i = n - 1; i >= 0; i--) {
          int prev = sa[i] - 1;
          if (prev >= 0 && t[prev] == 0) {
            sa[--b[mapped[prev]]] = prev;
          }
        }
      };

      // classify characters and find LMS characters
      t[n - 1] = S_TYPE;  // sentinel is immediately S_TYPE
      for (int i = n - 2; i >= 0; i--) {
        if (mapped[i] < mapped[i + 1])
          t[i] = S_TYPE;
        else if (mapped[i] > mapped[i + 1])
          t[i] = L_TYPE;
        else
          t[i] = t[i + 1];
      }

      for (int i = 1; i < n; i++) {
        if (t[i] == S_TYPE && t[i - 1] == L_TYPE)
          lms.push_back(i);
      }

      // first pass: add LMS to end of buckets
      std::fill(sa.begin(), sa.end(), -1);
      get_bound(true);
      for (int i = 0; i < static_cast<int>(lms.size()); i++) {
        int lms_i              = lms[i];
        sa[--b[mapped[lms_i]]] = lms_i;
      }
      induced_sort();

      // assign lexicographical ranks to LMS substrings to produce a reduced
      // array
      int              rank = 0;
      std::vector<int> ranked(n, -1);  // sparse ranking look-up array
      std::vector<int> reduced;
      int              prev = -1;
      for (int i = 0; i < n; i++) {
        int curr = sa[i];

        if (curr > 0 && t[curr] == S_TYPE && t[curr - 1] == L_TYPE) {
          if (prev == -1) {
            ranked[curr] = 0;
          } else {
            int step = 0;
            while (true) {
              if (mapped[curr + step] != mapped[prev + step]
                  || t[curr + step] != t[prev + step]) {
                rank++;
                break;
              }
              bool curr_lms = step > 0 && t[curr + step] == S_TYPE
                              && t[curr + step - 1] == L_TYPE;
              bool prev_lms = step > 0 && t[prev + step] == S_TYPE
                              && t[prev + step - 1] == L_TYPE;
              if (curr_lms && prev_lms)
                break;
              if (curr_lms || prev_lms) {
                rank++;
                break;
              }
              step++;
            }
          }
          ranked[curr] = rank;
          prev         = curr;
        }
      }
      for (int i = 0; i < static_cast<int>(lms.size()); i++) {
        reduced.push_back(ranked[lms[i]]);
      }
      // recursive call with reduced array
      std::vector<int> r_sa(reduced.size(), 0);
      // base case: all reduced characters are unique, map to r_sa
      if (rank + 1 == static_cast<int>(reduced.size())) {
        for (int i = 0; i < static_cast<int>(reduced.size()); i++) {
          r_sa[reduced[i]] = i;
        }
      } else {
        sa_is(reduced, r_sa, rank + 1);
      }

      // substitute into final sa array
      std::fill(sa.begin(), sa.end(), -1);
      get_bound(true);
      for (int i = static_cast<int>(r_sa.size() - 1); i >= 0; i--) {
        int lms_i              = lms[r_sa[i]];
        sa[--b[mapped[lms_i]]] = lms_i;
      }
      induced_sort();
    }

    SuffixArray::SuffixArray(std::string const& w)
        : sa_(w.empty() ? 0 : w.size() + 1) {
      if (w.empty())
        return;

      int const        n = static_cast<int>(w.size());
      std::vector<int> mapped(n + 1);
      for (int i = 0; i < n; ++i) {
        mapped[i] = static_cast<unsigned char>(w[i]) + 1;
      }
      mapped[n] = 0;  // sentinel

      build_sa(mapped, 257);
      build_isa();
      std::vector<int> height = build_height(mapped);
      build_sparse_table(height);
    }

    void SuffixArray::build_sa(std::vector<int> const& mapped, int k) {
      sa_is(mapped, sa_, k);
      sa_.erase(sa_.begin());  // drop sentinel
    }

    void SuffixArray::build_isa() {
      int const n = size();
      isa_.resize(n);
      for (int i = 0; i < n; i++) {
        isa_[sa_[i]] = i;
      }
    }

    // stores length of longest common prefix between ADJACENT suffixes in
    // sorted suffix array
    std::vector<int> SuffixArray::build_height(std::vector<int> const& mapped) {
      int const        n = size();
      std::vector<int> height(n, 0);

      int h = 0;
      // iterate in order of appearance in original string
      for (int i = 0; i < n; i++) {
        if (isa_[i] > 0) {
          int k = sa_[isa_[i] - 1];  // look at the left adjacent leaf
          while ((i + h) < n && (k + h) < n && mapped[i + h] == mapped[k + h]) {
            h++;
          }
          height[isa_[i]] = h;
          if (h > 0)
            h--;
        }
      }
      return height;
    }

    // O(nlogn) flat sparse table from height array
    // referencing: https://en.wikipedia.org/wiki/Range_minimum_query
    void SuffixArray::build_sparse_table(std::vector<int> const& height) {
      int const n = size();
      if (n == 0) {
        return;
      }

      int const levels = static_cast<int>(std::log2(n)) + 1;
      sparse_table_.resize(n * levels);

      // layer 0
      for (int i = 0; i < n; i++) {
        sparse_table_[i] = height[i];
      }

      for (int k = 1; k < levels; k++) {
        for (int j = 0; j + (1 << k) <= n; j++) {
          int l = sparse_table_[(k - 1) * n + j];
          int r
              = sparse_table_[(k - 1) * n + j
                              + (1
                                 << (k - 1))];  // jump forward 2^(k - 1) steps
          sparse_table_[k * n + j] = std::min(l, r);
        }
      }
    }

    // O(1) queries for minimum, assume l <= r
    int SuffixArray::rmq(int l, int r) const {
      assert(l <= r);

      int const n = size();
      int const k = static_cast<int>(std::log2(r - l + 1));
      return std::min(sparse_table_[k * n + l],
                      sparse_table_[k * n + r - (1 << k) + 1]);
    }

    // returns length of longest common prefix
    int SuffixArray::lcp(int x, int z) const {
      if (x == z) {
        return size() - x;
      }
      int rank_x = isa_[x];
      int rank_z = isa_[z];
      if (rank_x > rank_z) {
        std::swap(rank_x, rank_z);
      }
      return rmq(rank_x + 1, rank_z);
    }

    ////////////////////////////////////////////////////////////////////////
    // Lyndon Array & Maximal Runs
    ////////////////////////////////////////////////////////////////////////
    struct Run {
      int i;  // start index
      int j;  // end index
      int p;  // period
    };

    // Method and linearity guarantee from Bannai et al.: "The “Runs” Theorem".
    // Outputs lyndon array with longest lyndon word at each index (storing end
    // index j at i). Each maximal run contains a lyndon root, so this array is
    // the basis for the run-finding strategy.
    std::vector<int> build_lyndon_arr(std::string const& w,
                                      SuffixArray const& fwd,
                                      bool               rev) {
      int const                       n = static_cast<int>(w.size());
      std::vector<int>                ly_arr(n);
      std::stack<std::pair<int, int>> S;

      // Lambda helper for lexicographic order comparison of substrings.
      // True "rev" bool reverses the lexicographic order (z < ... < b < a).
      // We invoke lcp to reduce our problem to a single comparison of the first
      // different character.
      auto is_lex_smaller = [&](int i, int j, int i_v, int j_v) {
        int const len     = j - i + 1;
        int const len_v   = j_v - i_v + 1;
        int const lcp_len = fwd.lcp(i, i_v);

        if (i + lcp_len >= n || i_v + lcp_len >= n) {
          return len < len_v;
        }
        if (lcp_len < len && lcp_len < len_v) {
          if (rev) {
            return static_cast<unsigned char>(w[i + lcp_len])
                   > static_cast<unsigned char>(w[i_v + lcp_len]);
          }
          return static_cast<unsigned char>(w[i + lcp_len])
                 < static_cast<unsigned char>(
                     w[i_v + lcp_len]);  // compare first different character
        }
        return len < len_v;  // shorter string is lexicographically smaller
      };

      // iterate through the string backwards
      // check for right-mergeability with already computed longest lyndon words
      for (int i = n - 1; i >= 0; i--) {
        int j = i;
        while (!S.empty()) {
          int i_v = S.top().first;
          int j_v = S.top().second;
          if (!is_lex_smaller(i, j, i_v, j_v))
            break;  // fails merge
          j = j_v;  // merge string uv using previously established lyndon word
                    // at right (top of stack)
          S.pop();
        }
        S.push({i, j});
        ly_arr[i] = j;
      }
      return ly_arr;
    }

    // Also hailing from Bannai et al.: "The “Runs” Theorem".
    // Takes lyndon array and attempts left and right extensions for each lyndon
    // word. A valid maximal run must have at least two periods. The condition
    // (i' <= i < i' + p) appends only the first discovery of the run to the
    // output array. We look for runs from both the forward and reverse
    // lexicographical order lyndon arrays. We return "runs" deduplicated and
    // sorted by increasing period length.
    std::vector<Run> max_runs(std::string const&              w,
                              BidirectionalSuffixArray const& bsa) {
      int const          n = static_cast<int>(w.size());
      std::vector<Run>   runs;
      SuffixArray const& fwd = bsa.get_fwd();

      for (bool order : {false, true}) {
        std::vector<int> ly_arr = build_lyndon_arr(w, fwd, order);

        for (int i = 0; i < n; i++) {
          int const j       = ly_arr[i];
          int const p       = j - i + 1;
          int const i_prime = (i > 0) ? i - bsa.lcs(i - 1, j)
                                      : i;  // candidate left extension
          int const j_prime = (j < n - 1) ? j + bsa.lcp(i, j + 1)
                                          : j;  // candidate right extension

          if ((j_prime - i_prime + 1) >= 2 * p && i_prime <= i
              && i < i_prime + p) {
            // fix cycle start at first index
            runs.push_back(
                {i_prime, (j_prime - i_prime + 1) / p * p + i_prime - 1, p});
          }
        }
      }

      // now the following is O(nlogn)
      std::sort(runs.begin(), runs.end(), [](Run const& a, Run const& b) {
        return std::tie(a.p, a.i, a.j) < std::tie(b.p, b.i, b.j);
      });
      auto last = std::unique(
          runs.begin(), runs.end(), [](Run const& a, Run const& b) {
            return a.p == b.p && a.i == b.i && a.j == b.j;
          });
      runs.erase(last, runs.end());

      return runs;
    }

    // We choose a policy that outputs a "semi-minimal" expression with repeated
    // units expressed in form (x)^e. The two exceptions to true minimality are
    // as follows:
    //    - We don't consider cycle shifts. This would require a more complex
    // run selection algorithm. The Bannai maximum runs algorithm produces runs
    // that may include partial cycles at the start or end. We define a policy
    // that simply fixes the cycle start at the first index of the run (in
    // "max_runs" function). This potentially misses more ideal run boundaries.
    //    - We deliver the factored form instead of by-character optimisation
    // (ex. x^2 rather than xx, (ef)^2 rather than efef) This can be easily
    // changed by adjustment to the compression factor function. This translates
    // to minimality of original string characters rather than total output
    // characters, with respect to first exception.

    // This is executed as a dp-style algorithm maximising compression with
    //    compression factor (cf) = length - period
    // We accept only alpha and whitespace characters, else exception.
    // Inverses (uppercase characters) are currently considered
    // lexicographically smaller by way of ASCII mapping. Single character
    // repeats are output without parentheses (ex. x^2 rather than (x)^2).

    // Run discovery pipeline can theoretically run in O(n). For praticality,
    // lcp query link uses sparse table RMQ, which has O(nlogn) setup. Run
    // selection/compression process is worst case O(n^2), based on looping
    // over the period length of all runs. This is a more memory-heavy
    // implementation. The sparse table itself uses O(nlogn) space.
    std::string select_runs(std::string const&      w,
                            std::vector<Run> const& runs) {
      // runs must be sorted by ascending period length
      assert(std::is_sorted(
          runs.begin(), runs.end(), [](Run const& a, Run const& b) {
            return a.p < b.p;
          }));

      int const                     n = static_cast<int>(w.size());
      std::vector<int>              run_savings(runs.size(), 0);
      std::vector<std::vector<int>> nested_list(runs.size());

      // bucket by run end index: stores index into all_runs array
      std::vector<std::vector<int>> runs_by_end(n);
      for (int i = 0; i < static_cast<int>(runs.size()); i++) {
        runs_by_end[runs[i].j].push_back(i);
      }

      // compression factor function
      auto cf = [](Run const& r) {
        return (r.j - r.i + 1) - r.p;
      };  // omitting exponentiation syntax overhead

      // 1D DP per period, maximising compression factor based on nested periods
      // (run scope)
      for (int r = 0; r < static_cast<int>(runs.size()); r++) {
        Run const&                       run = runs[r];
        std::vector<std::pair<int, int>> p_dp(
            run.p, {0, -1});  // (total savings, index into "runs")

        for (int end = run.i; end < run.i + run.p; end++) {
          int const offset = end - run.i;
          if (offset > 0) {
            p_dp[offset]
                = p_dp[offset - 1];  // base case: carry over previous index
          }
          // loop through runs that start at an index inside larger period
          for (int nested_i : runs_by_end[end]) {
            Run const& nested = runs[nested_i];
            // break early if not valid, contained run
            if (nested.p >= run.p) {
              break;  // all remaining runs in this bucket have p >= run.p
            }
            if (nested.i < run.i) {
              continue;
            }

            int const start     = nested.i - run.i;
            int const prev      = (start > 0) ? p_dp[start - 1].first : 0;
            int const candidate = prev + run_savings[nested_i];
            if (candidate >= p_dp[offset].first) {
              p_dp[offset] = {candidate, nested_i};
            }
          }
        }

        // traverse p_dp backwards
        int curr = run.i + run.p - 1;
        while (curr >= run.i) {
          int const offset = curr - run.i;
          if (p_dp[offset].second >= 0) {
            int const child_i = p_dp[offset].second;
            nested_list[r].push_back(child_i);
            curr = runs[child_i].i - 1;
          } else {
            curr--;
          }
        }
        std::reverse(nested_list[r].begin(), nested_list[r].end());
        run_savings[r] = cf(run) + p_dp[run.p - 1].first;
      }

      // 1D DP by end index (string scope)
      std::vector<std::pair<int, int>> dp(n, {0, -1});
      for (int i = 0; i < n; i++) {
        if (i > 0)
          dp[i] = dp[i - 1];
        for (int r : runs_by_end[i]) {
          Run const& run       = runs[r];
          int        prev      = (run.i > 0) ? dp[run.i - 1].first : 0;
          int        candidate = prev + run_savings[r];
          if (candidate >= dp[i].first) {
            dp[i] = {candidate, r};
          }
        }
      }
      // build final string by traversing dp array backwards
      std::string     result = "";
      std::stack<int> selected;
      int             p = n - 1;
      while (p >= 0) {
        if (dp[p].second >= 0) {
          Run const& r = runs[dp[p].second];
          selected.push(dp[p].second);
          p = r.i - 1;
        } else {
          p--;
        }
      }

      // recursive lambda for final string reconstruction with nested runs
      auto render_run = [&](auto& self, int run_i) -> void {
        Run const&              r        = runs[run_i];
        std::vector<int> const& children = nested_list[run_i];

        if (r.p > 1)
          result += "(";

        int       curr       = r.i;
        int const end_period = r.i + r.p;
        int       child_i    = 0;

        while (curr < end_period) {
          if (child_i < static_cast<int>(children.size())
              && curr == runs[children[child_i]].i) {
            int const child_run_i = children[child_i];
            self(self, child_run_i);  // recursively render nested (child) run

            curr = runs[child_run_i].j + 1;
            child_i++;
          } else {
            result += w[curr];
            curr++;
          }
        }

        if (r.p > 1)
          result += ")";
        int const exponent = (r.j - r.i + 1) / r.p;
        result += "^" + std::to_string(exponent);
      };

      p = 0;
      while (p < n) {
        if (!selected.empty() && p == runs[selected.top()].i) {
          int top_run_i = selected.top();
          selected.pop();
          render_run(render_run, top_run_i);
          p = runs[top_run_i].j + 1;
        } else {
          result += w[p];
          p++;
        }
      }
      return result;
    }
  }  // namespace

  namespace detail {
    // This is not in an unnamed namespace because it is used by random_strings.
    // The random_strings return type is particularly nasty, and random_strings
    // should therefore probably remain an `auto inline` function defined in the
    // hpp file.
    void throw_if_random_string_should_throw(std::string const& alphabet,
                                             size_t             min,
                                             size_t             max) {
      if (min >= max) {
        LIBSEMIGROUPS_EXCEPTION(
            "the 2nd argument (min) must be less than the 3rd argument (max)");
      } else if (alphabet.empty() && min != 0) {
        LIBSEMIGROUPS_EXCEPTION("expected non-empty 1st argument (alphabet)");
      }
    }

    std::string const& chars_in_human_readable_order() {
      // Choose visible characters a-zA-Z0-9 first before anything else
      // The ascii ranges for these characters are: [97, 123), [65, 91),
      // [48, 58) so the remaining range of chars that are appended to the end
      // after these chars are [0,48), [58, 65), [91, 97), [123, 255]
      static std::string letters
          = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
      static bool first_call = true;
      if (first_call) {
        letters.resize(256);
        std::iota(
            letters.begin() + 62, letters.begin() + 110, static_cast<char>(0));
        std::iota(letters.begin() + 110,
                  letters.begin() + 117,
                  static_cast<char>(58));
        std::iota(letters.begin() + 117,
                  letters.begin() + 123,
                  static_cast<char>(91));
        std::iota(letters.begin() + 123, letters.end(), static_cast<char>(123));
        first_call = false;
        LIBSEMIGROUPS_ASSERT(letters.size()
                             == 1 + std::numeric_limits<char>::max()
                                    - std::numeric_limits<char>::min());
        LIBSEMIGROUPS_ASSERT(letters.end() == letters.begin() + 256);
      }
      return letters;
    }
  }  // namespace detail

  ////////////////////////////////////////////////////////////////////////
  // Words
  ////////////////////////////////////////////////////////////////////////

  uint64_t number_of_words(size_t n, size_t min, size_t max) {
    if (max <= min) {
      return 0;
    } else if (n == 1) {
      return max - min;
    }
    return geometric_progression(max, 1, n) - geometric_progression(min, 1, n);
  }

  word_type random_word(size_t length, size_t nr_letters) {
    static std::random_device rd;
    std::mt19937              mt(rd());

    if (nr_letters == 0) {
      LIBSEMIGROUPS_EXCEPTION(
          "the 2nd argument (number of letters) must be non-zero, found 0");
    }

    std::uniform_int_distribution<uint64_t> dist(0, nr_letters - 1);
    word_type                               out(length);
    std::generate(out.begin(), out.end(), [&dist, &mt]() { return dist(mt); });
    return out;
  }

  std::string random_string(std::string const& alphabet, size_t length) {
    static std::random_device       rd;
    static std::mt19937             generator(rd());
    std::uniform_int_distribution<> distribution(0, alphabet.size() - 1);

    std::string result;

    for (size_t i = 0; i < length; ++i) {
      result += alphabet[distribution(generator)];
    }

    return result;
  }

  // Random string with random length in the range [min, max) over <alphabet>
  std::string random_string(std::string const& alphabet,
                            size_t             min,
                            size_t             max) {
    detail::throw_if_random_string_should_throw(alphabet, min, max);
    if (max == min + 1) {
      return random_string(alphabet, min);
    }
    static std::random_device       rd;
    static std::mt19937             generator(rd());
    std::uniform_int_distribution<> distribution(min, max - 1);
    return random_string(alphabet, distribution(generator));
  }

  namespace words {

    std::string parse(std::string const& w) {
      return literals::operator""_p(w.c_str(), w.size());
    }

    std::string compress(std::string const& w) {
      std::string word;
      word.reserve(w.size());
      for (unsigned char c : w) {
        if (std::isspace(c)) {
          continue;
        }
        if (!std::isalpha(c)) {
          LIBSEMIGROUPS_EXCEPTION(
              "expects string argument with alphabet \"a-zA-Z\", "
              "all other symbols invalid");
        }
        word.push_back(c);
      }
      if (word.empty()) {
        return "";
      }

      BidirectionalSuffixArray bsa(word);
      std::vector<Run>         runs = max_runs(word, bsa);
      return select_runs(word, runs);
    }

    word_type operator+(word_type const& u, word_type const& w) {
      word_type result(u);
      result.insert(result.end(), w.cbegin(), w.cend());
      return result;
    }

    word_type operator+(word_type const& u, letter_type w) {
      word_type result(u);
      result.push_back(w);
      return result;
    }

    word_type operator+(letter_type w, word_type const& u) {
      return word_type({w}) + u;
    }

    word_type pow(std::initializer_list<letter_type> ilist, size_t n) {
      return pow(word_type(ilist), n);
    }

    std::string pow(std::string_view w, size_t n) {
      return pow(std::string(w), n);
    }

    size_t human_readable_index(char c) {
      static bool first_call = true;
      // It might be preferable to use an array here but char is sometimes
      // signed and so chars[i] can be negative in the loop below.
      static std::unordered_map<Presentation<std::string>::native_letter_type,
                                Presentation<word_type>::native_letter_type>
          map;
      if (first_call) {
        first_call        = false;
        auto const& chars = detail::chars_in_human_readable_order();
        for (Presentation<word_type>::native_letter_type i = 0;
             i < chars.size();
             ++i) {
          map.emplace(chars[i], i);
        }
      }
      LIBSEMIGROUPS_ASSERT(map.size() == 256);

      auto it = map.find(c);
      // There are only 256 chars and so it shouldn't be possible that <c> is
      // not in the map.
      LIBSEMIGROUPS_ASSERT(it != map.cend());
      return it->second;
    }
  }  // namespace words

  ////////////////////////////////////////////////////////////////////////
  // Literals
  ////////////////////////////////////////////////////////////////////////

  namespace literals {
    word_type operator""_w(char const* w, size_t n) {
      word_type result;
#ifdef LIBSEMIGROUPS_DEBUG
      static const std::string valid_chars = "0123456789";
#endif
      // 0 is unset, 1 is reading integers, 2 is parsing a string
      int mode = 0;
      for (size_t i = 0; i < n; ++i) {
        if (48 <= w[i] && w[i] < 58) {
          if (mode == 0) {
            mode = 1;
          } else if (mode == 2) {
            LIBSEMIGROUPS_EXCEPTION("cannot mix numbers and letters, expected "
                                    "digits in 0123456789, found {}",
                                    w[i]);
          }
          LIBSEMIGROUPS_ASSERT(valid_chars.find(w[i]) != std::string::npos);
          result.push_back(static_cast<letter_type>(w[i] - 48));
        } else if (97 <= w[i] && w[i] < 123) {
          if (mode == 0) {
            mode = 2;
          } else if (mode == 1) {
            LIBSEMIGROUPS_EXCEPTION("cannot mix numbers and letters, expected "
                                    "digits in 0123456789, found {}",
                                    w[i]);
          }
          result.push_back(words::human_readable_index(w[i]));
        } else {
          LIBSEMIGROUPS_EXCEPTION(
              "the argument contains the character \'{}\', expected only "
              "digits in 0123456789 or characters in \"a-zA-Z\"",
              detail::to_visible(w[i]));
        }
      }
      return result;
    }

    word_type operator""_w(const char* w) {
      return operator""_w(w, std::strlen(w));
    }

    std::string operator""_p(char const* w, size_t n) {
      return evaluate_rpn(shunting_yard(w, n), w);
    }

    std::string operator""_p(char const* w) {
      return operator""_p(w, std::strlen(w));
    }

    std::string operator""_c(char const* w, size_t n) {
      return words::compress(std::string(w, n));
    }

    std::string operator""_c(char const* w) {
      return operator""_c(w, std::strlen(w));
    }
  }  // namespace literals
}  // namespace libsemigroups
