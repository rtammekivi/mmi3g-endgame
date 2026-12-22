#ifndef CHBLOGDEVFUNCTIONFACTORY_H
#define CHBLOGDEVFUNCTIONFACTORY_H

#pragma interface
#include "CHBLogFuncCreateDataChannel.h"
#include "CHBLogFuncDataChannelList.h"
#include "CHBLogFuncDynArray.h"
#include "CHBLogFuncRemoveDataChannel.h"

class CHBLogFuncVersion : public CHBLogFuncProperty {
public:
    CHBLogFuncVersion();
    int m_424[18];
};

class CHBLogFunc90 : public CHBLogFuncBase {
public:
    CHBLogFunc90();
    char m_data[0x244 - sizeof(CHBLogFuncBase)];
};

class CHBLogFunc91 : public CHBLogFuncBase {
public:
    CHBLogFunc91();
    char m_data[0x1fc - sizeof(CHBLogFuncBase)];
};

class CHBLogFunc92 : public CHBLogFuncBase {
public:
    CHBLogFunc92();
    char m_data[0x244 - sizeof(CHBLogFuncBase)];
};

class CHBLogFunc93 : public CHBLogFuncBase {
public:
    CHBLogFunc93();
    char m_data[0x244 - sizeof(CHBLogFuncBase)];
};

class CHBLogFunc94 : public CHBLogFuncBase {
public:
    CHBLogFunc94();
    char m_data[0x1e8 - sizeof(CHBLogFuncBase)];
};

#endif
