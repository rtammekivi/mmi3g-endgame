#ifndef CDIAGDATABLOCKS_H
#define CDIAGDATABLOCKS_H

#pragma interface

#include "CDiagParameters.h"

struct CDiagDataBlock {
    unsigned m_size;
    const unsigned char *m_data;
    int m_copied;
};

class CDiagDataBlockList {
public:
    CDiagDataBlockList(int capacity);
    ~CDiagDataBlockList();
    unsigned count() const { return m_count; }
    CDiagDataBlock &at(int index) __asm__("FUN_08fd9d28");
    const CDiagDataBlock &at(int index) const __asm__("FUN_08fd9e10");
    void removeRange(int first, int last) __asm__("FUN_08fda120");
    void resize(int count, const CDiagDataBlock &value) __asm__("FUN_08fda2a8");

private:
    int m_count;
    int m_capacity;
    CDiagDataBlock *m_blocks;
    CDiagDataBlock m_default;
};

class CDiagBufferList {
public:
    CDiagBufferList(int capacity);
    ~CDiagBufferList();
    unsigned count() const { return m_count; }
    unsigned char *&at(int index) __asm__("FUN_08fda048");
    void append(unsigned char *const &buffer) __asm__("FUN_08fda424");

private:
    int m_count;
    int m_capacity;
    unsigned char **m_buffers;
    unsigned char *m_default;
};

class CDiagDataBlocks {
public:
    CDiagDataBlocks(int capacity);
    CDiagDataBlocks(int size, const unsigned char *data);
    CDiagDataBlocks(const CDiagParameters *parameters);
    ~CDiagDataBlocks();
    unsigned count() const __asm__("FUN_08fd9b28");
    int isCopied(unsigned index) const __asm__("FUN_08fd9e48");
    unsigned size(unsigned index) const __asm__("FUN_08fd9e6c");
    const unsigned char *data(unsigned index) const __asm__("FUN_08fd9e90");
    unsigned char toUInt32(unsigned &value) __asm__("FUN_08fd9d60");
    unsigned short totalSize() const __asm__("FUN_08fd9eb4");
    const unsigned char *data() const __asm__("FUN_093a6e10");
    void dump() const __asm__("FUN_08fd9f08");
    void freeBuffers() __asm__("FUN_08fda07c");
    unsigned consume(const unsigned &count) __asm__("FUN_08fda190");
    const unsigned char *head() const { return m_head; }
    unsigned short headSize() const { return m_headSize; }
    const unsigned char *tail() const { return m_tail; }
    unsigned short tailSize() const { return m_tailSize; }
    void setHead(unsigned char *data, unsigned short size) { m_headSize = size; m_head = data; }
    void setTail(unsigned char *data, unsigned short size) { m_tail = data; m_tailSize = size; }
    int append(const unsigned char *data, unsigned size, int copied) __asm__("FUN_08fda578");
    void load(const CDiagParameters *parameters) __asm__("FUN_08fda5ac");

private:
    CDiagDataBlockList m_blocks;
    CDiagBufferList m_buffers;
    unsigned short m_size;
    unsigned char *m_data;
    unsigned char *m_head;
    unsigned char *m_tail;
    unsigned short m_headSize;
    unsigned short m_tailSize;
};

#endif
