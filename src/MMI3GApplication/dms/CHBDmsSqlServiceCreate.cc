/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN14CHBSqlDatabaseC1EPKcRK9CHBStringRK14CHBSqlSettingsP15CHBSqlFunctionsP14CHBSqlRecoveryiiP17CHBSqlBusyHandler=0x08325f34 _ZN14CHBSqlSettingsC1Ev=0x0832446e _ZN15CDmsOptionTableC1Ev=0x08327dec _ZN15CDmsOptionTableD1Ev=0x08327d48 _ZN20CHBSqlMemoryDatabaseC1ERK9CHBStringRK14CHBSqlSettingsP15CHBSqlFunctionsii=0x08324168 _ZN21CHBSqlJobOpenDatabaseC1EiiP14CHBSqlDatabasePK16CHBDmsCollations=0x083208b4 _ZN9CDmsWhereC1Ev=0x08328cc4 _ZN9CDmsWhereD1Ev=0x08305d40 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 */
/* asmtree-syms: */
#include "CHBDmsSqlServiceImpl.h"
#include "CHBDmsSqlServiceJobs.h"

enum { DMS_EVENT_CREATE_SOURCE = 4716 };

extern const char maximumSize[] __asm__("s_09486f14");
extern const char autoVacuum[] __asm__("s_09486f28");
extern const char synchronousMode[] __asm__("s_09486f34");
extern const char pageSize[] __asm__("s_09486f48");
extern const char cacheSize[] __asm__("s_09486f54");
extern const char caseSensitiveLike[] __asm__("s_09486f60");
extern const char inMemory[] __asm__("s_09486f98");
extern const char createCommand[] __asm__("s_09486fa4");
extern const char createPrefix[] __asm__("s_09486fb4");
extern const char pathKeyword[] __asm__("s_09486fc8");

const char *const *hbProcessName() __asm__("FUN_0804d424");

void CHBDmsSqlServiceImpl::readSettings(CHBSqlSettings &settings)
{
    if (m_configuration && m_configuration->settings()) {
        CDmsOptionTable options;
        if (findSettings(CHBString(*hbProcessName()), options)) {
            CDmsWhere value;
            if (options.find(CHBString(maximumSize), value))
                m_maximumSize = value.toUInt();
            if (options.find(CHBString(autoVacuum), value))
                settings.setAutoVacuum(value.toUInt() != 0);
            if (options.find(CHBString(synchronousMode), value))
                settings.setSynchronous(value.toUInt());
            if (options.find(CHBString(pageSize), value))
                settings.setPageSize(value.toUInt());
            if (options.find(CHBString(cacheSize), value))
                settings.setCacheSize(value.toUInt());
            if (options.find(CHBString(caseSensitiveLike), value))
                settings.setIgnoreCase(value.toUInt() != 0);
        }
    }
}

int CHBDmsSqlServiceImpl::createDatabase(const CHBString &query)
{
    int result = -1;
    int position = 0;
    CHBString command(createCommand);
    if (isCommand(query, command, position) == 1) {
        CHBString name = nextWord(query, position);
        CHBString path = nextWord(query, position);
        path = nextWord(query, position);
        result = 0;
        if (!m_isOpen) {
            if (m_database) {
                delete m_database;
                m_database = 0;
            }
            result = 1;
            CHBString memory(inMemory);
            CHBSqlSettings settings;
            readSettings(settings);
            if (contains(query, memory) == 1) {
                if (m_configuration)
                    m_database = new CHBSqlMemoryDatabase(CHBString(name.c_str()), settings, m_configuration->functions(),
                                                          m_configuration->useBusyHandler(),
                                                          m_configuration->makeBackup());
                else
                    m_database = new CHBSqlMemoryDatabase(CHBString(name.c_str()), settings, 0, 0, 0);
            } else {
                CHBSqlResult error = makePath(path);
                if (!error.m_code) {
                    if (m_configuration)
                        m_database = new CHBSqlDatabase(path.c_str(), CHBString(name.c_str()), settings,
                                                        m_configuration->functions(), m_configuration->recovery(),
                                                        m_configuration->useBusyHandler(),
                                                        m_configuration->makeBackup(), m_configuration->busyHandler());
                    else
                        m_database = new CHBSqlDatabase(path.c_str(), CHBString(name.c_str()), settings, 0, 0, 0, 1, 0);
                } else {
                    result = 0;
                }
            }
            m_isOpen = m_database != 0;
        }
    }
    return result;
}

void CHBDmsSqlServiceImpl::requestCreateDatabase(const CHBString &name, const CHBString &path)
{
    CHBDmsStatus result = sourceState();
    if (result.m_code) {
        ((CHBDmsSourceStub *)this)->sendCreateResult(result);
        return;
    }
    if (m_isOpen) {
        ((CHBDmsSourceStub *)this)->sendCreateResult(result);
        return;
    }
    if (m_database) {
        delete m_database;
        m_database = 0;
    }
    CHBDmsSourceStub *stub = this;
    m_request = stub->newRequest();
    CHBString query(createPrefix);
    query.append(name);
    query.append(pathKeyword);
    query.append(path);
    CHBString memory(inMemory);
    CHBSqlSettings settings;
    readSettings(settings);
    if (contains(path, memory) == 1) {
        if (m_configuration)
            m_database = new CHBSqlMemoryDatabase(CHBString(name.c_str()), settings, m_configuration->functions(),
                                                  m_configuration->useBusyHandler(), m_configuration->makeBackup());
        else
            m_database = new CHBSqlMemoryDatabase(CHBString(name.c_str()), settings, 0, 0, 0);
        m_isOpen = m_database != 0;
    } else {
        CHBSqlResult error = makePath(path);
        if (!error.m_code) {
            if (m_configuration)
                m_database = new CHBSqlDatabase(path.c_str(), CHBString(name.c_str()), settings,
                                                m_configuration->functions(), m_configuration->recovery(),
                                                m_configuration->useBusyHandler(), m_configuration->makeBackup(),
                                                m_configuration->busyHandler());
            else
                m_database = new CHBSqlDatabase(path.c_str(), CHBString(name.c_str()), settings, 0, 0, 0, 1, 0);
            m_isOpen = m_database != 0;
        } else {
            stub->sendCreateResult(result);
            return;
        }
    }
    m_id = DMS_EVENT_CREATE_SOURCE;
    CHBSqlJobOpenDatabase *job;
    if (m_configuration)
        job = new CHBSqlJobOpenDatabase(m_request, m_id, m_database, m_configuration->collations());
    else
        job = new CHBSqlJobOpenDatabase(m_request, m_id, m_database, 0);
    startJob(job);
}
