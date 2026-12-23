/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN13CLwtJobWaiterC2Ev=0x08235e20 _ZTV11CLwtManager=0x0991dbe4 _ZN11CLwtManagerC1Ev=0x08f0930c _ZN11CLwtManagerD1Ev=0x08f073f0 _ZN11CLwtManagerD0Ev=0x08f07498 _ZN11CLwtManager10waitSignalEi=0x08f086bc _ZN19CLwtDatabaseMonitorC1EP13CNavDataQueuei=0x08f092c8 _ZN19CLwtDatabaseMonitorD1Ev=0x08f07374 _ZN22CLwtLocationInputCacheC1Ev=0x08f06a80 _ZN22CLwtLocationInputCacheD1Ev=0x08f06afc _ZN20CLwtPoiSearchManagerC1EP13CNavDataQueue=0x08f1cae0 _ZN20CLwtPoiSearchManagerD1Ev=0x08f1c720 _ZN11CLwtColumnsC1Ev=0x08ccdc4c _ZN23CLwtPoiCategorieSpellerC1EP13CNavDataQueue=0x08f1adf4 _ZN23CLwtPoiCategorieSpellerD1Ev=0x08f1ac3c _ZN16CLwtTryBestMatchC1EP13CNavDataQueue=0x08f147ac _ZN16CLwtTryBestMatchD1Ev=0x08f147da _ZN15CLwtTripStarterC1Ev=0x08f09d8a _ZdlPv=0x0807e414 _Znwj=0x0807e738 _ZN17CLwtNameListQueryC1Ev=0x08f1e754 _ZN15CLwtListRequestC1Ev=0x08f1ed6c _ZN18CLwtCountryDetailsC1Ev=0x08f14e84 _ZN14CLwtSpellCharsC1Ev=0x08f1a1dc _ZN16CLwtHouseNumbersC1Ev=0x08f162c4 _ZN20CLwtTryBestMatchPlusC1Ev=0x08f10130 _ZN18CLwtSDSGetListInfoC1EP23CLwtPoiCategorieSpeller=0x08f18c8c _ZN18CLwtSDSPrepareListC1EP20CLwtPoiSearchManagerP23CLwtPoiCategorieSpeller=0x08f170c8 _ZN18CLwtSDSReleaseListC1Ev=0x08f166e4 _ZN20CLwtSDSTranslateListC1Ev=0x08f16578 _ZN15CLwtZIPCityListC1Ev=0x08f0dd88 _ZN20CLwtLocDescTransformC1Ev=0x08f071d0 _ZN14CLwtSpellerJobC1Ev=0x08f0724c _ZN14CLwtGetDetailsC1EP13CISLitColumns=0x08f07270 _ZN17CLwtGetPoiDetailsC1EP13CISLitColumns=0x08f0729c strncpy=0x0804b1ac atexit=0x0804bfac __tcf_0=0x08f06814 _ZGVZ6runLwtvE7manager=0x09d5101c _ZZ6runLwtvE7manager=0x09d51024 */
#include "CLwtManager.h"
#include "CLwtCountryDetails.h"
#include "CLwtGetDetails.h"
#include "CLwtGetPoiDetails.h"
#include "CLwtListRequest.h"
#include "CLwtLitAccess.h"
#include "CLwtLocDescTransform.h"
#include "CLwtPoiResultHandlers.h"
#include "CLwtSDSGetListInfo.h"
#include "CLwtSDSPrepareList.h"
#include "CLwtSpellChars.h"
#include "CLwtTryBestMatchPlus.h"
#include "CLwtZIPCityList.h"
#include "lwtTracing.h"

extern "C" char *strncpy(char *target, const char *source, unsigned size);

class CLwtNameListQuery : public CLwtJobBase {
public:
    CLwtNameListQuery();
    virtual ~CLwtNameListQuery();
    virtual int handleRequest(CNavDataQueue *queue);

private:
    int m_16[173];
};

