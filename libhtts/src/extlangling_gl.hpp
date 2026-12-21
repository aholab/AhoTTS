#pragma once
//#include "ExtLangLing.hpp"
#include <memory>

class ExtLangLing_gl : public ExtLangLing {
  public:
    ExtLangLing_gl(const char* path, const char* variant);
    ~ExtLangLing_gl();

    char* normalization(const char* input) override;
    char* transcription(const char* input) override;

  private:
    struct ImplCotovia;
    std::unique_ptr<ImplCotovia> pImplCotovia;
};
