#ifndef CHBDMSSQLSERVICEIMPL_H
#define CHBDMSSQLSERVICEIMPL_H

#pragma interface

#include "CHBSqlDatabase.h"

class CHBSqlSerializedRecordset;
class CHBSqlJobBackup;
class CHBSqlJobEvent;

void *operator new(unsigned size) throw();

enum {
    SQL_NOTHING_PENDING = 55,
    SQL_UNKNOWN_DATABASE = 71
};

enum {
    DMS_EVENT_DATABASE_JOB = 4711,
    DMS_EVENT_BATCH = 4714,
    DMS_EVENT_SHUTDOWN = 4722,
    DMS_EVENT_DIAGNOSIS = 4723
};

class CHBDmsStringList {
public:
    CHBDmsStringList();
    CHBDmsStringList(int capacity);
    CHBDmsStringList(const CHBDmsStringList &list);
    ~CHBDmsStringList();
    CHBDmsStringList &operator=(const CHBDmsStringList &list) __asm__("FUN_080b1208");
    int count() const { return m_count; }
    CHBString &operator[](int index) __asm__("FUN_080643b4");
    const CHBString &operator[](int index) const __asm__("FUN_0806c590");
    void remove(const CHBString &text) __asm__("FUN_0830aa4c");
    int indexOf(const CHBString &text) const __asm__("FUN_080af8b8");
    void append(const CHBString &text) __asm__("FUN_08064d54");
    void clear() __asm__("FUN_0806e1c4");

private:
    int m_count;
    int m_4[3];
};

enum {
    DMS_VALUE_NONE = 0,
    DMS_VALUE_UINT = 4,
    DMS_VALUE_OPTIONS = 14
};

class CDmsWhere {
public:
    CDmsWhere();
    CDmsWhere(const CDmsWhere &where);
    ~CDmsWhere();
    CDmsWhere &operator=(const CDmsWhere &where) __asm__("FUN_0832900c");
    void columns(CHBDmsStringList &columns) const __asm__("FUN_083321b4");
    void values(CHBDmsStringList &values) const __asm__("FUN_0833226c");
    void split(CHBDmsStringList &columns, CDmsWhere &where, class CDmsOrder &order) const __asm__("FUN_08332488");
    class CDmsOptionTable options() const __asm__("FUN_08329414");
    unsigned toUInt() const __asm__("FUN_083290aa");
    int type() const { return m_type; }

private:
    unsigned char m_type;
    int m_4;
};

class CDmsOptionTable {
public:
    CDmsOptionTable();
    CDmsOptionTable(const CDmsOptionTable &options);
    ~CDmsOptionTable();
    CDmsWhere at(const CHBString &name) const __asm__("FUN_08327ae8");
    int find(const CHBString &name, CDmsWhere &value) const __asm__("FUN_08327ab8");

private:
    int m_0[2];
};

class CDmsOrder {
public:
    CDmsOrder();
    ~CDmsOrder();

private:
    int m_0[4];
};

class CDmsUpdate {
public:
    CDmsUpdate(const CHBString &query, const CDmsWhere &where, int returnsId, int ignoreErrors,
               const CHBString &alternative);
    ~CDmsUpdate();

    int m_returnsId;
    CHBString m_query;
    CHBString m_alternative;
    CDmsWhere m_where;
    int m_ignoreErrors;
};

class CDmsMultiStatement {
public:
    CDmsMultiStatement();
    CDmsMultiStatement(const CDmsMultiStatement &statements);
    ~CDmsMultiStatement();
    int count() const { return m_count; }
    CDmsUpdate &operator[](int index) __asm__("FUN_0830a744");
    void append(const CDmsUpdate &update) __asm__("FUN_0830b4b4");
    void add(const CHBString &query, const CDmsWhere &where, int returnsId, int ignoreErrors,
             const CHBString &alternative)
    {
        append(CDmsUpdate(query, where, returnsId, ignoreErrors, alternative));
    }
    void add(const CHBString &query, const CDmsWhere &where, int ignoreErrors)
    {
        append(CDmsUpdate(query, where, 0, ignoreErrors, CHBString()));
    }
    void add(const CHBString &query, int ignoreErrors)
    {
        append(CDmsUpdate(query, CDmsWhere(), 0, ignoreErrors, CHBString()));
    }

private:
    int m_count;
    int m_4[8];
};

