/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN13CHBThreadInfoC2Ev=0x08058b64 _ZN13CHBThreadInfoC1ERKS_=0x08058bac _ZN19CHBThreadInfoVectorC1EPK18CHBThreadInfoTable=0x080589ec _ZN19CHBThreadInfoVectorD1Ev=0x08058a78 _Znwj=0x080550a0 */
#include "CHBThreadInfoVector.h"

inline void *operator new(unsigned, void *place) throw() { return place; }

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
