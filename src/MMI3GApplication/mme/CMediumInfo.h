#ifndef CMEDIUMINFO_H
#define CMEDIUMINFO_H

#pragma interface

#include "CHBString.h"

class CMediumInfo {
public:
    CMediumInfo();
    CMediumInfo(const CMediumInfo &m);
    ~CMediumInfo();
    CMediumInfo &operator=(const CMediumInfo &m) __asm__("FUN_0918c490");

    union {
        struct {
            int m_0;
            int m_4;
        };
        long long m_key;
    };
    union {
        struct {
            unsigned m_id;
            int m_12;
        };
        long long m_fullId;
    };
    int m_mediaType;
    CHBString m_name;
    CHBString m_24;
    int m_28[4];
    int m_deviceType;
    int m_slotType;
    int m_52;
};

#endif
