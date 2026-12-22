#ifndef CSWFILE_H
#define CSWFILE_H

#pragma interface

class CSWKeyList;
class CSWString;

class CSWFileReader {
public:
    CSWFileReader();
    virtual bool open(const CSWString &path, int mode, bool binary) __asm__("FUN_086e6970");
    virtual bool close() __asm__("FUN_086e63c4");
    virtual bool read(unsigned char &value) __asm__("FUN_086e6920");
    virtual bool read(short &value) __asm__("FUN_086e7898");
    virtual void v4();
    virtual bool read(int &value) __asm__("FUN_086e78f6");
    virtual void v6();
    virtual bool read(CSWString &value) __asm__("FUN_086e79b0");
    virtual bool readLine(CSWString &line) __asm__("FUN_086e7ab4");
    virtual void v9();
    virtual bool isEnd() __asm__("FUN_086e6e38");
    virtual void v11();
    virtual bool readBlock(void *buffer, int size, int &count) __asm__("FUN_086e6dc8");
    virtual void openDirectory(const CSWString &path) __asm__("FUN_086e6fa0");
    virtual bool next(CSWString &name, CSWString &type) __asm__("FUN_086e7100");
    virtual bool exists(const CSWString &path, int mode) __asm__("FUN_086e732c");
    virtual bool directoryExists(const CSWString &path, int mode) __asm__("FUN_086e7424");
    virtual void v17();
    virtual ~CSWFileReader();
    int size(const CSWString &path) __asm__("FUN_086e7778");

private:
    int m_4[49];
};

class CSWFileWriter {
public:
    CSWFileWriter();
    virtual bool open(const CSWString &path, int mode) __asm__("FUN_086e5588");
    virtual void v1();
    virtual bool close() __asm__("FUN_086e5ac0");
    virtual bool write(unsigned char value) __asm__("FUN_086e5958");
    virtual bool write(short value) __asm__("FUN_086e5978");
    virtual bool write(const CSWKeyList &value) __asm__("FUN_086e46d4");
    virtual bool write(int value) __asm__("FUN_086e48cc");
    virtual void v7();
    virtual bool write(const CSWString &value) __asm__("FUN_086e53a4");
    virtual void v9();
    virtual bool write(const void *data, int size) __asm__("FUN_086e4a60");
    virtual void v11();
    virtual void v12();
    virtual bool remove(const CSWString &path) __asm__("FUN_086e4b88");
    virtual bool move(const CSWString &from, const CSWString &to) __asm__("FUN_086e4ce4");
    virtual void v15();
    virtual void v16();
    virtual bool removeDirectory(const CSWString &path) __asm__("FUN_086e4ed8");
    virtual bool removeFiles(const CSWString &path) __asm__("FUN_086e4ffc");
    virtual void v19();
    virtual bool makeDirectory(const CSWString &path) __asm__("FUN_086e44f8");
    virtual void v21();
    virtual void v22();
    virtual ~CSWFileWriter();

    bool create(const CSWString &path) __asm__("FUN_086e4618");
    bool writeLine(const CSWString &line) __asm__("FUN_086e45d0");
    bool writeShort(short value) __asm__("FUN_086e44bc");

private:
    int m_4[39];
};

#endif
