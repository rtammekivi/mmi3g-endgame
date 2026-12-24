#ifndef CSENSORDATAWRITER_H
#define CSENSORDATAWRITER_H

class CSensorDataWriter {
public:
    CSensorDataWriter(char *buffer, int size);
    ~CSensorDataWriter();
    int write(unsigned short identifier, unsigned short length, const void *data) __asm__("FUN_09375d7c");
    int finish(char *&data, int &length, int &capacity) __asm__("FUN_09375c00");

private:
    int m_0[12];
};

#endif
