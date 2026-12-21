#pragma once
//#include "ExtLangLing.hpp"
#include <string>

#if defined(_WIN32) || defined(_WIN64)
  #ifdef LIBAHOTTS_ESPEAK_STATIC
    #define AHOTTS_ESPEAK_API
  #elif LIBAHOTTS_ESPEAK_EXPORT_DLL
    #define AHOTTS_ESPEAK_API __declspec(dllexport)
  #else
    #define AHOTTS_ESPEAK_API
  #endif
#else
  #define AHOTTS_ESPEAK_API
#endif

class AHOTTS_ESPEAK_API ExtLangLing_ca : public ExtLangLing {
  public:
    static constexpr int SAMPA   = 0x01;
    static constexpr int IPA     = 0x02;
    static constexpr int IPA_TIE = 0x36182;

    ExtLangLing_ca(const char* path, const char* variant);
    ExtLangLing_ca(const char* path, const char* variant, int phonememode);
    ~ExtLangLing_ca();

    char* normalization(const char* input) override;
    char* transcription(const char* input) override;

  private:
    int phonememode{0};

    char* mapping(const char* input);

    std::string numberToWords(const std::string& w);
    std::string numberToWordsRecursive(long long number);
    std::string decimalToWords(const std::string& decimalPart);
    std::string timeToWords(const std::string& time);
    std::string dateToWords(const std::string& date);
    int romanToNumber(const std::string& roman);
};
