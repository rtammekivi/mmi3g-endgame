/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 memset=0x0804b7cc _ZN15CGPriorityTableC1EiijjjjPK15SGPriorityEntryi=0x092a08f4 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern "C" void *memset(void *data, int value, unsigned size);

extern const CHBTraceInfo traceSetEntries __asm__("d_09d88efc");
extern const char collisionFile[] __asm__("s_09a01090");
extern const char entriesFormat[] __asm__("s_09a010a4");
extern const char wrongTypeFormat[] __asm__("s_09a010c8");

struct SGPriorityEntry {
    unsigned m_priority;
    unsigned m_firstType;
    unsigned m_first;
    unsigned m_secondType;
    unsigned m_second;
};

class CGPriorityTable {
public:
    CGPriorityTable(int firstType, int secondType, unsigned firstFrom, unsigned firstTo, unsigned secondFrom, unsigned secondTo,
                    const SGPriorityEntry *entries, int count);

private:
    int m_0[7];
};

class CGMapCollisionGrid {
public:
    enum { TypeCount = 13 };

    void clear() __asm__("FUN_092a0bd0");
    void setEntries(const SGPriorityEntry *entries, int count) __asm__("FUN_092a147c");

private:
    int m_0[3];
    const SGPriorityEntry *m_entries;
    int m_count;
    unsigned char m_highestPriority;
    int m_24;
    CGPriorityTable *m_tables[TypeCount][TypeCount];
};

void CGMapCollisionGrid::setEntries(const SGPriorityEntry *entries, int count)
{
    CHBTrace trace(&traceSetEntries);
    if (entries != m_entries || count != m_count) {
        m_entries = entries;
        m_count = count;
        clear();
        if (entries) {
            unsigned firstFrom[TypeCount][TypeCount];
            unsigned secondFrom[TypeCount][TypeCount];
            unsigned firstTo[TypeCount][TypeCount];
            unsigned secondTo[TypeCount][TypeCount];
            int isUsed[TypeCount][TypeCount];
            memset(firstFrom, 255, sizeof(firstFrom));
            memset(secondFrom, 255, sizeof(secondFrom));
            memset(firstTo, 0, sizeof(firstTo));
            memset(secondTo, 0, sizeof(secondTo));
            memset(isUsed, 0, sizeof(isUsed));
            for (int i = count - 1; i >= 0; i--) {
                if (entries[i].m_firstType < TypeCount && entries[i].m_secondType < TypeCount) {
                    if (entries[i].m_priority > 255)
                        hbAssertFailed(832, collisionFile);
                    if (entries[i].m_priority > m_highestPriority)
                        m_highestPriority = entries[i].m_priority;
                    isUsed[entries[i].m_firstType][entries[i].m_secondType] = 1;
                    if (entries[i].m_firstType > entries[i].m_secondType)
                        hbAssertFailed(839, collisionFile);
                    if (entries[i].m_firstType == entries[i].m_secondType && entries[i].m_first > entries[i].m_second)
                        hbAssertFailed(842, collisionFile);
                    if (entries[i].m_first != 0xffffffff) {
                        if (entries[i].m_first < firstFrom[entries[i].m_firstType][entries[i].m_secondType])
                            firstFrom[entries[i].m_firstType][entries[i].m_secondType] = entries[i].m_first;
                        if (entries[i].m_first > firstTo[entries[i].m_firstType][entries[i].m_secondType])
                            firstTo[entries[i].m_firstType][entries[i].m_secondType] = entries[i].m_first;
                    }
                    if (entries[i].m_second != 0xffffffff) {
                        if (entries[i].m_second < secondFrom[entries[i].m_firstType][entries[i].m_secondType])
                            secondFrom[entries[i].m_firstType][entries[i].m_secondType] = entries[i].m_second;
                        if (entries[i].m_second > secondTo[entries[i].m_firstType][entries[i].m_secondType])
                            secondTo[entries[i].m_firstType][entries[i].m_secondType] = entries[i].m_second;
                    }
                } else {
                    trace.error(entriesFormat, entries, count);
                    trace.error(wrongTypeFormat, entries[i].m_firstType, entries[i].m_first, entries[i].m_secondType, entries[i].m_second);
                }
            }
            for (int first = TypeCount - 1; first >= 0; first--) {
                for (int second = TypeCount - 1; second >= 0; second--) {
                    if (isUsed[first][second])
                        m_tables[first][second] = new CGPriorityTable(first, second, firstFrom[first][second], firstTo[first][second],
                                                                      secondFrom[first][second], secondTo[first][second], entries, count);
                }
            }
        }
    }
}
