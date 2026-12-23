/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN11CDataBufferC1Ei=0x0924b5dc _ZN11CDataBufferD1Ev=0x0924b5ec _ZN14CBlockIteratorC1EPKvj=0x080b625e _ZN22CISGdbLitMainDirectoryC1EisiijP10CGdbLoaderP13CHeapJobQueue=0x08cc4e78 */
#include "CBlockIterator.h"
#include "CISGdbLitMainDirectory.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceOpenLit __asm__("d_098275a0");
extern const char byteOrderMark[] __asm__("d_098275ac");
extern const unsigned long long maximumShortFileSize __asm__("d_09827398");
extern const short isNewestVersionEnabled __asm__("d_09d0b03c");
extern const void *const litAttributeTables[] __asm__("d_09a5a704");
extern const char s_litReadHeader[] __asm__("s_09827328");
extern const char s_magic[] __asm__("s_09827338");
extern const char s_headerTimestamp[] __asm__("s_09827344");
extern const char s_databaseVersion[] __asm__("s_0982735c");
extern const char s_empty[] __asm__("s_09827384");
extern const char s_litDirectory[] __asm__("s_09827388");

enum { LitOk, LitReadFailed, LitInvalid, LitNoMemory = 4, LitIncomplete = 5, LitUnknown = 6 };
enum { MagicLit = 0x4c697402, MagicOldLit = 0xabadcafe, MagicTexts = 0x54544400, OldLitVersion = 203 };
enum { HeaderSize = 400, SectionSize = 16, EntrySize = 12, MaximumExtraSize = 0x20000, MaximumBlockAmount = 0x1000000 };

static inline int isDifferent(unsigned first, unsigned second) { return first != second; }

static inline int isAbove(unsigned value, unsigned maximum) { return value > maximum; }

static inline int isAtMost(unsigned value, unsigned maximum) { return value <= maximum; }