class CLwtHouseNumbers : public CLwtJobBase {
public:
    CLwtHouseNumbers();
    virtual ~CLwtHouseNumbers();
    virtual int handleRequest(CNavDataQueue *queue);

private:
    int m_16[2];
};

class CLwtSDSReleaseList : public CLwtJobBase {
public:
    CLwtSDSReleaseList();
    virtual ~CLwtSDSReleaseList();
    virtual int handleRequest(CNavDataQueue *queue);

private:
    int m_16;
};

class CLwtSDSTranslateList : public CLwtJobBase {
public:
    CLwtSDSTranslateList();
    virtual ~CLwtSDSTranslateList();
    virtual int handleRequest(CNavDataQueue *queue);
};

class CLwtSpellerJob : public CLwtJobBase {
public:
    CLwtSpellerJob();
    virtual ~CLwtSpellerJob();
    virtual int handleRequest(CNavDataQueue *queue);
};

struct SLwtConfiguration {
    char m_0[4];
    char m_isCacheEnabled;
};

int lwtQueue_getAmount(SLwtQueue *queue) __asm__("FUN_081fb74a");
void *lwtQueue_reserve(SLwtQueue *queue, unsigned size) __asm__("FUN_081fb790");
int lwtQueue_release(SLwtQueue *queue) __asm__("FUN_081fb910");
void *lwtQueue_peek(SLwtQueue *queue, unsigned *size) __asm__("FUN_081fb9b8");
int lwtQueue_copy(SLwtQueue *queue, void *target, unsigned size, unsigned *amount) __asm__("FUN_081fbae8");
int lwtQueue_commit(SLwtQueue *queue, unsigned size) __asm__("FUN_081fbdb8");
int lwtQueue_initialize(SLwtQueue *queue, void *storage, unsigned size, const char *name, int id, void *handler) __asm__("FUN_081fb630");
int sleepTicks(unsigned short ticks) __asm__("FUN_08e880d8");
unsigned getTicks() __asm__("FUN_08e882c4");
int getThreadState() __asm__("FUN_08e8be80");
int matchCommand(const char **text, const char *command) __asm__("FUN_08e8546c");
const char *getLwtVersion() __asm__("FUN_08f0c674");
const char *getLwtDate() __asm__("FUN_08f0c688");
CISGdbLitMainDirectory *getLwtDirectory(CLwtLitAccess *access) __asm__("FUN_08f070e0");
int getLwtActivity(CLwtLitAccess *access) __asm__("FUN_08f07168");
char getLwtSeparator(CLwtLitAccess *access) __asm__("FUN_08f07156");
void finishResult(CLwtLitAccess *access) __asm__("FUN_08f09640");
void setLwtPool(CLwtTryBestMatch *match, CISLitSearchPool *pool, CLwtJobBase *countries) __asm__("FUN_08f071aa");
void clearLwtPool(CLwtTryBestMatch *match) __asm__("FUN_08f071bc");
void releaseSpeller(CLwtPoiCategorieSpeller *speller) __asm__("FUN_08f1ac64");
int hasLwtPositions(CLwtPoiSearchManager *manager) __asm__("FUN_08f07196");
int testBestMatch(CLwtJobBase *job, const char *text) __asm__("FUN_08f115c0");
void *getLitDatabase() __asm__("FUN_08210c08");
int getDatabaseState(void *database) __asm__("FUN_0822c4e4");
int isDatabaseAvailable(void *database) __asm__("FUN_082362b8");
SLwtSavedCache *getSavedCache() __asm__("FUN_08f072c8");
void setSavedCache(CLwtLocationInputCache *cache, SLwtSavedCache *saved) __asm__("FUN_08f070a8");

