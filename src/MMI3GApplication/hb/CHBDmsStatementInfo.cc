/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN19CHBDmsStatementInfoC1ERK14CDmsStringList13CDmsStatementiiii=0x08316238 _ZN19CHBDmsStatementInfoC1ERK14CDmsStringList=0x083162b8 _ZN19CHBDmsStatementInfoC1Ev=0x083162fc _ZN12CHBDmsSharedI19CHBDmsStatementDataE6addRefEv=0x08315c34 _ZN12CHBDmsSharedI19CHBDmsStatementDataE7releaseEv=0x08316190 _ZN15CHBDmsSharedPtrI19CHBDmsStatementDataEC1EPS0_=0x08315bf0 _ZN13CDmsStatementC1ERKS_=0x08309d88 _ZN13CDmsStatementD1Ev=0x083078fc _ZN19CHBDmsStatementDataC1ERK14CDmsStringList=0x08315b9c _ZN19CHBDmsStatementDataC1ERK14CDmsStringList13CDmsStatementiiii=0x08315eb0 _ZN19CHBDmsStatementDataC1Ev=0x08315b64 _ZN12CHBDmsSharedI19CHBDmsStatementDataEC1EPS0_=0x08315bdc _ZN12CHBDmsSharedI19CHBDmsStatementDataED1Ev=0x08316164 _ZN14CDmsStringListC1ERKS_=0x0806c508 _ZN19CHBDmsStatementDataD1Ev=0x08315f2c _ZN15CHBDmsSharedPtrI19CHBDmsStatementDataED1Ev=0x083161f8 _ZNK15CHBDmsSharedPtrI19CHBDmsStatementDataE3getEv=0x08315c5c _ZN15CHBDmsSharedPtrI19CHBDmsStatementDataE4dataEv=0x08315cb4 _ZN19CHBDmsStatementDataC1ERKS_=0x08315e74 */
#define CHBDMSSHAREDPTR_EXT
#include "CHBDmsStatementInfo.h"

template class CHBDmsShared<CHBDmsStatementData>;
template class CHBDmsSharedPtr<CHBDmsStatementData>;

CHBDmsStatementData::CHBDmsStatementData(const CDmsStringList &tables, CDmsStatement statement, int a, const int b,
                                         int e, int flags)
    : m_statement(statement), m_tables(tables), m_a(a), m_b(b), m_e(e), m_flags(flags)
{
}

CHBDmsStatementInfo::CHBDmsStatementInfo(const CDmsStringList &tables, CDmsStatement statement, int a, int b, int e,
                                         int flags)
    : m_data(new CHBDmsStatementData(tables, statement, a, b, e, flags))
{
}

CHBDmsStatementInfo::CHBDmsStatementInfo(const CDmsStringList &tables)
    : m_data(new CHBDmsStatementData(tables))
{
}

CHBDmsStatementInfo::CHBDmsStatementInfo() : m_data(new CHBDmsStatementData)
{
}

CHBDmsStatementInfo &CHBDmsStatementInfo::assign(const CHBDmsStatementInfo &info)
{
    m_data.assign(info.m_data);
    return *this;
}

void CHBDmsStatementInfo::setNotify(int notify)
{
    CHBDmsSharedPtr<CHBDmsStatementData> data(new CHBDmsStatementData(*m_data.get()));
    data.data()->setFlags(notify);
    assign(*(CHBDmsStatementInfo *)&data);
}