class CDmsSelect {
public:
    CDmsSelect(const CHBString &query, const CHBDmsStringList &columns, int limit, const CDmsWhere &where,
               const CDmsOrder &order, int ignoreErrors);
    ~CDmsSelect();

    int m_limit;
    CHBString m_query;
    CHBDmsStringList m_columns;
    CDmsWhere m_where;
    CDmsOrder m_order;
    int m_ignoreErrors;
};

class CDmsStatement {
public:
    CDmsStatement();
    CDmsStatement(int capacity);
    CDmsStatement(const CDmsStatement &statement);
    ~CDmsStatement();
    int count() const { return m_count; }
    CDmsSelect &operator[](int index) __asm__("FUN_0830a77c");
    const CDmsSelect &operator[](int index) const __asm__("FUN_08309ff8");
    void append(const CDmsSelect &select) __asm__("FUN_0830b07c");
    void add(const CHBString &query, const CHBDmsStringList &columns, int limit, const CDmsWhere &where,
             const CDmsOrder &order, int ignoreErrors)
    {
        append(CDmsSelect(query, columns, limit, where, order, ignoreErrors));
    }
    void add(const CHBString &query, const CHBDmsStringList &columns, const CDmsWhere &where, const CDmsOrder &order,
             int ignoreErrors)
    {
        append(CDmsSelect(query, columns, 0, where, order, ignoreErrors));
    }
    void add(const CHBString &query, const CHBDmsStringList &columns, int ignoreErrors)
    {
        append(CDmsSelect(query, columns, 0, CDmsWhere(), CDmsOrder(), ignoreErrors));
    }
    void add(const CHBString &query, int ignoreErrors)
    {
        append(CDmsSelect(query, CHBDmsStringList(), 0, CDmsWhere(), CDmsOrder(), ignoreErrors));
    }
    void clear() __asm__("FUN_08309f6c");
    void reserve(int capacity) __asm__("FUN_08309e1c");

private:
    int m_count;
    int m_4[15];
};

struct CHBDmsCondition {
    CHBDmsCondition();
    ~CHBDmsCondition();
    CHBString operatorText(const int &comparison) const __asm__("FUN_0832cdfc");

    CHBString m_column;
    int m_comparison;
};

class CHBDmsConditionList {
public:
    int count() const { return m_count; }
    const CHBDmsCondition &operator[](int index) const __asm__("FUN_0830a518");

private:
    int m_count;
};

struct CHBDmsTable {
    CHBDmsTable();
    ~CHBDmsTable();

    CHBString m_query;
    CHBString m_database;
    int m_isAttached;
    int m_ignoreErrors;
    int m_hasParameters;
};

class CHBDmsTableList {
public:
    CHBDmsTableList();
    ~CHBDmsTableList();
    int count() const { return m_count; }
    CHBDmsTable &operator[](int index) __asm__("FUN_0830a2c8");
    const CHBDmsTable &operator[](int index) const __asm__("FUN_0830a030");
    void append(const CHBDmsTable &table) __asm__("FUN_0830b6b8");
    void insert(int index, int count, const CHBDmsTable *tables) __asm__("FUN_0830b54c");
    void remove(int first, int last) __asm__("FUN_0830aa84");

private:
    int m_count;
    int m_4[7];
};

class CHBDmsMultiStatementInfo {
public:
    const CDmsMultiStatement &statements() const __asm__("FUN_08315338");
};

struct CHBDmsJobId {
    CHBDmsJobId() : m_worker(0), m_number(0) {}
    CHBDmsJobId(const CHBDmsJobId &job) : m_worker(job.m_worker), m_number(job.m_number) {}
    int operator==(const CHBDmsJobId &job) const { return m_worker == job.m_worker && m_number == job.m_number; }
    CHBDmsJobId &operator=(const CHBDmsJobId &job)
    {
        m_worker = job.m_worker;
        m_number = job.m_number;
        return *this;
    }

    int m_worker;
    int m_number;
};

class CHBDmsJobEntry {
public:
    CHBDmsJobEntry(const CHBString &query, const CHBDmsJobId &job);
    ~CHBDmsJobEntry();

private:
    CHBString m_query;
    CHBDmsJobId m_job;
};