extern int lwtCommandCount __asm__("d_09d5e6b0");
extern int lwtCommand __asm__("d_09d5e6ac");
extern char lwtCommandText[] __asm__("d_09d5e2ac");
extern int isStreetLetterSkipped __asm__("d_09a5c150");
extern int isCityLetterSkipped __asm__("d_09a5c154");
extern const char isLwtCacheConfigured __asm__("d_09874970");
extern int lwtCacheState __asm__("d_09d5e2a8");
extern const char commandCity[] __asm__("s_0991dc48");
extern const char cityOn[] __asm__("s_0991dc5c");
extern const char cityOff[] __asm__("s_0991dc88");
extern const char commandStreet[] __asm__("s_0991dcb4");
extern const char streetOn[] __asm__("s_0991dcc8");
extern const char streetOff[] __asm__("s_0991dcf4");
extern const char commandPending[] __asm__("s_0991dd24");
extern const char commandTest[] __asm__("s_0991dd4c");
extern const char commandStarted[] __asm__("s_0991dd5c");
extern const char initializeReceived[] __asm__("s_0991dd90");
extern const char messageReceived[] __asm__("s_0991ddc8");
extern const char requestCanceled[] __asm__("s_0991de2c");
extern const char databaseMissing[] __asm__("s_0991decc");
extern const char waitingState[] __asm__("s_0991def4");
extern const char databaseChecked[] __asm__("s_0991df1c");
extern const char initializedNotSent[] __asm__("s_0991df50");
extern const char loopEntered[] __asm__("s_0991dff0");
extern const char requestUnknown[] __asm__("s_0991e030");
extern const char messageNotDropped[] __asm__("s_0991e068");
extern const char resultSent[] __asm__("s_0991e090");
extern const char resultNotSent[] __asm__("s_0991e0c4");

extern SLwtQueue lwtRequestQueue __asm__("d_09d46be0");
extern SLwtQueue lwtStatusQueue __asm__("d_09d46ba4");
extern char lwtRequestStorage[] __asm__("d_09d4701c");
extern char lwtStatusStorage[] __asm__("d_09d46c1c");

enum { CommandTest = 11, CommandSize = 1024, RequestSize = 40960, StatusSize = 1024 };

CLwtManager::~CLwtManager()
{
    for (unsigned short i = 0; i < JobAmount; i++)
        delete m_jobs[i];
}

void CLwtManager::createJobs()
{
    for (unsigned short i = 0; i < JobAmount; i++)
        m_jobs[i] = 0;
    m_jobs[JobNameList] = new CLwtNameListQuery;
    m_jobs[JobList] = new CLwtListRequest;
    m_jobs[JobCountryDetails] = new CLwtCountryDetails;
    m_jobs[JobSpellChars] = new CLwtSpellChars;
    m_jobs[JobHouseNumbers] = new CLwtHouseNumbers;
    m_jobs[JobBestMatch] = new CLwtTryBestMatchPlus;
    m_jobs[JobGetListInfo] = new CLwtSDSGetListInfo(&m_speller);
    m_jobs[JobPrepareList] = new CLwtSDSPrepareList((CLwtPoiSearchManager *)getQueue(), &m_speller);
    m_jobs[JobReleaseList] = new CLwtSDSReleaseList;
    m_jobs[JobTranslateList] = new CLwtSDSTranslateList;
    m_jobs[JobZipCityList] = new CLwtZIPCityList;
    m_jobs[JobDescription] = new CLwtLocDescTransform;
    m_jobs[JobSpeller] = new CLwtSpellerJob;
    m_jobs[JobDetails] = new CLwtGetDetails(&m_columns);
    m_jobs[JobPoiDetails] = new CLwtGetPoiDetails(&m_columns);
}

const char *handleLwtCommand(const char *text) __asm__("FUN_08f0773c");
const char *handleLwtCommand(const char *text)
{
    if (matchCommand(&text, commandCity)) {
        int isSkipped = *text == '1';
        isCityLetterSkipped = isSkipped;
        return isSkipped ? cityOn : cityOff;
    }
    if (matchCommand(&text, commandStreet)) {
        int isSkipped = *text == '1';
        isStreetLetterSkipped = isSkipped;
        return isSkipped ? streetOn : streetOff;
    }
    if (lwtCommandCount)
        return commandPending;
    lwtCommandCount = 1;
    if (matchCommand(&text, commandTest)) {
        lwtCommand = CommandTest;
        strncpy(lwtCommandText, text, CommandSize);
    }
    return commandStarted;
}

