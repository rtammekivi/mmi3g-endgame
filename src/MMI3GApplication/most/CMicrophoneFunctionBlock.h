#ifndef CMICROPHONEFUNCTIONBLOCK_H
#define CMICROPHONEFUNCTIONBLOCK_H

#pragma interface

#include "CMostFblock.h"

class CMicrophoneFunction113 : public CMostPropertyBase {
public:
    CMicrophoneFunction113();

private:
    int m_data[117];
};

class CMicrophoneFunctionc00 : public CMostPropertyBase {
public:
    CMicrophoneFunctionc00();

private:
    int m_data[114];
};

class CMicrophoneFunctionc21 : public CMostPropertyBase {
public:
    CMicrophoneFunctionc21();

private:
    int m_data[136];
};

class CMicrophoneFunctionBlock : public CMostFblock {
public:
    CMicrophoneFunctionBlock(unsigned char id);
    virtual ~CMicrophoneFunctionBlock();

    void registerProperties(unsigned char id) __asm__("FUN_090046fc");

private:
    CMicrophoneFunction113 m_function113;
    CMicrophoneFunctionc00 m_functionc00;
    CMicrophoneFunctionc21 m_functionc21;
};

#endif
