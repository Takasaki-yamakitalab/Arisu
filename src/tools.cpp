#include "Arisu/arisu.hpp"
#include <string>

#ifdef _WIN32
#include <windows.h>
#else
#include <iostream>
#include <iconv.h>
#include <cerrno>
#endif

namespace arisu {

std::wstring sjis2wstring(const std::string& sjis) {
    if (sjis.empty()) return {};
#ifdef _WIN32
    int len = MultiByteToWideChar(932, 0, sjis.c_str(), -1, nullptr, 0);
    std::wstring wstr(len - 1, L'\0');
    MultiByteToWideChar(932, 0, sjis.c_str(), -1, &wstr[0], len);
    return wstr;
#else
    iconv_t cd = iconv_open("WCHAR_T", "CP932");
    if (cd == reinterpret_cast<iconv_t>(-1)) {
        std::cerr << "iconv_open failed." << std::endl;
        abort();
    }
    char* in_buf = reinterpret_cast<char*>(sjis.data());
    size_t in_bytes_left = sjis.size();
    std::wstring wstr(in_bytes_left, L'\0');
    char* out_buf = reinterpret_cast<char*>(&wstr[0]);
    size_t out_bytes_left = wstr.size() * sizeof(wchar_t);
    size_t ret = iconv(cd, &in_buf, &in_bytes_left, &out_buf, &out_bytes_left);
    iconv_close(cd);
    if (ret == static_cast<size_t>(-1)) {
        std::cerr << "iconv conversion failed." << std::endl;
        abort();
    }
    wstr.resize((wstr.size() * sizeof(wchar_t) - out_bytes_left) / sizeof(wchar_t));
    return sjis;
#endif
}
std::string wstring2sjis(const std::wstring& wstr) {
    if (wstr.empty()) return {};
#ifdef _WIN32
    int len = WideCharToMultiByte(932, 0, wstr.data(), static_cast<int>(wstr.size()), nullptr, 0, nullptr, nullptr);
    std::string sjis(len, '\0');
    WideCharToMultiByte(CP_ACP, 0, wstr.data(), static_cast<int>(wstr.size()), sjis.data(), len, nullptr, nullptr);
    return sjis;
#else
    iconv_t cd = iconv_open("CP932", "WCHAR_T");
    if (cd == reinterpret_cast<iconv_t>(-1)) {
        std::cerr << "iconv_open failed." << std::endl;
        abort();
    }
    char* in_buf = reinterpret_cast<char*>(const_cast<wchar_t*>(wstr.data()));
    size_t in_bytes_left = wstr.size() * sizeof(wchar_t);
    std::string sjis(in_bytes_left, '\0');
    char* out_buf = &sjis[0];
    size_t out_bytes_left = sjis.size();
    size_t ret = iconv(cd, &in_buf, &in_bytes_left, &out_buf, &out_bytes_left);
    iconv_close(cd);
    if (ret == static_cast<size_t>(-1)) {
        std::cerr << "iconv conversion failed." << std::endl;
        abort();
    }
    sjis.resize(sjis.size() - out_bytes_left);
    return sjis;
#endif
}

}  // namespace arisu
