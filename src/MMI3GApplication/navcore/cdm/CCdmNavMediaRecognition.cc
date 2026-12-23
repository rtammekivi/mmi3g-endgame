/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-builtin */
/* asmtree-syms: strcmp=0x0804bcd4 _ZN23TCdmDirectoryPositionerC1Ev=0x08e8c914 _ZN23TCdmDirectoryPositionerD1Ev=0x08e8c478 _ZN14TCdmFileHandleC1Ev=0x08e8eda0 _ZN14TCdmFileHandleD1Ev=0x08e8edd0 */
#define REPORT(log, format, error, line) \
    do { \
        int code = (short)(error); \
        if (code) \
            print(log, format, code, line); \
    } while (0)

enum { NameSize = 24, LabelSize = 64, TagSize = 32, MaximumDepth = 10, DefaultPriority = 1 };
enum { NoDriver = -21, NoDisc = -20, NoMoreEntries = -102, InvalidHandle = -101, NoDiscType = -110, ScanFailed = -1 };
enum EDisc { CurrentDisc, StandardDisc };
enum EDiscUse { UsedByNone, UsedByStandard, UsedByCurrent, UsedByBoth };
enum EEntryType { EntryInvalid, EntryDirectory, EntryFile };
enum EStatus { StatusPrepared = 1, StatusRunning = 2, StatusDone = 3 };
enum EInsertState {
    StateInvalid = 5,
    StateStandard = 6,
    StateExternal = 7,
    StateUpdate = 8,
    StateOther = 13
};

struct SCdmFileHandle {
    int m_0[5];
};

struct SCdmDirectoryIterator;

struct SCdmDriver {
    int m_0[5];
    int (*m_getType)(const SCdmDriver *driver, const SCdmFileHandle *handle);
    int (*m_getInfo)(const SCdmDriver *driver, const SCdmFileHandle *handle, void *device, char *name, int nameSize,
                     unsigned *size, void *position);
    int (*m_findEntry)(const SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *entry,
                       const void *name, int mode);
};

struct SCdmDirectoryIterator {
    const SCdmDriver *m_driver;
    int m_4[5];
    const void *m_name;
    int m_28[6];
};

class TCdmFileHandle {
public:
    TCdmFileHandle();
    virtual ~TCdmFileHandle();
    void assign(const SCdmFileHandle *handle) __asm__("FUN_08e8ee58");
    int getFilename(char *name, int size) __asm__("FUN_08e8ee70");
    int getType() __asm__("FUN_08e8eed0");

private:
    const SCdmDriver *m_driver;
    int m_8[4];
};

class TCdmDirectoryPositioner {
public:
    TCdmDirectoryPositioner();
    virtual ~TCdmDirectoryPositioner();
    int init(const SCdmFileHandle *directory) __asm__("FUN_08e8c968");
    int getNextEntry(SCdmFileHandle *entry) __asm__("FUN_08e8ede8");

private:
    SCdmDirectoryIterator m_iterator;
};

struct SCdmDatabase {
    SCdmFileHandle m_handle;
    int m_priority;
};

class CCdmDatabaseList {
public:
    int add(const SCdmFileHandle *handle, int priority) __asm__("FUN_08e91228");
    int getFirst(int priority, SCdmDatabase *database) __asm__("FUN_08e912bc");
    int getNext(int priority, SCdmDatabase *database) __asm__("FUN_08e91314");
    int getPriority() const { return m_priority; }

private:
    int m_0[193];
    int m_priority;
};

struct SCdmDiscTag {
    int m_0[12];
};

struct SCdmInsertState {
    int m_0;
    int m_changeCount;
    int m_isChanged;
};

class CCdmNavMediaRecognition {
public:
    virtual ~CCdmNavMediaRecognition();
    int addFileToDatabase(const SCdmFileHandle *handle, int *context) __asm__("FUN_08e8ec6c");
    int addDatabases(int *context) __asm__("FUN_08e8eca8");
    int analyzeDisc() __asm__("FUN_08e8ef14");
    int scanDirectory(const SCdmFileHandle *directory, int depth, int *context) __asm__("FUN_08e8f1d4");
    int recognize() __asm__("FUN_08e8f480");

private:
    int m_4[6];
    int m_status;
    SCdmFileHandle m_root;
    int m_startTime;
    int m_endTime;
    int m_result;
    CCdmDatabaseList m_databases;
};

