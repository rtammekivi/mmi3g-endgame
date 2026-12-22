/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 */
#include "CGtmFileReader.h"

extern "C" void *memcpy(void *to, const void *from, unsigned int size);

class CGtmChunkSource {
public:
    unsigned int getType() __asm__("FUN_0822fd18");
    int getPosition() __asm__("FUN_0823131c");
    int getFirst(int type) __asm__("FUN_08231fd0");
    int getSecond(int type) __asm__("FUN_0823200c");
};

class CGtmChunkData {
public:
    bool readFrom(CGtmChunkSource *source, int offset) __asm__("FUN_0823142c");
    bool read(int offset) __asm__("FUN_08231e1c");

private:
    void *m_vtable;
    int m_isValid;
    int m_offset;
    int m_headerOffset;
    int m_trackOffset;
    int m_headerEnd;
    int m_trackEnd;
    int m_pointOffset;
    int m_pointEnd;
    int m_type;
    CGtmFileReader *m_reader;
    int m_size;
    int m_values[2];
    void *m_data;
};

bool CGtmChunkData::read(int offset)
{
    bool isRead = false;
    if (m_reader) {
        if (m_reader->isOpen() || m_reader->open()) {
            const void *data = m_reader->read(offset, m_size);
            if (data) {
                memcpy(m_data, data, m_size);
                m_isValid = 1;
                m_offset = offset;
                isRead = true;
            }
        }
    }
    return isRead;
}

bool CGtmChunkData::readFrom(CGtmChunkSource *source, int offset)
{
    bool isRead = false;
    m_offset = offset;
    if (read(offset)) {
        switch (source->getType()) {
        case 0:
            m_trackEnd = 0;
            m_pointEnd = 0;
            m_trackOffset = source->getPosition();
            break;
        case 1:
            m_pointEnd = 0;
            m_trackEnd = source->getPosition();
            m_trackOffset = source->getSecond(0);
            break;
        default:
            m_trackEnd = source->getSecond(1);
            m_trackOffset = source->getSecond(0);
            m_pointEnd = m_offset - 8;
            break;
        }
        m_headerOffset = source->getFirst(0);
        m_headerEnd = source->getFirst(1);
        m_pointOffset = m_offset + 8;
        if (m_headerEnd == m_pointOffset || m_headerOffset == m_pointOffset)
            m_pointOffset = 0;
        isRead = true;
    }
    return isRead;
}
