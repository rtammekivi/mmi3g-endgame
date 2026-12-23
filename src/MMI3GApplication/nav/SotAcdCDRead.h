#ifndef SOTACDCDREAD_H
#define SOTACDCDREAD_H

#include "SotTrace.h"
#include "SotAcdList.h"
#include "SotAcdCDConfig.h"
#include "SotAcdChunks.h"
#include "SotLwdbIndex.h"

struct SotAcdMemory {
    char m_0[7388];
    int m_isComplete;
    int m_isInterrupted;
    char m_index[240576];
    char m_buffer[524800];
    SotAcdSotChunkInfo m_chunks;
};

struct SotAcdChunkData {
    char *m_data;
    unsigned char m_file;
    int m_distance;
    int m_number;
};

class SotAcdCDRead {
public:
    enum State {
        Idle = 0,
        Start = 1,
        ReadingIndex = 2,
        IndexRead = 3,
        ReadingChunk = 4,
        ChunkRead = 5,
        ChunkReady = 6,
        StartExternal = 7,
        OpenExternal = 8,
        ReadingExternal = 9,
        ExternalRead = 10,
        JobDone = 11,
        JobFinished = 12,
        JobRunning = 13,
        Finished = 14,
        NoDisc = 15,
        Failed = 16
    };
    enum { MaxIndexSize = 0x3b000, MaxChunkSize = 8192, ExternalChunk = 64, SectorSize = 2048 };

    static void swapBytes(char *data, int size) __asm__("FUN_08f4410e");
    char *align(char *address) const __asm__("FUN_08f44198");
    void init(SotAcdMemory *memory) __asm__("FUN_08f441bc");
    void load(SotAcdMemory *memory) __asm__("FUN_08f44260");
    int startReload(const SotAcdPosition *position) __asm__("FUN_08f4433c");
    int restart() __asm__("FUN_08f443a8");
    int findExternalFile() __asm__("FUN_08f443ec");
    int pollJob() __asm__("FUN_08f44444");
    int openMedium() __asm__("FUN_08f444b0");
    int openFile(const char *name) __asm__("FUN_08f44558");
    int readData(char *data, int position, int size) __asm__("FUN_08f445a4");
    int readNextChunk() __asm__("FUN_08f44608");
    int readExternal() __asm__("FUN_08f44784");
    int openNextFile() __asm__("FUN_08f4498c");
    int distance(const SotAcdPosition *position, const SotAcdPosition *low, const SotAcdPosition *high) const
        __asm__("FUN_08f44b0c");
    int selectChunks() __asm__("FUN_08f44bd8");
    void updateDistances() __asm__("FUN_08f44ea8");
    int read(SotAcdChunkData *result) __asm__("FUN_08f44f5c");
    int needsReload(const SotAcdPosition *position, int limit) const __asm__("FUN_08f45440");
    int isInside(const SotAcdPosition *position) const __asm__("FUN_08f455fc");
    void trace() __asm__("FUN_08f45688");
    void startExternal() __asm__("FUN_08f44394");
    int state() const __asm__("FUN_08f3d028");
    int isComplete() const __asm__("FUN_08f3d048");
    void setComplete(int isComplete) __asm__("FUN_08f3d038");
    int reloadReason() const __asm__("FUN_08f3d058");
    int setReloadReason(int reason) __asm__("FUN_08f3d06c");
    int isTraced() const __asm__("FUN_08f3d084");
    void setInterrupted(int isInterrupted) { m_isInterrupted = isInterrupted; }
    int isInterrupted() const { return m_isInterrupted; }

private:
    int m_isInterrupted;
    signed char m_file;
    int m_state;
    int m_isComplete;
    SotAcdCDConfig *m_config;
    SotLwdbIndex m_index;
    char *m_buffer;
    SotAcdSotChunkInfo *m_chunks;
    int m_chunk;
    SotAcdChunkCache m_cache;
    int m_reloadReason;
    int m_isTraced;
};

int xacIsInside(const SotAcdPosition *position, const SotAcdPosition *low, const SotAcdPosition *high)
    __asm__("FUN_0827c418");
SotAcdPosition *normalisePosition(SotAcdPosition *position) __asm__("FUN_0827c314");
int planeDistance(const SotAcdPosition *from, const SotAcdPosition *to) __asm__("FUN_08f43354");

#endif
