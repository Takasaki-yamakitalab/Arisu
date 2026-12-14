#include "Arisu/arisu.hpp"
#include <cstdlib>
#include <iostream>
#include <istream>

namespace arisu {

Arisu::Arisu() : inst(0), data(30000, 0) { set_encode(ENCODE_ASCII); }
Arisu::Arisu(bool debug) : inst(0), data(30000, 0), is_debug(debug) { set_encode(ENCODE_ASCII); }

void Arisu::check_data_index() {
    if (this->data_index < 0) {
        std::cerr << "[Error] Segmentation fault" << std::endl;
        std::cerr << "abort." << std::endl;
        std::abort();
    }
    if ((int)this->data.size() <= this->data_index) {
        std::cerr << "[Error] Stack Overflow" << std::endl;
        std::cerr << "stack size: " << this->data.size() << std::endl;
        std::cerr << "requested: " << this->data_index << std::endl;
        std::cerr << "at instruction " << this->inst_index << std::endl;
        std::cerr << "abort." << std::endl;
        std::abort();
    }
}

void Arisu::inc_ptr() { this->data_index++; }
void Arisu::dec_ptr() { this->data_index--; }
void Arisu::inc_val() {
    check_data_index();
    this->data[this->data_index]++;
}
void Arisu::dec_val() {
    check_data_index();
    this->data[this->data_index]--;
}
void Arisu::putchar(std::ostream& os) {
    check_data_index();
    os.put(this->data[this->data_index]);
}
void Arisu::getchar(std::istream& is) {
    check_data_index();
    this->data[this->data_index] = static_cast<char>(is.get());
}
void Arisu::if0jump() {
    check_data_index();
    if (this->data[this->data_index] == 0) {
        int depth = 0;
        for (int index = this->inst_index; index < this->inst.size(); index++) {
            if (this->inst[index] == IF0JUMP) depth++;
            if (this->inst[index] == IFN0BACK) depth--;
            if (depth == 0 && this->inst[index] == IFN0BACK) {
                this->inst_index = index;
                return;
            }
        }
        std::cerr << "Syntax error: expected \"questkanryoudesu!\" is not exists. (" << this->inst_index << ")"
                  << std::endl;
        abort();
    }
}
void Arisu::ifn0back() {
    check_data_index();
    if (this->data[this->data_index] != 0) {
        int depth = 0;
        for (int index = this->inst_index; index >= 0; index--) {
            if (this->inst[index] == IFN0BACK) depth++;
            if (this->inst[index] == IF0JUMP) depth--;
            if (depth == 0 && this->inst[index] == IF0JUMP) {
                this->inst_index = index;
                return;
            }
        }
        std::cerr << "Syntax error: expected \"questkaishi.\" is not exists. (" << this->inst_index << ")" << std::endl;
        abort();
    }
}
}  // namespace arisu
