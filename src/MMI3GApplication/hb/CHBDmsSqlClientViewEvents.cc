/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN9CHBStringD1Ev=0x08077774 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantC1ERK13CHBVariantMap=0x08328f70 _ZN10CHBVariantD1Ev=0x08305d40 _ZN14CHBVariantListC1Ev=0x08328944 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN13CHBVariantMapC1Ev=0x083274e4 _ZN13CHBVariantMapD1Ev=0x08327464 _ZN7CHBListIiEC1Ei=0x08069378 _ZN7CHBListIiEC1ERKS0_=0x080bbb08 _ZN7CHBListIiED1Ev=0x0804d504 _ZN14CDmsStringListC1Ev=0x080642b0 _ZN14CDmsStringListC1Ei=0x0806c468 _ZN14CDmsStringListC1ERKS_=0x0806c508 _ZN14CDmsStringListD1Ev=0x0804d4b0 _ZN9CDmsWhereC1Ev=0x08328cc4 _ZN9CDmsWhereD1Ev=0x08305d40 _ZN9CDmsOrderC1Ev=0x0810f770 _ZN9CDmsOrderD1Ev=0x08111b6c _ZN10CDmsSelectC1ERK9CHBStringRK14CDmsStringListiRK9CDmsWhereRK9CDmsOrderi=0x08318510 _ZN10CDmsSelectD1Ev=0x08318428 _ZN13CDmsStatementC1Ev=0x08309a08 _ZN13CDmsStatementC1ERKS_=0x08309d88 _ZN13CDmsStatementD1Ev=0x083078fc _ZN19CHBDmsStatementInfoC1ERK14CDmsStringList13CDmsStatementiiii=0x08316238 _ZN19CHBDmsStatementInfoD1Ev=0x08316220 _ZN16CHBDmsTableStateC1Ev=0x0832cfb4 _ZN16CHBDmsTableStateD1Ev=0x0832d01c _ZN16CHBDmsColumnInfoC1ER15CHBDmsResultSet=0x08f614dc _ZThn16_N16CHBDmsViewClient14queryInterfaceEPKv=0x08f5d8bc _ZThn16_N16CHBDmsViewClient5fetchEiii=0x08f5d694 _ZThn16_N16CHBDmsViewClient9fetchFromEi=0x08f5d73c _ZThn16_N16CHBDmsViewClient11addListenerEP18CHBDmsViewListener=0x08f5eba4 _ZThn16_N16CHBDmsViewClient14removeListenerEP18CHBDmsViewListener=0x08f5e7cc _ZThn16_N16CHBDmsViewClient9addTablesERK14CDmsStringList=0x08f5e83c _ZThn16_N16CHBDmsViewClient5queryEPK17CDmsSelectOptionsiii=0x08f5e91c _ZThn20_N16CHBDmsViewClient7onTimerEPK13CHBTimerEvent=0x08f5e134 */
#include "CHBDmsSqlClientView.h"

enum {
    DMS_EVENT_VIEW = 0x80000000,
    DMS_EVENT_NOTIFIED = 0x80000002,
    DMS_EVENT_TABLE = 0xc0000000,
    DMS_EVENT_REPLY = 512,
    DMS_EVENT_CHANGED = 517
};

extern const char sourceFileDmsSqlClientViewEvents[] __asm__("s_09930570");
extern const char textUnknownTimer[] __asm__("s_09930588");
extern const int dmsViewInterfaceId __asm__("d_09d7692c");

void hbAssertFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

void CHBDmsViewClient::release()
{
    bool alive = atomic_sub_value(&m_refs, 1) != 1;
    if (!alive) {
        CHBDmsViewFacade *facade = hbDmsFindFacade(m_name);
        facade->removeView(this);
        facade->release(0, 0);
        delete this;
    }
}

void *CHBDmsViewClient::queryInterface(const void *id)
{
    if (id == &dmsViewInterfaceId)
        return static_cast<CHBDmsView *>(this);
    return 0;
}

int CHBDmsViewClient::fetch(int first, int count, int row)
{
    int request = 0;
    m_info.setRow(row);
    m_info.setRowCount(count);
    m_info.setFirstRow(first);
    if (m_proxy && !m_notified) {
        m_proxy->removeListener(this);
        request = m_proxy->open(this, m_info);
    }
    return request;
}

void CHBDmsViewClient::fetchFrom(int row)
{
    if (m_proxy)
        m_proxy->fetch(this, m_info, row);
}

void CHBDmsViewClient::addListener(CHBDmsViewListener *listener)
{
    int i;
    for (i = 0; i < m_listeners.count(); i++)
        if (m_listeners[i] == listener)
            break;
    if (i >= m_listeners.count())
        m_listeners.append(listener);
}

void CHBDmsViewClient::removeListener(CHBDmsViewListener *listener)
{
    int i;
    for (i = 0; i < m_listeners.count(); i++)
        if (m_listeners[i] == listener)
            break;
    if (i < m_listeners.count())
        m_listeners.remove(i, i);
}

void CHBDmsViewClient::addTables(const CDmsStringList &tables)
{
    if (m_proxy) {
        int isChanged = 0;
        CDmsStringList added;
        CDmsStringList current((const CDmsStringList &)m_info.view());
        for (int i = 0; i < tables.count(); i++) {
            if (current.indexOf(tables.at(i)) < 0) {
                isChanged = 1;
                added.append(tables.at(i));
            }
        }
        if (isChanged && m_table)
            m_table->add(added, this);
        m_info.addTables(tables);
    }
}

