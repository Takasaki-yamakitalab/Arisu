#pragma once

#include <istream>
#include <ostream>
#include <string>
#include <vector>
#include <map>

namespace arisu {

enum {
    NOP = 0,
    INC_PTR,
    DEC_PTR,
    INC_VAL,
    DEC_VAL,
    PUTCHAR,
    GETCHAR,
    IF0JUMP,
    IFN0BACK,
};

constexpr int ENCODE_ASCII = 0;
constexpr int ENCODE_SJIS = 932;
constexpr int ENCODE_UTF8 = 65001;

// tools.cpp
std::wstring sjis2wstring(const std::string& sjis);
std::string wstring2sjis(const std::wstring& wstr);

class Arisu {
   private:
    int encode = ENCODE_ASCII;
    int inst_index = 0;
    int data_index = 0;
    std::vector<int> inst;
    std::vector<char> data;
    bool is_debug = false;
    std::map<std::string, int> INSTRUCTIONS;

   public:
    Arisu();
    Arisu(bool debug);
    void set_encode(int id);
    void execute(const std::string& script);

   private:
    void check_data_index();

    void inc_ptr();
    void dec_ptr();
    void inc_val();
    void dec_val();
    void putchar(std::ostream& os);
    void getchar(std::istream& is);
    void if0jump();
    void ifn0back();

    void parse(const std::string& script);
    void parse_sjis(const std::string& script);
    void parse_default(const std::string& script);
};

}  // namespace arisu
