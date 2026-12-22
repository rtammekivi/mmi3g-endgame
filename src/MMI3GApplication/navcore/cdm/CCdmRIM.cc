/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc strcmp=0x0804bcd4 strncpy=0x0804b1ac */
enum { EntryCount = 7, PathSize = 256, NameSize = 24, PatternSize = 444 };
enum { NoMoreEntries = -102, UnknownMessage = -1, StandardDisc = 1 };
enum EMessage { MessageStatus = 5500, MessageSearch = 5501, MessageResult = 5502 };
enum { SuppressTicks = 1500, ReportTicks = 100, TicksPerSecond = 100, SuppressSeconds = 15 };
enum EPolicy { PolicyInserted = 1, PolicyStarted = 2, PolicyConfigured = 3 };
enum EInsertState {
    StateUnknown,
    StateEjected,
    StateReading,
    StateEmpty,
    StateChecking,
    StateInvalid,
    StateStandard,
    StateChanged,
    StateUpdate,
    StateAudio,
    StateData,
    StateVideo,
    StateOther,
    StateNone
};

struct SCdmFileHandle {
    int m_0[5];
};

struct SCdmDirectoryIterator {
    int m_0[13];
};

struct SCdmMessageEntry {
    int m_isValid;
    char m_path[PathSize];
    char m_name[PathSize];
    int m_516;
    int m_offset;
    int m_524;
    int m_size;
    int m_changeCount;
    int m_isStandard;
    int m_540;
};

struct SCdmMessage {
    int m_context;
    int m_type;
    int m_count;
    SCdmMessageEntry m_entries[EntryCount];
};

struct SCdmSearchRequest {
    int m_context;
    int m_type;
    char m_pattern[PatternSize];
};

struct SMessageBasket {
    void *m_send;
    void *m_receive;
};

struct SCdmSettings {
    int m_0[3];
    int m_mostPolicy;
};

class CCdmRIM {
public:
    void sendStatus() __asm__("FUN_08e8cd50");
    void searchFileNamesInDbs(SCdmMessage *reply, const char *pattern) __asm__("FUN_08e8cdbc");
    void searchFileNamesInFS(SCdmMessage *reply, const char *pattern) __asm__("FUN_08e8cf98");
    void handleSearch() __asm__("FUN_08e8d124");
    void setInsertState(int state, const char *reason) __asm__("FUN_08e8d234");
    int isMostAccepted() __asm__("FUN_08e8d38c");
    int hasWork() __asm__("FUN_08e8d428");

private:
    int m_state;
    int m_changeCount;
    int m_isChanged;
    SMessageBasket m_basket;
    int m_insertTime;
    int m_reportTime;
    int m_isSuppressed;
};

extern "C" {
void *memset(void *target, int value, unsigned size);
int strcmp(const char *left, const char *right);
char *strncpy(char *target, const char *source, unsigned size);
}

void print(void *log, const char *format, ...) __asm__("FUN_08e832b0");
int getTicks() __asm__("FUN_08e882c4");
int sleepTicks(int ticks) __asm__("FUN_08e880d8");
int sendMessage(SMessageBasket *basket, const SCdmMessage *message) __asm__("FUN_08e91498");
int receiveMessage(SMessageBasket *basket, int type, SCdmSearchRequest *request) __asm__("FUN_08e914ec");
int hasMessage(SMessageBasket *basket) __asm__("FUN_08e915ec");
const char *getInsertStateName(int state) __asm__("FUN_08e991c0");
int getDirectoryIterator(SCdmDirectoryIterator *iterator, int disc) __asm__("FUN_08e8bfcc");
int openRootDirectory(SCdmDirectoryIterator *iterator, const SCdmFileHandle *root) __asm__("FUN_08e8c9e4");
void setSearchPattern(SCdmDirectoryIterator *iterator, const char *pattern) __asm__("FUN_08e8c4f0");
int rewindDirectory(SCdmDirectoryIterator *iterator) __asm__("FUN_08e8c73c");
int getNextEntry(SCdmDirectoryIterator *iterator, SCdmFileHandle *entry) __asm__("FUN_08e8c6a0");
int getFileHandleInfo(const SCdmFileHandle *handle, void *device, char *name, int nameSize, volatile int *size,
                      void *position) __asm__("FUN_08e8c130");
int getRawHandle(SCdmFileHandle *handle) __asm__("FUN_08e8bf1c");
int getFileOffset(const SCdmFileHandle *handle, int *offset) __asm__("FUN_08e9942c");
int getPhysicalName(const SCdmFileHandle *handle, char *name, int size) __asm__("FUN_08e9945c");
int getStartState(int) __asm__("FUN_08eb2664");
int getConfiguration() __asm__("FUN_08210c08");
int getConfigurationState(int configuration) __asm__("FUN_0822c4e4");
int isMostReady(void *manager) __asm__("FUN_08e8cc9c");