int CLwtManager::waitForInitialize()
{
    int isInitialized = 0;
    do {
        unsigned size;
        if (lwtQueue_getAmount(m_statuses)) {
            SLwtStatus *status = (SLwtStatus *)lwtQueue_peek(m_statuses, &size);
            if (status && size) {
                if (status->m_type == SLwtStatus::Initialize) {
                    isInitialized = 1;
                    lwtTrace(lwtTraceInfo, initializeReceived);
                    m_replies = status->m_queue;
                    m_poiAmount = status->m_amount;
                }
                lwtQueue_release(m_statuses);
            }
        } else {
            sleepTicks(1);
        }
    } while (!isInitialized);
    return isInitialized;
}

int CLwtManager::startJob()
{
    int result = 0;
    unsigned size;
    SLwtManagerRequest *request = (SLwtManagerRequest *)lwtQueue_peek(m_requests, &size);
    if (request) {
        m_job = 0;
        switch (request->m_kind) {
        case 2:
            m_job = m_jobs[JobNameList];
            break;
        case 8:
            m_job = m_jobs[JobList];
            break;
        case 18:
        case 19:
        case 21:
            m_job = m_jobs[JobCountryDetails];
            break;
        case 32:
            m_job = m_jobs[JobSpellChars];
            break;
        case 25:
            m_job = m_jobs[JobHouseNumbers];
            break;
        case 30:
            m_job = m_jobs[JobZipCityList];
            break;
        case 11:
            m_job = m_jobs[JobBestMatch];
            break;
        case 15:
        case 16:
            m_job = m_jobs[JobGetListInfo];
            break;
        case 12:
        case 13:
            m_job = m_jobs[JobPrepareList];
            break;
        case 17:
            m_job = m_jobs[JobReleaseList];
            break;
        case 14:
            m_job = m_jobs[JobTranslateList];
            break;
        case 1:
            m_job = m_jobs[JobSpeller];
            break;
        case 5:
            m_job = m_jobs[JobDetails];
            break;
        case 6:
            m_job = m_jobs[JobPoiDetails];
            break;
        }
        if (m_job) {
            result = m_job->handleRequest((CNavDataQueue *)m_requests);
            if (result)
                lwtQueue_release(m_requests);
        }
    }
    return result;
}

int CLwtManager::handleRequest()
{
    int result = 0;
    SLwtRequestHeader header;
    unsigned size;
    if (lwtQueue_copy(m_requests, &header, sizeof header, &size) == 0) {
        lwtTrace(lwtTraceInfo, messageReceived, header.m_type, header.m_job, header.m_handle, size,
                 m_requests->m_storage + m_requests->m_readOffset);
        switch (header.m_type) {
        case 1:
        case 2:
            m_job = &m_searchManager;
            result = m_job->handleRequest((CNavDataQueue *)m_requests);
            break;
        case 0:
            result = startJob();
            break;
        case 3:
            m_job = m_jobs[JobReleaseList];
            result = m_job->handleRequest((CNavDataQueue *)m_requests);
            lwtQueue_release(m_requests);
            break;
        case 5:
            m_job = m_jobs[JobDescription];
            result = m_job->handleRequest((CNavDataQueue *)m_requests);
            lwtQueue_release(m_requests);
            break;
        }
    }
    return result;
}

int CLwtManager::handleStatus()
{
    int result = 1;
    unsigned size;
    SLwtStatus *status = (SLwtStatus *)lwtQueue_peek(m_statuses, &size);
    if (status && size) {
        switch (status->m_type) {
        case SLwtStatus::Cancel:
            sendState(m_replies, StateCanceled);
            lwtTrace(lwtTraceInfo, requestCanceled);
            m_isCanceled = 0;
            break;
        case SLwtStatus::Stop:
            if (m_job)
                m_job->cancel();
            break;
        default:
            result = 0;
            break;
        }
    }
    lwtQueue_release(m_statuses);
    return result;
}

