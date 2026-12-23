/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "SotAcdCDRead.h"

extern const char s_openFailed[] __asm__("s_09928f30");
extern const char s_startExternal[] __asm__("s_09928f6c");
extern const char s_externalFailed[] __asm__("s_09928f94");
extern const char s_waitExternal[] __asm__("s_09928fd0");
extern const char s_externalArrived[] __asm__("s_09929008");
extern const char s_waitChunk[] __asm__("s_09929038");
extern const char s_gotChunk[] __asm__("s_0992906c");
extern const char s_noBuffer[] __asm__("s_099290a0");

static inline int isInvalidRange(unsigned char first, unsigned char last)
{
    int isEmpty = (first > 7) | (last == 0);
    if (isEmpty)
        return 1;
    return last > 8;
}

int SotAcdCDRead::read(SotAcdChunkData *result)
{
    if (m_config && m_config->isInserted()) {
        if (m_state == NoDisc) {
            if (m_config->isReady() || m_config->isForeign())
                m_state = Idle;
        } else if (m_state == Idle) {
            if (!m_config->isReady() && !m_config->isForeign())
                m_state = NoDisc;
        } else if (m_state == Start) {
            m_file = -1;
            if (openMedium()) {
                m_state = openNextFile();
            } else {
                sotTrace(&sotDebug, s_openFailed);
                m_state = Failed;
            }
        } else if (m_state == StartExternal) {
            sotTrace(&sotDebug, s_startExternal);
            if (openMedium()) {
                m_state = findExternalFile() ? OpenExternal : Finished;
            } else {
                sotTrace(&sotDebug, s_externalFailed);
                m_state = Failed;
            }
        } else if (m_state == OpenExternal) {
            m_state = readExternal();
        } else {
            if (m_state == JobRunning) {
                m_state = pollJob();
                if (m_state == JobDone)
                    m_state = JobFinished;
            } else if (m_state == ReadingIndex) {
                int state = pollJob();
                if (state == JobDone) {
                    char *header = (char *)m_index.header();
                    swapBytes(header + 38, 2);
                    swapBytes(header + 44, 4);
                    swapBytes(header + 40, 4);
                    int count = m_index.count();
                    for (int i = 0; i < count; i++) {
                        SotLwdbChunk *chunk = const_cast<SotLwdbChunk *>(&m_index.header()->m_chunks[i]);
                        swapBytes((char *)&chunk->m_size, 4);
                        swapBytes((char *)&chunk->m_position, 4);
                        swapBytes((char *)&chunk->m_x, 4);
                        swapBytes((char *)&chunk->m_y, 4);
                        swapBytes((char *)&chunk->m_width, 4);
                        swapBytes((char *)&chunk->m_height, 4);
                    }
                    m_index.trace();
                    m_state = IndexRead;
                    int first = m_index.header()->m_48[0] & 15;
                    unsigned char last = m_index.header()->m_48[0] >> 4 & 15;
                    unsigned char start = first - 1;
                    if (isInvalidRange(start, last)) {
                        first = 0;
                        last = 7;
                    } else {
                        first = start;
                        last--;
                    }
                    m_config->file(m_file)->setFirstCountry(first);
                    m_config->file(m_file)->setLastCountry(last);
                } else if (state != JobRunning) {
                    m_state = state;
                }
            }
            if (m_state == ReadingExternal) {
                int state = pollJob();
                sotTrace(&sotDebug, s_waitExternal, state);
                if (state == JobDone)
                    m_state = ExternalRead;
                else if (state != JobRunning)
                    m_state = state;
            }
            if (m_state == ExternalRead) {
                sotTrace(&sotDebug, s_externalArrived);
                m_chunk = m_cache.chunkCount() - 1;
                m_state = ChunkReady;
            }
            if (m_state == IndexRead) {
                if (m_config->isReady()) {
                    selectChunks();
                    m_state = readNextChunk();
                } else {
                    updateDistances();
                    m_chunk = -1;
                    m_state = ChunkReady;
                }
            }
            if (m_state == ReadingChunk) {
                int state = pollJob();
                sotTrace(&sotDebug, s_waitChunk, m_chunk, state);
                if (state == JobDone) {
                    if (m_chunks) {
                        m_chunks->setPending(m_chunk, 0);
                        m_state = ChunkRead;
                        sotTrace(&sotDebug, s_gotChunk, m_chunk, m_chunks->chunk(m_chunk)->m_number,
                                 m_chunks->chunk(m_chunk)->m_cacheIndex);
                    }
                } else if (state != JobRunning) {
                    m_state = state;
                }
            }
            if (m_state == ChunkRead)
                m_state = readNextChunk();
            if (m_chunks && m_state == ChunkReady) {
                bool isFound = false;
                while (++m_chunk < (int)m_chunks->count()) {
                    if (m_chunks->isUsed(m_chunk)) {
                        isFound = true;
                        break;
                    }
                }
                if (result && isFound) {
                    int index = m_chunks->cacheIndex(m_chunk);
                    if (index == -1) {
                        sotTrace(&sotError, s_noBuffer, m_chunk);
                    } else {
                        result->m_data = m_cache.address(index);
                        result->m_file = m_file;
                        result->m_distance = m_chunks->distance(m_chunk);
                        result->m_number = m_chunks->chunk(m_chunk)->m_number;
                    }
                } else if (m_chunk == (int)m_chunks->count()) {
                    m_chunk++;
                    if (m_config && m_cache.hasReserved()) {
                        int i;
                        for (i = 0; i < (int)m_config->count(); i++)
                            if (m_config->file(i)->kind() == 3)
                                break;
                        if (result && i < (int)m_config->count()) {
                            result->m_data = m_cache.address(m_chunks->chunk(ExternalChunk)->m_cacheIndex);
                            result->m_file = i;
                            result->m_distance = 0;
                            result->m_number = -1;
                        }
                    } else {
                        m_state = openNextFile();
                    }
                } else {
                    m_state = openNextFile();
                }
            }
        }
    } else {
        m_state = NoDisc;
    }
    return m_state;
}
