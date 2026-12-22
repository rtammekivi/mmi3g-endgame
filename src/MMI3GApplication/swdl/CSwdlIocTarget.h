#ifndef CSWDLIOCTARGET_H
#define CSWDLIOCTARGET_H

#include "CSwdlTargetBases.h"
#include "CSwdlMostClients.h"
#include "CSPSwdlDevCtrlClientJob.h"

#pragma interface

struct CSwdlFinishedJob;

class CSwdlIocListener {
public:
    virtual void ioc0();
    virtual void ioc1();
    virtual void ioc2();
    virtual void ioc3();
    int m_4[2];
};

class CSwdlIocJob : public CSPSwdlDevCtrlClientJob, public CSwdlIocListener {
public:
    CSwdlIocJob(const char *name);
    ~CSwdlIocJob();
};

class CSwdlIocTarget : public CSwdlTargetBase,
                       public CSwdlMostControl,
                       public CSwdlIocJob,
                       public CSwdlMostClient {
public:
    CSwdlIocTarget(const CASWDLString &name);
    virtual ~CSwdlIocTarget();
    virtual void activate();
    virtual void deactivate();
    void readVersions() __asm__("FUN_086d5cc4");
    void jobFinished(CSwdlFinishedJob *job) __asm__("FUN_086d59a4");
    void writeBlock(const void *data, int size, int position) __asm__("FUN_086d5ac4");
    void startTransfer() __asm__("FUN_086d55c8");
    CHBString persistentName() __asm__("FUN_086d4e2c");
    void writeVersion() __asm__("FUN_086d517c");
    void runJob(CSwdlWorker *job) __asm__("FUN_086d556c");
    int reasonOf(int error) __asm__("FUN_086d4f9c");

    int m_154;
    CSwdlDeviceVersion m_version;
    int m_isLoaderForced;
    int m_isApplicationForced;
    int m_address;
    unsigned m_written;
    CHBString m_name;
    CSwdlWorker *m_reader;
    CSwdlWorker *m_writer;
    short m_process;
};

#endif
