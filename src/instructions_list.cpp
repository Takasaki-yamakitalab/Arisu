#include <iostream>
#include "Arisu/arisu.hpp"

namespace arisu {

void Arisu::set_encode(int enc) {
    static std::map<std::string, int> inst_ascii = {
        {"sensei!", INC_PTR},
        {"chibimeidosama!", DEC_PTR},
        {"panpakapaan!", INC_VAL},
        {"uwaan!", DEC_VAL},
        {"hikariyo!", PUTCHAR},
        {"arisushittemasu!", GETCHAR},
        {"questkaishi.", IF0JUMP},
        {"questkanryoudesu!", IFN0BACK},
    };
    static std::map<std::string, int> inst_sjis = {
        {"\x90\xe6\x90\xb6\x81\x49", INC_PTR}, // 先生！
        {"\x83\x60\x83\x72\x83\x81\x83\x43\x83\x68\x97\x6c\x81\x49", DEC_PTR}, // チビメイド様！
        {"\x82\xcf\x82\xf1\x82\xcf\x82\xa9\x82\xcf\x81\x5b\x82\xf1\x81\x49", INC_VAL}, // ぱんぱかぱーん！
        {"\x82\xa4\x82\xed\x81\x5b\x82\xf1\x81\x49", DEC_VAL}, // うわ-ん！
        {"\x8c\xf5\x82\xe6\x81\x49", PUTCHAR}, // 光よ！
        {"\x83\x41\x83\x8a\x83\x58\x92\x6d\x82\xc1\x82\xc4\x82\xdc\x82\xb7\x81\x49", GETCHAR}, // アリス知ってます！
        {"\x83\x4e\x83\x47\x83\x58\x83\x67\x8a\x4a\x8e\x6e\x81\x42", IF0JUMP}, // クエスト開始。
        {"\x83\x4e\x83\x47\x83\x58\x83\x67\x8a\xae\x97\xb9\x82\xc5\x82\xb7\x81\x49", IFN0BACK}, // クエスト完了です！
    };
    static std::map<std::string, int> inst_utf8 = {
        {"\xe5\x85\x88\xe7\x94\x9f\xef\xbc\x81", INC_PTR}, // 先生！
        {"\xe3\x83\x81\xe3\x83\x93\xe3\x83\xa1\xe3\x82\xa4\xe3\x83\x89\xe6\xa7\x98\xef\xbc\x81", DEC_PTR}, // チビメイド様！
        {"\xe3\x81\xb1\xe3\x82\x93\xe3\x81\xb1\xe3\x81\x8b\xe3\x81\xb1\xe3\x83\xbc\xe3\x82\x93\xef\xbc\x81", INC_VAL}, // ぱんぱかぱーん！
        {"\xe3\x81\x86\xe3\x82\x8f\xe3\x83\xbc\xe3\x82\x93\xef\xbc\x81", DEC_VAL}, // うわ-ん！
        {"\xe5\x85\x89\xe3\x82\x88\xef\xbc\x81", PUTCHAR}, // 光よ！
        {"\xe3\x82\xa2\xe3\x83\xaa\xe3\x82\xb9\xe7\x9f\xa5\xe3\x81\xa3\xe3\x81\xa6\xe3\x81\xbe\xe3\x81\x99\xef\xbc\x81", GETCHAR}, // アリス知ってます！
        {"\xe3\x82\xaf\xe3\x82\xa8\xe3\x82\xb9\xe3\x83\x88\xe9\x96\x8b\xe5\xa7\x8b\xe3\x80\x82", IF0JUMP}, // クエスト開始。
        {"\xe3\x82\xaf\xe3\x82\xa8\xe3\x82\xb9\xe3\x83\x88\xe5\xae\x8c\xe4\xba\x86\xe3\x81\xa7\xe3\x81\x99\xef\xbc\x81", IFN0BACK}, // クエスト完了です！
    };
    INSTRUCTIONS = inst_ascii;
    this->encode = ENCODE_ASCII;
    if (enc == ENCODE_SJIS) {
        INSTRUCTIONS.merge(inst_sjis);
        this->encode = enc;
        if (this->is_debug) std::cout << "[DEBUG] encode: Shift-JIS" << std::endl;
    }
    if (enc == ENCODE_UTF8) {
        INSTRUCTIONS.merge(inst_utf8);
        this->encode = enc;
        if (this->is_debug) std::cout << "[DEBUG] encode: UTF-8" << std::endl;
    }
}
}  // namespace arisu
