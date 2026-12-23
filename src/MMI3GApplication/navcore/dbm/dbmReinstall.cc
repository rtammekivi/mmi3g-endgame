/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "dbmDatabase.h"
#include "dbmTrace.h"

struct SAreaBlocks {
    int m_area;
    SMemoryBlock *m_first;
    SMemoryBlock *m_last;
};

struct SDatabaseUser;

struct SDatabaseUserTable {
    void *m_unknown0;
    void (*m_open)(SDatabaseUser *user);
};

struct SDatabaseUser {
    const SDatabaseUserTable *m_table;
};

struct SFeRegistration;

extern STraceChannel *s_startupTrace __asm__("d_09874e68");
extern const char s_blockLock[] __asm__("d_09897618");
extern const char s_reinstallLock[] __asm__("d_09897624");
extern const char s_reinstall[] __asm__("s_09896b50");
extern const char s_memoryChecked[] __asm__("s_09896b90");
extern const char s_reopened[] __asm__("s_09896bb8");
extern const char s_unicodeChanged[] __asm__("s_09896be0");
extern const char s_noUnicode[] __asm__("s_09896c78");
extern const char s_useUnicode[] __asm__("s_09896cac");
extern const char s_startOpening[] __asm__("s_09896cf4");
extern const char s_endOpening[] __asm__("s_09896d0c");
extern const char s_databaseFound[] __asm__("s_09896d20");
extern const char s_noDatabase[] __asm__("s_09896d48");

int installBlocks(int mode, SAreaBlocks blocks) __asm__("FUN_08eae028");
void setMemoryState(int state) __asm__("FUN_08ec6578");
void openNames(SDbmHeader *header) __asm__("FUN_082813f8");
int xacReopenDatabase() __asm__("FUN_08281448");
void restoreBlock(SMemoryBlock *block) __asm__("FUN_08ebe848");
int registerUnicode(char *first, char *second, char *third, char *fourth) __asm__("FUN_08e8074c");
void setTextEncoding(int encoding) __asm__("FUN_08277ba8");
void traceInfo(const char *text) __asm__("FUN_08e830f0");
void restartJobs() __asm__("FUN_08ead970");
void traceStartup(STraceChannel *channel, const char *text) __asm__("FUN_08e89ac0");
int reinstallDatabase() __asm__("FUN_08ec1084");

int reinstallDatabase()
{
    resetWatch();
    dbmTrace(&traceDbm, s_reinstall, s_dbmData->m_isValid, s_isDbmValid);
    signalInvalidArea();
    dbmTrace(&traceDbm, s_memoryChecked, checkMemory(1, 1));
    SAreaBlocks blocks;
    blocks.m_area = 0;
    blocks.m_first = &s_dbmData->m_firstBlock;
    blocks.m_last = &s_dbmData->m_lastBlock;
    installBlocks(0, blocks);
    lockDatabase(s_blockLock);
    s_dbmHeader = &s_dbmData->m_header;
    setMemoryState(1);
    unlockDatabase(s_blockLock, 2169);
    if (s_dbmData->m_isValid) {
        openNames(&s_dbmData->m_header);
        int error = xacReopenDatabase();
        if (error)
            dbmTrace(&traceDbm, s_reopened, error);
    }
    lockDatabase(s_reinstallLock);
    if (s_dbmData->m_isValid) {
        restoreBlock(&s_dbmData->m_header.m_unicodeBlocks[0]);
        restoreBlock(&s_dbmData->m_header.m_unicodeBlocks[1]);
        restoreBlock(&s_dbmData->m_header.m_unicodeBlocks[3]);
        restoreBlock(&s_dbmData->m_header.m_unicodeBlocks[2]);
        int handle = registerUnicode(s_dbmData->m_header.m_unicodeBlocks[0].m_data,
                                     s_dbmData->m_header.m_unicodeBlocks[1].m_data,
                                     s_dbmData->m_header.m_unicodeBlocks[3].m_data,
                                     s_dbmData->m_header.m_unicodeBlocks[2].m_data);
        if (s_dbmData->m_header.m_unicodeHandle != handle)
            dbmTrace(&traceNavError, s_unicodeChanged, -1, 2209, s_dbmData->m_header.m_unicodeHandle, handle);
        if (s_dbmData->m_header.m_unicodeHandle == -1) {
            setTextEncoding(2);
            traceInfo(s_noUnicode);
        } else {
            setTextEncoding(4);
            traceInfo(s_useUnicode);
        }
    }
    enterNav();
    s_loadedLayers = s_dbmData->m_layerBlock.m_data;
    s_dbmFes = (SDbmFe *)s_dbmData->m_feBlock.m_data;
    validateDatabase(s_dbmData->m_isValid);
    setDbmStatus(s_dbmData->m_status);
    setUnknown10(s_dbmData->m_unknown10);
    leaveNav();
    unlockDatabase(s_reinstallLock, 2236);
    restartJobs();
    if (s_isDbmValid)
        signalLoadedArea();
    else
        signalInvalidArea();
    if (s_isDbmValid) {
        traceStartup(s_startupTrace, s_startOpening);
        traceStartup(s_startupTrace, s_endOpening);
        dbmTrace(&traceDbm, s_databaseFound);
    } else {
        dbmTrace(&traceDbm, s_noDatabase);
    }
    return s_isDbmValid ? 0 : -1;
}
