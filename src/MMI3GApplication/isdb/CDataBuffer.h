#ifndef CDATABUFFER_H
#define CDATABUFFER_H

#pragma interface

class CDataBuffer {
public:
    CDataBuffer(int size);
    ~CDataBuffer();

    int allocate(int size) __asm__("FUN_0924b5a0");
    char *getData() __asm__("FUN_0924b5fc");
    void clear() __asm__("FUN_0924b57c");

private:
    char *m_data;
    int m_size;
};

#endif
