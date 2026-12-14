#include "Arisu/arisu.hpp"
#include <fstream>
#include <iostream>
#include <iterator>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "usage: " << argv[0] << " <path>" << std::endl;
        return -1;
    }
    arisu::Arisu intprt(false);

    std::string script;
    for (int i = 1; i < argc; i++) {
        if (std::string(argv[i]) == "-enc" && i < argc - 1) {
            std::string enc_name(argv[++i]);
            if (enc_name == "utf8" || enc_name == "utf-8" || enc_name == "UTF8" || enc_name == "UTF-8") {
                intprt.set_encode(arisu::ENCODE_UTF8);
            }
            else if (enc_name == "sjis" || enc_name == "shift-jis" || enc_name =="SJIS" || enc_name == "Shift-JIS") {
                intprt.set_encode(arisu::ENCODE_SJIS);
            }
            continue;
        }
        std::ifstream ifs(argv[i]);
        if (!ifs.is_open()) {
            std::cout << "failed to open " << argv[i] << std::endl;
            return -1;
        }
        std::string buff((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
        script += buff;
    }

    intprt.execute(script);
    return 0;
}
