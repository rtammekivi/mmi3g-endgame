/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 memset=0x0804b7cc _ZN18CDiagDataBlockListC1Ei=0x08fd9b38 _ZN15CDiagBufferListC1Ei=0x08fd9b78 _ZN15CDiagDataBlocksC1Ei=0x08fd9ba8 _ZN15CDiagDataBlocksC1EiPKh=0x08fd9bec _ZN15CDiagDataBlocksC1EPK15CDiagParameters=0x08fda744 _ZN14CDiagByteOrderC1E14EDiagByteOrder=0x086f169c */
#include "CDiagDataBlocks.h"
#include "diagLog.h"

extern "C" {
void *memset(void *to, int value, size_t size);
int hbPrintf(const char *format, ...) __asm__("FUN_08048fc4");
}


extern const char sNDataBytesD[] __asm__("s_0996fbd4");
extern const char sData[] __asm__("s_0996fbe4");
extern const char s02x[] __asm__("s_0996fbec");
extern const char sDumpLimitReached[] __asm__("s_0996fbf4");
extern const char sText[] __asm__("d_0996fc0c");

enum {
    DUMP_LIMIT = 1000
};

CDiagDataBlocks::CDiagDataBlocks(int capacity)
    : m_blocks(capacity), m_buffers(0), m_size(0), m_data(0), m_head(0), m_tail(0), m_headSize(0), m_tailSize(0)
{
}

CDiagDataBlocks::CDiagDataBlocks(int size, const unsigned char *data)
    : m_blocks(0), m_buffers(0), m_size(size), m_data(0), m_head(0), m_tail(0), m_headSize(0), m_tailSize(0)
{
    if (data && m_size) {
        m_data = new unsigned char[m_size];
        memcpy(m_data, data, m_size);
    }
}

unsigned char CDiagDataBlocks::toUInt32(unsigned &value)
{
    unsigned char bytes = 0;
    unsigned count = m_blocks.count();
    if (count) {
        unsigned index = 0;
        unsigned char left = 4;
        unsigned result = 0;
        unsigned char position = 0;
        CDiagDataBlock *block = &m_blocks.at(0);
        while ((left && index < count) != 0) {
            if (position < block->m_size) {
                left--;
                result |= block->m_data[position] << (left * 8);
                position++;
            } else {
                index++;
                if (index < count) {
                    position = 0;
                    block = &m_blocks.at(index);
                }
            }
        }
        value = result >> (left * 8);
        bytes = 4 - left;
    }
    return bytes;
}

unsigned short CDiagDataBlocks::totalSize() const
{
    unsigned count = m_blocks.count();
    if (count) {
        unsigned short size = 0;
        for (unsigned i = 0; i < count; i++)
            size += m_blocks.at(i).m_size;
        return size;
    }
    return m_size;
}

void CDiagDataBlocks::dump() const
{
    unsigned short limit = DUMP_LIMIT;
    diagPrint(sNDataBytesD, totalSize());
    unsigned count = m_blocks.count();
    if (count) {
        diagPrint(sData);
        for (unsigned i = 0; (i < count && limit) != 0; i++) {
            const unsigned char *bytes = data(i);
            unsigned length = size(i);
            if ((bytes && length) != 0) {
                for (unsigned j = 0; (j < length && limit) != 0; j++) {
                    diagPrint(s02x, bytes[j]);
                    limit--;
                }
            }
        }
    } else if (m_size) {
        hbPrintf(sData);
        if (m_data) {
            for (int j = 0; (j < m_size && limit) != 0; j++) {
                diagPrint(s02x, m_data[j]);
                limit--;
            }
        }
    }
    if (!limit)
        diagPrint(sDumpLimitReached);
    diagPrint(sText);
}

void CDiagDataBlocks::freeBuffers()
{
    unsigned count = m_buffers.count();
    for (unsigned i = 0; i < count; i++) {
        if (m_buffers.at(i))
            delete[] m_buffers.at(i);
    }
}

unsigned CDiagDataBlocks::consume(const unsigned &count)
{
    unsigned done = 0;
    unsigned blocks = m_blocks.count();
    if (blocks && count) {
        unsigned index = 0;
        CDiagDataBlock *block = &m_blocks.at(0);
        while ((done < count && index < blocks) != 0) {
            unsigned rest = count - done;
            if (rest < block->m_size) {
                block->m_data += rest;
                done += rest;
                block->m_size -= rest;
            } else {
                done += block->m_size;
                m_blocks.removeRange(0, 0);
                index++;
                if (index < blocks)
                    block = &m_blocks.at(0);
            }
        }
    }
    return done;
}

void CDiagDataBlocks::load(const CDiagParameters *parameters)
{
    if (!parameters)
        return;
    CDiagDataBlock empty;
    memset(&empty, 0, sizeof(empty));
    m_blocks.resize(0, empty);
    freeBuffers();
    int count = parameters->valueCount();
    for (int i = 0; i < count; i++) {
        unsigned short first = i;
        const CDiagParameter *parameter = &parameters->parameter(first, DIAG_RAW);
        if (parameter->type() == DIAG_UINT8_PTR) {
            const unsigned char *data = parameter->shared();
            append(data, parameter->length(), 0);
        } else {
            unsigned size = 0;
            int number = 0;
            int next = i;
            while (parameter->type() != DIAG_UINT8_PTR && next < count) {
                size += parameter->size();
                next++;
                number++;
                if (next < count)
                    parameter = &parameters->parameter((unsigned short)next, DIAG_RAW);
            }
            if (size) {
                unsigned char *data = new unsigned char[size];
                unsigned offset = 0;
                CDiagByteOrder order(DIAG_BIG_ENDIAN);
                parameter = &parameters->parameter(first, DIAG_RAW);
                while (parameter->type() != DIAG_UINT8_PTR && (i < count && offset < size) != 0) {
                    parameter->serialize(data + offset, order);
                    offset += parameter->size();
                    i++;
                    if (i < count)
                        parameter = &parameters->parameter((unsigned short)i, DIAG_RAW);
                }
                m_buffers.append(data);
                append(data, size, 1);
            } else
                i += number;
        }
    }
}

CDiagDataBlocks::CDiagDataBlocks(const CDiagParameters *parameters)
    : m_blocks(0), m_buffers(0), m_size(0), m_data(0), m_head(0), m_tail(0), m_headSize(0), m_tailSize(0)
{
    load(parameters);
}