CISGdbLitMainDirectory *CISGdbLitMainDirectory::openLit(CGdbLoader *const loader, CHeapJobQueue *const queue,
                                                        int &error, unsigned long long fileSize)
{
    CGnTraceScope trace(&traceOpenLit);
    GN_TRACE(&traceOpenLit, GnInfo, (s_litReadHeader));
    error = LitUnknown;
    CDataBuffer buffer(0);
    int isRead;
    if (!buffer.allocate(HeaderSize)) {
        error = LitNoMemory;
        return 0;
    }
    isRead = readFromSingleFile(loader, queue, 0, HeaderSize, buffer.getData());
    if (!isRead) {
        error = LitReadFailed;
        return 0;
    }
    CBlockIterator iterator(buffer.getData(), 0);
    unsigned magic = iterator.readUInt32();
    unsigned version;
    unsigned timestamp = 0;
    int blockAmount;
    int offset;
    unsigned extraOffset = 0;
    unsigned extraSize = 0;
    int entrySize;
    int skippedSize;
    int offsetFormat;
    int compressedSizeFormat;
    int sizeFormat = 0;
    int flagsFormat = 0;
    GN_TRACE(&traceOpenLit, GnInfo, (s_magic, magic));
    if (magic == MagicLit) {
        CBlockIterator &header = iterator;
        version = (short)header.readUInt16() + 11;
        unsigned headerSize = header.readUInt16();
        timestamp = header.readUInt32();
        header.readUInt32();
        header.readUInt32();
        header.readUInt32();
        header.readUInt16();
        header.readUInt8();
        header.readUInt8();
        GN_TRACE(&traceOpenLit, GnInfo, (s_headerTimestamp, timestamp));
        iterator.readUInt32();
        iterator.readUInt32();
        iterator.readUInt32();
        iterator.readUInt32();
        iterator.readUInt32();
        iterator.readUInt32();
        iterator.readUInt32();
        unsigned sectionOffset = iterator.readUInt32();
        unsigned sectionEntrySize = iterator.readUInt32();
        unsigned sectionAmount = iterator.readUInt32();
        offset = iterator.readUInt32();
        blockAmount = iterator.readUInt32();
        skippedSize = iterator.readUInt8();
        offsetFormat = iterator.readUInt8();
        compressedSizeFormat = iterator.readUInt8();
        if (version > 12) {
            sizeFormat = iterator.readUInt8();
            flagsFormat = iterator.readUInt8();
        }
        entrySize = iterator.readUInt8();
        if (sectionOffset + sectionEntrySize * sectionAmount <= HeaderSize) {
            iterator.set(buffer.getData() + sectionOffset, 0);
        } else {
            isRead = readFromSingleFile(loader, queue, sectionOffset, SectionSize, buffer.getData());
            if (!isRead) {
                error = LitReadFailed;
                return 0;
            }
            iterator.set(buffer.getData(), 0);
        }
        unsigned sectionMagic = iterator.readUInt32();
        unsigned sectionVersion = iterator.readUInt32();
        extraOffset = iterator.readUInt32();
        extraSize = iterator.readUInt32();
        if ((isDifferent(sectionMagic, MagicTexts) | isDifferent(sectionVersion, 1)) ||
            (isAbove(headerSize, extraOffset) | isAtMost(extraSize, 9)) ||
            extraSize > MaximumExtraSize) {
            error = LitInvalid;
            return 0;
        }
        if (fileSize <= maximumShortFileSize) {
            unsigned position = (blockAmount - 1) * entrySize + offset + skippedSize;
            isRead = readFromSingleFile(loader, queue, position, EntrySize, buffer.getData());
            if (!isRead) {
                error = LitReadFailed;
                return 0;
            }
            iterator.set(buffer.getData(), 0);
            unsigned long long lastOffset = 0;
            for (int i = 0; i < offsetFormat; i++)
                lastOffset = lastOffset << 8 | iterator.readUInt8();
            if (lastOffset >= fileSize) {
                GN_DEBUG();
                error = LitIncomplete;
                return 0;
            }
        }
    } else {
        if (magic != MagicOldLit) {
            error = LitInvalid;
            return 0;
        }
        if (iterator.readUInt32() != OldLitVersion) {
            error = LitInvalid;
            return 0;
        }
        version = iterator.readUInt32();
        blockAmount = iterator.readUInt32();
        offset = (int)iterator.m_data;
        offset -= (int)buffer.getData();
        entrySize = 8;
        skippedSize = 0;
        offsetFormat = 4;
        compressedSizeFormat = 4;
    }
    unsigned maximumVersion = 12;
    if (isNewestVersionEnabled)
        maximumVersion = 13;
    GN_TRACE(&traceOpenLit, GnInfo, (s_databaseVersion, version, maximumVersion));
    if ((isAtMost(version, 2) | isAbove(version, maximumVersion)) || (version <= 11 && !litAttributeTables[version])) {
        GN_DEBUG();
        error = LitInvalid;
        return 0;
    }
    if (blockAmount == 0 || (unsigned)blockAmount > MaximumBlockAmount) {
        error = LitInvalid;
        return 0;
    }
    unsigned directoryAmount = (unsigned)(blockAmount + 255) >> 8;
    CISGdbLitMainDirectory *litDirectory = new ((CHeapManagement *)queue, directoryAmount * sizeof(CHeapObjectBasePointer) + extraSize)
        CISGdbLitMainDirectory(blockAmount, entrySize, offset, entrySize * blockAmount, version, loader, queue);
    if (!litDirectory)
        GN_ASSERT(&traceOpenLit, GnError, 304, s_litDirectory, (s_empty));
    if (!litDirectory) {
        error = LitNoMemory;
        return 0;
    }
    litDirectory->m_44 = timestamp;
    litDirectory->m_skippedSize = skippedSize;
    litDirectory->m_offsetFormat = offsetFormat;
    litDirectory->m_compressedSizeFormat = compressedSizeFormat;
    litDirectory->m_sizeFormat = sizeFormat;
    litDirectory->m_flagsFormat = flagsFormat;
    if (extraSize) {
        char *attributes = (char *)&litDirectory->m_directories[directoryAmount];
        isRead = readFromSingleFile(loader, queue, extraOffset, extraSize, attributes);
        if (!isRead) {
            error = LitReadFailed;
            return 0;
        }
        if (byteOrderMark[0] == 2) {
            char *character = attributes;
            for (unsigned i = 0; i < extraSize; i += 2) {
                char first = character[0];
                character[0] = character[1];
                character++;
                *character++ = first;
            }
        }
        litDirectory->m_tables.m_attributes = attributes;
    }
    litDirectory->addReference();
    error = LitOk;
    return litDirectory;
}
