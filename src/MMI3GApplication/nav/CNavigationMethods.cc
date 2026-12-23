/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN17CHBFunctionMethodC2Ev=0x080ab738 _ZN13CHBParaNumberC1EaRK17CHBParaNumberInfo=0x0809c8cc _ZN13CHBParaNumberC1EhRK17CHBParaNumberInfo=0x0809ca50 _ZN13CHBParaNumberC1EiRK17CHBParaNumberInfo=0x0809cdf4 _ZN13CHBParaNumberC1EjRK17CHBParaNumberInfo=0x0809cf20 _ZN13CHBParaNumberC1EsRK17CHBParaNumberInfo=0x0809cb14 _ZN13CHBParaNumberC1EtRK17CHBParaNumberInfo=0x0809cc98 _ZN11CHBParaBoolC1Ei=0x0809e614 _ZN13CHBParaStreamC1Ev=0x0809b87c _ZN13CHBParaStreamC1Ej=0x0809b8c0 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN22CNavigationFunction103C1Ev=0x08df6614 _ZTV22CNavigationFunction103=0x0985c038 _ZN22CNavigationFunction23DC1Ev=0x08df8994 _ZTV22CNavigationFunction23D=0x0985c760 _ZN22CNavigationFunctionF31C1Ev=0x08df99a0 _ZTV22CNavigationFunctionF31=0x0985c8e8 _ZN22CNavigationFunction444C1Ev=0x08dfb86c _ZTV22CNavigationFunction444=0x0985cc50 _ZN22CNavigationFunctionF45C1Ev=0x08dfbad8 _ZTV22CNavigationFunctionF45=0x0985cce8 _ZN22CNavigationFunction450C1Ev=0x08dfc6a0 _ZTV22CNavigationFunction450=0x0985ce70 _ZN22CNavigationFunction251C1Ev=0x08dfcba0 _ZTV22CNavigationFunction251=0x0985cf08 _ZN22CNavigationFunction452C1Ev=0x08dfd054 _ZTV22CNavigationFunction452=0x0985cfa0 _ZN22CNavigationFunction253C1Ev=0x08dfd494 _ZTV22CNavigationFunction253=0x0985d038 _ZN22CNavigationFunction254C1Ev=0x08dfdae4 _ZTV22CNavigationFunction254=0x0985d0d0 _ZN22CNavigationFunction255C1Ev=0x08dfe2a8 _ZTV22CNavigationFunction255=0x0985d168 _ZN22CNavigationFunction456C1Ev=0x08dfeac4 _ZTV22CNavigationFunction456=0x0985d200 _ZN22CNavigationFunctionF52C1Ev=0x08dfef78 _ZTV22CNavigationFunctionF52=0x0985d298 _ZN22CNavigationFunction260C1Ev=0x08dff75c _ZTV22CNavigationFunction260=0x0985d420 _ZN22CNavigationFunctionF60C1Ev=0x08dffc20 _ZTV22CNavigationFunctionF60=0x0985d4b8 */
#include "CNavigationFunctions.h"

CNavigationFunction103::CNavigationFunction103()
    : m_item1((unsigned char)0, navigationInfo1),
      m_item2((unsigned char)0, uint8Info)
{
    CHBFunctionBase::m_4[0] = 1;
    CHBFunctionBase::m_4[1] = 0;
    m_repliesToSender = 1;
    m_functionId = 0x103;
    m_processingInterval = 0;
    m_292 = 0;
    m_processingTimeout = 0;
    m_20 = 0x9804;
    m_resultParams.reserve(2);
    m_resultParams.append(&m_item2);
    m_resultParams.append(&m_item1);
    m_startParams.reserve(0);
    m_176.reserve(2);
    m_176.append(&m_item2);
    m_176.append(&m_item1);
    m_abortParams.reserve(0);
    m_resultMask.resize(2, 0);
}