extern char g_errorLog[] __asm__("d_09a5bc04");
extern char g_infoLog[] __asm__("d_09a5bbe4");
extern char g_searchLog[] __asm__("d_09a5bbf4");
extern const SCdmSettings *g_settings __asm__("d_09874968");
extern const bool g_isSuppressing __asm__("d_09874984");
extern int g_isMostAccepted __asm__("d_09a5bbc0");
extern void *g_mostManager __asm__("d_09a32a80");
extern const char g_noStandardIterator[] __asm__("s_09877784");
extern const char g_tooManyEntries[] __asm__("s_098777cc");
extern const char g_infoFailedInDbs[] __asm__("s_09877800");
extern const char g_noPhysicalName[] __asm__("s_0987783c");
extern const char g_noFileOffset[] __asm__("s_0987787c");
extern const char g_searchFailed[] __asm__("s_098778b4");
extern const char g_noRootHandle[] __asm__("s_098778f8");
extern const char g_noDirectoryIterator[] __asm__("s_09877928");
extern const char g_infoFailedInFs[] __asm__("s_09877960");
extern const char g_anyName[] __asm__("s_0987799c");
extern const char g_anyFile[] __asm__("s_098779a0");
extern const char g_patternTooGeneral[] __asm__("s_098779a4");
extern const char g_stateSuppressed[] __asm__("s_098779d8");
extern const char g_stateChanged[] __asm__("s_09877a10");
extern const char g_sendUpdate[] __asm__("s_09877a44");
extern const char g_unknownState[] __asm__("s_09877a60");
extern const char g_mostAccepted[] __asm__("s_09877a78");

void CCdmRIM::sendStatus()
{
    if (m_isChanged == 1) {
        SCdmMessage message;
        memset(&message, 0, sizeof(message));
        message.m_context = 0;
        message.m_type = MessageStatus;
        message.m_count = m_changeCount;
        if (m_state == StateStandard)
            message.m_entries[0].m_isValid = 1;
        else
            message.m_entries[0].m_isValid = 0;
        *(int *)message.m_entries[0].m_path = 0;
        if (sendMessage(&m_basket, &message) == 1)
            m_isChanged = 0;
    }
}

void CCdmRIM::searchFileNamesInDbs(SCdmMessage *reply, const char *pattern)
{
    SCdmDirectoryIterator iterator;
    SCdmFileHandle handle;
    char name[NameSize];
    char path[PathSize];
    volatile int size;
    int offset;
    int count = reply->m_count;
    if (getDirectoryIterator(&iterator, StandardDisc)) {
        print(g_errorLog, g_noStandardIterator);
        return;
    }
    setSearchPattern(&iterator, pattern);
    rewindDirectory(&iterator);
    int result;
    do {
        result = getNextEntry(&iterator, &handle);
        if (result)
            break;
        if (count >= EntryCount) {
            print(g_infoLog, g_tooManyEntries, count, EntryCount);
            break;
        }
        result = getFileHandleInfo(&handle, 0, name, NameSize, &size, 0);
        if (result) {
            print(g_infoLog, g_infoFailedInDbs);
        } else {
            result = getPhysicalName(&handle, path, PathSize);
            if (result) {
                print(g_errorLog, g_noPhysicalName);
                path[0] = 0;
            }
            result = getFileOffset(&handle, &offset);
            if (result) {
                print(g_errorLog, g_noFileOffset);
                offset = 0;
                result = 0;
            }
            SCdmMessageEntry *entry = &reply->m_entries[count];
            entry->m_isValid = 1;
            strncpy(entry->m_path, path, PathSize);
            strncpy(entry->m_name, name, NameSize);
            entry->m_516 = 0;
            entry->m_offset = offset;
            entry->m_524 = 0;
            entry->m_size = size;
            entry->m_changeCount = m_changeCount;
            entry->m_540 = 0;
            if (m_state == StateStandard)
                entry->m_isStandard = 1;
            else
                entry->m_isStandard = 0;
            count++;
            reply->m_count = count;
        }
    } while (!result);
    if (result != NoMoreEntries)
        print(g_searchLog, g_searchFailed, pattern, result);
}

