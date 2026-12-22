/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN13CHBByteStreamC1Ej=0x08c7a868 _ZN13CHBByteStreamD1Ev=0x08c7a8d0 atomic_sub_value=0x0804aac8 memcpy=0x08049910 */
#include "CHBByteStream.h"

extern "C" unsigned atomic_sub_value(volatile unsigned *location, unsigned value);
extern "C" void *memcpy(void *to, const void *from, unsigned size);
void *hbAllocate(unsigned size) __asm__("FUN_0807e348");
void hbFree(void *data, unsigned size) __asm__("FUN_0807e428");

extern CHBByteBlock emptyBlock __asm__("d_09a583c4");

inline int isShared(volatile unsigned &count)
{
    return atomic_sub_value(&count, 1) != 1;
}

inline unsigned blockSize(unsigned size)
{
    return sizeof(CHBByteBlock) + (size + 7) / 8 * 8;
}

inline void initialize(CHBByteBlock *block, const unsigned &size)
{
    block->count = 1;
    block->size = size;
    block->data = (char *)(block + 1);
}

void CHBByteStream::release()
{
    if (m_block != &emptyBlock && !isShared(m_block->count))
        hbFree(m_block, blockSize(m_block->size));
    m_block = &emptyBlock;
}

CHBByteStream::CHBByteStream(unsigned size) : m_block(&emptyBlock)
{
    if (size) {
        CHBByteBlock *block = (CHBByteBlock *)hbAllocate(blockSize(size));
        if (block) {
            initialize(block, size);
            m_block = block;
        }
    }
}

CHBInputStream &operator>>(CHBInputStream &stream, CHBByteStream &bytes)
{
    unsigned size = 0;
    stream >> size;
    if (size) {
        CHBByteBlock *block = (CHBByteBlock *)hbAllocate(blockSize(size));
        if (block) {
            initialize(block, size);
            bytes.release();
            bytes.m_block = block;
            stream.readBytes(block->data, size);
        }
    } else {
        bytes.release();
        bytes.m_block = &emptyBlock;
    }
    return stream;
}

inline unsigned smaller(unsigned a, unsigned b)
{
    if (a < b)
        return a;
    return b;
}

void CHBByteStream::resize(unsigned size, int force)
{
    if (size == m_block->size)
        if (!force)
            return;
    CHBByteStream resized(size);
    unsigned count = smaller(size, m_block->size);
    if (count)
        memcpy(resized.m_block->data, m_block->data, count);
    *this = resized;
}

void CHBByteStream::reserve(unsigned size, int force)
{
    if (!(size > m_block->size))
        if (!force)
            return;
    resize(size <= m_block->size ? m_block->size : size, force);
}

int CHBByteStream::write(const char *data, int size, int position)
{
    if (!data)
        return 0;
    reserve(size + position, m_block->count > 1);
    memcpy(m_block->data + position, data, size);
    return size;
}
