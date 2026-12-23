/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZN17CDeviationRequestC1Ev=0x08e3df6c _ZN17CDeviationRequestD1Ev=0x08e3dfdc _ZN17CDeviationRequestD0Ev=0x08e3e040 _ZTV17CDeviationRequest=0x0986a0fc _ZN17CDeviationRequestaSERKS_=0x08e3e184 _ZN22CNavDeviationParameterC1Ev=0x08e3e478 _ZN22CNavDeviationParameterD1Ev=0x08e3e4c0 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 */
#include "navStreamObject.h"

#pragma interface

void *operator new[](unsigned size) throw();

class CNavDeviationParameter {
public:
    CNavDeviationParameter();
    virtual ~CNavDeviationParameter();
    virtual bool v2();
    virtual bool read(CNavDataBuffer &buffer);
    virtual bool write(CNavDataBuffer &buffer) const;
    CNavDeviationParameter &operator=(const CNavDeviationParameter &other) __asm__("FUN_08e3f0fc");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e3e890");

private:
    CNavDataBuffer *m_buffer;
};

class CDeviationRequest {
public:
    enum { MAXIMUM = 1024, INITIAL_CAPACITY = 4 };

    CDeviationRequest();
    virtual ~CDeviationRequest();
    virtual bool read(CNavDataBuffer &buffer);
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e3e374");
    CDeviationRequest &operator=(const CDeviationRequest &other);
    int count() const __asm__("FUN_08e3e0ac");
    const CNavDeviationParameter &at(int index) const __asm__("FUN_08e3e1f0");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e3e21c");

private:
    void copy(const CDeviationRequest &other) __asm__("FUN_08e3e0d0");

    CNavDeviationParameter m_default;
    int m_count;
    int m_capacity;
    CNavDeviationParameter *m_parameters;
};

CDeviationRequest::CDeviationRequest()
    : m_count(0), m_capacity(INITIAL_CAPACITY), m_parameters(0)
{
    m_parameters = new CNavDeviationParameter[INITIAL_CAPACITY];
    if (!m_parameters)
        m_capacity = 0;
}

CDeviationRequest::~CDeviationRequest()
{
    if (m_parameters)
        delete[] m_parameters;
    m_parameters = 0;
    m_count = 0;
    m_capacity = 0;
}

void CDeviationRequest::copy(const CDeviationRequest &other)
{
    if (!m_parameters && other.m_parameters) {
        int count = other.count();
        m_capacity = count;
        m_parameters = new CNavDeviationParameter[count];
        if (!m_parameters)
            m_capacity = 0;
        else {
            for (int i = 0; i < count; i++)
                m_parameters[i] = other.m_parameters[i];
            m_count = count;
        }
    } else
        m_count = 0;
}

CDeviationRequest &CDeviationRequest::operator=(const CDeviationRequest &other)
{
    if (this != &other) {
        if (m_parameters) {
            delete[] m_parameters;
            m_parameters = 0;
        }
        m_count = 0;
        m_capacity = 0;
        copy(other);
    }
    return *this;
}

const CNavDeviationParameter &CDeviationRequest::at(int index) const
{
    if (index >= 0 && index < m_count && m_parameters)
        return m_parameters[index];
    return m_default;
}

bool CDeviationRequest::readFromStream(const CMostPayload &payload)
{
    bool isRead = true;
    CHBByteReader reader(payload);
    reader.readCount(m_count);
    if ((unsigned)m_count > MAXIMUM) {
        m_count = 0;
        isRead = false;
    }
    if (m_capacity < m_count) {
        if (m_parameters)
            delete[] m_parameters;
        m_parameters = 0;
        m_capacity = m_count;
        if (m_count)
            m_parameters = new CNavDeviationParameter[m_count];
        if (!m_parameters) {
            m_count = 0;
            m_capacity = 0;
            isRead = false;
        }
    }
    if (isRead && m_parameters) {
        bool isFailed = false;
        for (int i = 0; i < m_count && !isFailed; i++) {
            if (!m_parameters[i].readFromStream(payload)) {
                isRead = false;
                isFailed = true;
            }
        }
    }
    if (reader.isReadErr())
        isRead = false;
    if (!isRead)
        m_count = 0;
    return isRead;
}

bool CDeviationRequest::write(CNavDataBuffer &buffer) const
{
    bool isWritten = true;
    if (m_parameters) {
        buffer.writeCount(m_count);
        for (int i = 0; i < m_count; i++)
            m_parameters[i].write(buffer);
    } else {
        isWritten = false;
        buffer.writeCount(0);
    }
    return isWritten;
}
