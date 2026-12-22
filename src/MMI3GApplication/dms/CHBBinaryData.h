#ifndef CHBBINARYDATA_H
#define CHBBINARYDATA_H

#pragma interface

class CHBDmsInputStream;
class CHBDmsOutputStream;

class CHBBinaryBuffer {
public:
    CHBBinaryBuffer(int capacity, int increment);
    virtual ~CHBBinaryBuffer();
    static CHBBinaryBuffer *create(int capacity, int increment) __asm__("FUN_0832c1a4");
    unsigned size() const __asm__("FUN_0832c0d6");
    const char *data(unsigned offset, unsigned *left) const __asm__("FUN_0832bfdc");
    int append(const void *data, unsigned size) __asm__("FUN_0832c320");
    bool reserve(int size) __asm__("FUN_0832c0e8");
    bool write(unsigned offset, const void *data, unsigned size) __asm__("FUN_0832c1e4");
    bool insert(unsigned offset, const void *data, unsigned size) __asm__("FUN_0832c260");

    static CHBBinaryBuffer *s_empty __asm__("d_09cd8c98");

private:
    int m_references;
    unsigned m_size;
    unsigned m_capacity;
    int m_initial;
    int m_increment;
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
    CHBBinaryData &operator=(const CHBBinaryData &data) __asm__("FUN_0832ca40");
    const CHBBinaryPtr &ptr() const __asm__("FUN_0832c5e4");

    void clear() __asm__("FUN_0832c7d4");
    void retain() __asm__("FUN_0832c6cc");
    CHBBinaryBuffer *buffer() const { return m_ptr.get(); }
    int write(CHBDmsOutputStream &stream) const __asm__("FUN_0832c5f4");
    int read(CHBDmsInputStream &stream) __asm__("FUN_0832c960");

private:
    CHBBinaryPtr m_ptr;
};

class CHBBinaryBuilderRef {
public:
    CHBBinaryBuffer *get() const __asm__("FUN_0832c352");
    CHBBinaryBuffer *detach() __asm__("FUN_0832c3b4");
    CHBBinaryBuilderRef &operator=(CHBBinaryBuffer *buffer) __asm__("FUN_0832c42c");
    operator const void *() const { return m_buffer; }

private:
    CHBBinaryBuffer *m_buffer;
};

class CHBBinaryBuilder {
public:
    CHBBinaryBuilder(unsigned capacity, unsigned increment);
    ~CHBBinaryBuilder();
    const char *data(unsigned offset, unsigned *left) const __asm__("FUN_0832c364");
    CHBBinaryData detach() __asm__("FUN_0832c3c8");
    int create() __asm__("FUN_0832c45c");
    int append(const void *data, unsigned size) __asm__("FUN_0832c4a0");
    int reserve(unsigned size) __asm__("FUN_0832c4f4");

private:
    int m_capacity;
    int m_increment;
    CHBBinaryBuilderRef m_buffer;
};

#endif