class CHBDmsJobMap {
public:
    CHBDmsJobMap(int capacity);
    ~CHBDmsJobMap();
    CHBDmsJobId &insert(const CHBString &query, const CHBDmsJobId &job) __asm__("FUN_0830fa04");
    int indexOf(const CHBString &query) const __asm__("FUN_0830d67c");
    const CHBDmsJobId &at(int index) const __asm__("FUN_08309fe0");

private:
    int find(const CHBDmsJobEntry &entry) const __asm__("FUN_0830d624");

    int m_0[4];
};

struct CHBDmsTableEntry {
    int m_request;
    CHBDmsStringList m_tables;
};

class CHBDmsTableMap {
public:
    CHBDmsTableMap(int capacity);
    ~CHBDmsTableMap();
    CHBDmsStringList &insert(const int &request, const CHBDmsStringList &tables) __asm__("FUN_0830e948");
    int indexOf(const int &request) const __asm__("FUN_0830e540");
    const CHBDmsTableEntry &at(int index) const __asm__("FUN_0830aa14");
    void remove(int first, int last) __asm__("FUN_0830ee04");

private:
    int m_0[10];
};

class CHBSqlDatabase;
class CHBSqlJob;
class CHBThread {
public:
    CHBThread(const char *name, int priority);
    CHBDmsJobId start(CHBSqlJob *job) __asm__("FUN_08305dac");
    ~CHBThread();
    void stop() __asm__("FUN_08c779f8");
    int join() __asm__("FUN_08c7795c");
    int isDone(const CHBDmsJobId &job) __asm__("FUN_08c77a40");
    int cancel(const CHBDmsJobId &job) __asm__("FUN_08c77aac");

private:
    int m_0[10];
};

class CHBDmsCollator {
public:
    virtual ~CHBDmsCollator();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void setLocale(const CHBString &locale);
};

class CHBDmsCollations {
public:
    int indexOf(const CHBString &name) const __asm__("FUN_0830da64");
    int insert(const CHBString &name, CHBDmsCollator *const &collator) __asm__("FUN_083127e8");
};

class CHBDmsDatabases {
public:
    virtual ~CHBDmsDatabases();
    virtual const CHBString &name(int index) const;
    virtual const CDmsWhere &options(int index) const;
    virtual int count() const;
};

class CHBDmsSqlConfiguration;

class CHBDmsSqlConfigurationProvider {
public:
    virtual ~CHBDmsSqlConfigurationProvider();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual int isEnabled() const;
    virtual CHBDmsSqlConfiguration *current();
};

class CHBDmsStatementCatalog {
public:
    virtual ~CHBDmsStatementCatalog();
    virtual int find(const CHBString &name, CHBDmsTableList &tables) const;
};

class CHBSqlExporter;

class CHBDmsExporters {
public:
    virtual ~CHBDmsExporters();
    virtual int find(const CHBString &name, CHBSqlExporter *&exporter) const;
};

class CHBDmsSettings {
public:
    virtual ~CHBDmsSettings();
    virtual int find(const CHBString &process, CDmsOptionTable &options) const;
};

class CHBDmsSqlConfiguration {
public:
    virtual ~CHBDmsSqlConfiguration();
    virtual const CHBDmsStatementCatalog *statements() const;
    virtual const CHBDmsDatabases *databases() const;
    virtual CHBDmsCollator *unicodeCollator() const;
    virtual const CHBString &locale() const;
    virtual const CHBDmsExporters *exporters() const;
    virtual CHBSqlRecovery *recovery() const;
    virtual CHBSqlBusyHandler *busyHandler() const;
    virtual CHBDmsSettings *settings() const;
    virtual void vf10();
    virtual void vf11();
    virtual CHBSqlFunctions *functions() const;
    virtual int useBusyHandler() const;
    virtual void vf14();
    virtual int makeBackup() const;
    virtual CHBDmsCollations *collations() const;
};

class CHBDmsSqlActions;

class CHBDmsSqlStateMachine {
public:
    CHBDmsSqlStateMachine(CHBDmsSqlActions &actions);
    ~CHBDmsSqlStateMachine();
    void start() __asm__("FUN_08316848");
    void initialized() __asm__("FUN_08316cec");
    void finished() __asm__("FUN_08316e84");
    void finishedAndClosed() __asm__("FUN_08316a28");
    void startup() __asm__("FUN_08317020");
    void closed() __asm__("FUN_08316b60");
    void startDiagnosis() __asm__("FUN_08317624");
    void stopDiagnosis() __asm__("FUN_08317380");
    void shutdown() __asm__("FUN_0831713c");

private:
    int m_0[16];
};


