/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
/* asmtree-syms: _ZN26CHeapLoadableMemoryPointerD1Ev=0x08cc48ec memcpy=0x08049910 */
#include "COrionContainerObject.h"

enum { Compression_None = 1, Compression_Squeezed = 2 };
enum { MaxCompressedBlocks = 8 };

extern const CGnTraceContext traceUncompress __asm__("d_0982aa64");
extern const char s_status[] __asm__("s_09829bb4");
extern const char s_blockCountInRange[] __asm__("s_0982a4f0");
extern const char s_tooManyBlocks[] __asm__("s_0982a51c");
extern const char s_squeezer[] __asm__("s_0982a544");
extern const char s_noSqueezer[] __asm__("s_0982a550");
extern const char s_canNotAllocate[] __asm__("s_0982a574");
extern const char s_uncompressError[] __asm__("s_0982a5b8");

struct SCompressionHeader {
    UInt8 m_blockCount;
};

struct SCompressedBlock {
    UInt32 m_compressedSize;
    UInt32 m_size;
};

class CLockedSqueezer {
public:
    CLockedSqueezer(CSqueezer *squeezer, CMutex &mutex) : m_squeezer(squeezer), m_mutex(&mutex) { m_mutex->lock(); }
    ~CLockedSqueezer() { m_mutex->unlock(); }
    Bool isValid() const { return m_squeezer != 0; }
    CSqueezer *operator->() const { return m_squeezer; }

    CSqueezer *m_squeezer;
    CMutex *m_mutex;
};

class CByteReader {
public:
    CByteReader(const UInt8 *data) : m_data(data) {}
    ~CByteReader() {}
    UInt8 readUInt8() { return *m_data++; }
    UInt32 readUInt32()
    {
        UInt32 value = m_data[0] | m_data[1] << 8 | m_data[2] << 16 | m_data[3] << 24;
        m_data += 4;
        return value;
    }

    const UInt8 *m_data;
};

Bool COrionContainerObject::uncompress(SOrionContainerObjectCreation &creation, COrionDatabase &database,
                                       CHeapLoadableMemoryPointer &memory)
{
    CGnTraceScope trace(&traceUncompress);
    if (creation.m_container->m_compression == Compression_Squeezed) {
        SCompressedBlock blocks[MaxCompressedBlocks];
        CHeapLoadableMemoryPointer uncompressed;
        CByteReader reader(creation.m_container->m_data);
        SCompressionHeader header;
        header.m_blockCount = reader.readUInt8();
        if (header.m_blockCount > MaxCompressedBlocks) {
            GN_ASSERT(&traceUncompress, GnError, 0x2db, s_blockCountInRange, (s_tooManyBlocks, header.m_blockCount));
            return false;
        }
        UInt8 i;
        for (i = 0; header.m_blockCount > i; i++) {
            blocks[i].m_compressedSize = reader.readUInt32();
            blocks[i].m_size = reader.readUInt32();
        }
        const UInt8 *source = reader.m_data;
        CLockedSqueezer squeezer(database.m_squeezer, database.m_squeezerMutex);
        if (!squeezer.isValid()) {
            GN_ASSERT(&traceUncompress, GnError, 0x2ee, s_squeezer, (s_noSqueezer));
            return false;
        }
        UInt32 size = sizeof(SOrionContainerDescription) + 4;
        for (UInt8 i = 0; header.m_blockCount > i; i++)
            size += blocks[i].m_size;
        Bool isValid = createLoadableMemory(size, database.m_management, database.m_loadManagement, uncompressed);
        if (!isValid) {
            GN_ASSERT(&traceUncompress, GnError, 0x2fe, s_status, (s_canNotAllocate, size));
            return false;
        }
        SOrionContainerDescription *container = static_cast<SOrionContainerDescription *>(uncompressed->getMemory());
        memcpy(container, creation.m_container, sizeof(SOrionContainerDescription));
        UInt8 *target = reinterpret_cast<UInt8 *>(container + 1);
        UInt32 remaining = size - sizeof(SOrionContainerDescription);
        creation.m_container = container;
        creation.m_data = target;
        for (i = 0; isValid && header.m_blockCount > i; i++) {
            SCompressedBlock &block = blocks[i];
            if (block.m_compressedSize != block.m_size) {
                UInt32 uncompressedSize;
                isValid = squeezer->uncompress(source, block.m_compressedSize, uncompressedSize, target, remaining) & 1;
                if (block.m_size != uncompressedSize)
                    isValid = false;
            } else {
                memcpy(target, source, block.m_compressedSize);
            }
            target += block.m_size;
            remaining -= block.m_size;
            source += block.m_compressedSize;
        }
        if (!isValid) {
            GN_ASSERT(&traceUncompress, GnError, 0x326, s_status, (s_uncompressError));
            return false;
        }
        memory = uncompressed;
        container->m_compression = Compression_None;
        return true;
    }
    return false;
}