int CLwtManager::openDatabase()
{
    CLwtLitAccess *access = getLwtLitAccess();
    access->open();
    if (access->isOpen(1)) {
        m_source = access->getSource();
        m_pool = access->getPool();
        m_iterator = access->getIterator();
        for (unsigned short i = 0; i < JobAmount; i++)
            m_jobs[i]->openDatabase();
        m_searchManager.init();
        m_searchManager.allocate(m_poiAmount);
        setLwtPool(&m_bestMatch, m_pool, m_jobs[JobCountryDetails]);
        m_cache.init(getLwtDirectory(access), m_pool);
        getLwtPoiResultHandlers()->setHandler(5, static_cast<CLwtSDSGetListInfo *>(m_jobs[JobGetListInfo]));
        getLwtPoiResultHandlers()->setHandler(6, static_cast<CLwtSDSPrepareList *>(m_jobs[JobPrepareList]));
    } else {
        lwtTrace(lwtTraceInfo, databaseMissing);
    }
    return access->isOpen(1);
}

void CLwtManager::closeDatabase()
{
    getLwtLitAccess()->close();
    clearLwtPool(&m_bestMatch);
    releaseSpeller(&m_speller);
    m_searchManager.release();
    for (unsigned short i = 0; i < JobAmount; i++)
        m_jobs[i]->closeDatabase();
    m_iterator = 0;
    m_pool = 0;
    m_source = 0;
}

int CLwtManager::sendInitialized(int isAvailable, int isReady)
{
    SLwtStateMessage *message = (SLwtStateMessage *)lwtQueue_reserve(m_replies, sizeof *message);
    if (message) {
        message->m_type = 0;
        message->m_isAvailable = isAvailable;
        message->m_isReady = isReady;
        message->m_hasPositions = hasLwtPositions(&m_searchManager);
        message->m_separator = getLwtSeparator(getLwtLitAccess());
        lwtQueue_commit(m_replies, sizeof *message);
    }
    return message != 0;
}

int CLwtManager::waitSignal(int job)
{
    while (isWaiting(job)) {
        int delay = 100;
        if (m_isCaching) {
            if (lwtQueue_getAmount(m_requests)) {
                m_cache.cancel(0);
                return 0;
            }
            delay = 5;
        } else {
            if (getLwtLitAccess()->isOpen(1)) {
                unsigned ticks = getTicks();
                if ((int)(ticks - m_ticks) > 10) {
                    lwtTrace(lwtTraceInfo, waitingState, getLwtActivity(getLwtLitAccess()));
                    m_ticks = ticks;
                }
            }
            if (lwtQueue_getAmount(m_statuses) && !handleStatus() && m_job)
                m_job->handleStatus((CNavDataQueue *)m_statuses);
            if (m_job) {
                if (lwtQueue_getAmount(m_requests) && m_job->checkRequest((CNavDataQueue *)m_requests) == 1)
                    lwtQueue_release(m_requests);
                delay = m_job->getDelay();
            }
        }
        sleepTicks(delay);
    }
    int error = getError();
    if (m_isCacheEnabled && (error == 3 || error == 4)) {
        if (m_isCaching)
            m_cache.cancel(1);
        else
            m_isCanceled = 1;
    } else {
        m_isCanceled = 0;
    }
    return 1;
}

int CLwtManager::checkDatabase(int *isAvailable)
{
    *isAvailable = 0;
    void *database = getLitDatabase();
    int state;
    while (true) {
        state = getDatabaseState(database);
        if (state == 2)
            break;
        sleepTicks(1);
    }
    *isAvailable = isDatabaseAvailable(database);
    return state == 2;
}