CNavigationFunction23D::CNavigationFunction23D()
    : m_item1((unsigned char)0, navigationInfo5)
{
    CHBFunctionBase::m_4[0] = 1;
    CHBFunctionBase::m_4[1] = 0;
    m_repliesToSender = 1;
    m_functionId = 0x23d;
    m_processingInterval = 0;
    m_292 = 0;
    m_processingTimeout = 0;
    m_20 = 0x9004;
    m_resultParams.reserve(1);
    m_resultParams.append(&m_item1);
    m_startParams.reserve(0);
    m_176.reserve(1);
    m_176.append(&m_item1);
    m_abortParams.reserve(0);
    m_resultMask.resize(1, 0);
}

CNavigationFunctionF31::CNavigationFunctionF31()
    : m_item1((unsigned short)0, uint16Info)
{
    CHBFunctionBase::m_4[0] = 1;
    CHBFunctionBase::m_4[1] = 0;
    m_repliesToSender = 1;
    m_functionId = 0xf31;
    m_processingInterval = 0;
    m_292 = 0;
    m_processingTimeout = 0;
    m_20 = 0x9004;
    m_resultParams.reserve(1);
    m_startParams.reserve(0);
    m_176.reserve(1);
    m_176.append(&m_item1);
    m_abortParams.reserve(0);
    m_resultMask.resize(1, 0);
}

CNavigationFunction444::CNavigationFunction444()
    : m_item1(1024u)
{
    CHBFunctionBase::m_4[0] = 1;
    CHBFunctionBase::m_4[1] = 0;
    m_repliesToSender = 1;
    m_functionId = 0x444;
    m_processingInterval = 0;
    m_292 = 0;
    m_processingTimeout = 0;
    m_20 = 0x9804;
    m_resultParams.reserve(1);
    m_resultParams.append(&m_item1);
    m_startParams.reserve(0);
    m_176.reserve(1);
    m_abortParams.reserve(0);
    m_resultMask.resize(1, 0);
}

CNavigationFunctionF45::CNavigationFunctionF45()
    : m_item1(4024u),
      m_item2(4024u)
{
    CHBFunctionBase::m_4[0] = 1;
    CHBFunctionBase::m_4[1] = 0;
    m_repliesToSender = 1;
    m_functionId = 0xf45;
    m_processingInterval = 0;
    m_292 = 0;
    m_processingTimeout = 0;
    m_20 = 0x9004;
    m_resultParams.reserve(1);
    m_resultParams.append(&m_item2);
    m_startParams.reserve(0);
    m_176.reserve(1);
    m_176.append(&m_item1);
    m_abortParams.reserve(0);
    m_resultMask.resize(1, 0);
}

CNavigationFunction450::CNavigationFunction450()
    : m_item1((short)-32768, int16Info),
      m_item2((unsigned short)0, uint16Info),
      m_item3(CHBString(), 255, 0, 0, 0, '?')
{
    CHBFunctionBase::m_4[0] = 1;
    CHBFunctionBase::m_4[1] = 0;
    m_repliesToSender = 1;
    m_functionId = 0x450;
    m_processingInterval = 0;
    m_292 = 0;
    m_processingTimeout = 0;
    m_20 = 0xb704;
    m_resultParams.reserve(1);
    m_resultParams.append(&m_item3);
    m_startParams.reserve(0);
    m_176.reserve(1);
    m_176.append(&m_item2);
    m_abortParams.reserve(0);
    m_resultMask.resize(1, 0);
}

void CNavigationFunction450::initializeSession(CHBMethodSession *session)
{
    if (session) {
        CHBParameter *parameter1 = new CHBParaNumber((unsigned short)0, uint16Info);
        session->m_parameters.append(parameter1);
        CHBParameter *parameter2 = new CHBParaString(CHBString(), 255, 0, 0, 0, '?');
        session->m_parameters.append(parameter2);
        session->m_resultParams.reserve(2);
        session->m_resultParams.append(parameter2);
        session->m_startAckParams.reserve(2);
        session->m_startAckParams.append(parameter1);
        session->m_startResultAckParams.reserve(0);
        session->m_abortAckParams.reserve(0);
        session->m_resultMask.resize(2, 0);
    }
}

