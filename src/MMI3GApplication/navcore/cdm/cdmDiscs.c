/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc */
enum { DiscCount = 2, CdmNotInitialized = -22, CdmFailed = -1 };

typedef struct SCdmDriver SCdmDriver;

typedef struct SCdmDisc {
    int m_0[2];
    int (*m_open)(struct SCdmDisc *disc, void *handle);
    int m_12[17];
} SCdmDisc;

typedef struct {
    int m_0[211];
} SCdmDiscCache;

typedef struct SCdmStatus {
    int m_0[15];
    int (*m_update)(struct SCdmStatus *status);
} SCdmStatus;

extern int g_errorLog __asm__("d_09a5b6a4");
extern int g_cdmErrorLog __asm__("d_09a5bc04");
extern int g_cdmLog __asm__("d_09a5bbe4");
extern int g_cdmFatalLog __asm__("d_09a5bc24");
extern int g_areDiscsReady __asm__("d_09a5bbbc");
extern SCdmStatus *g_cdmStatus __asm__("d_09a5bbd0");
extern int g_usesIsoDriver __asm__("d_09d1697c");
extern int g_usesDatabaseDriver __asm__("d_09d16980");
extern SCdmDisc g_discs[] __asm__("d_09d1698c");
extern SCdmDiscCache g_discCaches[] __asm__("d_09d16a2c");
extern const char g_readNotInitialized[] __asm__("s_0987711c");
extern const char g_mountNotInitialized[] __asm__("s_09877150");
extern const char g_notInitialized[] __asm__("s_09877258");
extern const char g_databaseDriver[] __asm__("s_098773a8");
extern const char g_isoDriver[] __asm__("s_098773e4");
extern const char g_noDriver[] __asm__("s_09877418");
extern const char g_discOutOfRange[] __asm__("s_09877438");

#define REPORT_ERROR(format, ...) \
    do { \
        printDebprotLine(&g_errorLog, format, CdmFailed, __VA_ARGS__); \
    } while (0)

void *memset(void *target, int value, unsigned size);
void printDebprotLine(const void *config, const char *format, ...) __asm__("FUN_08e832b0");
int isCdmInitialized() __asm__("FUN_08e902e8");
int isCdmStopped() __asm__("FUN_08e8be80");
void *getCdmScheduler() __asm__("FUN_08e90a88");
int startReadJob(void *scheduler, void *job, int disc, int priority, void *file, void *data, int size, void *context)
    __asm__("FUN_08e90d9c");
int startMountJob(void *scheduler, void *job, int disc, int priority, void *file, void *data, int size, void *context)
    __asm__("FUN_08e90e58");
void initFileHandle(void *handle, int value) __asm__("FUN_08e9936c");
SCdmDriver *createDatabaseDriver() __asm__("FUN_08e91a98");
SCdmDriver *createIsoDriver() __asm__("FUN_08e93278");
void initDisc(SCdmDisc *disc, SCdmDiscCache *cache, SCdmDriver *driver, int number) __asm__("FUN_08e98d30");

int startAlignedRead(void *job, int disc, int priority, void *file, void *data, int size, void *context)
    __asm__("FUN_08e8bbd0");
int startDiscMount(void *job, int disc, int priority, void *file, void *data, int size, void *context)
    __asm__("FUN_08e8bc48");
int getRootHandle(void *handle, unsigned disc) __asm__("FUN_08e8becc");
int updateCdmStatus() __asm__("FUN_08e8bf60");
SCdmDriver *createCdmDriver() __asm__("FUN_08e8c2d4");
SCdmDisc *getDisc(unsigned disc) __asm__("FUN_08e8c364");

int startAlignedRead(void *job, int disc, int priority, void *file, void *data, int size, void *context)
{
    if (isCdmInitialized() == 1)
        return startReadJob(getCdmScheduler(), job, disc, priority, file, data, size, context);
    printDebprotLine(&g_cdmErrorLog, g_readNotInitialized);
    return CdmNotInitialized;
}

int startDiscMount(void *job, int disc, int priority, void *file, void *data, int size, void *context)
{
    if (isCdmInitialized() == 1)
        return startMountJob(getCdmScheduler(), job, disc, priority, file, data, size, context);
    printDebprotLine(&g_cdmErrorLog, g_mountNotInitialized);
    return CdmNotInitialized;
}

int getRootHandle(void *handle, unsigned number)
{
    SCdmDisc *disc;
    if (!isCdmInitialized())
        return CdmFailed;
    disc = getDisc(number);
    if (!disc) {
        initFileHandle(handle, 0);
        return CdmFailed;
    }
    return disc->m_open(disc, handle);
}

int updateCdmStatus()
{
    int state[3];
    if (!isCdmInitialized())
        return 0;
    if (isCdmStopped() == 1)
        return 0;
    memset(state, 0, sizeof(state));
    if (!g_cdmStatus) {
        printDebprotLine(&g_cdmErrorLog, g_notInitialized);
        return CdmFailed;
    }
    return g_cdmStatus->m_update(g_cdmStatus);
}

SCdmDriver *createCdmDriver()
{
    SCdmDriver *driver = 0;
    if (g_usesDatabaseDriver) {
        driver = createDatabaseDriver();
        if (driver) {
            printDebprotLine(&g_cdmLog, g_databaseDriver);
            return driver;
        }
    }
    if (g_usesIsoDriver) {
        driver = createIsoDriver();
        if (driver) {
            printDebprotLine(&g_cdmLog, g_isoDriver);
            return driver;
        }
    }
    if (!driver)
        printDebprotLine(&g_cdmFatalLog, g_noDriver);
    return driver;
}

SCdmDisc *getDisc(unsigned number)
{
    if (!g_areDiscsReady) {
        SCdmDriver *driver = createCdmDriver();
        int i;
        for (i = 0; i < DiscCount; i++)
            initDisc(&g_discs[i], &g_discCaches[i], driver, i);
        g_areDiscsReady = 1;
    }
    if (number >= DiscCount) {
        REPORT_ERROR(g_discOutOfRange, 248, number);
        return 0;
    }
    return &g_discs[number];
}
