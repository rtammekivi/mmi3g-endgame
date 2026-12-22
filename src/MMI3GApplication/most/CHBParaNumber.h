#ifndef CHBPARANUMBER_H
#define CHBPARANUMBER_H

#pragma interface
#include "CHBParameter.h"

class CHBMessageStream;
struct CHBUInt8Range;
struct CHBInt8Range;
struct CHBUInt16Range;
struct CHBInt16Range;
struct CHBUInt32Range;

extern const CHBUInt8Range uint8Range __asm__("d_09a6ba18");
extern const CHBInt8Range int8Range __asm__("d_09a6ba08");
extern const CHBUInt16Range uint16Range __asm__("d_09a6b9f8");
extern const CHBUInt32Range uint32Range __asm__("d_09a6b9d8");

class CHBParaFlag : public CHBParameter {
public:
    CHBParaFlag(int value);

    int m_12[2];
};

class CHBParaUInt8 : public CHBParameter {
public:
    CHBParaUInt8(int value, const CHBUInt8Range &range);
    virtual ~CHBParaUInt8();

    int m_12[3];
};

class CHBParaInt8 : public CHBParameter {
public:
    CHBParaInt8(int value, const CHBInt8Range &range);

    int m_12[3];
};

class CHBParaUInt16 : public CHBParameter {
public:
    CHBParaUInt16(int value, const CHBUInt16Range &range);

    int m_12[3];
};

class CHBParaInt16 : public CHBParameter {
public:
    CHBParaInt16(int value, const CHBInt16Range &range);

    int m_12[3];
};

class CHBParaUInt32 : public CHBParameter {
public:
    CHBParaUInt32(int value, const CHBUInt32Range &range);

    int m_12[3];
};

class CHBParaShortStream : public CHBParameter {
public:
    CHBParaShortStream(unsigned maxLength);
    virtual ~CHBParaShortStream();
    virtual void vf24();
    virtual int setValue(const CHBMessageStream &stream);

    int m_12[14];
};

#endif
