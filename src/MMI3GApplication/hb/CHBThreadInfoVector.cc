/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBThreadInfoC2Ev=0x08082360 _ZN13CHBThreadInfoC1ERKS_=0x080823a8 _ZN19CHBThreadInfoVectorC1EPK18CHBThreadInfoTable=0x080821b4 _ZN19CHBThreadInfoVectorC1ERKS_=0x08082240 _ZN19CHBThreadInfoVectorD1Ev=0x08082274 _Znwj=0x0807e738 _ZdlPv=0x0807e414 memset=0x0804b7cc */
#include "CHBThreadInfoVector.h"

extern "C" void *memset(void *data, int value, unsigned size);
extern const char noProcessName[] __asm__("s_093d627c");

inline void *operator new(unsigned, void *place) throw() { return place; }

CHBThreadInfo::CHBThreadInfo()
{
    memset(this, 0, sizeof *this);
    m_id = 0x7fff;
    m_threadId = 0;
    m_processId = -2;
    m_priority = -1;
    m_name[0] = 0;
    m_cpuTime = 0;
    m_processName = noProcessName;
}

CHBThreadInfoVector::CHBThreadInfoVector(const CHBThreadInfoTable *table) : m_data(0)
{
    if (table != 0 && table->m_count != 0) {
        m_data = (Data *)operator new(table->m_count * sizeof(CHBThreadInfo) + 8);
        m_data->m_references = 1;
        m_data->m_count = table->m_count;
        for (unsigned i = 0; i < (unsigned)table->m_count; i++)
            new (&m_data->m_items[i]) CHBThreadInfo(table->m_items[i]);
    }
}

CHBThreadInfoVector::CHBThreadInfoVector(const CHBThreadInfoVector &other) : CHBThreadInfo()
{
    share(other);
}

CHBThreadInfoVector::~CHBThreadInfoVector()
{
    release();
}

CHBThreadInfoVector &CHBThreadInfoVector::operator=(const CHBThreadInfoVector &other)
{
    if (m_data != other.m_data) {
        release();
        share(other);
    }
    return *this;
}