extern "C" int strcmp(const char *left, const char *right);
void print(void *log, const char *format, ...) __asm__("FUN_08e832b0");
void traceTiming(void *log, const char *format) __asm__("FUN_08e89ac0");
int getTicks() __asm__("FUN_08e882c4");
void beginCall(int disc, const char *function) __asm__("FUN_08e8eaa4");
void endCall(const char *function) __asm__("FUN_08e8eab2");
int getFileName(const SCdmFileHandle *handle, char *name, int size) __asm__("FUN_08e993f8");
int getHandleType(const SCdmFileHandle *handle) __asm__("FUN_08e99398");
int isDatabaseName(const char *name) __asm__("FUN_08e90488");
int getDatabasePriority(const char *name) __asm__("FUN_08e904b8");
int getRootState() __asm__("FUN_08e904e8");
void setInsertState(int state, const char *reason) __asm__("FUN_08e9031c");
SCdmInsertState *getInsertState() __asm__("FUN_08e8cce0");
void *getFirstDatabase() __asm__("FUN_08e97d1c");
void *getNextDatabase(void *database) __asm__("FUN_08e97d44");
int isOnStandardDisc(void *database) __asm__("FUN_08e97f98");
int isDatabaseOnDisc(void *database, int disc) __asm__("FUN_08e97ff8");
void moveDatabases(int source, int target) __asm__("FUN_08e9805c");
void closeDatabases(int disc) __asm__("FUN_08e980f0");
void openDatabases(int disc) __asm__("FUN_08e98168");
void clearDiscCache(void *disc) __asm__("FUN_08e98de8");
int getDiscLabel(int disc, char *label, int size) __asm__("FUN_08e99de0");
int openDiscTag(SCdmDiscTag *tag, int disc, const char *name) __asm__("FUN_08e99c20");
int setDiscTagMode(SCdmDiscTag *tag, int mode) __asm__("FUN_08e99cf4");
int readDiscTag(SCdmDiscTag *tag, char *text, int size) __asm__("FUN_08e99d08");
int isMountPrevented() __asm__("FUN_08e99aa8");
const char *getInternalLabel() __asm__("FUN_08e99dcc");
int isDiscUnchanged() __asm__("FUN_08e8ff54");
int isCurrentDisc() __asm__("FUN_08e8ffe4");

extern char g_errorLog[] __asm__("d_09a5bc04");
extern char g_fatalLog[] __asm__("d_09a5bc14");
extern char g_infoLog[] __asm__("d_09a5bbe4");
extern char g_reportLog[] __asm__("d_09a5b6a4");
extern char g_criticalLog[] __asm__("d_09a5b694");
extern void *const g_timing __asm__("d_09874e68");
extern const bool g_isDefaultPriorityOnly __asm__("d_09874985");
extern void *g_currentDisc __asm__("d_09a5bbc8");
extern void *g_standardDisc __asm__("d_09a5bbcc");
extern char g_entryName[] __asm__("d_09d175a0");
extern const char g_onlyDefault[] __asm__("s_0987888c");
extern const char g_nameFailed[] __asm__("s_098788b8");
extern const char g_addFailed[] __asm__("s_098788dc");
extern const char g_onlyPriority[] __asm__("s_09878900");
extern const char g_added[] __asm__("s_09878928");
extern const char g_nextNoDriver[] __asm__("s_09878950");
extern const char g_getNextEntry[] __asm__("s_09878980");
extern const char g_getFilename[] __asm__("s_098789a4");
extern const char g_unusedDatabase[] __asm__("s_098789d8");
extern const char g_illegalDiscs[] __asm__("s_09878a68");
extern const char g_logicError[] __asm__("s_09878a7c");
extern const char g_discLabel[] __asm__("s_09878af8");
extern const char g_standardKnown[] __asm__("s_09878b14");
extern const char g_navigationTag[] __asm__("s_09878b34");
extern const char g_typeTag[] __asm__("s_09878b44");
extern const char g_externalFound[] __asm__("s_09878b4c");
extern const char g_noTag[] __asm__("s_09878b7c");
extern const char g_navigationFound[] __asm__("s_09878b90");
extern const char g_otherActive[] __asm__("s_09878bc4");
extern const char g_labelDiffers[] __asm__("s_09878be0");
extern const char g_standardFirst[] __asm__("s_09878bfc");
extern const char g_noStandard[] __asm__("s_09878c20");
extern const char g_tooDeep[] __asm__("s_09878cb8");
extern const char g_scanInitFailed[] __asm__("s_09878d40");
extern const char g_scanFailed[] __asm__("s_09878d6c");
extern const char g_entryNameFailed[] __asm__("s_09878d9c");
extern const char g_foundDatabase[] __asm__("s_09878e24");
extern const char g_skipFile[] __asm__("s_09878e40");
extern const char g_skipDirectory[] __asm__("s_09878e5c");
extern const char g_notRecursing[] __asm__("s_09878e7c");
extern const char g_scanning[] __asm__("s_09878ea4");
extern const char g_addFileFailed[] __asm__("s_09878ec4");
extern const char g_invalidEntry[] __asm__("s_09878f50");
extern const char g_wrongStatus[] __asm__("s_09878fd4");
extern const char g_start[] __asm__("s_09879000");
extern const char g_newRoot[] __asm__("s_09879018");
extern const char g_discInserted[] __asm__("s_0987902c");
extern const char g_invalidRoot[] __asm__("s_09879050");
extern const char g_end[] __asm__("s_098790d4");
extern const char g_discChangedReport[] __asm__("s_098790e8");
extern const char g_discChanged[] __asm__("s_09879180");
extern const char g_readFailed[] __asm__("s_09879190");
extern const char g_invalidDisc[] __asm__("s_0987923c");
extern const char g_analyzed[] __asm__("s_0987924c");

