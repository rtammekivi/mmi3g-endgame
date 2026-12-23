/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "dbmMemory.h"

enum EDumpState { DUMP_IDLE, DUMP_ACTIVE, DUMP_CLOSED };

enum EDumpRecord { DUMP_START = 1, DUMP_DATA, DUMP_GAP, DUMP_4, DUMP_END };

void lockNdl(const char *name) __asm__("FUN_08ea3cac");
void unlockNdl(const char *name, int line) __asm__("FUN_08ea3d14");
void unloadRecord(unsigned int *parts, unsigned int mask, SMemoryBlock *record, int chunk, short layer) __asm__("FUN_08eb625c");
void updateDumpChecksum(int value) __asm__("FUN_08eb7280");
void writeDump(int kind, int value) __asm__("FUN_08eb72b4");
void addDumpRecord(int kind, int value) __asm__("FUN_08eb744c");
void addDumpAddress(int address) __asm__("FUN_08eb74e0");

extern const char unloadLock[] __asm__("d_0988f0d4");
extern int dumpChecksum __asm__("d_09d2306c");
extern int dumpState __asm__("d_09d2307c");
extern int dumpEnd __asm__("d_09d23080");
extern int dumpStart __asm__("d_09d23084");

extern const char helpUnloadLayerFeTeileText[] __asm__("s_0988eafc");
extern const char couldNotDeleteTeilOfText[] __asm__("s_0988eb84");
extern const char outputAtEndText[] __asm__("s_0988f8e4");

void unloadRecord(unsigned int *parts, unsigned int mask, SMemoryBlock *record, int chunk, short layer)
{
    if (!parts) {
        navTrace(xacTraceChannel, helpUnloadLayerFeTeileText, -1, 998);
        return;
    }
    if (!(*parts & mask))
        return;
    if (record && record->m_memory) {
        lockNdl(unloadLock);
        int error = releaseBlock(record);
        unlockNdl(unloadLock, 1008);
        if (error) {
            XAC_TRACE(couldNotDeleteTeilOfText, error, 1012, mask, chunk, layer);
            return;
        }
    }
    *parts &= ~mask;
}

void updateDumpChecksum(int value)
{
    if (dumpChecksum < 0)
        dumpChecksum = dumpChecksum * 2 ^ 0x104281;
    else
        dumpChecksum = dumpChecksum * 2;
    dumpChecksum += value;
}

void addDumpRecord(int kind, int value)
{
    updateDumpChecksum(value);
    switch (kind) {
    case DUMP_START:
        writeDump(0, 0);
    case DUMP_DATA:
    case DUMP_GAP:
        writeDump(1, value);
        break;
    case DUMP_4:
        break;
    case DUMP_END:
        writeDump(2, 0);
        break;
    }
}

void addDumpAddress(int address)
{
    switch (dumpState) {
    case DUMP_IDLE:
        addDumpRecord(DUMP_START, address);
        dumpState = DUMP_ACTIVE;
        dumpStart = address;
        dumpEnd = address + 1;
        break;
    case DUMP_ACTIVE:
        if (address == dumpEnd) {
            dumpEnd = address + 1;
        } else {
            addDumpRecord(DUMP_DATA, dumpEnd - dumpStart);
            addDumpRecord(DUMP_GAP, address - dumpEnd);
            dumpStart = address;
            dumpEnd = address + 1;
        }
        break;
    case DUMP_CLOSED:
        navTrace(xacTraceChannel, outputAtEndText, -1, 963);
        break;
    }
}
