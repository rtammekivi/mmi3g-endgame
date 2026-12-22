/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 */
#include "CGtmFileReader.h"

extern "C" void *memcpy(void *to, const void *from, unsigned int size);

class CGtmChunkData {
public:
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
