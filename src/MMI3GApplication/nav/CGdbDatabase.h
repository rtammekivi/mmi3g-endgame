#ifndef CGDBDATABASE_H
#define CGDBDATABASE_H

#pragma interface

class CGdbLevel;

class CGHeapRequest;

class CGdbReaderPool {
public:
    CGHeapRequest *createJob(int position, int flags, int size, char *data) __asm__("FUN_08cc4630");
    virtual void pool0();
    virtual void pool1();
    virtual void pool2();
    virtual int request(int position, int flags, int size);
};

class CGHeapReference;

class CGdbDatabase {
public:
    int left() __asm__("FUN_08cb3a38");
    int bottom() __asm__("FUN_08cb3a40");
    int blockSize() __asm__("FUN_08cb3ae8");
    CGHeapReference cluster(int id, int isLocked) __asm__("FUN_08cb2a40");
    CGdbLevel *level(int number) __asm__("FUN_08cb2920");
    const char *text() const { return m_text; }
    int owner() const { return m_owner; }
    int tileKind() const { return m_tileKind; }
    int version() const { return m_version; }
    int isShared() const { return m_flags & 1; }
    int isPacked() const { return (m_flags >> 1) & 1; }
    CGdbReaderPool *readerPool() const { return m_readerPool; }

private:
    int m_0[226];
    int m_tileKind;
    int m_908[103];
    char m_text[272];
    short m_1592;
    unsigned short m_version;
    unsigned m_flags;
    CGdbReaderPool *m_readerPool;
    int m_1604[6];
    int m_owner;
};

#endif
