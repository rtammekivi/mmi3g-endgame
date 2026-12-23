/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "xacDatabase.h"

struct SXacTableCursor {
    int m_session;
    int m_index;
};

enum EXacVersionChange {
    XAC_CHANGE_BEGIN,
    XAC_CHANGE_NEXT,
    XAC_CHANGE_END,
    XAC_CHANGE_VALIDATE
};

enum { LAST_TABLE = 99, VERSION_PENDING = -2 };

int tmcDbmCheckCounter() __asm__("FUN_08ea45cc");
const SXacRecord *getXacTable(int index) __asm__("FUN_08eaaa30");
int copyXacTableName(int data, char *name) __asm__("FUN_08eaa6a0");
void changeXacVersion(unsigned int change) __asm__("FUN_08ea460c");
int tmcNextTable(SXacTableCursor *cursor, char *id, char *part, char *name) __asm__("FUN_08ea47b4");

extern int xacVersion __asm__("d_09a5bd98");
extern int nextXacVersion __asm__("d_09a5bd9c");
extern int xacVersionDepth __asm__("d_09a5bda0");

extern const char tltDbInvalidText[] __asm__("s_0987ffa8");
extern const char tltNestingNegativText[] __asm__("s_09880018");
extern const char tltNestingNotDecrementedText[] __asm__("s_0988008c");

void changeXacVersion(unsigned int change)
{
    if (!isXacLoaded) {
        XAC_TRACE(tltDbInvalidText, -1, 1509);
        return;
    }
    if (xacVersionDepth < 0) {
        XAC_TRACE(tltNestingNegativText, -1, 1515);
        xacVersionDepth = 0;
        return;
    }
    navCoreLock();
    switch (change) {
    case XAC_CHANGE_BEGIN:
        xacVersionDepth++;
        nextXacVersion = 0;
        break;
    case XAC_CHANGE_NEXT:
        if (xacVersion != VERSION_PENDING) {
            nextXacVersion = xacVersion;
            if (xacVersion == -1)
                nextXacVersion = 0;
            nextXacVersion++;
            if (nextXacVersion < 0)
                nextXacVersion = 0;
        }
        if (xacVersionDepth > 0 && xacVersion != VERSION_PENDING)
            xacVersion = VERSION_PENDING;
        else if (xacVersion != VERSION_PENDING)
            xacVersion = nextXacVersion;
        break;
    case XAC_CHANGE_END:
        if (xacVersionDepth > 0)
            xacVersionDepth--;
        else
            XAC_TRACE(tltNestingNotDecrementedText, -1, 1562);
        if (!xacVersionDepth && xacVersion == VERSION_PENDING)
            xacVersion = nextXacVersion < 0 ? 0 : nextXacVersion;
        break;
    case XAC_CHANGE_VALIDATE:
        if (!xacVersionDepth && xacVersion < 0)
            xacVersion = 0;
        break;
    }
    navCoreUnlock();
}

int tmcNextTable(SXacTableCursor *cursor, char *id, char *part, char *name)
{
    if (!cursor)
        return -1;
    int session = tmcDbmCheckCounter();
    if (session < 0 || cursor->m_session != session)
        return -2;
    for (int index = cursor->m_index + 1; index <= LAST_TABLE; index++) {
        const SXacRecord *table = getXacTable(index);
        if (table && table->m_data) {
            if (id)
                *id = table->m_id;
            if (part)
                *part = table->m_part;
            if (name)
                copyXacTableName(table->m_data, name);
            cursor->m_index = index;
            return 0;
        }
    }
    cursor->m_index = LAST_TABLE + 1;
    return -1;
}
