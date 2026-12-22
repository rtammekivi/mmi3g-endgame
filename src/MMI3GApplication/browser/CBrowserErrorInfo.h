#ifndef CBROWSERERRORINFO_H
#define CBROWSERERRORINFO_H

#pragma interface

#include "CHBString.h"

class CBrowserSerializable {
public:
    CBrowserSerializable();
    ~CBrowserSerializable();
};

struct CBrowserErrorInfo : public CBrowserSerializable {
    CBrowserErrorInfo() {}
    CBrowserErrorInfo(int window, int error, const char *text) : m_window(window), m_error(error), m_text(text) {}

    int m_window;
    int m_error;
    CHBString m_text;
};

class CBrowserMemoryErrorData {
public:
    CBrowserMemoryErrorData(const CBrowserErrorInfo &info);
    ~CBrowserMemoryErrorData();

private:
    int m_0[2];
};

void postEvent(const CBrowserMemoryErrorData &data) __asm__("FUN_083b7414");

#endif
