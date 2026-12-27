/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 strcpy=0x08048cd0 strcmp=0x0804bcd4 strlen=0x0804cc08 strnicmp=0x0804c2bc */
enum { LabelSize = 64, CurrentDisc = 0, StandardDisc = 1 };
enum { MountFailed = -1, NoDisc = -20, InvalidArgument = -22, InvalidHandle = -101 };
enum EJobState { JobRunning = 2, JobDone = 4, JobFailed = 5 };
enum EDiscState { StandardNavigation = 6, UpdateNavigation = 8 };
enum EInsertState { InsertedUpdate = 8, InsertedOther = 12, InsertedUnknown = 13 };
enum ESkipDatabase { SkipNever = 1, SkipUpdate = 2, SkipAlways = 3 };

struct SCdmFileHandle {
    int m_0[5];
};

struct SDiscInfo {
    char m_label[LabelSize];
    int m_databaseCount;
    int m_databasePart;
    int m_isValid;
    SCdmFileHandle m_root;
};

struct SMediaRecognition;

struct SMediaRecognitionTable {
    int m_0[2];
    int (*m_start)(SMediaRecognition *recognition);
};

struct SMediaRecognition {
    const SMediaRecognitionTable *m_table;
};

struct SCdmDriver {
    int m_0[2];
    int (*m_getRootHandle)(const SCdmDriver *driver, SCdmFileHandle *handle);
};

class CCdmMountJob {
public:
    virtual ~CCdmMountJob();
    int prepare(int source, const SCdmFileHandle *root, int type, char *nobss, int nobssSize) __asm__("FUN_08e8f798");
    int isDatabaseSkipped(int disc) __asm__("FUN_08e8f7f0");
    int checkHandle() __asm__("FUN_08e8f8a4");
    int mountOther() __asm__("FUN_08e8f9c8");
    int declareStandard() __asm__("FUN_08e8fbc8");
    int mountStandard() __asm__("FUN_08e8fd84");
    int execute() __asm__("FUN_08e8fe44");

private:
    int m_source;
    int m_state;
    int m_result;
    int m_16[3];
    SCdmFileHandle m_root;
    int m_type;
    char *m_nobss;
    int m_nobssSize;
};

extern "C" {
void *memcpy(void *target, const void *source, unsigned size);
char *strcpy(char *target, const char *source);
int strcmp(const char *left, const char *right);
int strnicmp(const char *left, const char *right, unsigned size);
int strlen(const char *text);
void print(void *log, const char *format, ...) __asm__("FUN_08e832b0");
int getMilliseconds() __asm__("FUN_08e882c4");
int getInsertState() __asm__("FUN_08e8be80");
int getRootHandle(SCdmFileHandle *handle, unsigned disc) __asm__("FUN_08e8becc");
int getRawHandle(SCdmFileHandle *handle) __asm__("FUN_08e8bf1c");
SMediaRecognition *getMediaRecognition() __asm__("FUN_08e8ebb0");
int initMediaRecognition(SMediaRecognition *recognition, int state, const SCdmFileHandle *root) __asm__("FUN_08e8ebf4");
void clearDiscInfo() __asm__("FUN_08e8f6d0");
void storeDiscInfo() __asm__("FUN_08e8f6f0");
void reportNobssChange() __asm__("FUN_08e8f950");
void setInsertState(int state, const char *reason) __asm__("FUN_08e9031c");
void clearNobss() __asm__("FUN_08e95004");
int collectNobssGarbage() __asm__("FUN_08e9558c");
int saveNobss(char *target, int size) __asm__("FUN_08e955ac");
int restoreNobss(char *source, int size) __asm__("FUN_08e955dc");
int searchSkipDatabase(int, int, int disc) __asm__("FUN_08e95a80");
void moveDatabases(int source, int target) __asm__("FUN_08e9805c");
void closeDatabases(int disc) __asm__("FUN_08e980f0");
void openDatabases(int disc) __asm__("FUN_08e98168");
void clearDiscCache(void *disc) __asm__("FUN_08e98de8");
const char *getDiscName(int disc) __asm__("FUN_08e99180");
const char *getInsertStateName(int state) __asm__("FUN_08e991c0");
int isHandleValid(const SCdmFileHandle *handle) __asm__("FUN_08e99398");
int isSameHandle(const SCdmFileHandle *left, const SCdmFileHandle *right) __asm__("FUN_08e99528");
int isHandleOnDisc(const SCdmFileHandle *handle, int disc) __asm__("FUN_08e9958c");
int getDatabaseCount(int disc, int *count) __asm__("FUN_08e996e4");
int getDatabasePart(int disc, int *part) __asm__("FUN_08e998d8");
const char *getDiscLabel() __asm__("FUN_08e99e7c");
void trimLabel(char *label) __asm__("FUN_08e9a2d8");
int isDiscUnchanged() __asm__("FUN_08e8ff54");
int isCurrentDisc() __asm__("FUN_08e8ffe4");
}

