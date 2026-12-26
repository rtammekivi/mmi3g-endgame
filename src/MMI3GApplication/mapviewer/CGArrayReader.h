#ifndef CGARRAYREADER_H
#define CGARRAYREADER_H

#pragma interface

class CGArrayReader {
public:
    CGArrayReader(const void *data, unsigned size);
    unsigned char readByte() __asm__("FUN_08d2f908");
    unsigned short readUnsignedShort() __asm__("FUN_08d2f984");
    short readShort() __asm__("FUN_08d2f9d8");
    unsigned readUnsigned() __asm__("FUN_08d2fa2c");
    int readInt() __asm__("FUN_08d2faac");
    int readSignedByte() __asm__("FUN_08d2f948");
    int hasMore() const { return !isAtEnd(); }
    int isAtEnd() const { return (unsigned)m_position >= m_size; }
    void skip(unsigned size) { m_position += size; }

private:
    int next() { return m_data ? m_data[m_position++] : 0; }

    const unsigned char *m_data;
    int m_position;
    unsigned m_size;
};

#endif
