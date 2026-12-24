#ifndef CHBSHAREDMEMORY_H
#define CHBSHAREDMEMORY_H

#pragma interface

unsigned hbStringLength(const char *text) __asm__("FUN_0804cc08");
extern const char *memoryNamePrefix __asm__("d_09a58fd4");

class CHBSharedMemory {
public:
    CHBSharedMemory(const char *name, unsigned size);
    ~CHBSharedMemory();
    int map(int recreate, int readOnly, int clear) __asm__("FUN_08c7b19c");
    void unmap() __asm__("FUN_08c7b328");
    void remove() __asm__("FUN_08c7b144");
    int isMapped() const { return m_address != 0; }
    const char *name() const
    {
        if (!m_name)
            return 0;
        unsigned length = hbStringLength(memoryNamePrefix);
        return m_name + length;
    }
    void *address() const { return m_address; }
    unsigned mappedSize() const { return isMapped() ? m_size : 0; }

private:
    void *m_address;
    char *m_name;
    unsigned m_size;
    int m_handle;
};

#endif
