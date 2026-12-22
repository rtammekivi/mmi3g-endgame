#ifndef CHBDMSSQLSERVICEEVENTS_H
#define CHBDMSSQLSERVICEEVENTS_H

#pragma interface

#include "CHBSqlJob.h"
#include "CHBSqlSerializedRecordset.h"

struct CHBSqlJobGetMetadataEvent : public CHBSqlJobEvent {
    CHBSqlJobGetMetadataEvent(const CHBSqlJobGetMetadataEvent &event);
    virtual ~CHBSqlJobGetMetadataEvent();

    CHBSqlMetadata m_metadata;
};

struct CHBSqlJobChangeCollationSettingEvent : public CHBSqlJobEvent {
    CHBSqlJobChangeCollationSettingEvent(const CHBSqlJobChangeCollationSettingEvent &event);
    virtual ~CHBSqlJobChangeCollationSettingEvent();

    int m_setting;
};

struct CHBSqlJobExecuteBatchEvent : public CHBSqlJobEvent {
    CHBSqlJobExecuteBatchEvent(const CHBSqlJobExecuteBatchEvent &event);
    virtual ~CHBSqlJobExecuteBatchEvent();

    int m_count;
};

struct CHBSqlJobExportDataEvent : public CHBSqlJobEvent {
    CHBSqlJobExportDataEvent(const CHBSqlJobExportDataEvent &event);
    virtual ~CHBSqlJobExportDataEvent();

    int m_records;
};

struct CHBSqlJobQueryEvent : public CHBSqlJobEvent {
    CHBSqlJobQueryEvent(const CHBSqlJobQueryEvent &event);
    virtual ~CHBSqlJobQueryEvent();

    CHBSqlSerializedRecordset m_recordset;
    int m_position;
};

struct CHBSqlJobBackupEvent : public CHBSqlJobEvent {
    CHBSqlJobBackupEvent(const CHBSqlJobBackupEvent &event);
    virtual ~CHBSqlJobBackupEvent();
};

struct CHBSqlJobCreateTableEvent : public CHBSqlJobEvent {
    CHBSqlJobCreateTableEvent(const CHBSqlJobCreateTableEvent &event);
    virtual ~CHBSqlJobCreateTableEvent();

    int m_version;
};

struct CHBSqlJobCloseDatabaseEvent : public CHBSqlJobEvent {
    CHBSqlJobCloseDatabaseEvent(const CHBSqlJobCloseDatabaseEvent &event);
    virtual ~CHBSqlJobCloseDatabaseEvent();
};

struct CHBSqlJobAttachDetachEvent : public CHBSqlJobEvent {
    CHBSqlJobAttachDetachEvent(const CHBSqlJobAttachDetachEvent &event);
    virtual ~CHBSqlJobAttachDetachEvent();

    int m_version;
};

struct CHBSqlJobOpenDatabaseEvent : public CHBSqlJobEvent {
    CHBSqlJobOpenDatabaseEvent(const CHBSqlJobOpenDatabaseEvent &event);
    virtual ~CHBSqlJobOpenDatabaseEvent();

    CHBSqlSchema m_schema;
};

struct CHBSqlJobGetSchemaEvent : public CHBSqlJobEvent {
    CHBSqlJobGetSchemaEvent(const CHBSqlJobGetSchemaEvent &event);
    virtual ~CHBSqlJobGetSchemaEvent();

    CHBSqlSchema m_schema;
};

struct CHBSqlJobExecuteWithoutTransactionEvent : public CHBSqlJobEvent {
    CHBSqlJobExecuteWithoutTransactionEvent(const CHBSqlJobExecuteWithoutTransactionEvent &event);
    virtual ~CHBSqlJobExecuteWithoutTransactionEvent();
    int lastId() const { return m_lastId; }
    int changes() const { return m_changes; }

    int m_executed;
    int m_lastId;
    int m_version;
    int m_changes;
    CHBString m_name;
};

struct CHBSqlJobExecuteExplicitEvent : public CHBSqlJobEvent {
    CHBSqlJobExecuteExplicitEvent(const CHBSqlJobExecuteExplicitEvent &event);
    virtual ~CHBSqlJobExecuteExplicitEvent();
    int lastId() const { return m_lastId; }
    int changes() const { return m_changes; }

    int m_executed;
    int m_lastId;
    CHBList<int> m_ids;
    int m_version;
    int m_changes;
    CHBString m_name;
};

struct CHBSqlJobExecuteMultiTransactionEvent : public CHBSqlJobEvent {
    CHBSqlJobExecuteMultiTransactionEvent(const CHBSqlJobExecuteMultiTransactionEvent &event);
    virtual ~CHBSqlJobExecuteMultiTransactionEvent();
    int lastId() const { return m_lastId; }
    int changes() const { return m_changes; }

    int m_executed;
    int m_lastId;
    CHBList<int> m_ids;
    int m_version;
    int m_changes;
    CHBString m_name;
};

struct CHBSqlJobExecuteTransactionEvent : public CHBSqlJobEvent {
    CHBSqlJobExecuteTransactionEvent(const CHBSqlJobExecuteTransactionEvent &event);
    virtual ~CHBSqlJobExecuteTransactionEvent();
    int lastId() const { return m_lastId; }
    int changes() const { return m_changes; }

    int m_executed;
    int m_lastId;
    CHBList<int> m_ids;
    int m_version;
    int m_changes;
    CHBString m_name;
};

#endif
