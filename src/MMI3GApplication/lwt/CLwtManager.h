#ifndef CLWTMANAGER_H
#define CLWTMANAGER_H

#pragma interface

#include "CLwtJobBase.h"
#include "CLwtLocationInputCache.h"
#include "CLwtPoiCategorieSpeller.h"
#include "CLwtPoiSearchManager.h"
#include "CLwtTextQuery.h"
#include "CLwtTryBestMatch.h"

struct SLwtQueue {
    const char *m_name;
    int m_id;
    void *m_handler;
    int m_isInitialized;
    char *m_storage;
    unsigned m_size;
    int m_count;
    unsigned m_writeOffset;
    unsigned m_readOffset;
    int m_36[5];
};

struct SLwtManagerRequest : public SLwtRequest {
    enum { Command = 0, Message = 6 };

    int m_kind;
};

struct SLwtRequestHeader {
    SLwtQueue *m_queue;
    int m_4;
    unsigned short m_job;
    unsigned short m_handle;
    int m_type;
};

struct SLwtColumnsRequest : public SLwtManagerRequest {
    CISLitColumns m_columns;
    unsigned m_flags;
};

struct SLwtTripRequest : public SLwtColumnsRequest {
    enum { OptionAmount = 33 };

    char m_116c[136];
    int m_optionAmount;
    int m_options[OptionAmount];
    int m_handle;
    char m_target[1];
};

struct SLwtStatus {
    enum { Initialize, Cancel, Stop };

    SLwtQueue *m_queue;
    int m_type;
    unsigned short m_amount;
};

struct SLwtStateMessage {
    int m_type;
    int m_isAvailable;
    int m_isReady;
    int m_hasPositions;
    char m_separator;
};

class CLwtDatabaseMonitor {
public:
    CLwtDatabaseMonitor(CNavDataQueue *queue, int amount);
    ~CLwtDatabaseMonitor();

private:
    int m_0[2];

public:
    class CGrant {
    public:
        int isGranted() __asm__("FUN_08ebbc9c");
        void confirm() __asm__("FUN_08ebbbec");

    private:
        int m_0[0x1c02];
    } m_grant;
};

class CLwtTripStarter {
public:
    CLwtTripStarter();
    int start(const void *criteria, int handle, const int *options, int amount) __asm__("FUN_08f0b064");

private:
    int m_state;
    int m_trip;
    int m_viaList;
};

class CLwtJobWaiter {
public:
    CLwtJobWaiter();
    virtual int waitSignal(int job);
    virtual void signal(int job);
    virtual int isInterruptible();

    int isWaiting(int job) const __asm__("FUN_080b8a38");
    int getError() const __asm__("FUN_08235f24");

private:
    int m_4[7];
};

class CLwtManager : public CLwtJobWaiter {
public:
    enum Job {
        JobNameList,
        JobList,
        JobCountryDetails,
        JobSpellChars,
        JobHouseNumbers,
        JobBestMatch,
        JobGetListInfo,
        JobPrepareList,
        JobReleaseList,
        JobTranslateList,
        JobZipCityList,
        JobDescription,
        JobSpeller,
        JobDetails,
        JobPoiDetails,
        JobAmount
    };
    enum State { StateCanceled = 1, StateAborted = 2, StateStopped = 3 };
    enum { ThreadIdle = 6, MaximumDelay = 4 };

    CLwtManager();
    virtual int waitSignal(int job);
    virtual ~CLwtManager();

    CNavDataQueue *getQueue() __asm__("FUN_08f07214");
    void init(SLwtQueue *requests, SLwtQueue *statuses) __asm__("FUN_08f07808");
    void createJobs() __asm__("FUN_08f07548");
    int waitForInitialize() __asm__("FUN_08f07858");
    int startJob() __asm__("FUN_08f07900");
    int handleRequest() __asm__("FUN_08f07a6c");
    int handleStatus() __asm__("FUN_08f07bc4");
    void sendState(SLwtQueue *queue, int state) __asm__("FUN_08f07b80");
    void *createReply(int size, int type) __asm__("FUN_08f07c6c");
    int handleMessage(const SLwtRequestHeader *request) __asm__("FUN_08f08264");
    int handleCommand(const SLwtRequestHeader *request) __asm__("FUN_08f08e74");
    int openDatabase() __asm__("FUN_08f08408");
    void closeDatabase() __asm__("FUN_08f08560");
    int sendInitialized(int isAvailable, int isReady) __asm__("FUN_08f085f4");
    int isDatabaseKnown() __asm__("FUN_08f08680");
    int checkDatabase(int *isAvailable) __asm__("FUN_08f08848");
    int start() __asm__("FUN_08f088a4");
    void run() __asm__("FUN_08f08f54");

    int listNames(const SLwtColumnsRequest *request) __asm__("FUN_08f07cbc");
    int setColumns(const SLwtColumnsRequest *request) __asm__("FUN_08f07d90");
    int getText(const SLwtColumnsRequest *request) __asm__("FUN_08f082a8");
    int countResults(const SLwtColumnsRequest *request) __asm__("FUN_08f08364");
    int getPhonemes(const SLwtColumnsRequest *request) __asm__("FUN_08f07e6c");
    int startTrip(const SLwtTripRequest *request) __asm__("FUN_08f08954");

private:
    void *m_source;
    CISLitSearchPool *m_pool;
    CISLitDatabaseIterator *m_iterator;
    CLwtDatabaseMonitor m_monitor;
    CLwtLocationInputCache m_cache;
    unsigned short m_poiAmount;
    CLwtPoiSearchManager m_searchManager;
    CLwtJobBase *m_jobs[JobAmount];
    CISLitColumns m_columns;
    CLwtPoiCategorieSpeller m_speller;
    CLwtTryBestMatch m_bestMatch;
    CLwtTripStarter m_trip;
    SLwtRequestHeader *m_request;
    int m_isCacheEnabled;
    int m_isCacheUsable;
    int m_isCaching;
    int m_isCanceled;
    unsigned m_ticks;
    SLwtQueue *m_requests;
    int m_state;
    SLwtQueue *m_statuses;
    SLwtQueue *m_replies;
    CLwtJobBase *m_job;
};

#endif