class CHBDmsSqlBatch {
public:
    CHBDmsSqlBatch();
    int count() const { return m_count; }
    ~CHBDmsSqlBatch();
    void append(CHBSqlJob *const &job) __asm__("FUN_0805f580");
    CHBSqlJob *&at(int index) __asm__("FUN_0805f3e4");
    void remove(int first, int last) __asm__("FUN_080772e0");

private:
    int m_count;
    int m_4[3];
};

struct CHBDmsTableNotification {
    CHBDmsStringList tables() const __asm__("FUN_08308fe4");

    int m_client;
    CHBDmsStringList m_tables;
    int m_changes;
    int m_id;
};

struct CHBDmsJobEvent {
    int m_0[5];
    CHBDmsTableNotification m_notification;
};

struct CHBDmsTableChange {
    CHBDmsTableChange();
    CHBDmsTableChange(const CHBDmsTableChange &change);
    ~CHBDmsTableChange();

    int m_type;
    CHBString m_table;
};

struct CHBDmsSourceChange {
    CHBDmsSourceChange();
    CHBDmsSourceChange(const CHBDmsSourceChange &change);
    ~CHBDmsSourceChange();

    int m_type;
    CHBString m_source;
};

struct CHBDmsListener {
    int m_client;
    CHBDmsSourceChange m_change;
};

class CHBDmsSourceList {
public:
    CHBDmsSourceList(int capacity);
    ~CHBDmsSourceList();
    int count() const { return m_count; }
    CHBDmsSourceChange &at(int index) __asm__("FUN_0830a1d4");
    void append(const CHBDmsSourceChange &change) __asm__("FUN_0830dc8c");

private:
    int m_count;
    int m_4[4];
};

class CHBDmsListenerList {
public:
    CHBDmsListenerList(int capacity);
    ~CHBDmsListenerList();
    int insert(const int &client, const CHBDmsSourceChange &change) __asm__("FUN_08312264");
    int indexOf(const int &client) const __asm__("FUN_0830e660");
    const CHBDmsListener &at(int index) const __asm__("FUN_0830a9dc");
    void remove(int first, int last) __asm__("FUN_08311ce8");

private:
    int m_0[8];
};

class CHBDmsStatementInfo {
public:
    const CDmsStatement &statement() const __asm__("FUN_08315d58");
    const CHBDmsStringList &tables() const __asm__("FUN_08315d78");
    int isCount() const __asm__("FUN_08315cd8");
    int row() const __asm__("FUN_08315cf8");
    int rows() const __asm__("FUN_08315d18");
    int firstRow() const __asm__("FUN_08315d38");
};

class CHBDmsSqlStub {
public:
    CHBDmsSqlStub();
    virtual ~CHBDmsSqlStub();
    virtual void vf2();
    virtual void vf3();
    virtual void tableChanged(const CHBDmsTableChange &change);
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void sendTransactionResult(const CHBSqlResult &result, const int &transaction = 0, const int &changes = -1);
    virtual void sendQueryResult(const CHBSqlResult &result, const CHBSqlSerializedRecordset &recordset, const int &transaction);
    virtual void sendExportResult(const CHBSqlResult &result);
    virtual void sendStatementResult(const CHBSqlResult &result, const CHBList<int> &ids, const int &changes);
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void notifyOperational();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void executeInsert(const CHBString &table, const CHBDmsStringList &columns, const CHBDmsStringList &values,
                               const int &mode, const int &id);
    virtual void executeDelete(const CHBString &table, const CHBString &condition, const int &limit,
                               const CHBDmsStringList &values, const int &id);
    virtual void executeUpdate(const CHBString &table, const CHBDmsStringList &columns, const int &limit,
                               const CHBDmsStringList &values, const CHBDmsStringList &arguments,
                               const CHBString &condition, const int &mode, const int &id);
    virtual void notifySource(const CHBDmsSourceChange &change);
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    int newRequest() __asm__("FUN_0806fb00");
    void resumeRequest(int request) __asm__("FUN_0806f7f0");

private:
    int m_4[29];
};