int CCdmNavMediaRecognition::addDatabases(int *context)
{
    SCdmDatabase database;
    char name[NameSize];
    int priority;
    if (g_isDefaultPriorityOnly) {
        print(g_infoLog, g_onlyDefault);
        priority = DefaultPriority;
    } else {
        priority = m_databases.getPriority();
        print(g_infoLog, g_onlyPriority, priority);
    }
    for (int found = m_databases.getFirst(priority, &database); found == 1;
         found = m_databases.getNext(priority, &database)) {
        int result = getFileName(&database.m_handle, name, NameSize);
        if (result) {
            print(g_errorLog, g_nameFailed, result);
            return result;
        }
        result = addFileToDatabase(&database.m_handle, context);
        if (result) {
            print(g_errorLog, g_addFailed, name, result);
            return result;
        }
        print(g_infoLog, g_added, name);
    }
    return 0;
}

int TCdmDirectoryPositioner::getNextEntry(SCdmFileHandle *entry)
{
    if (!m_iterator.m_driver) {
        print(g_errorLog, g_nextNoDriver);
        return NoDriver;
    }
    beginCall(-1, g_getNextEntry);
    int result = m_iterator.m_driver->m_findEntry(m_iterator.m_driver, &m_iterator, entry, m_iterator.m_name, 1);
    endCall(g_getNextEntry);
    return result;
}

int TCdmFileHandle::getFilename(char *name, int size)
{
    if (!m_driver)
        return NoDriver;
    beginCall(-1, g_getFilename);
    int result = m_driver->m_getInfo(m_driver, (const SCdmFileHandle *)&m_driver, 0, name, size, 0, 0);
    endCall(g_getFilename);
    return result;
}

int CCdmNavMediaRecognition::analyzeDisc()
{
    char label[LabelSize];
    SCdmDiscTag tag;
    char type[TagSize];
    int isStandardUsed = 0;
    int isCurrentUsed = 0;
    int isDifferent = 0;
    for (void *database = getFirstDatabase(); database; database = getNextDatabase(database)) {
        unsigned discs = UsedByNone;
        if (isOnStandardDisc(database))
            discs = UsedByStandard;
        if (isDatabaseOnDisc(database, CurrentDisc))
            discs |= UsedByCurrent;
        switch (discs) {
        case UsedByNone:
            print(g_reportLog, g_unusedDatabase, ScanFailed, 452);
            break;
        case UsedByStandard:
            isStandardUsed = isDifferent = 1;
            break;
        case UsedByCurrent:
            isDifferent = 1;
            isCurrentUsed = 1;
            break;
        case UsedByBoth:
            isStandardUsed = isCurrentUsed = 1;
            break;
        default:
            print(g_fatalLog, g_illegalDiscs, discs);
            break;
        }
    }
    if (!isCurrentUsed)
        return StateInvalid;
    clearDiscCache(g_currentDisc);
    int result = getDiscLabel(CurrentDisc, label, LabelSize);
    if (result) {
        REPORT(g_reportLog, g_logicError, result, 517);
        return StateInvalid;
    }
    print(g_infoLog, g_discLabel, label);
    if (!isDifferent) {
        print(g_infoLog, g_standardKnown);
        return StateStandard;
    }
    openDiscTag(&tag, CurrentDisc, g_navigationTag);
    setDiscTagMode(&tag, 3);
    if (readDiscTag(&tag, type, TagSize)) {
        openDiscTag(&tag, CurrentDisc, g_typeTag);
        setDiscTagMode(&tag, 3);
        if (!readDiscTag(&tag, type, TagSize)) {
            print(g_infoLog, g_externalFound, type);
            return StateExternal;
        }
        print(g_infoLog, g_noTag);
        m_result = NoDiscType;
        return StateInvalid;
    }
    print(g_infoLog, g_navigationFound, type);
    if (isStandardUsed) {
        print(g_infoLog, g_otherActive);
        if (isMountPrevented() == 1)
            return StateOther;
        return StateUpdate;
    }
    const char *internalLabel = getInternalLabel();
    if (internalLabel && *internalLabel && strcmp(internalLabel, label)) {
        print(g_infoLog, g_labelDiffers);
        if (isMountPrevented() == 1)
            return StateOther;
        return StateUpdate;
    }
    int isUnchanged = isDiscUnchanged();
    if (isUnchanged == 1) {
        print(g_infoLog, g_standardFirst);
        moveDatabases(CurrentDisc, StandardDisc);
        openDatabases(StandardDisc);
        clearDiscCache(g_standardDisc);
        SCdmInsertState *state = getInsertState();
        state->m_changeCount++;
        state->m_isChanged = isUnchanged;
        return StateStandard;
    }
    if (isCurrentDisc() == 1) {
        print(g_infoLog, g_noStandard);
        return StateOther;
    }
    print(g_infoLog, g_noStandard);
    return StateUpdate;
}

