#ifndef CHBBINARYDATA_H
#define CHBBINARYDATA_H

#pragma interface

class CHBBinaryBuffer {
public:
    CHBBinaryBuffer(int capacity, int increment);
    virtual ~CHBBinaryBuffer();
    static CHBBinaryBuffer *create(int capacity, int increment) __asm__("FUN_0832c1a4");
    unsigned size() const __asm__("FUN_0832c0d6");
    const char *data(unsigned offset, unsigned *left) const __asm__("FUN_0832bfdc");
    int append(const void *data, unsigned size) __asm__("FUN_0832c320");
    bool reserve(unsigned size) __asm__("FUN_0832c0e8");
    bool write(unsigned offset, const void *data, unsigned size) __asm__("FUN_0832c1e4");
    bool insert(unsigned offset, const void *data, unsigned size) __asm__("FUN_0832c260");

private:
    int m_references;
    unsigned m_size;
    unsigned m_capacity;
    int m_initial;
    unsigned m_increment;
    char *m_data;
};

class CHBBinaryPtr {
public:
    CHBBinaryPtr(CHBBinaryBuffer *buffer);
    CHBBinaryPtr(const CHBBinaryPtr &ptr) : m_buffer(ptr.m_buffer) {}
    ~CHBBinaryPtr();
    CHBBinaryBuffer *get() const __asm__("FUN_083221ee");

private:
    CHBBinaryBuffer *m_buffer;
};

class CHBBinaryRef {
public:
    CHBBinaryRef(CHBBinaryBuffer *buffer);
    ~CHBBinaryRef();
    CHBBinaryBuffer *buffer() const { return m_buffer; }

private:
    CHBBinaryBuffer *m_buffer;
};

class CHBBinaryData {
public:
    CHBBinaryData();
    CHBBinaryData(CHBBinaryBuffer *buffer, int retained);
    CHBBinaryData(const CHBBinaryData &data);
    ~CHBBinaryData();
    void operator=(const CHBBinaryPtr &ptr) __asm__("FUN_0832c820");
    const CHBBinaryPtr &ptr() const __asm__("FUN_0832c5e4");

private:
    CHBBinaryPtr m_ptr;
};

#endif