int CNavigationFunction450::setResult0(unsigned long long id, const CHBString &value)
{
    int isSet = 0;
    CHBMethodSession *found = session(id);
    if (found) {
        if (static_cast<CHBParaString *>(found->m_resultParams.at(0))->setValueString(value) &&
            setResultChanged(id, found->m_resultParams.at(0))) {
            isSet = 1;
            if (!found->m_resultMask.isSet(0))
                found->m_resultMask.set(0);
        }
    }
    return isSet;
}

CNavigationFunction251::CNavigationFunction251()
    : m_item1((short)-32768, int16Info),
      m_item2(1023u),
      m_item3(1023u)
{
    CHBFunctionBase::m_4[0] = 1;
    CHBFunctionBase::m_4[1] = 0;
    m_repliesToSender = 1;
    m_functionId = 0x251;
    m_processingInterval = 0;
    m_292 = 0;
    m_processingTimeout = 0;
    m_20 = 0xb704;
    m_resultParams.reserve(1);
    m_resultParams.append(&m_item3);
    m_startParams.reserve(0);
    m_176.reserve(1);
    m_176.append(&m_item2);
    m_abortParams.reserve(0);
    m_resultMask.resize(1, 0);
}

void CNavigationFunction251::initializeSession(CHBMethodSession *session)
{
    if (session) {
        CHBParameter *parameter1 = new CHBParaStream(1023u);
        session->m_parameters.append(parameter1);
        CHBParameter *parameter2 = new CHBParaStream(1023u);
        session->m_parameters.append(parameter2);
        session->m_resultParams.reserve(2);
        session->m_resultParams.append(parameter2);
        session->m_startAckParams.reserve(2);
        session->m_startAckParams.append(parameter1);
        session->m_startResultAckParams.reserve(0);
        session->m_abortAckParams.reserve(0);
        session->m_resultMask.resize(2, 0);
    }
}

int CNavigationFunction251::setResult0(unsigned long long id, const CHBMessageStream &value)
{
    int isSet = 0;
    CHBMethodSession *found = session(id);
    if (found) {
        if (static_cast<CHBParaStream *>(found->m_resultParams.at(0))->setValue(value) &&
            setResultChanged(id, found->m_resultParams.at(0))) {
            isSet = 1;
            if (!found->m_resultMask.isSet(0))
                found->m_resultMask.set(0);
        }
    }
    return isSet;
}

CNavigationFunction452::CNavigationFunction452()
    : m_item1((short)-32768, int16Info),
      m_item2(1024u)
{
    CHBFunctionBase::m_4[0] = 1;
    CHBFunctionBase::m_4[1] = 0;
    m_repliesToSender = 1;
    m_functionId = 0x452;
    m_processingInterval = 0;
    m_292 = 0;
    m_processingTimeout = 0;
    m_20 = 0xb704;
    m_resultParams.reserve(1);
    m_resultParams.append(&m_item2);
    m_startParams.reserve(0);
    m_176.reserve(1);
    m_176.append(&m_item2);
    m_abortParams.reserve(0);
    m_resultMask.resize(1, 0);
}

void CNavigationFunction452::initializeSession(CHBMethodSession *session)
{
    if (session) {
        CHBParameter *parameter1 = new CHBParaStream(1024u);
        session->m_parameters.append(parameter1);
        session->m_resultParams.reserve(2);
        session->m_resultParams.append(parameter1);
        session->m_startAckParams.reserve(2);
        session->m_startAckParams.append(parameter1);
        session->m_startResultAckParams.reserve(0);
        session->m_abortAckParams.reserve(0);
        session->m_resultMask.resize(2, 0);
    }
}

int CNavigationFunction452::setResult0(unsigned long long id, const CHBMessageStream &value)
{
    int isSet = 0;
    CHBMethodSession *found = session(id);
    if (found) {
        if (static_cast<CHBParaStream *>(found->m_resultParams.at(0))->setValue(value) &&
            setResultChanged(id, found->m_resultParams.at(0))) {
            isSet = 1;
            if (!found->m_resultMask.isSet(0))
                found->m_resultMask.set(0);
        }
    }
    return isSet;
}