extern char g_errorLog[] __asm__("d_09a5bc04");
extern char g_criticalLog[] __asm__("d_09a5bc24");
extern char g_infoLog[] __asm__("d_09a5bbe4");
extern void *g_currentDisc __asm__("d_09a5bbc8");
extern void *g_standardDisc __asm__("d_09a5bbcc");
extern const SCdmDriver *g_cdmDriver __asm__("d_09a5bbd0");
extern SDiscInfo g_discInfo __asm__("d_09d175c8");
extern const char g_wrongSource[] __asm__("s_09879298");
extern const char g_skipFound[] __asm__("s_098792bc");
extern const char g_skipUpdateUsed[] __asm__("s_098792e4");
extern const char g_skipUpdateRejected[] __asm__("s_09879314");
extern const char g_skipFailed[] __asm__("s_09879348");
extern const char g_handleIsStandard[] __asm__("s_09879388");
extern const char g_noRootHandle[] __asm__("s_098793b8");
extern const char g_rootIsRaw[] __asm__("s_098793ec");
extern const char g_handleInvalid[] __asm__("s_09879410");
extern const char g_saveFailed[] __asm__("s_09879470");
extern const char g_noNobssMemory[] __asm__("s_0987948c");
extern const char g_recognitionFailed[] __asm__("s_098794c0");
extern const char g_rootHandlesFailed[] __asm__("s_098794ec");
extern const char g_restoreFailed[] __asm__("s_09879510");
extern const char g_mountIncorrect[] __asm__("s_09879528");
extern const char g_noDiscInfo[] __asm__("s_09879558");
extern const char g_wrongInsertState[] __asm__("s_0987958c");
extern const char g_declareCalled[] __asm__("s_098795bc");
extern const char g_declareStandard[] __asm__("s_098795f0");
extern const char g_databaseCount[] __asm__("s_09879614");
extern const char g_databasePart[] __asm__("s_09879640");
extern const char g_rootIsStandard[] __asm__("s_09879664");
extern const char g_updateNavcd[] __asm__("s_09879694");
extern const char g_setCurrentUpdate[] __asm__("s_098796b0");
extern const char g_wrongUpdateState[] __asm__("s_098796cc");
extern const char g_unsupportedJob[] __asm__("s_0987970c");
extern const char g_executeMount[] __asm__("s_09879734");
extern const char g_mountOk[] __asm__("s_09879748");
extern const char g_mountFailed[] __asm__("s_0987976c");
extern const char g_infoInvalid[] __asm__("s_09879798");
extern const char g_currentLabel[] __asm__("s_098797b8");
extern const char g_storedLabel[] __asm__("s_098797cc");
extern const char g_infoLabel[] __asm__("s_098797e8");
extern const char g_labelLengthDiffers[] __asm__("s_098797fc");
extern const char g_labelDiffers[] __asm__("s_09879840");
extern const char g_countOfDiscs[] __asm__("s_09879874");
extern const char g_storedCount[] __asm__("s_09879884");
extern const char g_countDiffers[] __asm__("s_098798ac");
extern const char g_part[] __asm__("s_098798d0");
extern const char g_storedPart[] __asm__("s_098798dc");
extern const char g_partDiffers[] __asm__("s_09879900");

void storeDiscInfo()
{
    strcpy(g_discInfo.m_label, getDiscLabel());
    getDatabaseCount(CurrentDisc, &g_discInfo.m_databaseCount);
    getDatabasePart(CurrentDisc, &g_discInfo.m_databasePart);
    g_discInfo.m_isValid = 1;
}

int CCdmMountJob::prepare(int source, const SCdmFileHandle *root, int type, char *nobss, int nobssSize)
{
    if (source != 1) {
        print(g_errorLog, g_wrongSource);
        return InvalidArgument;
    }
    m_source = source;
    memcpy(&m_root, root, sizeof(m_root));
    m_type = type;
    m_nobss = nobss;
    m_nobssSize = nobssSize;
    return 0;
}