void CCdmRIM::searchFileNamesInFS(SCdmMessage *reply, const char *pattern)
{
    SCdmDirectoryIterator iterator;
    SCdmFileHandle handle;
    SCdmFileHandle root;
    char path[PathSize];
    volatile int size;
    int count = reply->m_count;
    if (getRawHandle(&root)) {
        print(g_infoLog, g_noRootHandle);
        return;
    }
    if (openRootDirectory(&iterator, &root)) {
        print(g_infoLog, g_noDirectoryIterator);
        return;
    }
    setSearchPattern(&iterator, pattern);
    rewindDirectory(&iterator);
    int result;
    do {
        result = getNextEntry(&iterator, &handle);
        if (result)
            break;
        if (count >= EntryCount) {
            print(g_infoLog, g_tooManyEntries, count, EntryCount);
            break;
        }
        result = getFileHandleInfo(&handle, 0, path, PathSize, &size, 0);
        if (!result) {
            SCdmMessageEntry *entry = &reply->m_entries[count];
            entry->m_isValid = 1;
            strncpy(entry->m_path, path, PathSize);
            entry->m_name[0] = 0;
            entry->m_516 = 0;
            entry->m_offset = 0;
            entry->m_524 = 0;
            entry->m_size = size;
            entry->m_changeCount = m_changeCount;
            entry->m_540 = 0;
            if (m_state == StateStandard)
                entry->m_isStandard = 1;
            else
                entry->m_isStandard = 0;
            count++;
            reply->m_count = count;
        } else {
            print(g_infoLog, g_infoFailedInFs);
        }
    } while (!result);
    if (result != NoMoreEntries)
        print(g_searchLog, g_searchFailed, pattern, result);
}

void CCdmRIM::handleSearch()
{
    SCdmSearchRequest request;
    SCdmMessage reply;
    if (receiveMessage(&m_basket, MessageSearch, &request) == 1) {
        memset(&reply, 0, sizeof(reply));
        if (!strcmp(g_anyName, request.m_pattern) || !strcmp(g_anyFile, request.m_pattern)) {
            print(g_infoLog, g_patternTooGeneral, request.m_pattern);
            reply.m_context = request.m_context;
            reply.m_type = UnknownMessage;
            reply.m_entries[0].m_isValid = MessageResult;
            reply.m_count = -1;
            reply.m_entries[0].m_path[0] = 0;
            sendMessage(&m_basket, &reply);
        } else {
            reply.m_type = MessageResult;
            reply.m_context = request.m_context;
            searchFileNamesInDbs(&reply, request.m_pattern);
            searchFileNamesInFS(&reply, request.m_pattern);
            sendMessage(&m_basket, &reply);
        }
    }
}

void CCdmRIM::setInsertState(int state, const char *reason)
{
    if (m_state == state)
        return;
    if (g_isSuppressing) {
        int isSuppressed = m_isSuppressed == 1 && state == StateEjected;
        if (isSuppressed && getTicks() - m_insertTime < SuppressTicks) {
            if (getTicks() - m_reportTime >= ReportTicks) {
                m_reportTime = getTicks();
                print(g_infoLog, g_stateSuppressed, state, getInsertStateName(state), SuppressSeconds,
                      (getTicks() - m_insertTime) / TicksPerSecond);
            }
            return;
        }
        m_isSuppressed = 0;
    }
    print(g_infoLog, g_stateChanged, m_state, getInsertStateName(m_state), state, getInsertStateName(state), reason);
    switch (state) {
    case StateChanged:
        m_changeCount++;
        m_isChanged = 1;
        break;
    case StateEjected:
    case StateEmpty:
    case StateInvalid:
    case StateStandard:
    case StateUpdate:
    case StateAudio:
    case StateData:
    case StateVideo:
    case StateOther:
    case StateNone:
        m_isChanged = 1;
        print(g_infoLog, g_sendUpdate, getInsertStateName(state));
    case StateUnknown:
    case StateReading:
    case StateChecking:
        if (m_state == StateChanged) {
            m_changeCount++;
            m_isChanged = 1;
        }
        break;
    default:
        print(g_errorLog, g_unknownState, state);
        break;
    }
    m_state = state;
}

int CCdmRIM::isMostAccepted()
{
    int isStandard = m_state == StateStandard;
    const SCdmSettings *settings;
    if (!isStandard || (settings = g_settings)->m_mostPolicy == PolicyInserted)
        return isStandard;
    int isStarted = getStartState(0) == 3;
    if (!isStarted || settings->m_mostPolicy == PolicyStarted)
        return isStarted;
    int isConfigured = getConfigurationState(getConfiguration()) == 2;
    if (!isConfigured || settings->m_mostPolicy == PolicyConfigured)
        return isConfigured;
    while (!g_mostManager)
        sleepTicks(10);
    return isMostReady(g_mostManager);
}

int CCdmRIM::hasWork()
{
    if (!g_isMostAccepted) {
        g_isMostAccepted = isMostAccepted();
        if (g_isMostAccepted)
            print(g_infoLog, g_mostAccepted, g_settings->m_mostPolicy);
        if (!g_isMostAccepted)
            return 0;
    }
    if (m_isChanged == 1 || hasMessage(&m_basket) == 1)
        return 1;
    return 0;
}
