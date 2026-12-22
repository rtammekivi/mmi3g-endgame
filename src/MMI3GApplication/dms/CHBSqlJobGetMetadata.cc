/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 _ZN14CHBSqlMetadataC1Ev=0x08324444 __movstrSI12_i4=0x0804d180 _ZN14CHBSqlJobEventC2ERKS_=0x083180ec _ZN25CHBSqlJobGetMetadataEventC1EiiRK14CHBSqlMetadata=0x08319bb8 _ZN25CHBSqlJobGetMetadataEventC1ERKS_=0x08319e6c _ZTV25CHBSqlJobGetMetadataEvent=0x09487d6c */
#pragma interface

#include "CHBSqlJob.h"

class CHBSqlJobGetMetadataEvent : public CHBSqlJobEvent {
public:
    CHBSqlJobGetMetadataEvent(int client, int id, const CHBSqlMetadata &metadata);
    CHBSqlJobGetMetadataEvent(const CHBSqlJobGetMetadataEvent &event);
    virtual ~CHBSqlJobGetMetadataEvent();

private:
    CHBSqlMetadata m_metadata;
};

class CHBSqlJobGetMetadata : public CHBSqlJob {
public:
    CHBSqlJobGetMetadata(int client, int id, CHBSqlDatabase *database);
    virtual ~CHBSqlJobGetMetadata();
    virtual int execute() __asm__("FUN_08319d64");
    virtual void vf4_WorkerJob();
    virtual void sendResult(const CHBSqlMetadata &metadata);
    virtual void sendError(const CHBSqlResult &result, const CHBString &message);
};

CHBSqlJobGetMetadataEvent::CHBSqlJobGetMetadataEvent(int client, int id, const CHBSqlMetadata &metadata)
    : CHBSqlJobEvent(client, id, CHBSqlResult(SQL_OK), sqlNoMessage), m_metadata(metadata)
{
}

CHBSqlJobGetMetadataEvent::CHBSqlJobGetMetadataEvent(const CHBSqlJobGetMetadataEvent &event)
    : CHBSqlJobEvent(event), m_metadata(event.m_metadata)
{
}

int CHBSqlJobGetMetadata::execute()
{
    if (m_database->isOpen()) {
        CHBSqlMetadata metadata;
        if (m_database->getMetadata(metadata))
            sendResult(metadata);
        else
            sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
    } else {
        sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
    }
    return 1;
}
