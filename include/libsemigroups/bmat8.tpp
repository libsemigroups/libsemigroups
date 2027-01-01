
//
// libsemigroups - C++ library for semigroups and monoids
// Copyright (C) 2019-2026 Finn Smith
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

    template <typename BMat>
    size_t minimum_dim(BMat const& x) noexcept {
      size_t   i = 0;
      uint64_t c = x.to_int();
      if (!c) {
        return 0;
      }
      uint64_t d = x.to_int();
      uint64_t y, z;
      if constexpr (std::is_same_v<BMat, BMat8>) {
        y = bmat8::transpose(x).to_int();
        z = y;
      } else {
#ifdef LIBSEMIGROUPS_HPCOMBI_ENABLED
        static_assert(std::is_same_v<BMat, HPCombi::BMat8>);
        y = x.transpose().to_int();
        z = y;
#endif
      }

      do {
        d = d >> 8;
        y = y >> 8;
        ++i;
      } while (i < 8 && (d << (8 * i)) == c && (y << (8 * i)) == z);

      return 9 - i;
    }

    template <typename BMat, typename>
    std::string to_human_readable_repr(BMat const&      x,
                                       std::string_view prefix,
                                       std::string_view braces) {
      if (braces.size() != 2) {
        LIBSEMIGROUPS_EXCEPTION(
            "the argument <braces> must have size 2, found {}", braces.size());
      }

      auto n = minimum_dim(x);
      if (n == 0) {
        return fmt::format("{}(0)", prefix);
      }

      auto lbrace = braces[0], rbrace = braces[1];

      std::string result = fmt::format("{}({}", prefix, lbrace);
      std::string rindent;
      for (size_t r = 0; r < n; ++r) {
        result += fmt::format("{}{}", rindent, lbrace);
        rindent.resize(prefix.size() + 2, ' ');
        std::string csep = "";
        for (size_t c = 0; c < n; ++c) {
          result += fmt::format("{}{:d}", csep, x(r, c));
          csep = ", ";
        }
        result += fmt::format("{}", rbrace);
        if (r != n - 1) {
          result += ",\n";
        }
      }
      result += fmt::format("{})", rbrace);
      return result;
    }
  }  // namespace detail
}  // namespace libsemigroups
