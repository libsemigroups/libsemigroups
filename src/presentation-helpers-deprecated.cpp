//
// libsemigroups - C++ library for semigroups and monoids
// Copyright (C) 2023-2026 Murray T. Whyte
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

#include "libsemigroups/presentation-helpers-deprecated.hpp"

#include <cstring>  // for strlen
#include <string>   // for string

#include "libsemigroups/presentation-class.hpp"    // for Presentation
#include "libsemigroups/presentation-helpers.hpp"  // for add_rule, etc.

namespace libsemigroups::presentation {

  void add_inverse_rules(Presentation<std::string>& p,
                         char const*                vals,
                         char                       e) {
    add_inverse_rules(p, std::string(vals), e);
  }

  // TODO(1) can the following functions be simplified by using
  // std::string_view instead? I.e. reduce the number of functions

  void add_rule(Presentation<std::string>& p,
                char const*                lhop,
                char const*                rhop) {
    // TODO(1) pass iterators to p.add_rule and don't construct std::string
    // here
    add_rule(p, std::string(lhop), std::string(rhop));
  }

  void add_rule(Presentation<std::string>& p,
                std::string const&         lhop,
                char const*                rhop) {
    // TODO(1) pass iterators to p.add_rule and don't construct std::string
    // here
    add_rule(p, lhop, std::string(rhop));
  }

  void add_rule(Presentation<std::string>& p,
                char const*                lhop,
                std::string const&         rhop) {
    // TODO(1) pass iterators to p.add_rule and don't construct std::string
    // here
    add_rule(p, std::string(lhop), rhop);
  }

  void add_rule_no_checks(Presentation<std::string>& p,
                          char const*                lhop,
                          char const*                rhop) {
    // TODO(1) pass iterators to p.add_rule and don't construct std::string
    // here
    add_rule_no_checks(p, std::string(lhop), std::string(rhop));
  }

  void add_rule_no_checks(Presentation<std::string>& p,
                          std::string const&         lhop,
                          char const*                rhop) {
    // TODO(1) pass iterators to p.add_rule and don't construct std::string
    // here
    add_rule_no_checks(p, lhop, std::string(rhop));
  }

  void add_rule_no_checks(Presentation<std::string>& p,
                          char const*                lhop,
                          std::string const&         rhop) {
    add_rule_no_checks(p, std::string(lhop), rhop);
  }

  typename Presentation<std::string>::native_letter_type
  replace_word_with_new_generator(Presentation<std::string>& p, char const* w) {
    return replace_word_with_new_generator(p, w, w + std::strlen(w));
  }

}  // namespace libsemigroups::presentation