CNavigationFunction253::CNavigationFunction253()
    : m_item1((short)-32768, int16Info),
      m_item2(1024u),
      m_item3(0u, uint32Info),
      m_item4(0)
{
    CHBFunctionBase::m_4[0] = 1;
    CHBFunctionBase::m_4[1] = 0;
    m_repliesToSender = 1;
    m_functionId = 0x253;
    m_processingInterval = 0;
    m_292 = 0;
    m_processingTimeout = 0;
    m_20 = 0xb704;
    m_resultParams.reserve(2);
    m_resultParams.append(&m_item3);
    m_resultParams.append(&m_item4);
    m_startParams.reserve(0);
    m_176.reserve(1);
    m_176.append(&m_item2);
    m_abortParams.reserve(0);
    m_resultMask.resize(2, 0);
}

void CNavigationFunction253::initializeSession(CHBMethodSession *session)
{
    if (session) {
        CHBParameter *parameter1 = new CHBParaStream(1024u);
        session->m_parameters.append(parameter1);
        CHBParameter *parameter2 = new CHBParaNumber(0u, uint32Info);
        session->m_parameters.append(parameter2);
        CHBParameter *parameter3 = new CHBParaBool(0);
        session->m_parameters.append(parameter3);
        session->m_resultParams.reserve(3);
        session->m_resultParams.append(parameter2);
        session->m_resultParams.append(parameter3);
        session->m_startAckParams.reserve(2);
        session->m_startAckParams.append(parameter1);
        session->m_startResultAckParams.reserve(0);
        session->m_abortAckParams.reserve(0);
        session->m_resultMask.resize(3, 0);
    }
}

int CNavigationFunction253::setResult0(unsigned long long id, unsigned value)
{
    int isSet = 0;
    CHBMethodSession *found = session(id);
    if (found) {
        if (static_cast<CHBParaNumber *>(found->m_resultParams.at(0))->set(value) &&
            setResultChanged(id, found->m_resultParams.at(0))) {
            isSet = 1;
            if (!found->m_resultMask.isSet(0))
                found->m_resultMask.set(0);
        }
    }
    return isSet;
}

int CNavigationFunction253::setResult1(unsigned long long id, int value)
{
    int isSet = 0;
    CHBMethodSession *found = session(id);
    if (found) {
        if (static_cast<CHBParaBool *>(found->m_resultParams.at(1))->set(value) &&
            setResultChanged(id, found->m_resultParams.at(1))) {
            isSet = 1;
            if (!found->m_resultMask.isSet(1))
                found->m_resultMask.set(1);
        }
    }
    return isSet;
}

CNavigationFunction254::CNavigationFunction254()
    : m_item1((short)-32768, int16Info),
      m_item2(1024u),
      m_item3((unsigned char)0, uint8Info),
      m_item4((unsigned char)0, navigationInfo17),
      m_item5(2048u)
{
    CHBFunctionBase::m_4[0] = 1;
    CHBFunctionBase::m_4[1] = 0;
    m_repliesToSender = 1;
    m_functionId = 0x254;
    m_processingInterval = 0;
    m_292 = 0;
    m_processingTimeout = 0;
    m_20 = 0xb704;
    m_resultParams.reserve(3);
    m_resultParams.append(&m_item3);
    m_resultParams.append(&m_item4);
    m_resultParams.append(&m_item5);
    m_startParams.reserve(0);
    m_176.reserve(1);
    m_176.append(&m_item2);
    m_abortParams.reserve(0);
    m_resultMask.resize(3, 0);
}

void CNavigationFunction254::initializeSession(CHBMethodSession *session)
{
    if (session) {
        CHBParameter *parameter1 = new CHBParaStream(1024u);
        session->m_parameters.append(parameter1);
        CHBParameter *parameter2 = new CHBParaNumber((unsigned char)0, uint8Info);
        session->m_parameters.append(parameter2);
        CHBParameter *parameter3 = new CHBParaNumber((unsigned char)0, navigationInfo17);
        session->m_parameters.append(parameter3);
        CHBParameter *parameter4 = new CHBParaStream(2048u);
        session->m_parameters.append(parameter4);
        session->m_resultParams.reserve(4);
        session->m_resultParams.append(parameter2);
        session->m_resultParams.append(parameter3);
        session->m_resultParams.append(parameter4);
        session->m_startAckParams.reserve(2);
        session->m_startAckParams.append(parameter1);
        session->m_startResultAckParams.reserve(0);
        session->m_abortAckParams.reserve(0);
        session->m_resultMask.resize(4, 0);
    }
}

