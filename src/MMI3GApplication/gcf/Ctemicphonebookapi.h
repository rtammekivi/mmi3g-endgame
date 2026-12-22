#ifndef CTEMICPHONEBOOKAPI_H
#define CTEMICPHONEBOOKAPI_H

#pragma interface

#include "CHBString.h"
#include "CGcfMessage.h"
#include "CGScpApi.h"

struct CtemicphonebookProperties {
    int storage;
    int access;
    int availability;
    int totalSize;
    int usedSize;
};

struct CtemicphonebookEntry {
    int index;
    const char *name;
    int tag;
    int motherTag;
    const char *number;
    int category;
};

class CtemicphonebookapiListener : public CtemicscpapiListener {
public:
    virtual int respGetTelephoneBookEntries(int rc, int count, CtemicphonebookEntry *entries, CtemicscpCallback *cookie);
    virtual int respGetTelephoneBookProperties(int rc, int count, CtemicphonebookProperties *properties,
                                               CtemicscpCallback *cookie);
    virtual int respDownloadTelephoneBooks(int rc, CtemicscpCallback *cookie);
    virtual int respGetTelephoneBookTypes(int rc, int count, int *types, CtemicscpCallback *cookie);
    virtual int eventAvailability(int storage, int available);
};

class Ctemicphonebookapi : public Ctemicscpapi {
public:
    Ctemicphonebookapi(const char *connection, const char *service);
    virtual ~Ctemicphonebookapi();
    virtual char **ctrlStrings() __asm__("FUN_092305d4");
    virtual const char *name() __asm__("FUN_09230704");
    virtual void mapGCFMessageToApi(CtemicscpapiListener *listener, const CHBString &name, GCFStruct *gcf,
                                    CtemicscpCallback *callback) __asm__("FUN_092321c4");
    virtual void registered() __asm__("FUN_092321b0");
    virtual const char *getVersion() __asm__("FUN_09230920");
    virtual int onGetTelephoneBookProperties(CtemicscpCallback *cookie, unsigned count, const int *storages)
        __asm__("FUN_09230a1c");
    virtual int onGetTelephoneBookEntries(CtemicscpCallback *cookie, int storage, int start, int end)
        __asm__("FUN_09231364");
    virtual int onGetTelephoneBookTypes(CtemicscpCallback *cookie) __asm__("FUN_09232538");
    virtual int onDownloadTelephoneBooks(CtemicscpCallback *cookie, unsigned count, const int *storages)
        __asm__("FUN_09232914");
    virtual void respGetTelephoneBookProperties(CtemicphonebookapiListener *listener, GCFStruct *gcf,
                                                CtemicscpCallback *cookie) __asm__("FUN_0923125c");
    virtual void respGetTelephoneBookEntries(CtemicphonebookapiListener *listener, GCFStruct *gcf,
                                             CtemicscpCallback *cookie) __asm__("FUN_09231fb4");
    virtual void respGetTelephoneBookTypes(CtemicphonebookapiListener *listener, GCFStruct *gcf,
                                           CtemicscpCallback *cookie) __asm__("FUN_09232644");
    virtual void respDownloadTelephoneBooks(CtemicphonebookapiListener *listener, GCFStruct *gcf,
                                            CtemicscpCallback *cookie) __asm__("FUN_09232b18");
    virtual void eventAvailability(CtemicphonebookapiListener *listener, GCFStruct *gcf) __asm__("FUN_09232464");
    int getErrorCode(GCFStruct *gcf) __asm__("FUN_0923093c");
    CtemicphonebookProperties *getInformationTable(GCFStruct *gcf, int *count) __asm__("FUN_09230c20");
    CtemicphonebookEntry *getTelephoneBookEntries(GCFStruct *gcf, int *failed, int *count) __asm__("FUN_0923157c");
    void setEventDestination() __asm__("FUN_092320c8");

    CHBString *m_connection;
    CHBString *m_service;
    CHBString *m_mostConnection;
    char **m_ctrlStrings;
    int m_156;
};

#endif
