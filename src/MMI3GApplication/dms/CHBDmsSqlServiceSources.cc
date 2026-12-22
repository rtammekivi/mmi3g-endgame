/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN16CHBDmsStringListC1ERKS_=0x0806c508 _ZN16CHBDmsStringListD1Ev=0x0804d4b0 _ZN17CHBDmsTableChangeC1ERKS_=0x0832cffc _ZN17CHBDmsTableChangeC1Ev=0x0832cfb4 _ZN17CHBDmsTableChangeD1Ev=0x0832d01c _ZN18CHBDmsSourceChangeC1Ev=0x0832fff8 _ZN18CHBDmsSourceChangeD1Ev=0x08330060 */
/* asmtree-syms: */
#include "CHBDmsSqlServiceImpl.h"
#include "CHBDmsSqlServiceEvents.h"

enum {
    DMS_CHANGE_UPDATE = 2,
    DMS_CHANGE_ALL = 3,
    DMS_CHANGE_CLOSED = 4,
    DMS_CHANGE_REMOVED = 5
};

int CHBDmsSqlServiceImpl::sourceIndex(const CHBString &name)
{
    for (int i = 0; i < m_sources.count(); i++) {
        if (m_sources.at(i).m_source == name)
            return i;
    }
    return -1;
}

void CHBDmsSqlServiceImpl::updateSource(const CHBDmsSourceChange &change)
{
    int index = sourceIndex(change.m_source);
    if (index < 0)
        m_sources.append(change);
    else
        m_sources.at(index).m_type = change.m_type;
}

void CHBDmsSqlServiceImpl::refreshSources()
{
    CHBDmsTableChange change;
    CHBDmsSourceChange source;
    for (int i = 0; i < m_sources.count(); i++) {
        change.m_table = m_sources.at(i).m_source;
        int previous = m_sources.at(i).m_type;
        if (isSourceClosed(change.m_table)) {
            if (hasFile(change.m_table)) {
                change.m_type = DMS_CHANGE_CLOSED;
                source.m_type = DMS_CHANGE_CLOSED;
            } else {
                change.m_type = DMS_CHANGE_ALL;
                source.m_type = DMS_CHANGE_REMOVED;
            }
        } else {
            change.m_type = DMS_CHANGE_ALL;
            source.m_type = DMS_CHANGE_ALL;
        }
        if (source.m_type != previous) {
            source.m_source = m_sources.at(i).m_source;
            updateSource(source);
            notifyTable(CHBDmsTableChange(change));
        }
    }
}

void CHBDmsSqlServiceImpl::processEvent(const CHBDmsJobMessage<CHBSqlJobGetSchemaEvent> &message)
{
    const CHBSqlSchemaTable &tables = message.m_event.m_schema.m_tables[0];
    CHBDmsStringList removed(m_files);
    int i;
    for (i = 0; i < tables.count(); i++) {
        if (m_files.indexOf(tables[i].m_name) < 0)
            m_files.append(tables[i].m_name);
        else
            removed.remove(tables[i].m_name);
    }
    for (i = 0; i < removed.count(); i++)
        m_files.remove(removed[i]);
    refreshSources();
}

void CHBDmsSqlServiceImpl::tablesChanged(const CHBDmsStringList &tables)
{
    CHBDmsTableChange change;
    CHBDmsSourceChange source;
    for (int i = 0; i < tables.count(); i++) {
        change.m_table = tables[i];
        source.m_source = tables[i];
        if (isSourceClosed(tables[i])) {
            if (hasFile(tables[i])) {
                change.m_type = DMS_CHANGE_CLOSED;
                source.m_type = DMS_CHANGE_CLOSED;
            } else {
                change.m_type = DMS_CHANGE_ALL;
                source.m_type = DMS_CHANGE_REMOVED;
            }
        } else {
            change.m_type = DMS_CHANGE_ALL;
            source.m_type = DMS_CHANGE_ALL;
        }
        updateSource(source);
        tableChanged(CHBDmsTableChange(change));
    }
}

void CHBDmsSqlServiceImpl::notifyChanges(int request)
{
    int index = m_changedTables.indexOf(request);
    if (index == -1)
        return;
    CHBDmsStringList tables(m_changedTables.at(index).m_tables);
    int i;
    for (i = 0; i < tables.count(); i++) {
        if (sourceIndex(tables[i]) >= 0 && isSourceClosed(tables[i])) {
            CHBDmsTableChange change;
            change.m_table = tables[i];
            change.m_type = DMS_CHANGE_UPDATE;
            tableChanged(CHBDmsTableChange(change));
        }
    }
    for (i = 0; i < tables.count(); i++) {
        if (sourceIndex(tables[i]) >= 0 && isSourceClosed(tables[i])) {
            CHBDmsTableChange change;
            change.m_table = tables[i];
            change.m_type = DMS_CHANGE_CLOSED;
            tableChanged(CHBDmsTableChange(change));
        }
    }
    m_changedTables.remove(index, index);
}
