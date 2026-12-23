#ifndef CISMOIPSPY_H
#define CISMOIPSPY_H

#pragma interface

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size) throw();
void operator delete(void *object);

class CISMOIPSpy {
public:
    enum { DIRECTION_IN, DIRECTION_OUT };

    CISMOIPSpy(int direction, const char *name);

    int flush() __asm__("FUN_08df6120");
    void log(unsigned short headerSize, const void *header, unsigned short dataSize, const void *data)
        __asm__("FUN_08df6210");

private:
    enum { BUFFER_SIZE = 0x2000 };

    int m_file;
    unsigned char m_buffer[BUFFER_SIZE];
    unsigned short m_used;
};

#endif
