#ifndef JSON_HELPERS_H
#define JSON_HELPERS_H

#include <sstream>
#include <string>
#include <vector>

// Lightweight JSON builder — no external dependencies.
// Produces a flat JSON object from key-value pairs.
class JsonBuilder {
public:
    JsonBuilder& add(const std::string& key, const std::string& value) {
        entries_.push_back("\"" + key + "\":\"" + escape(value) + "\"");
        return *this;
    }

    JsonBuilder& add(const std::string& key, int value) {
        entries_.push_back("\"" + key + "\":" + std::to_string(value));
        return *this;
    }

    JsonBuilder& add(const std::string& key, double value) {
        std::ostringstream oss;
        oss << std::fixed;
        oss.precision(2);
        oss << value;
        entries_.push_back("\"" + key + "\":" + oss.str());
        return *this;
    }

    std::string build() const {
        std::string result = "{";
        for (size_t i = 0; i < entries_.size(); ++i) {
            if (i > 0) result += ",";
            result += entries_[i];
        }
        result += "}";
        return result;
    }

private:
    static std::string escape(const std::string& s) {
        std::string out;
        out.reserve(s.size());
        for (char c : s) {
            switch (c) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n";  break;
            case '\r': out += "\\r";  break;
            case '\t': out += "\\t";  break;
            default:   out += c;
            }
        }
        return out;
    }

    std::vector<std::string> entries_;
};

// Extract the value for a given key from a flat JSON string.
// Returns empty string if key is not found.
inline std::string json_get_string(const std::string& json,
                                   const std::string& key) {
    std::string search = "\"" + key + "\":\"";
    auto pos = json.find(search);
    if (pos == std::string::npos) return "";

    pos += search.size();
    auto end = json.find('"', pos);
    if (end == std::string::npos) return "";
    return json.substr(pos, end - pos);
}

inline int json_get_int(const std::string& json, const std::string& key) {
    std::string search = "\"" + key + "\":";
    auto pos = json.find(search);
    if (pos == std::string::npos) return 0;

    pos += search.size();
    return std::atoi(json.c_str() + pos);
}

#endif // JSON_HELPERS_H