int CNavigationFunction254::setResult0(unsigned long long id, unsigned char value)
{
    int isSet = 0;
    CHBMethodSession *found = session(id);
    if (found) {
        if (static_cast<CHBParaNumber *>(found->m_resultParams.at(0))->set(value) &&
            setResultChanged(id, found->m_resultParams.at(0))) {
            isSet = 1;
            if (!found->m_resultMask.isSet(0))
                found->m_resultMask.set(0);
        }
    }
    return isSet;
}

int CNavigationFunction254::setResult1(unsigned long long id, int value)
{
    int isSet = 0;
    CHBMethodSession *found = session(id);
    if (found) {
        if (static_cast<CHBParaNumber *>(found->m_resultParams.at(1))->set((unsigned char)value) &&
            setResultChanged(id, found->m_resultParams.at(1))) {
            isSet = 1;
            if (!found->m_resultMask.isSet(1))
                found->m_resultMask.set(1);
        }
    }
    return isSet;
}

int CNavigationFunction254::setResult2(unsigned long long id, const CHBMessageStream &value)
{
    int isSet = 0;
    CHBMethodSession *found = session(id);
    if (found) {
        if (static_cast<CHBParaStream *>(found->m_resultParams.at(2))->setValue(value) &&
            setResultChanged(id, found->m_resultParams.at(2))) {
            isSet = 1;
            if (!found->m_resultMask.isSet(2))
                found->m_resultMask.set(2);
        }
    }
    return isSet;
}

CNavigationFunction255::CNavigationFunction255()
    : m_item1((short)-32768, int16Info),
      m_item2(1024u),
      m_item3(CHBString(), 255, 0, 0, 0, '?'),
      m_item4(CHBString(), 255, 0, 0, 0, '?'),
      m_item5(0)
{
    CHBFunctionBase::m_4[0] = 1;
    CHBFunctionBase::m_4[1] = 0;
    m_repliesToSender = 1;
    m_functionId = 0x255;
    m_processingInterval = 0;
    m_292 = 0;
    m_processingTimeout = 0;
    m_20 = 0xb704;
    m_resultParams.reserve(3);
    m_resultParams.append(&m_item3);
    m_resultParams.append(&m_item4);
    m_resultParams.append(&m_item5);
    m_startParams.reserve(0);
    m_176.reserve(1);
    m_176.append(&m_item2);
    m_abortParams.reserve(0);
    m_resultMask.resize(3, 0);
}

void CNavigationFunction255::initializeSession(CHBMethodSession *session)
{
    if (session) {
        CHBParameter *parameter1 = new CHBParaStream(1024u);
        session->m_parameters.append(parameter1);
        CHBParameter *parameter2 = new CHBParaString(CHBString(), 255, 0, 0, 0, '?');
        session->m_parameters.append(parameter2);
        CHBParameter *parameter3 = new CHBParaString(CHBString(), 255, 0, 0, 0, '?');
        session->m_parameters.append(parameter3);
        CHBParameter *parameter4 = new CHBParaBool(0);
        session->m_parameters.append(parameter4);
        session->m_resultParams.reserve(4);
        session->m_resultParams.append(parameter2);
        session->m_resultParams.append(parameter3);
        session->m_resultParams.append(parameter4);
        session->m_startAckParams.reserve(2);
        session->m_startAckParams.append(parameter1);
        session->m_startResultAckParams.reserve(0);
        session->m_abortAckParams.reserve(0);
        session->m_resultMask.resize(4, 0);
    }
}

