#ifndef CMLDEVICERECORDS_H
#define CMLDEVICERECORDS_H

#pragma interface
#include "CHBString.h"

struct CMlDeviceIdentity {
    CMlDeviceIdentity();

    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    bool m_20;
    int m_24;
    int m_28;
    CHBString m_text;
};

struct CMlDeviceDescription {
    CMlDeviceDescription();

    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    bool m_20;
    int m_24;
    int m_28;
    bool m_32;
    bool m_33;
    bool m_34;
    CHBString m_texts0;
    CHBString m_texts1;
    CHBString m_texts2;
    CHBString m_texts3;
    CHBString m_texts4;
    CHBString m_texts5;
};

struct CMlDeviceName {
    CMlDeviceName();

    int m_0;
    int m_4;
    int m_8;
    bool m_12;
    int m_16;
    CHBString m_text;
};

struct CMlDeviceTexts {
    CMlDeviceTexts();
    CMlDeviceTexts &operator=(const CMlDeviceTexts &texts) __asm__("FUN_085f7528");

    int m_0;
    int m_4;
    int m_8;
    bool m_12;
    int m_16;
    CHBString m_20;
    CHBString m_24;
    CHBString m_28;
    CHBString m_32;
    CHBString m_36;
    CHBString m_40;
};

#endif