int CCdmMountJob::isDatabaseSkipped(int disc)
{
    SCdmFileHandle root;
    int isSkipped = 0;
    int hasRoot = 0;
    if (!getRootHandle(&root, disc))
        hasRoot = 1;
    int result = searchSkipDatabase(0, 0, disc);
    switch (result) {
    case SkipUpdate:
        print(g_infoLog, g_skipFound);
        isSkipped = 1;
        break;
    case SkipAlways:
        if (hasRoot == 1) {
            print(g_infoLog, g_skipUpdateUsed);
            isSkipped = 1;
        } else {
            print(g_infoLog, g_skipUpdateRejected);
        }
        break;
    case SkipNever:
        break;
    default:
        print(g_errorLog, g_skipFailed, result);
        break;
    }
    return isSkipped;
}

int CCdmMountJob::checkHandle()
{
    SCdmFileHandle root;
    if (isHandleOnDisc(&m_root, StandardDisc)) {
        print(g_errorLog, g_handleIsStandard);
        return 0;
    }
    if (getRawHandle(&root)) {
        print(g_criticalLog, g_noRootHandle);
        return NoDisc;
    }
    if (isSameHandle(&m_root, &root)) {
        print(g_errorLog, g_rootIsRaw);
        return NoDisc;
    }
    if (!isHandleValid(&m_root)) {
        print(g_errorLog, g_handleInvalid);
        return InvalidHandle;
    }
    return 0;
}

int CCdmMountJob::mountOther()
{
    SCdmFileHandle root;
    int result;
    int count;
    int part;
    int isSaved = 0;
    if (m_nobss && m_nobssSize) {
        isSaved = 1;
        clearDiscInfo();
        storeDiscInfo();
        closeDatabases(CurrentDisc);
        clearDiscCache(g_currentDisc);
        result = saveNobss(m_nobss, m_nobssSize);
        if (result) {
            print(g_errorLog, g_saveFailed);
            return result;
        }
    } else {
        clearDiscInfo();
        storeDiscInfo();
        print(g_infoLog, g_noNobssMemory);
    }
    clearNobss();
    reportNobssChange();
    result = g_cdmDriver->m_getRootHandle(g_cdmDriver, &root);
    if (!result) {
        result = initMediaRecognition(getMediaRecognition(), StandardNavigation, &root);
        if (!result) {
            SMediaRecognition *recognition = getMediaRecognition();
            result = recognition->m_table->m_start(recognition);
        } else {
            print(g_errorLog, g_recognitionFailed);
        }
    } else {
        print(g_errorLog, g_rootHandlesFailed);
    }
    if (result) {
        if (isSaved == 1) {
            result = restoreNobss(m_nobss, m_nobssSize);
            if (result) {
                print(g_errorLog, g_restoreFailed);
            } else {
                openDatabases(StandardDisc);
                result = MountFailed;
                clearDiscCache(g_standardDisc);
            }
        }
    } else {
        if (g_discInfo.m_isValid == 1) {
            count = result;
            part = result;
            getDatabaseCount(CurrentDisc, &count);
            getDatabasePart(CurrentDisc, &part);
            if (g_discInfo.m_databasePart != part || g_discInfo.m_databaseCount != count ||
                strcmp(g_discInfo.m_label, getDiscLabel()))
                print(g_infoLog, g_mountIncorrect);
        } else {
            print(g_infoLog, g_noDiscInfo);
        }
        memcpy(&g_discInfo.m_root, &root, sizeof(root));
    }
    return result;
}

int CCdmMountJob::declareStandard()
{
    SCdmFileHandle root;
    int count;
    int result;
    if (getInsertState() != InsertedUnknown && getInsertState() != InsertedOther &&
        getInsertState() != InsertedUpdate) {
        print(g_errorLog, g_wrongInsertState, getInsertStateName(getInsertState()));
        return MountFailed;
    }
    print(g_infoLog, g_declareCalled);
    if (getRootHandle(&root, StandardDisc)) {
        result = 0;
        moveDatabases(CurrentDisc, StandardDisc);
        openDatabases(StandardDisc);
        clearDiscCache(g_standardDisc);
        setInsertState(StandardNavigation, g_declareStandard);
    } else if (!isDatabaseSkipped(CurrentDisc)) {
        closeDatabases(StandardDisc);
        storeDiscInfo();
        result = collectNobssGarbage();
        if (!result) {
            count = 0;
            openDatabases(CurrentDisc);
            clearDiscCache(g_currentDisc);
            moveDatabases(CurrentDisc, StandardDisc);
            openDatabases(StandardDisc);
            clearDiscCache(g_standardDisc);
            getDatabaseCount(StandardDisc, &count);
            print(g_infoLog, g_databaseCount, count, getDiscName(StandardDisc));
            getDatabaseCount(CurrentDisc, &count);
            print(g_infoLog, g_databaseCount, count, getDiscName(CurrentDisc));
            getDatabasePart(StandardDisc, &count);
            print(g_infoLog, g_databasePart, count, getDiscName(StandardDisc));
            getDatabasePart(CurrentDisc, &count);
            print(g_infoLog, g_databasePart, count, getDiscName(CurrentDisc));
            setInsertState(StandardNavigation, g_declareStandard);
        }
    } else {
        result = mountOther();
    }
    return result;
}

