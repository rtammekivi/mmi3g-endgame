/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "dbmMemory.h"

enum EDumpState { DUMP_IDLE, DUMP_ACTIVE, DUMP_CLOSED };

enum EDumpRecord { DUMP_START = 1, DUMP_DATA, DUMP_GAP, DUMP_4, DUMP_END };

void lockNdl(const char *name) __asm__("FUN_08ea3cac");
void unlockNdl(const char *name, int line) __asm__("FUN_08ea3d14");
void unloadRecord(unsigned int *parts, unsigned int mask, SMemoryBlock *record, int chunk, short layer) __asm__("FUN_08eb625c");
void updateDumpChecksum(int value) __asm__("FUN_08eb7280");
void writeDumpText(const char *format, ...) __asm__("FUN_08eb7108");
void writeDump(int kind, int value) __asm__("FUN_08eb72b4");
void addDumpRecord(int kind, int value) __asm__("FUN_08eb744c");
void addDumpAddress(int address) __asm__("FUN_08eb74e0");

extern const char unloadLock[] __asm__("d_0988f0d4");
extern int dumpChecksum __asm__("d_09d2306c");
extern int dumpState __asm__("d_09d2307c");
extern int dumpEnd __asm__("d_09d23080");
extern int dumpStart __asm__("d_09d23084");

extern int dumpColumn __asm__("d_09d23088");
extern int dumpValue __asm__("d_09d2308c");
extern int isDumpPending __asm__("d_09d23090");

extern const char helpUnloadLayerFeTeileText[] __asm__("s_0988eafc");
extern const char couldNotDeleteTeilOfText[] __asm__("s_0988eb84");
extern const char dBDText[] __asm__("s_0988f8c4");
extern const char emptyText[] __asm__("s_0988f8d0");
extern const char emptyText2[] __asm__("s_0988f8c0");
extern const char emptyText3[] __asm__("s_0988f8d4");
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

void writeDump(int kind, int value)
{
    char text[12];
    int next;
    int hasNext;
    hasNext = 0;
    next = 0;
    switch (kind) {
    case 0:
        dumpColumn = 3;
        isDumpPending = kind;
        return;
    case 1:
        if (isDumpPending) {
            next = value;
            hasNext = 1;
        } else {
            isDumpPending = kind;
            dumpValue = value;
        }
        break;
    }
    if (dumpColumn > 235) {
        writeDumpText(dBDText);
        dumpColumn = 0;
    }
    if (isDumpPending && !__builtin_expect(!hasNext && kind != 2, 1)) {
        if (dumpValue >= 1 && dumpValue <= 6) {
            writeDumpText(emptyText, (char)(dumpValue + 39));
            dumpColumn++;
            dumpValue = next;
            isDumpPending = hasNext;
        } else {
            char *position = &text[1];
            int count = 0;
            if (dumpValue < 0) {
                *position++ = '-';
                dumpValue = -dumpValue;
                dumpColumn++;
            }
            do {
                *position++ = dumpValue % 80 + '0';
                dumpValue /= 80;
                count++;
            } while (dumpValue);
            if (__builtin_expect(hasNext && count <= 2, 0) && next == 1) {
                text[0] = count + 37;
                isDumpPending = 0;
            } else {
                text[0] = count + 32;
                dumpValue = next;
                isDumpPending = hasNext;
            }
            dumpColumn++;
            dumpColumn += count;
            *position = 0;
            writeDumpText(emptyText2, text);
        }
    }
    if (kind == 2)
        writeDumpText(emptyText3);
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
