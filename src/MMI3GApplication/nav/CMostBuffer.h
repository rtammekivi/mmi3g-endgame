#ifndef CMOSTBUFFER_H
#define CMOSTBUFFER_H

class CMostBuffer {
public:
    CMostBuffer(char *data, unsigned int size);

    char *getData() __asm__("FUN_08e9cbe0");
    unsigned int getSize() __asm__("FUN_08e9cbb0");

protected:
    char *m_data;
    unsigned int m_size;
};

class CTextWriter : public CMostBuffer {
public:
    CTextWriter(char *data, unsigned int size);

    void clear() __asm__("FUN_08e9cbf0");
    int add(unsigned int first, unsigned int second, unsigned int third) __asm__("FUN_08e9cc74");
    unsigned int getCapacity() __asm__("FUN_08e9cc64");
    unsigned int getLength() const __asm__("FUN_08e9cda4");
    int getCount() const __asm__("FUN_08e9cd90");
    unsigned int getUsedSize() const __asm__("FUN_08e9cdb4");
    unsigned int copyTo(char *target, unsigned int size) const __asm__("FUN_08e9cd54");

private:
    unsigned int m_position;
    unsigned short m_count;
};

class CMessageWriter : public CMostBuffer {
public:
    CMessageWriter(char *data, unsigned int size);

    int addText(const CTextWriter &text) __asm__("FUN_08e9cfe0");
    int addSymbols(unsigned int symbols) __asm__("FUN_08e9d0d4");
    int addDistance(const void *data) __asm__("FUN_08e9d17c");
    int setSize(unsigned int position, unsigned int size) __asm__("FUN_08e9ce40");
    int setCount(unsigned int position, unsigned int count) __asm__("FUN_08e9ce88");

private:
    unsigned int m_position;
};

#endif
