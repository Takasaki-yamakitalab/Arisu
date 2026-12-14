#include "Arisu/arisu.hpp"

#include <iostream>

namespace arisu {
void Arisu::execute(const std::string& script) {
    this->parse(script);
    if (is_debug) std::cout << "[DEBUG] size: " << inst.size() << std::endl;
    for (this->inst_index = 0; this->inst_index < this->inst.size(); this->inst_index++) {
        if (is_debug) {
            std::cout << this->inst_index << ": [ ";
            for (int i = 0; i < 10; i++) {
                std::cout << (int)this->data[i] << " ";
            }
            std::cout << "], " << this->data_index << std::endl;
        }
        if (inst[inst_index] == INC_PTR) inc_ptr();
        else if (inst[inst_index] == DEC_PTR) dec_ptr();
        else if (inst[inst_index] == INC_VAL) inc_val();
        else if (inst[inst_index] == DEC_VAL) dec_val();
        else if (inst[inst_index] == PUTCHAR) putchar(std::cout);
        else if (inst[inst_index] == GETCHAR) getchar(std::cin);
        else if (inst[inst_index] == IF0JUMP) if0jump();
        else if (inst[inst_index] == IFN0BACK) ifn0back();
    }
}
}  // namespace arisu