class CHBDmsSourceStub {
public:
    CHBDmsSourceStub();
    virtual ~CHBDmsSourceStub();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void sendCreateResult(const CHBDmsStatus &result);
    virtual void sendCreateTableResult(const CHBDmsStatus &result);
    virtual void sendInsertResult(const CHBDmsStatus &result);
    virtual void sendDeleteResult(const CHBDmsStatus &result);
    virtual void sendUpdateResult(const CHBDmsStatus &result);
    virtual void sendCloseResult(const CHBDmsStatus &result);
    virtual void vf22();
    virtual void vf23();
    int newRequest() __asm__("FUN_0806fb00");
    void resumeRequest(int request) __asm__("FUN_0806f7f0");

private:
    int m_4[29];
};

class CHBDmsAdministrationStub {
public:
    CHBDmsAdministrationStub();
    virtual ~CHBDmsAdministrationStub();
    virtual void vf2();
    virtual void vf3();
    virtual void sendStatus(const int &status);
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void sendDiagnosisStarted(const int &status);
    virtual void sendDiagnosisStopped(const int &status);
    virtual void sendDiagnosisLeft(const int &status);
    virtual void sendMetadata(const CHBString &database, const int &freeSize, const CHBDmsStatus &result);
    virtual void sendLocaleResult(const CHBDmsStatus &result);
    virtual void sendDiagnosisResult(const CHBDmsStatus &result, const CHBString &message) __asm__("FUN_0832eeac");
    virtual void sendShutdownResult(const CHBDmsStatus &result, const CHBString &message);
    virtual void sendBackupResult(const CHBDmsStatus &result);
    virtual void sendCancelResult(const CHBDmsStatus &result);
    virtual void sendCollationKeyLevelResult(const CHBDmsStatus &result);
    virtual void vf30();
    virtual void vf31();
    int newRequest() __asm__("FUN_0806fb00");
    void resumeRequest(int request) __asm__("FUN_0806f7f0");
    const int &status() const { return m_status; }

private:
    int m_4[26];
    int m_status;
    int m_112;
};

class CHBObject {
public:
    CHBObject();
    virtual ~CHBObject();

private:
    int m_4[4];
};

template <int kind> class CHBDmsSqlJobHandler {
public:
    CHBDmsSqlJobHandler();
    virtual ~CHBDmsSqlJobHandler();
    virtual void handle();
    void attach();

private:
    int m_4[3];
};

class CHBDmsSqlActions {
public:
    CHBDmsSqlActions();
    virtual ~CHBDmsSqlActions();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
};

inline int initialRequest()
{
    int request;
    for (int i = 0; i < 1; ++i)
        request = 0;
    return request;
}

class CHBDmsTraceOutput {
public:
    CHBDmsTraceOutput(const int &setting, const CHBString &name);
    virtual ~CHBDmsTraceOutput();
    void trace(const char *query) __asm__("FUN_08308f10");

    int m_setting;
    CHBString m_name;
};

class CHBDmsProfileOutput {
public:
    CHBDmsProfileOutput(const int &setting, const CHBString &name, unsigned threshold);
    virtual ~CHBDmsProfileOutput();

private:
    int m_setting;
    CHBString m_name;
    unsigned m_threshold;
};

template <class Event> struct CHBDmsJobMessage {
    int m_0[5];
    Event m_event;
};

class CHBSqlJobAttachDetachEvent;
class CHBSqlJobBackupEvent;
class CHBSqlJobChangeCollationSettingEvent;
class CHBSqlJobCloseDatabaseEvent;
class CHBSqlJobCreateTableEvent;
class CHBSqlJobExecuteBatchEvent;
class CHBSqlJobExportDataEvent;
class CHBSqlJobGetMetadataEvent;
class CHBSqlJobExecuteExplicitEvent;
class CHBSqlJobExecuteMultiTransactionEvent;
class CHBSqlJobExecuteTransactionEvent;
class CHBSqlJobExecuteWithoutTransactionEvent;
class CHBSqlJobGetSchemaEvent;
class CHBSqlJobOpenDatabaseEvent;
class CHBSqlJobQueryEvent;

