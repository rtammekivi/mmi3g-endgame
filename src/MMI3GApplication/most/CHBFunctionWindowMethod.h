#ifndef CHBFUNCTIONWINDOWMETHOD_H
#define CHBFUNCTIONWINDOWMETHOD_H

#pragma interface
#include "CHBLogFuncBase.h"

class CHBParaTag {
public:
    CHBParaTag(int value);
    ~CHBParaTag();
    int read(CHBMessageStream *stream, int statusOnly) __asm__("FUN_0809daf0");
    unsigned short value() const __asm__("FUN_0809d2a8");

private:
    int m_0[5];
    const void *const m_range;
};

struct CHBMethodSession {
    int m_0;
    CHBParameterList m_parameters;
    CHBParameterList m_resultParameters;
    CHBParameterList m_statusParameters;
    CHBParameterList m_64[3];
    CHBParameterMask m_readMask;
};

class CHBWindowFunction {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void moveWindow(long long handle, unsigned short window, unsigned char position, int steps, int direction,
                            int withAck);
    virtual int isRemote();
};

class CHBFunctionBlock {
public:
    CHBWindowFunction *find(unsigned short functionId) __asm__("FUN_0808edb4");
};

class CHBFunctionWindowMethod {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void sendErrorAck(long long handle, int code, const CHBMessageStream &info);

    int supports(int flags) const __asm__("FUN_08099b04");
    int isCompletelyRead(CHBMessageStream *stream) __asm__("FUN_08099c9c");
    void sendLengthError(int receiver) __asm__("FUN_0809a0ec");
    void sendProcessing(int opType, int receiver, long long handle) __asm__("FUN_080ad074");
    int hasSession(long long handle) __asm__("FUN_080ae674");
    CHBMethodSession *session(long long handle) __asm__("FUN_080ad560");
    void setError(long long handle, int error) __asm__("FUN_080ad630");
    void setErrorInfo(long long handle, const CHBMessageStream &info) __asm__("FUN_080ad5a8");
    void sendError(long long handle) __asm__("FUN_080aded8");
    int deleteSession(long long handle) __asm__("FUN_080ae7fc");
    void endSession(long long handle) __asm__("FUN_080ae940");
    int areReadable(CHBMessageStream *stream, CHBParameterList *parameters, int receiver) __asm__("FUN_080abb7c");
    void readParameters(CHBMessageStream *stream, CHBParameterList *parameters) __asm__("FUN_080abdb0");

protected:
    int m_4[21];
    CHBFunctionBlock *m_block;
};

static inline long long sessionHandle(unsigned short sender, int receiver)
{
    return (long long)receiver << 32 | sender;
}

#endif
