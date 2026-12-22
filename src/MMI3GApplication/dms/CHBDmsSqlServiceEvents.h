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

#endif
