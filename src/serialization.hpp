#pragma once
#include <string>
#include <string_view>
#include <optional>
#include <cmath>
#include <iomanip>
#include <limits>
#include <locale>
#include <sstream>

namespace precision_save {
inline std::optional<std::string> number(float value) {
    if (!std::isfinite(value)) return std::nullopt;
    std::ostringstream stream;
    stream.imbue(std::locale::classic());
    stream << std::setprecision(std::numeric_limits<float>::max_digits10) << value;
    return stream.str();
}

// Only replace values of existing keys. Leave malformed strings untouched.
template<class Replacer>
std::string rewrite(std::string_view original, Replacer replace) {
    std::string out;
    out.reserve(original.size() + 32);
    std::size_t pos = 0;
    while (pos < original.size()) {
        auto keyEnd = original.find(',', pos);
        if (keyEnd == std::string_view::npos || keyEnd == pos)
            return std::string(original);
        auto key = original.substr(pos, keyEnd - pos);
        for (char c : key) if (c < '0' || c > '9') return std::string(original);
        auto valueStart = keyEnd + 1;
        auto valueEnd = original.find(',', valueStart);
        if (valueEnd == std::string_view::npos) valueEnd = original.size();
        auto old = original.substr(valueStart, valueEnd - valueStart);
        out.append(key);
        out.push_back(',');
        auto next = replace(key);
        if (next) out.append(*next); else out.append(old);
        if (valueEnd == original.size()) break;
        out.push_back(',');
        pos = valueEnd + 1;
    }
    return out;
}
}