class CHBDmsSqlServiceImpl : public CHBDmsSqlStub,
                             public CHBDmsSourceStub,
                             public CHBDmsAdministrationStub,
                             public CHBObject,
                             public CHBDmsSqlJobHandler<0>,
                             public CHBDmsSqlJobHandler<1>,
                             public CHBDmsSqlJobHandler<2>,
                             public CHBDmsSqlJobHandler<3>,
                             public CHBDmsSqlJobHandler<4>,
                             public CHBDmsSqlJobHandler<5>,
                             public CHBDmsSqlJobHandler<6>,
                             public CHBDmsSqlJobHandler<7>,
                             public CHBDmsSqlJobHandler<8>,
                             public CHBDmsSqlJobHandler<9>,
                             public CHBDmsSqlJobHandler<10>,
                             public CHBDmsSqlJobHandler<11>,
                             public CHBDmsSqlJobHandler<12>,
                             public CHBDmsSqlActions,
                             public CHBDmsSqlJobHandler<13>,
                             public CHBDmsSqlJobHandler<14>,
                             public CHBDmsSqlJobHandler<15>,
                             public CHBDmsSqlJobHandler<16> {
public:
    CHBDmsSqlServiceImpl(CHBDmsSqlConfigurationProvider *provider);
    CHBDmsSqlServiceImpl(CHBDmsSqlConfiguration *configuration);
    virtual ~CHBDmsSqlServiceImpl();
    using CHBDmsSqlStub::newRequest;
    using CHBDmsSqlStub::resumeRequest;
    void beginTransaction(const int &mode) __asm__("FUN_08311508");
    void rollbackTransaction() __asm__("FUN_08310d54");
    void executeInTransaction(const CHBDmsMultiStatementInfo &info, int id) __asm__("FUN_083106ec");
    void commitTransaction(const CHBDmsMultiStatementInfo &info, int id) __asm__("FUN_08310e7c");
    void execute(const CHBDmsStringList &tables, const int &changes, const CHBDmsMultiStatementInfo &info) __asm__("FUN_08310044");
    void executeMulti(const CHBDmsMultiStatementInfo &info, int id, const int &mode) __asm__("FUN_083115f8");
    void requestExecuteMulti(const CHBDmsMultiStatementInfo &info, const int &mode) __asm__("FUN_08313944");
    void shutdown() __asm__("FUN_083131e4");
    void closeForDiagnosis() __asm__("FUN_08313188");
    void setConfiguration(CHBDmsSqlConfiguration *configuration, int request) __asm__("FUN_0831328c");
    void registerListener(const CHBDmsSourceChange &change, int kind, const CHBString &query) __asm__("FUN_083122ac");
    void handleJobEvent(const CHBDmsJobEvent &event) __asm__("FUN_08311d70");
    void requestQuery(const CHBDmsStatementInfo &info, int id, int kind, const int &mode) __asm__("FUN_083134a8");
    bool openDatabase(const CHBString &query) __asm__("FUN_08313410");

    void processEvent(const CHBDmsJobMessage<CHBSqlJobGetMetadataEvent> &message) __asm__("FUN_08306484");
    void processEvent(const CHBDmsJobMessage<CHBSqlJobChangeCollationSettingEvent> &message) __asm__("FUN_08306560");
    void processEvent(const CHBDmsJobMessage<CHBSqlJobExecuteBatchEvent> &message) __asm__("FUN_08306614");
    void processEvent(const CHBDmsJobMessage<CHBSqlJobExportDataEvent> &message) __asm__("FUN_08306710");
    void processEvent(const CHBDmsJobMessage<CHBSqlJobQueryEvent> &message) __asm__("FUN_083067a0");
    void processEvent(const CHBDmsJobMessage<CHBSqlJobBackupEvent> &message) __asm__("FUN_0830687c");
    void processEvent(const CHBDmsJobMessage<CHBSqlJobCreateTableEvent> &message) __asm__("FUN_083069f0");
    void processEvent(const CHBDmsJobMessage<CHBSqlJobCloseDatabaseEvent> &message) __asm__("FUN_0830de2c");
    void processEvent(const CHBDmsJobMessage<CHBSqlJobAttachDetachEvent> &message) __asm__("FUN_0830dfa4");
    void processEvent(const CHBDmsJobMessage<CHBSqlJobOpenDatabaseEvent> &message) __asm__("FUN_0830e110");
    void processEvent(const CHBDmsJobMessage<CHBSqlJobGetSchemaEvent> &message) __asm__("FUN_0830e2ac");
    void processEvent(const CHBDmsJobMessage<CHBSqlJobExecuteWithoutTransactionEvent> &message) __asm__("FUN_0830f11c");
    void processEvent(const CHBDmsJobMessage<CHBSqlJobExecuteExplicitEvent> &message) __asm__("FUN_0830f22c");
    void processEvent(const CHBDmsJobMessage<CHBSqlJobExecuteMultiTransactionEvent> &message) __asm__("FUN_0830f35c");
    void processEvent(const CHBDmsJobMessage<CHBSqlJobExecuteTransactionEvent> &message) __asm__("FUN_0830f54c");
    void tablesChanged(const CHBDmsStringList &tables) __asm__("FUN_0830e380");
    void executeQuery(const CHBDmsStatementInfo &info) __asm__("FUN_0830be78");
    void exportQuery(const CHBDmsStatementInfo &info, const CHBString &format) __asm__("FUN_0830bab0");
    void cancelQuery(const CHBString &query) __asm__("FUN_0830d6d4");
    void clearTable(int request, const CHBString &table) __asm__("FUN_0830fb58");
    void requestCreateTable(int request, const CHBString &table, const CHBString &query) __asm__("FUN_0830fcf8");
    void insertRows(const CHBString &table, const CHBString &index, const CHBDmsStringList &rows,
                    const CHBDmsStringList &columns, const int &updates) __asm__("FUN_0830a344");
    void deleteRows(const CHBString &table, const CHBString &index, const CHBDmsConditionList &conditions,
                    const CHBDmsStringList &rows, const int &updates) __asm__("FUN_0830a55c");
    void updateRows(const CHBString &table, const CHBString &index, const CHBDmsConditionList &conditions,
                    const CHBDmsStringList &keys, const CHBDmsStringList &rows, const CHBDmsStringList &columns,
                    const int &mode, const int &updates) __asm__("FUN_0830ab08");
    void insertRow(const CHBString &table, const CHBDmsStringList &columns, const CDmsWhere &values, const int &mode,
                   const int &id) __asm__("FUN_08307864");
    void deleteRows(const CHBString &table, const CHBString &condition, const int &limit, const CDmsWhere &values,
                    const int &id) __asm__("FUN_083077c0");
    void updateRows(const CHBString &table, const CHBDmsStringList &columns, const int &limit, const CDmsWhere &values,
                    const CDmsWhere &arguments, const CHBString &condition, const int &mode, const int &id)
        __asm__("FUN_083076f4");
    void enterShutdown() __asm__("FUN_08308320");
    void enterOperational() __asm__("FUN_08308358");
    void leaveDiagnosis() __asm__("FUN_083083a0");
    void notifyDiagnosis() __asm__("FUN_08308478");
    void requestBackup() __asm__("FUN_0830707c");
    void cancelBackup() __asm__("FUN_0830601c");
    void requestMetadata(const CHBString &name) __asm__("FUN_08307118");
    void startDiagnosis(const int &mode) __asm__("FUN_08306084");
    void stopDiagnosis() __asm__("FUN_083060e8");
    void beginShutdown(const int &mode) __asm__("FUN_0830613c");
    void requestDiagnosis() __asm__("FUN_08306230");
    void setLocale(const CHBString &locale, const CHBString &variant) __asm__("FUN_08306de0");
    void setCollationKeyLevel(const int &level) __asm__("FUN_08306d30");
    void startProfile(const int &setting, const CHBString &name, const unsigned &threshold) __asm__("FUN_08306eb0");
    void stopProfile() __asm__("FUN_08306f6c");
    void startTrace(const int &setting, const CHBString &name) __asm__("FUN_08308df4");
    void stopTrace() __asm__("FUN_08306ff4");
    void requestCloseSource() __asm__("FUN_08306bd4");
    void requestRemoveDatabase() __asm__("FUN_08306c40");
    void requestCreateDatabase(const CHBString &name, const CHBString &path) __asm__("FUN_08307f90");
    void openAttached(const CHBString &name, const CHBString &file, const CHBString &connection) __asm__("FUN_08308ac0");
    void requestAttach(const CHBString &name, const CHBString &file) __asm__("FUN_0830ea40");

private:
    int findSettings(const CHBString &process, CDmsOptionTable &options) const
    {
        return m_configuration->settings()->find(process, options);
    }
    int hasReplacement(const CHBString &query) __asm__("FUN_083071c4");
    int replaceMarks(CHBString &query, CHBDmsStringList &arguments) const __asm__("FUN_0830a068");
    int sourceIndex(const CHBString &name) __asm__("FUN_0830a20c");
    int isSourceClosed(const CHBString &name) __asm__("FUN_0830a26c");
    int hasFile(const CHBString &name) const __asm__("FUN_08306340");
    void refreshSources() __asm__("FUN_0830dd00");
    void notifyChanges(int request) __asm__("FUN_0830ee7c");
    void removeJob(const CHBString &query) __asm__("FUN_0830f0f0");
    void readSettings(CHBSqlSettings &settings) __asm__("FUN_083074fc");
    CHBDmsStatus sourceState() const __asm__("FUN_08306310");
    int openTable(const CHBString &query, const CHBDmsTableList &tables, int &index, const CDmsStatement &statements,
                   int statement) __asm__("FUN_0830eb04");
    bool requestClose(const CHBString &query) __asm__("FUN_083073d4");
    int isAttach(const CHBString &query, CHBString &file, CHBString &name) __asm__("FUN_08308640");
    void attach(const CHBString &file, const CHBString &name) __asm__("FUN_0830e984");
    void appendQuery(const CHBString &query, const CHBDmsTableList &tables, int &index, const CDmsStatement &statements,
                     int statement) __asm__("FUN_0830b098");
    void startQueries(int kind, const int &mode, const CHBString &query) __asm__("FUN_0830fa40");
    int prepareAttach(const CHBString &file) __asm__("FUN_08308a2c");
    CHBString nextWord(const CHBString &text, int &position) const __asm__("FUN_08307260");
    CHBSqlResult makeDirectory(const CHBString &path) __asm__("FUN_08307a5c");
    CHBSqlResult makeDirectories(const CHBString &path) __asm__("FUN_08307af0");
    CHBSqlResult makePath(const CHBString &file) __asm__("FUN_08307bb0");
    int contains(const CHBString &text, const CHBString &pattern) const __asm__("FUN_083062b4");
    void storeShutdownError(const CHBString &message, const CHBDmsStatus &result) __asm__("FUN_083063b4");
    void completeShutdown() __asm__("FUN_08306364");
    void startBatch() __asm__("FUN_0830c294");
    void notifyTable(const CHBDmsTableChange &change) __asm__("FUN_083085ec");
    void updateSource(const CHBDmsSourceChange &change) __asm__("FUN_0830dca8");
    CHBSqlResult state() const __asm__("FUN_083061dc");
    int resolve(const CHBString &query, CHBDmsTableList &tables, CHBDmsStringList &columns) __asm__("FUN_0830b6d4");
    void closeDatabases(int event) __asm__("FUN_08312824");
    int createDatabase(const CHBString &query) __asm__("FUN_08307c88");
    int createTable(const CHBString &query, CHBString &name) __asm__("FUN_08307448");
    int isCommand(const CHBString &query, const CHBString &command, int &position) __asm__("FUN_08307314");
    int closeDatabase(int request) __asm__("FUN_08306b4c");
    void reportError(const CHBString &function, int code, const CHBString &message) __asm__("FUN_08306414");
    void startJob(CHBSqlJob *job) __asm__("FUN_0830692c");

    int m_652[2];
    CHBString m_databaseName;
    CDmsWhere m_options;
    CHBDmsStringList m_arguments;
    int m_isShutdown;
    int m_isDiagnosis;
    int m_request;
    CHBThread *m_worker;
    CHBDmsSqlConfiguration *m_configuration;
    CHBSqlDatabase *m_database;
    int m_id;
    CHBDmsSqlBatch *m_batch;
    CHBDmsJobId m_job;
    CHBDmsSqlStateMachine m_stateMachine;
    CHBDmsSourceList m_sources;
    CHBDmsStringList m_files;
    int m_schemaVersion;
    CHBDmsTableMap m_changedTables;
    int m_nextListener;
    CHBDmsListenerList m_listeners;
    CHBString m_text;
    unsigned m_maximumSize;
    int m_isOpen;
    int m_isClosing;
    int m_isBatch;
    int m_isEnabled;
    CHBDmsStringList m_tables;
    CHBDmsTraceOutput *m_traceOutput;
    CHBDmsProfileOutput *m_profileOutput;
    CHBDmsStatus m_shutdownResult;
    CHBString m_shutdownText;
    int m_shutdownJobs;
    int m_shutdownRequest;
    int m_openQueries;
    CDmsStatement m_queries;
    CHBDmsStringList m_queryTables;
    CHBSqlJobBackup *m_backup;
    CHBDmsJobMap m_jobs;
};

#endif
