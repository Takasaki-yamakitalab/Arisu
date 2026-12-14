#include "Arisu/arisu.hpp"
#include <regex>
#include <iostream>
#include <sstream>
#include <string>

namespace arisu {

void Arisu::parse(const std::string& script) {
    std::vector<std::string> inst_list;
    for (auto& temp : INSTRUCTIONS) {
        std::string str = temp.first;
        inst_list.push_back(str);
    }
    std::string pattern_str;
    for (int i = 0; i < inst_list.size(); i++) {
        pattern_str += inst_list[i];
        if (i != inst_list.size() - 1) pattern_str += "|";
    }
    std::regex pattern_reg(pattern_str);

    std::stringstream ss(script);
    std::string line;
    while (std::getline(ss, line, '\n')) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        size_t line_comment = line.find("//");
        if (line_comment != std::string::npos) {
            line.erase(line_comment);
        }
        auto words_begin = std::sregex_iterator(line.begin(), line.end(), pattern_reg);
        auto words_end = std::sregex_iterator();
        for (std::sregex_iterator i = words_begin; i != words_end; i++) {
            auto it = INSTRUCTIONS.find(i->str());
            if (it == INSTRUCTIONS.end()) continue;
            this->inst.push_back(it->second);
            if (is_debug) std::cout << "[DEBUG] inst: " << i->str() << " (" << it->second << ")" << std::endl;
        }
    }

    if (is_debug) std::cout << "[DEBUG] finish parse!" << std::endl;
}
} // namespace arisu
