#ifndef CSWFILE_H
#define CSWFILE_H

#pragma interface

class CSWString;

class CSWFileReader {
public:
    CSWFileReader();
    ~CSWFileReader();
    bool open(const CSWString &path, int mode, bool binary) __asm__("FUN_086e6970");
    bool exists(const CSWString &path, int mode) __asm__("FUN_086e732c");
    bool read(unsigned char &value) __asm__("FUN_086e6920");
    void openDirectory(const CSWString &path) __asm__("FUN_086e6fa0");
    bool next(CSWString &name, CSWString &type) __asm__("FUN_086e7100");
    bool isEnd() __asm__("FUN_086e6e38");

private:
    int m_0[50];
};

class CSWFileWriter {
public:
    CSWFileWriter();
    ~CSWFileWriter();
    bool makeDirectory(const CSWString &path) __asm__("FUN_086e44f8");
    bool remove(const CSWString &path) __asm__("FUN_086e4b88");
    bool removeDirectory(const CSWString &path) __asm__("FUN_086e4ed8");
    bool open(const CSWString &path, int mode) __asm__("FUN_086e5588");
    bool write(unsigned char value) __asm__("FUN_086e5958");

private:
    int m_0[40];
};

#endif
