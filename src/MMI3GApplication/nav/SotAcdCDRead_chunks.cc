/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "SotAcdCDRead.h"

struct SCdEntry;

extern SCdEntry cdEntry __asm__("d_09d76430");
extern const char s_chunkTooBig[] __asm__("s_09928ca0");
extern const char s_chunkFailed[] __asm__("s_09928cd8");
extern const char s_chunkError[] __asm__("s_09928d00");
extern const char s_noInfo[] __asm__("s_09928d44");
extern const char s_noSize[] __asm__("s_09928d7c");
extern const char s_cannotOpen[] __asm__("s_09928da0");
extern const char s_noIndex[] __asm__("s_09928dd4");
extern const char s_externalTooBig[] __asm__("s_09928e10");
extern const char s_dropExternal[] __asm__("s_09928e3c");
extern const char s_dropChunk[] __asm__("s_09928e70");
extern const char s_noSpace[] __asm__("s_09928e94");
extern const char s_readFile[] __asm__("s_09928ecc");
extern const char s_processFile[] __asm__("s_09928f04");

int cdEntryInfo(SCdEntry *entry, int flags, char *name, int nameSize, int *size, int *time)
    __asm__("FUN_08e8c130");

int SotAcdCDRead::readNextChunk()
{
    int isFound = 0;
    if (!m_chunks || !m_config)
        return Failed;
    while (++m_chunk < m_cache.chunkCount()) {
        if (m_chunks->chunk(m_chunk)->m_number >= 0 && m_chunks->chunk(m_chunk)->m_isPending) {
            isFound = 1;
            break;
        }
    }
    if (m_chunks) {
        if (isFound) {
            if (!m_config->isReady())
                return NoDisc;
            if (m_chunks->chunk(m_chunk)->m_cacheIndex == -1)
                m_chunks->setCacheIndex(m_chunk, m_cache.allocate());
            char *buffer = m_cache.address(m_chunks->chunk(m_chunk)->m_cacheIndex);
            int number = m_chunks->chunk(m_chunk)->m_number;
            int position = m_index.chunkPosition(number);
            int size = m_index.chunkSize(number);
            if ((unsigned int)size > MaxChunkSize) {
                sotTrace(&sotError, s_chunkTooBig, size);
                size = MaxChunkSize;
            }
            int hasBuffer = buffer != 0;
            int isValid = position >= 0;
            if (hasBuffer & isValid) {
            if (size >= 0) {
                if (readData(buffer, position, size) == JobRunning)
                    return ReadingChunk;
                sotTrace(&sotError, s_chunkFailed, m_chunks->chunk(m_chunk)->m_number);
                return Failed;
            }
            }
            sotTrace(&sotError, s_chunkError, m_chunk, buffer, position, size);
            return Failed;
        }
    }
    m_chunk = -1;
    return ChunkReady;
}

int SotAcdCDRead::readExternal()
{
    char name[24];
    int size;
    int time;
    if (cdEntryInfo(&cdEntry, 0, name, sizeof name, &size, &time)) {
        sotTrace(&sotError, s_noInfo);
        return Failed;
    }
    if (size <= 0) {
        sotTrace(&sotError, s_noSize, name);
        return Failed;
    }
    if (!openFile(name)) {
        sotTrace(&sotError, s_cannotOpen, name);
        return Failed;
    }
    int rest = size - MaxIndexSize;
    if (rest < 0) {
        sotTrace(&sotError, s_noIndex, name);
        return Failed;
    }
    rest += SectorSize - 1;
    rest = rest / SectorSize * SectorSize;
    if (m_cache.freeSize() < rest) {
        sotTrace(&sotError, s_externalTooBig);
        return Failed;
    }
    if (m_cache.hasReserved()) {
        int index = m_chunks->chunk(ExternalChunk)->m_cacheIndex;
        sotTrace(&sotDebug, s_dropExternal, index);
        m_cache.release(index);
        m_chunks->setCacheIndex(ExternalChunk, -1);
    }
    while (m_cache.availableSize() < rest) {
        int index = m_chunks->chunk(m_chunks->count() - 1)->m_cacheIndex;
        sotTrace(&sotDebug, s_dropChunk, index);
        m_cache.release(index);
        m_chunks->setNumber(m_chunks->count() - 1, -1);
    }
    m_chunks->setCacheIndex(ExternalChunk, m_cache.reserve(rest));
    char *buffer = m_cache.address(m_chunks->chunk(ExternalChunk)->m_cacheIndex);
    if (!buffer) {
        sotTrace(&sotError, s_noSpace);
        return Failed;
    }
    sotTrace(&sotDebug, s_readFile, name, size);
    if (readData(buffer, MaxIndexSize, rest) == JobRunning)
        return ReadingExternal;
    return Failed;
}

int SotAcdCDRead::openNextFile()
{
    int isFound = 0;
    if (!m_config)
        return Failed;
    while (++m_file < (int)m_config->count()) {
        if (m_config->file(m_file)->isPresent()) {
            int kind = m_config->file(m_file)->kind();
            if (kind == 1 || kind == 2) {
                isFound = 1;
                break;
            }
        }
    }
    if (!isFound)
        return Finished;
    if (!m_config->isReady()) {
        if (m_config->file(m_file)->kind() != 2)
            return NoDisc;
        m_chunk = -1;
        if (m_index.isValid())
            return IndexRead;
        return NoDisc;
    }
    if (!openFile(m_config->file(m_file)->name()))
        return Failed;
    sotTrace(&sotDebug, s_processFile, m_config->file(m_file)->name());
    if (m_config->file(m_file)->kind() != 2)
        return Failed;
    m_chunk = -1;
    if (m_index.isValid())
        return IndexRead;
    unsigned int size = m_config->file(m_file)->size();
    if (size > MaxIndexSize)
        size = MaxIndexSize;
    if (readData((char *)m_index.header(), 0, size) == JobRunning)
        return ReadingIndex;
    return Failed;
}