int CCdmNavMediaRecognition::scanDirectory(const SCdmFileHandle *directory, int depth, int *context)
{
    TCdmDirectoryPositioner iterator;
    SCdmFileHandle handle;
    if (!directory)
        return ScanFailed;
    if (depth > MaximumDepth) {
        do {
            print(g_reportLog, g_tooDeep, ScanFailed, 316, depth);
        } while (0);
        return ScanFailed;
    }
    int result = iterator.init(directory);
    if (result) {
        print(g_infoLog, g_scanInitFailed, result);
        return result;
    }
    for (;;) {
        TCdmFileHandle file;
        result = iterator.getNextEntry(&handle);
        if (result == NoMoreEntries)
            break;
        if (result) {
            print(g_infoLog, g_scanFailed, result);
            return result;
        }
        file.assign(&handle);
        result = file.getFilename(g_entryName, NameSize);
        if (result) {
            REPORT(g_reportLog, g_entryNameFailed, result, 353);
            return result;
        }
        switch (file.getType()) {
        case EntryFile:
            if (isDatabaseName(g_entryName)) {
                print(g_infoLog, g_foundDatabase, g_entryName);
                result = m_databases.add(&handle, getDatabasePriority(g_entryName));
                if (result)
                    return result;
            } else {
                print(g_infoLog, g_skipFile, g_entryName);
            }
            break;
        case EntryDirectory:
            if (g_entryName[0] == '.') {
                print(g_infoLog, g_skipDirectory, g_entryName);
            } else if (depth < 0) {
                print(g_infoLog, g_notRecursing, g_entryName);
            } else {
                print(g_infoLog, g_scanning, g_entryName);
                result = scanDirectory(&handle, depth + 1, context);
                if (result) {
                    REPORT(g_reportLog, g_addFileFailed, result, 395);
                    return result;
                }
            }
            break;
        case EntryInvalid:
            print(g_reportLog, g_invalidEntry, ScanFailed, 404);
            return ScanFailed;
        }
    }
    return addDatabases(context);
}

int CCdmNavMediaRecognition::recognize()
{
    int result;
    if (m_status != StatusPrepared) {
        print(g_errorLog, g_wrongStatus, m_status);
        return NoDisc;
    }
    m_status = StatusRunning;
    traceTiming(g_timing, g_start);
    m_startTime = getTicks();
    m_endTime = -1;
    m_result = 0;
    setInsertState(getRootState(), g_newRoot);
    print(g_infoLog, g_discInserted);
    switch (getHandleType(&m_root)) {
    case EntryFile: {
        int context = 0;
        result = addFileToDatabase(&m_root, &context);
        if (result)
            REPORT(g_criticalLog, g_addFileFailed, result, 121);
        break;
    }
    case EntryDirectory: {
        int context = 0;
        result = scanDirectory(&m_root, -1, &context);
        if (result)
            REPORT(g_criticalLog, g_addFileFailed, result, 140);
        break;
    }
    default:
        result = InvalidHandle;
        REPORT(g_criticalLog, g_invalidRoot, InvalidHandle, 153);
        break;
    }
    if (result) {
        traceTiming(g_timing, g_end);
        m_endTime = getTicks();
        closeDatabases(CurrentDisc);
        clearDiscCache(g_currentDisc);
        if (result == InvalidHandle) {
            REPORT(g_criticalLog, g_discChangedReport, InvalidHandle, 168);
            setInsertState(StateInvalid, g_discChanged);
        } else {
            REPORT(g_reportLog, g_readFailed, result, 174);
            setInsertState(StateInvalid, g_invalidDisc);
        }
    } else {
        openDatabases(CurrentDisc);
        setInsertState(analyzeDisc(), g_analyzed);
        m_endTime = getTicks();
        traceTiming(g_timing, g_end);
    }
    m_result = result;
    m_status = StatusDone;
    return result;
}
