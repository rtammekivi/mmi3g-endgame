#ifndef CHBBUFFER_H
#define CHBBUFFER_H

#pragma interface

struct CHBBufferData {
    int m_0;
    int m_4;
    char *m_data;
};

class CHBBuffer {
public:
    CHBBuffer();
    explicit CHBBuffer(int size);
    ~CHBBuffer();
    CHBBuffer &operator=(const CHBBuffer &o) __asm__("FUN_08068824");
    int write(const void *data, int size, int offset) __asm__("FUN_08068788");
    int read(void *data, int size, int offset) const __asm__("FUN_080687e0");
    const char *data() const { return m_p->m_data; }

private:
    CHBBufferData *m_p;
};

#endif