int CNavigationFunction255::setResult0(unsigned long long id, const CHBString &value)
{
    int isSet = 0;
    CHBMethodSession *found = session(id);
    if (found) {
        if (static_cast<CHBParaString *>(found->m_resultParams.at(0))->setValueString(value) &&
            setResultChanged(id, found->m_resultParams.at(0))) {
            isSet = 1;
            if (!found->m_resultMask.isSet(0))
                found->m_resultMask.set(0);
        }
    }
    return isSet;
}

int CNavigationFunction255::setResult1(unsigned long long id, const CHBString &value)
{
    int isSet = 0;
    CHBMethodSession *found = session(id);
    if (found) {
        if (static_cast<CHBParaString *>(found->m_resultParams.at(1))->setValueString(value) &&
            setResultChanged(id, found->m_resultParams.at(1))) {
            isSet = 1;
            if (!found->m_resultMask.isSet(1))
                found->m_resultMask.set(1);
        }
    }
    return isSet;
}

int CNavigationFunction255::setResult2(unsigned long long id, int value)
{
    int isSet = 0;
    CHBMethodSession *found = session(id);
    if (found) {
        if (static_cast<CHBParaBool *>(found->m_resultParams.at(2))->set(value) &&
            setResultChanged(id, found->m_resultParams.at(2))) {
            isSet = 1;
            if (!found->m_resultMask.isSet(2))
                found->m_resultMask.set(2);
        }
    }
    return isSet;
}

CNavigationFunction456::CNavigationFunction456()
    : m_item1((short)-32768, int16Info),
      m_item2(1024u),
      m_item3(1024u)
{
    CHBFunctionBase::m_4[0] = 1;
    CHBFunctionBase::m_4[1] = 0;
    m_repliesToSender = 1;
    m_functionId = 0x456;
    m_processingInterval = 0;
    m_292 = 0;
    m_processingTimeout = 0;
    m_20 = 0xb704;
    m_resultParams.reserve(1);
    m_resultParams.append(&m_item3);
    m_startParams.reserve(0);
    m_176.reserve(1);
    m_176.append(&m_item2);
    m_abortParams.reserve(0);
    m_resultMask.resize(1, 0);
}

void CNavigationFunction456::initializeSession(CHBMethodSession *session)
{
    if (session) {
        CHBParameter *parameter1 = new CHBParaStream(1024u);
        session->m_parameters.append(parameter1);
        CHBParameter *parameter2 = new CHBParaStream(1024u);
        session->m_parameters.append(parameter2);
        session->m_resultParams.reserve(2);
        session->m_resultParams.append(parameter2);
        session->m_startAckParams.reserve(2);
        session->m_startAckParams.append(parameter1);
        session->m_startResultAckParams.reserve(0);
        session->m_abortAckParams.reserve(0);
        session->m_resultMask.resize(2, 0);
    }
}

int CNavigationFunction456::setResult0(unsigned long long id, const CHBMessageStream &value)
{
    int isSet = 0;
    CHBMethodSession *found = session(id);
    if (found) {
        if (static_cast<CHBParaStream *>(found->m_resultParams.at(0))->setValue(value) &&
            setResultChanged(id, found->m_resultParams.at(0))) {
            isSet = 1;
            if (!found->m_resultMask.isSet(0))
                found->m_resultMask.set(0);
        }
    }
    return isSet;
}

CNavigationFunctionF52::CNavigationFunctionF52()
    : m_item1(1024u),
      m_item2(0)
{
    CHBFunctionBase::m_4[0] = 1;
    CHBFunctionBase::m_4[1] = 0;
    m_repliesToSender = 1;
    m_functionId = 0xf52;
    m_processingInterval = 0;
    m_292 = 0;
    m_processingTimeout = 0;
    m_20 = 0x9804;
    m_resultParams.reserve(1);
    m_resultParams.append(&m_item2);
    m_startParams.reserve(0);
    m_176.reserve(1);
    m_176.append(&m_item1);
    m_abortParams.reserve(0);
    m_resultMask.resize(1, 0);
}