int CHBDmsViewClient::query(const CDmsSelectOptions *options, int first, int count, int row)
{
    int request = 0;
    if (m_proxy) {
        CDmsStringList columns(3);
        options->columns(columns);
        CDmsStatement statement(m_info.statement());
        CHBString query;
        int limit = 0;
        if (statement.count() > 0) {
            query = statement[0].query();
            limit = statement[0].flags();
        }
        CDmsSelect select(query, columns, limit, CDmsWhere(), CDmsOrder(), 0);
        CDmsStatement updated;
        updated.set(select);
        CHBDmsStatementInfo info((const CDmsStringList &)m_info.view(), updated, m_info.firstRow(), m_info.tableCount(),
                                 m_info.row(), 0);
        if (count) {
            info.setFirstRow(first);
            info.setRowCount(count);
            info.setRow(row);
        }
        m_info = info;
        m_proxy->removeListener(this);
        if (m_notify && m_info.tableCount() > 0) {
            m_info.setNotify(1);
            request = m_proxy->open(this, m_info);
            m_notified = 1;
        } else {
            request = m_proxy->open(this, m_info);
        }
    }
    return request;
}

void CHBDmsViewClient::onTimer(const CHBTimerEvent *event)
{
    if (timerOwns(event->m_timer, &m_timer))
        notifyState();
    else
        hbAssertFailed(623, sourceFileDmsSqlClientViewEvents, textUnknownTimer);
}

void CHBDmsViewClient::update(const CHBDmsTableState &table, int force)
{
    if (m_proxy) {
        CDmsStringList tables((const CDmsStringList &)m_info.view());
        if (tables.indexOf(table.m_name) >= 0) {
            bool isIgnored = false;
            switch (table.m_state) {
            case 0:
            case 1:
            case 3:
                m_state = 3;
                break;
            case 4:
                m_state = 0;
                break;
            case 2:
                isIgnored = true;
                break;
            default:
                m_state = 1;
                break;
            }
            if (!isIgnored) {
                if (m_state == 0) {
                    for (int i = 0; i < tables.count(); i++) {
                        const CHBString &name = tables[i];
                        if (m_table->state(name) != 4) {
                            isIgnored = true;
                            break;
                        }
                    }
                }
                if (!isIgnored) {
                    if (m_state == 0 && !m_deferred)
                        execute();
                    if (force) {
                        CHBDmsViewFacade *facade = hbDmsFindFacade(m_name);
                        addRef();
                        notifyState();
                        release();
                        facade->release(0, 0);
                    } else if (m_deferred) {
                        m_timer.start(10, 1);
                    } else {
                        m_pending = 1;
                    }
                }
            }
        }
    }
}

void CHBDmsViewClient::processEvent(const CHBDmsEvent *event)
{
    m_eventType = event->m_type;
    m_eventId = event->m_id;
    int state = m_proxy->state();
    CHBDmsStatus status = m_proxy->result().status();
    if (!m_proxy)
        return;
    if (m_eventId == (int)DMS_EVENT_VIEW) {
        CHBDmsViewFacade *facade = hbDmsFindFacade(m_name);
        addRef();
        int request = event->m_request;
        if (m_listener)
            m_listener->onOpened(status, this, request);
        if (m_eventType == DMS_EVENT_REPLY) {
            if (state == 2) {
                CHBDmsResultSet &result = m_proxy->resultSet();
                if (m_notified) {
                    if (result.columnCount() != 0) {
                        CHBVariantList row = readRow(result.m_data, result.m_offsets, 0, result.columnCount());
                        m_rowCount = row.at(0).toUInt();
                    } else {
                        m_rowCount = 0;
                    }
                } else {
                    m_data = result.m_data;
                    m_offsets = result.m_offsets;
                    if (m_columns) {
                        delete m_columns;
                        m_columns = 0;
                    }
                    m_columns = new CHBDmsColumnInfo(result);
                    m_value = m_proxy->value();
                    m_currentRow = -1;
                    m_rows = CHBVariant();
                }
            }
        } else if (m_eventType == DMS_EVENT_CHANGED) {
            m_proxy->open(this, m_info);
        }
        if (m_pending)
            notifyState();
        m_pending = 0;
        if (m_notified) {
            m_notified = 0;
            m_info.setNotify(0);
            m_proxy->open(this, m_info);
        } else {
            if (m_listener) {
                m_listener->onResult(status, this, request);
                m_listener->onResult(status, this);
                m_listener->onChanged(this);
            }
            for (int i = 0; i < m_listeners.count(); i++) {
                if (m_listeners[i]) {
                    CHBDmsViewListener *listener = m_listeners[i];
                    listener->onResult(status, this, request);
                    m_listeners[i]->onChanged(this);
                }
            }
        }
        release();
        facade->release(0, 0);
    } else if (m_eventId == (int)DMS_EVENT_NOTIFIED) {
        if (m_eventType == DMS_EVENT_REPLY) {
            if (state == 2) {
                addRef();
                if (m_listener)
                    m_listener->onNotified(this, status);
                for (int i = 0; i < m_listeners.count(); i++) {
                    if (m_listeners[i]) {
                        CHBDmsViewListener *listener = m_listeners[i];
                        listener->onNotified(this, status);
                    }
                }
                release();
            }
        }
    } else if (m_eventId == (int)DMS_EVENT_TABLE) {
        CHBDmsTableState table;
        int tableEvent = m_proxy->tableEvent();
        table = m_proxy->table();
        if (tableEvent == 2)
            update(table, 1);
    }
}
