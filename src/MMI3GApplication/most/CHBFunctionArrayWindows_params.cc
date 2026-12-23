/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _Znwj=0x0807e738 _ZN13CHBParaUInt16C1EiRK14CHBUInt16Range=0x0809cc98 _ZN12CHBParaUInt8C1EiRK13CHBUInt8Range=0x0809ca50 _ZN13CHBParaStreamC1Ev=0x0809b87c */
#include "CHBFunctionMethod.h"
#include "CHBParaStream.h"
#include "CHBParaTypes.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size) throw();

extern const CHBUInt16Range countRange __asm__("d_09a6b998");
extern const CHBUInt8Range flagRange __asm__("d_09a6b9b8");

class CHBWindowIdParameter : public CHBParameter {
public:
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual int setValue(unsigned short value);
};

class CHBFunctionDynArrayIns : public CHBFunctionMethod {
public:
    void createParams(CHBMethodSession *session) __asm__("FUN_09240834");
};

class CHBFunctionDynArrayDel : public CHBFunctionMethod {
public:
    void createParams(CHBMethodSession *session) __asm__("FUN_09240f80");
};

class CHBFunctionCreateArrayWindow : public CHBFunctionMethod {
public:
    void createParams(CHBMethodSession *session) __asm__("FUN_09241d9c");
    int setWindowId(unsigned long long id, unsigned short windowId) __asm__("FUN_09242008");
    void sendWindowId(unsigned long long id, unsigned short windowId) __asm__("FUN_09242290");

private:
    int markResult(unsigned long long id, CHBParameter *parameter) __asm__("FUN_080ad720");
};

void CHBFunctionDynArrayIns::createParams(CHBMethodSession *session)
{
    if (session) {
        CHBParaUInt16 *tag = new CHBParaUInt16(0, uint16Range);
        session->m_parameters.append(tag);
        CHBParaStream *records = new CHBParaStream();
        session->m_parameters.append(records);
        CHBParaUInt16 *functionId = new CHBParaUInt16(0, uint16Range);
        session->m_parameters.append(functionId);
        CHBParaUInt16 *count = new CHBParaUInt16(0, uint16Range);
        session->m_parameters.append(count);
        session->m_startResultAckParams.append(functionId);
        session->m_startResultAckParams.append(tag);
        session->m_startResultAckParams.append(count);
        session->m_startResultAckParams.append(records);
        session->m_124.resize(4, 0);
    }
}

void CHBFunctionDynArrayDel::createParams(CHBMethodSession *session)
{
    if (session) {
        CHBParaUInt16 *tag = new CHBParaUInt16(0, uint16Range);
        session->m_parameters.append(tag);
        CHBParaUInt16 *functionId = new CHBParaUInt16(0, countRange);
        session->m_parameters.append(functionId);
        CHBParaUInt16 *count = new CHBParaUInt16(0, uint16Range);
        session->m_parameters.append(count);
        session->m_startResultAckParams.append(functionId);
        session->m_startResultAckParams.append(tag);
        session->m_startResultAckParams.append(count);
        session->m_startAckParams.append(functionId);
        session->m_startAckParams.append(tag);
        session->m_startAckParams.append(count);
        session->m_124.resize(3, 0);
    }
}

void CHBFunctionCreateArrayWindow::createParams(CHBMethodSession *session)
{
    if (session) {
        CHBParaUInt16 *size = new CHBParaUInt16(0, uint16Range);
        session->m_parameters.append(size);
        CHBParaUInt16 *functionId = new CHBParaUInt16(0, uint16Range);
        session->m_parameters.append(functionId);
        CHBParaUInt16 *windowId = new CHBParaUInt16(0, uint16Range);
        session->m_parameters.append(windowId);
        CHBParaUInt8 *mode = new CHBParaUInt8(1, flagRange);
        session->m_parameters.append(mode);
        session->m_resultParams.append(windowId);
        session->m_startResultAckParams.append(functionId);
        session->m_startResultAckParams.append(size);
        session->m_startResultAckParams.append(mode);
        session->m_resultMask.resize(1, 0);
        session->m_124.resize(3, 0);
    }
}

int CHBFunctionCreateArrayWindow::setWindowId(unsigned long long id, unsigned short windowId)
{
    int isSet = 0;
    CHBMethodSession *current = session(id);
    CHBParameterList *parameters = &current->m_resultParams;
    if (static_cast<CHBWindowIdParameter *>(parameters->at(0))->setValue(windowId)) {
        if (markResult(id, parameters->at(0))) {
            current->m_resultMask.set(0);
            isSet = 1;
        }
    }
    return isSet;
}

void CHBFunctionCreateArrayWindow::sendWindowId(unsigned long long id, unsigned short windowId)
{
    if (setWindowId(id, windowId))
        finishSession(id);
}