CNavigationFunction260::CNavigationFunction260()
    : m_item1((unsigned short)0, uint16Info),
      m_item2(4024u),
      m_item3((unsigned short)0, uint16Info)
{
    CHBFunctionBase::m_4[0] = 1;
    CHBFunctionBase::m_4[1] = 0;
    m_repliesToSender = 1;
    m_functionId = 0x260;
    m_processingInterval = 0;
    m_292 = 0;
    m_processingTimeout = 0;
    m_20 = 0xbd04;
    m_resultParams.reserve(1);
    m_resultParams.append(&m_item3);
    m_startParams.reserve(0);
    m_176.reserve(1);
    m_176.append(&m_item2);
    m_abortParams.reserve(0);
    m_resultMask.resize(1, 0);
}

void CNavigationFunction260::initializeSession(CHBMethodSession *session)
{
    if (session) {
        CHBParameter *parameter1 = new CHBParaStream(4024u);
        session->m_parameters.append(parameter1);
        CHBParameter *parameter2 = new CHBParaNumber((unsigned short)0, uint16Info);
        session->m_parameters.append(parameter2);
        session->m_resultParams.reserve(2);
        session->m_resultParams.append(parameter2);
        session->m_startAckParams.reserve(2);
        session->m_startAckParams.append(parameter1);
        session->m_startResultAckParams.reserve(0);
        session->m_abortAckParams.reserve(0);
        session->m_resultMask.resize(2, 0);
    }
}

int CNavigationFunction260::setResult0(unsigned long long id, unsigned short value)
{
    int isSet = 0;
    CHBMethodSession *found = session(id);
    if (found) {
        if (static_cast<CHBParaNumber *>(found->m_resultParams.at(0))->set(value) &&
            setResultChanged(id, found->m_resultParams.at(0))) {
            isSet = 1;
            if (!found->m_resultMask.isSet(0))
                found->m_resultMask.set(0);
        }
    }
    return isSet;
}

CNavigationFunctionF60::CNavigationFunctionF60()
    : m_item1((unsigned short)0, uint16Info),
      m_item2((unsigned short)0, uint16Info),
      m_item3((unsigned char)0, uint8Info),
      m_item4(CHBString(), 512, 0, 0, 0, '?'),
      m_item5(4024u),
      m_item6((unsigned short)0, uint16Info)
{
    CHBFunctionBase::m_4[0] = 1;
    CHBFunctionBase::m_4[1] = 0;
    m_repliesToSender = 1;
    m_functionId = 0xf60;
    m_processingInterval = 0;
    m_292 = 0;
    m_processingTimeout = 0;
    m_20 = 0xbd04;
    m_resultParams.reserve(1);
    m_resultParams.append(&m_item6);
    m_startParams.reserve(0);
    m_176.reserve(4);
    m_176.append(&m_item2);
    m_176.append(&m_item3);
    m_176.append(&m_item4);
    m_176.append(&m_item5);
    m_abortParams.reserve(0);
    m_resultMask.resize(1, 0);
}

void CNavigationFunctionF60::initializeSession(CHBMethodSession *session)
{
    if (session) {
        CHBParameter *parameter1 = new CHBParaNumber((unsigned short)0, uint16Info);
        session->m_parameters.append(parameter1);
        CHBParameter *parameter2 = new CHBParaNumber((unsigned char)0, uint8Info);
        session->m_parameters.append(parameter2);
        CHBParameter *parameter3 = new CHBParaString(CHBString(), 512, 0, 0, 0, '?');
        session->m_parameters.append(parameter3);
        CHBParameter *parameter4 = new CHBParaStream(4024u);
        session->m_parameters.append(parameter4);
        CHBParameter *parameter5 = new CHBParaNumber((unsigned short)0, uint16Info);
        session->m_parameters.append(parameter5);
        session->m_resultParams.reserve(2);
        session->m_resultParams.append(parameter5);
        session->m_startAckParams.reserve(5);
        session->m_startAckParams.append(parameter1);
        session->m_startAckParams.append(parameter2);
        session->m_startAckParams.append(parameter3);
        session->m_startAckParams.append(parameter4);
        session->m_startResultAckParams.reserve(0);
        session->m_abortAckParams.reserve(0);
        session->m_resultMask.resize(2, 0);
    }
}
