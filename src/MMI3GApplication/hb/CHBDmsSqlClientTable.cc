/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN16CHBDmsFacadeBaseC2Ev=0x08f6017c _ZN16CHBDmsFacadeBaseD2Ev=0x08f601a0 _ZN20CHBDmsSqlClientViewsC1Ei=0x08f5b8d0 _ZN20CHBDmsSqlClientViewsD1Ev=0x0805f374 _ZN17CHBDmsTableStatesC1Ei=0x08f5ccd8 _ZN17CHBDmsTableStatesD1Ev=0x08f5cc80 _ZTV20CHBDmsSqlClientTable=0x099302e8 _ZN20CHBDmsSqlClientTableC1ERK9CHBString=0x08f5cd48 _ZN20CHBDmsSqlClientTableD1Ev=0x08f5cf98 _ZN20CHBDmsSqlClientTableD0Ev=0x08f5cee4 */
#include "CHBDmsSqlClientFacadeTypes.h"

extern const char sourceFileDmsSqlClientTable[] __asm__("s_099302fc");

int isEqual(const CHBString &a, const CHBString &b) __asm__("FUN_0806d7e8");

class CHBDmsSqlClientViewUpdater {
public:
    void update(const CHBDmsTableState &table, int force) __asm__("FUN_08f5e1f8");
};

CHBDmsSqlClientTable::CHBDmsSqlClientTable(const CHBString &name)
    : m_eventType(0), m_eventId(-1), m_proxy(0), m_views(5), m_tables(5), m_attached(0), m_name(name)
{
    m_proxy = hbDmsSqlProxyClient(m_name.c_str());
    if (!m_proxy)
        hbAssertFailed(35, sourceFileDmsSqlClientTable);
}

CHBDmsSqlClientTable::~CHBDmsSqlClientTable()
{
    if (!m_proxy) {
        hbAssertFailed(41, sourceFileDmsSqlClientTable);
    } else {
        m_proxy->removeListener(this);
        hbDmsReleaseSqlProxyClient(m_proxy);
        m_proxy = 0;
    }
    for (int i = 0; i < m_views.count(); i++)
        delete m_views[i];
}

int CHBDmsSqlClientTable::find(const CHBString &table)
{
    for (int i = 0; i < m_tables.count(); i++)
        if (isEqual(m_tables[i].m_name, table))
            return i;
    return -1;
}

void CHBDmsSqlClientTable::updateViews(const CHBDmsTableState &table)
{
    for (int i = 0; i < m_views.count(); i++)
        ((CHBDmsSqlClientViewUpdater *)m_views[i])->update(table, 1);
}
