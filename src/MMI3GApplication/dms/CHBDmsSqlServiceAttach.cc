/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -DCHBSTRING_ITERATOR_DECREMENT -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN14CHBSqlDatabaseC1EPKcRK9CHBStringRK14CHBSqlSettingsP15CHBSqlFunctionsP14CHBSqlRecoveryiiP17CHBSqlBusyHandler=0x08325f34 _ZN14CHBSqlSettingsC1Ev=0x0832446e _ZN16CHBDmsStringListC1Ei=0x0806c468 _ZN16CHBDmsStringListD1Ev=0x0804d4b0 _ZN21CHBSqlJobAttachDetachC1EiiP14CHBSqlDatabaseRK9CHBStringS4_=0x083217a4 _ZN21CHBSqlJobOpenDatabaseC1EiiP14CHBSqlDatabaseiRK9CHBStringiPK16CHBDmsCollations=0x08320904 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 */
/* asmtree-syms: */
#include "CHBDmsSqlServiceImpl.h"
#include "CHBDmsSqlServiceJobs.h"

extern const char noText[] __asm__("d_09487014");
extern const char attachCommand[] __asm__("s_09486fd0");
extern const char detachCommand[] __asm__("s_09486fd8");
extern const char asKeyword[] __asm__("s_09486fe0");

int CHBDmsSqlServiceImpl::isAttach(const CHBString &query, CHBString &file, CHBString &name)
{
    CHBString attaching(attachCommand);
    CHBString detaching(detachCommand);
    CHBString attachedFile;
    CHBString attachedName;
    int result = 0;
    CHBStringIterator end = query.end();
    CHBStringIterator position = query.find(attaching);
    CHBStringIterator begin = query.begin();
    begin++;
    if (position != end && begin == position) {
        result = 1;
        begin.advance(begin, 6);
        while (*begin == '"' || *begin == '\'' || *begin == ' ')
            begin++;
        CHBString text = query.mid(begin);
        position = text.find(CHBString(asKeyword));
        position--;
        while (*position == '"' || *position == '\'' || *position == ' ')
            position--;
        position++;
        file = text.left(position);
        while (*position == '"' || *position == '\'' || *position == ' ')
            position++;
        position.advance(position, 4);
        while (*position == '"' || *position == '\'' || *position == ' ')
            position++;
        position--;
        CHBString connection = text.mid(position);
        end = connection.end();
        end--;
        while (*end == '"' || *end == '\'' || *end == ' ')
            end--;
        end++;
        name = connection.left(end);
    } else if (contains(query, detaching) == 1) {
        result = 1;
        begin.advance(begin, 6);
        while (*begin == '"' || *begin == '\'' || *begin == ' ')
            begin++;
        CHBString connection = query.mid(begin);
        end = connection.end();
        end--;
        while (*end == '"' || *end == '\'' || *end == ' ')
            end--;
        end++;
        name = connection.left(end);
    }
    return result;
}

void CHBDmsSqlServiceImpl::openAttached(const CHBString &name, const CHBString &file, const CHBString &connection)
{
    CHBSqlResult result = state();
    if (result.m_code) {
        sendTransactionResult(result);
        return;
    }
    int isValid = prepareAttach(file);
    if (m_database) {
        delete m_database;
        m_database = 0;
        m_isOpen = 0;
    }
    if (!isValid) {
        m_database = new CHBSqlDatabase(0, CHBString(noText), CHBSqlSettings(), 0, 0, 0, 1, 0);
    } else {
        CHBSqlSettings settings;
        readSettings(settings);
        if (m_configuration)
            m_database = new CHBSqlDatabase(file.c_str(), CHBString(name.c_str()), settings,
                                            m_configuration->functions(), m_configuration->recovery(),
                                            m_configuration->useBusyHandler(), m_configuration->makeBackup(),
                                            m_configuration->busyHandler());
        else
            m_database = new CHBSqlDatabase(file.c_str(), CHBString(name.c_str()), settings, 0, 0, 0, 1, 0);
    }
    m_isOpen = m_database != 0;
    if (m_isOpen && !m_isClosing) {
        m_id = DMS_EVENT_DATABASE_JOB;
        m_request = newRequest();
        CHBSqlJobOpenDatabase *job;
        if (isValid && m_configuration)
            job = new CHBSqlJobOpenDatabase(m_request, m_id, m_database, isValid, connection, 1,
                                            m_configuration->collations());
        else
            job = new CHBSqlJobOpenDatabase(m_request, m_id, m_database, isValid, connection, 1, 0);
        startJob(job);
    } else {
        result.set(SQL_DATABASE_NOT_OPEN);
        sendTransactionResult(result);
    }
}

void CHBDmsSqlServiceImpl::attach(const CHBString &file, const CHBString &name)
{
    if (m_isOpen && !m_isClosing) {
        m_openQueries--;
        CHBDmsStringList tables(0);
        prepareAttach(file);
        startJob(new CHBSqlJobAttachDetach(m_request, m_id, m_database, file, name));
        m_changedTables.insert(m_request, tables);
    }
}

void CHBDmsSqlServiceImpl::requestAttach(const CHBString &name, const CHBString &file)
{
    CHBSqlResult result = state();
    if (result.m_code) {
        sendTransactionResult(result);
        return;
    }
    m_request = newRequest();
    m_openQueries = 1;
    m_id = DMS_EVENT_DATABASE_JOB;
    attach(file, name);
    if (m_openQueries) {
        resumeRequest(m_request);
        result.set(SQL_DATABASE_NOT_OPEN);
        sendTransactionResult(result);
    }
}