int CCdmMountJob::mountStandard()
{
    SCdmFileHandle root;
    if (isHandleOnDisc(&m_root, StandardDisc)) {
        print(g_infoLog, g_rootIsStandard);
        return 0;
    }
    if (getRawHandle(&root)) {
        print(g_criticalLog, g_noRootHandle);
        return NoDisc;
    }
    if (isSameHandle(&m_root, &root)) {
        print(g_errorLog, g_rootIsRaw);
        return NoDisc;
    }
    if (isHandleValid(&m_root))
        return declareStandard();
    print(g_errorLog, g_handleInvalid);
    return InvalidHandle;
}

int CCdmMountJob::execute()
{
    int result;
    m_state = JobRunning;
    switch (m_type) {
    case StandardNavigation:
        print(g_infoLog, g_executeMount);
        result = mountStandard();
        break;
    case UpdateNavigation:
        print(g_infoLog, g_updateNavcd);
        result = checkHandle();
        if (result == 0) {
            if (getInsertState() == InsertedOther) {
                setInsertState(InsertedUpdate, g_setCurrentUpdate);
            } else {
                print(g_errorLog, g_wrongUpdateState);
                result = NoDisc;
            }
        }
        break;
    default:
        result = InvalidArgument;
        print(g_errorLog, g_unsupportedJob, getInsertStateName(m_type));
    }
    if (result == 0) {
        print(g_infoLog, g_mountOk, getMilliseconds());
        m_state = JobDone;
    } else {
        print(g_infoLog, g_mountFailed, getMilliseconds(), result);
        m_state = JobFailed;
    }
    m_result = result;
    return result;
}

int isDiscUnchanged()
{
    char label[LabelSize];
    int count = 0;
    int part = 0;
    if (g_discInfo.m_isValid) {
        strcpy(label, getDiscLabel());
        if (strcmp(label, g_discInfo.m_label))
            return 0;
        getDatabaseCount(CurrentDisc, &count);
        if (g_discInfo.m_databaseCount != count)
            return 0;
        getDatabasePart(CurrentDisc, &part);
        return g_discInfo.m_databasePart == part;
    }
    return 1;
}

int isCurrentDisc()
{
    char label[LabelSize];
    char storedLabel[LabelSize];
    if (!g_discInfo.m_isValid) {
        print(g_infoLog, g_infoInvalid);
        return 0;
    }
    int count = 0;
    int part = 0;
    strcpy(label, getDiscLabel());
    strcpy(storedLabel, g_discInfo.m_label);
    print(g_infoLog, g_currentLabel, label);
    print(g_infoLog, g_storedLabel, g_discInfo.m_label);
    print(g_infoLog, g_infoLabel, storedLabel);
    trimLabel(label);
    trimLabel(storedLabel);
    int length = strlen(label);
    int storedLength = strlen(storedLabel);
    if (length != storedLength) {
        print(g_infoLog, g_labelLengthDiffers, label, length, storedLabel, storedLength);
        return 0;
    }
    if (strnicmp(label, storedLabel, length)) {
        print(g_infoLog, g_labelDiffers, label, storedLabel);
        return 0;
    }
    getDatabaseCount(CurrentDisc, &count);
    print(g_infoLog, g_countOfDiscs, count);
    print(g_infoLog, g_storedCount, g_discInfo.m_databaseCount);
    if (g_discInfo.m_databaseCount != count) {
        print(g_infoLog, g_countDiffers);
        return 0;
    }
    getDatabasePart(CurrentDisc, &part);
    print(g_infoLog, g_part, part);
    print(g_infoLog, g_storedPart, g_discInfo.m_databasePart);
    if (g_discInfo.m_databasePart == part)
        return 1;
    print(g_infoLog, g_partDiffers);
    return 1;
}
