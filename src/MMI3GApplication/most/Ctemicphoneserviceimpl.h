#ifndef CTEMICPHONESERVICEIMPL_H
#define CTEMICPHONESERVICEIMPL_H

#pragma interface

#include "CMostServiceImpl.h"

extern const CHBTraceInfo phoneServiceTrace __asm__("d_09d08e34");

struct CPhoneListElement {
    int id;
    int type;
    int state;
};

class CtemicphoneListReader : public Ctemicscpapi {
public:
    CtemicphoneListReader(const char *name, const char *connection);
    virtual ~CtemicphoneListReader();
    virtual void processEvent(CtemicscpEvent *event);
    virtual char **ctrlStrings();
    virtual const char *name();
    virtual void mapGCFMessageToApi(CtemicscpapiListener *listener, const CHBString &name, GCFStruct *gcf,
                                    CtemicscpCallback *callback);
    virtual CPhoneListElement * getFblockList(unsigned &count);
    virtual int r12();
    virtual int updateFblocks(char **message);
    virtual void requestFblockList();

private:
    char m_140[48];
};

class CtemicphoneServiceReader : public Ctemicscpapi {
public:
    CtemicphoneServiceReader(const char *name, int id, const char *connection);
    virtual ~CtemicphoneServiceReader();
    virtual void processEvent(CtemicscpEvent *event);
    virtual char **ctrlStrings();
    virtual const char *name();
    virtual void mapGCFMessageToApi(CtemicscpapiListener *listener, const CHBString &name, GCFStruct *gcf,
                                    CtemicscpCallback *callback);
    virtual const char *fblockName();

private:
    char m_140[28];
};

class CtemicphoneserviceStub {
public:
    CtemicphoneserviceStub();
    virtual ~CtemicphoneserviceStub();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();

private:
    char m_4[104];
};

class Ctemicphoneserviceimpl;

class CPhoneWriter {
public:
    CPhoneWriter(const char *name, unsigned instance, Ctemicphoneserviceimpl *service, int id);
    virtual ~CPhoneWriter();
    int fblockId() __asm__("FUN_089e73b4");
    int instanceId() __asm__("FUN_089e73ce");

private:
    char m_4[468];
};

struct CPhoneFblockEntry {
    CMostSession *session;
    CPhoneWriter *writer;
    CtemicphoneServiceReader *reader;
    int type;
    int state;
};

class Ctemicphoneserviceimpl : public CtemicphoneserviceStub, public CHBMOSTDeviceStub, public CHBObject, public CHBTimerListener {
public:
    Ctemicphoneserviceimpl();
    virtual ~Ctemicphoneserviceimpl();
    virtual void processEvent();

private:
    CPhoneFblockEntry *createFBlocks(CPhoneListElement * list, unsigned count) __asm__("FUN_089de788");
    void updateFblock() __asm__("FUN_089dea40");

    CtemicphoneListReader *m_reader;
    CPhoneFblockEntry *m_table;
    unsigned m_count;
    CHBTimer *m_timer;
    CtemicscpMutex m_mutex;
};

#endif