int CLwtManager::start()
{
    int isAvailable = 0;
    while (!isDatabaseKnown())
        sleepTicks(1);
    int isReady = checkDatabase(&isAvailable);
    lwtTrace(lwtTraceInfo, databaseChecked, isAvailable ? 'T' : 'F', isReady ? 'T' : 'F');
    if (isAvailable) {
        while (!openDatabase())
            sleepTicks(10);
    }
    if (!sendInitialized(isAvailable, isReady))
        lwtTrace(lwtTraceInfo, initializedNotSent);
    return isAvailable;
}

void CLwtManager::run()
{
    lwtTrace(lwtTraceInfo, loopEntered, getLwtVersion(), getLwtDate());
    if (!waitForInitialize()) {
        while (true)
            sleepTicks(200);
    }
    unsigned short delay = 0;
    int isAvailable = start();
    for (;; delay += delay <= MaximumDelay ? 1 : 0) {
        while (true) {
            if (!m_monitor.m_grant.isGranted()) {
                closeDatabase();
                m_monitor.m_grant.confirm();
                isAvailable = start();
            }
            if (!isAvailable) {
                sleepTicks(100);
                continue;
            }
            if (lwtQueue_getAmount(m_statuses)) {
                if (handleStatus())
                    delay = 0;
            }
            if (m_isCanceled) {
                if (getThreadState() == ThreadIdle) {
                    m_isCanceled = 0;
                    delay = 0;
                    sendState(m_replies, StateStopped);
                    break;
                }
            } else if (lwtQueue_getAmount(m_requests)) {
                int size = 0;
                delay = 1;
                m_isCacheUsable = 0;
                m_isCaching = 0;
                m_ticks = getTicks();
                if (handleRequest())
                    continue;
                unsigned amount;
                m_request = (SLwtRequestHeader *)lwtQueue_peek(m_requests, &amount);
                if (m_request && amount) {
                    if (m_isCacheEnabled && getThreadState() == ThreadIdle)
                        m_cache.unlock();
                    m_isCanceled = 0;
                    switch (m_request->m_type) {
                    case SLwtManagerRequest::Message:
                        size = handleMessage(m_request);
                        break;
                    case SLwtManagerRequest::Command:
                        size = handleCommand(m_request);
                        break;
                    default:
                        lwtTrace(lwtTraceInfo, requestUnknown);
                        break;
                    }
                    if (m_isCanceled) {
                        lwtQueue_commit(m_request->m_queue, 0);
                        sendState(m_replies, StateAborted);
                    } else {
                        if (int error = lwtQueue_release(m_requests))
                            lwtTrace(lwtTraceInfo, messageNotDropped, error);
                        if (size) {
                            char *position = m_request->m_queue->m_storage + m_request->m_queue->m_writeOffset;
                            int error = lwtQueue_commit(m_request->m_queue, size);
                            if (error == 0)
                                lwtTrace(lwtTraceInfo, resultSent, size, position);
                            else
                                lwtTrace(lwtTraceInfo, resultNotSent, error, position);
                        }
                        if (m_isCacheEnabled && m_isCacheUsable && getThreadState() == ThreadIdle && !lwtQueue_getAmount(m_requests))
                            m_cache.start(&m_isCaching);
                    }
                }
                delay = 0;
                finishResult(getLwtLitAccess());
                break;
            } else if (lwtCommandCount) {
                if (lwtCommand == CommandTest && m_jobs[JobBestMatch])
                    testBestMatch(m_jobs[JobBestMatch], lwtCommandText);
                lwtCommandCount = 0;
            }
            if (delay)
                sleepTicks(delay);
            break;
        }
    }
}

void runLwt() __asm__("FUN_08f06830");
void runLwt()
{
    static CLwtManager manager;
    lwtQueue_initialize(&lwtRequestQueue, lwtRequestStorage, RequestSize, 0, 0, 0);
    lwtQueue_initialize(&lwtStatusQueue, lwtStatusStorage, StatusSize, 0, 0, 0);
    manager.init(&lwtRequestQueue, &lwtStatusQueue);
    manager.run();
}
