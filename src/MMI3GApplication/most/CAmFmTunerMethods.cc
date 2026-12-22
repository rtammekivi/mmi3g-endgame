/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN11CHBParaBoolC1Ei=0x0809e614 _ZN11CHBParaByteC1EiRK16CHBParaByteRange=0x0809ca50 _ZN10CHBParaTagC1EiPKv=0x0809cc98 _ZN12CHBParaULongC1EiRK17CHBParaULongRange=0x0809cf20 _ZN16CHBParaShortTextC1Ei=0x0809b8c0 */
#include "CHBLogFuncMethodUnclassified.h"
#include "CHBParaTag.h"

struct CHBParaByteRange;
struct CHBParaULongRange;

extern const CHBParaByteRange defaultByteRange __asm__("d_09a6ba18");
extern const CHBParaByteRange methode06Byte0Range __asm__("d_09cdec90");
extern const CHBParaByteRange methode06Byte3Range __asm__("d_09cdec80");
extern const CHBParaULongRange defaultLongRange __asm__("d_09a6b9d8");
extern const int tagRange __asm__("d_09a6b9f8");

class CHBParaBool : public CHBParameter {
public:
    CHBParaBool(int value);

    int m_12[2];
};

class CHBParaByte : public CHBParameter {
public:
    CHBParaByte(int value, const CHBParaByteRange &range);

    int m_12[3];
};

class CHBParaULong : public CHBParameter {
public:
    CHBParaULong(int value, const CHBParaULongRange &range);

    int m_12[3];
};

class CHBParaShortText : public CHBParameter {
public:
    CHBParaShortText(int maxLength);

    int m_12[14];
};

class CAmFmTunerMethodcb1 : public CHBLogFuncMethodUnclassified {
public:
    CAmFmTunerMethodcb1();
    virtual ~CAmFmTunerMethodcb1();
    void createParams(CHBMethodSession *session) __asm__("FUN_084e6444");
};

class CAmFmTunerMethodcb3 : public CHBLogFuncMethodUnclassified {
public:
    CAmFmTunerMethodcb3();
    virtual ~CAmFmTunerMethodcb3();
    void createParams(CHBMethodSession *session) __asm__("FUN_084e69a8");
};

class CAmFmTunerMethode06 : public CHBLogFuncMethodUnclassified {
public:
    CAmFmTunerMethode06();
    virtual ~CAmFmTunerMethode06();
    void createParams(CHBMethodSession *session) __asm__("FUN_084e7d38");
};

void CAmFmTunerMethodcb1::createParams(CHBMethodSession *session)
{
    if (session) {
        CHBParaBool *flag = new CHBParaBool(0);
        session->m_params.append(flag);
        session->m_resultParams.reserve(1);
        session->m_startParams.reserve(0);
        session->m_startResultParams.reserve(2);
        session->m_startResultParams.append(flag);
        session->m_abortParams.reserve(1);
        session->m_resultMask.resize(1, 0);
        session->m_startMask.resize(0, 0);
        session->m_startMask.resize(2, 0);
        session->m_abortMask.resize(1, 0);
    }
}

void CAmFmTunerMethodcb3::createParams(CHBMethodSession *session)
{
    if (session) {
        CHBParaByte *status = new CHBParaByte(0, defaultByteRange);
        session->m_params.append(status);
        CHBParaShortText *text = new CHBParaShortText(5);
        session->m_params.append(text);
        session->m_resultParams.reserve(2);
        session->m_resultParams.append(text);
        session->m_startParams.reserve(0);
        session->m_startResultParams.reserve(2);
        session->m_startResultParams.append(status);
        session->m_abortParams.reserve(1);
        session->m_resultMask.resize(2, 0);
        session->m_startMask.resize(0, 0);
        session->m_startMask.resize(2, 0);
        session->m_abortMask.resize(1, 0);
    }
}

void CAmFmTunerMethode06::createParams(CHBMethodSession *session)
{
    if (session) {
        CHBParaByte *mode = new CHBParaByte(0, methode06Byte0Range);
        session->m_params.append(mode);
        CHBParaTag *tag = new CHBParaTag(0, &tagRange);
        session->m_params.append(tag);
        CHBParaULong *frequency = new CHBParaULong(0, defaultLongRange);
        session->m_params.append(frequency);
        CHBParaByte *subchannel = new CHBParaByte(0, methode06Byte3Range);
        session->m_params.append(subchannel);
        session->m_resultParams.reserve(1);
        session->m_startParams.reserve(0);
        session->m_startResultParams.reserve(5);
        session->m_startResultParams.append(mode);
        session->m_startResultParams.append(tag);
        session->m_startResultParams.append(frequency);
        session->m_startResultParams.append(subchannel);
        session->m_abortParams.reserve(1);
        session->m_resultMask.resize(1, 0);
        session->m_startMask.resize(0, 0);
        session->m_startMask.resize(5, 0);
        session->m_abortMask.resize(1, 0);
    }
}
