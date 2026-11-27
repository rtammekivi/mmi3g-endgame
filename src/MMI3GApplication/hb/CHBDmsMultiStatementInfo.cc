/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN24CHBDmsMultiStatementInfoC1ERK14CDmsStringList18CDmsMultiStatementiii=0x083158e4 _ZN24CHBDmsMultiStatementInfoC1ERK14CDmsStringList=0x0831595c _ZN24CHBDmsMultiStatementInfoC1Ev=0x083159a0 _ZN12CHBDmsSharedI24CHBDmsMultiStatementDataE6addRefEv=0x083152ec _ZN12CHBDmsSharedI24CHBDmsMultiStatementDataE7releaseEv=0x0831583c _ZN15CHBDmsSharedPtrI24CHBDmsMultiStatementDataEC1EPS0_=0x083152a8 _ZN18CDmsMultiStatementC1ERKS_=0x0830a830 _ZN18CDmsMultiStatementD1Ev=0x083079ac _ZN24CHBDmsMultiStatementDataC1ERK14CDmsStringList=0x08315258 _ZN24CHBDmsMultiStatementDataC1ERK14CDmsStringList18CDmsMultiStatementiii=0x083154c4 _ZN24CHBDmsMultiStatementDataC1Ev=0x08315220 _ZN12CHBDmsSharedI24CHBDmsMultiStatementDataEC1EPS0_=0x08315294 _ZN12CHBDmsSharedI24CHBDmsMultiStatementDataED1Ev=0x08315810 _ZN14CDmsStringListC1ERKS_=0x0806c508 _ZN24CHBDmsMultiStatementDataD1Ev=0x083155f8 */
#include "CHBDmsStatementInfo.h"

template class CHBDmsShared<CHBDmsMultiStatementData>;
template class CHBDmsSharedPtr<CHBDmsMultiStatementData>;

CHBDmsMultiStatementData::CHBDmsMultiStatementData(const CDmsStringList &tables, CDmsMultiStatement statement, int y,
                                                   int z, int w)
    : m_statement(statement), m_tables(tables), m_y(y), m_z(z), m_w(w)
{
}

CHBDmsMultiStatementInfo::CHBDmsMultiStatementInfo(const CDmsStringList &tables, CDmsMultiStatement statement, int y,
                                                   int z, int w)
    : m_data(new CHBDmsMultiStatementData(tables, statement, y, z, w))
{
}

CHBDmsMultiStatementInfo::CHBDmsMultiStatementInfo(const CDmsStringList &tables)
    : m_data(new CHBDmsMultiStatementData(tables))
{
}

CHBDmsMultiStatementInfo::CHBDmsMultiStatementInfo() : m_data(new CHBDmsMultiStatementData)
{
}

CHBDmsMultiStatementInfo &CHBDmsMultiStatementInfo::assign(const CHBDmsMultiStatementInfo &info)
{
    m_data.assign(info.m_data);
    return *this;
}
