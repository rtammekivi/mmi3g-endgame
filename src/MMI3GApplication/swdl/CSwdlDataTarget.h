#ifndef CSWDLDATATARGET_H
#define CSWDLDATATARGET_H

#pragma interface

#include "CSwdlString.h"

class CAGetFFSDataTarget {
public:
    CAGetFFSDataTarget();
    ~CAGetFFSDataTarget();
    bool open(const CSwdlString &name, int raw, int block) __asm__("FUN_086e6970");
    bool readLine(CSwdlString &line) __asm__("FUN_086e7ab4");
    bool readBlock(char *data, unsigned size, unsigned *read) __asm__("FUN_086e6dc8");
    int close() __asm__("FUN_086e63c4");
    bool exists(const CSwdlString &name, int follow) __asm__("FUN_086e732c");
    bool isDirectory(const CSwdlString &name, int follow) __asm__("FUN_086e7424");
    void openDirectory(const CSwdlString &name) __asm__("FUN_086e6fa0");
    bool readDirectory(CSwdlString &name, CSwdlString &type) __asm__("FUN_086e7100");
    int size(const CSwdlString &name) __asm__("FUN_086e7778");
    long long directorySize(const CSwdlString &name) __asm__("FUN_086e751c");
    bool read(CSwdlString &value) __asm__("FUN_086e79b0");
    bool read(int &value) __asm__("FUN_086e78f6");
    bool read(long long &value) __asm__("FUN_086e7952");
    bool read(char &value) __asm__("FUN_086e6920");

private:
    const int m_0;
    char m_4[196];
};

class CADataTarget {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual bool writeText(const CSwdlString &text);
};

class CAWriteFFSDataTarget : public CADataTarget {
public:
    CAWriteFFSDataTarget();
    ~CAWriteFFSDataTarget();
    bool open(const CSwdlString &name, int uncompressed) __asm__("FUN_086e5588");
    bool openAppend(const CSwdlString &name) __asm__("FUN_086e48ac");
    bool makeDirectories(const CSwdlString &name) __asm__("FUN_086e4618");
    bool write(const CSwdlString &text) __asm__("FUN_086e45d0");
    bool writeValue(const CSwdlString &value) __asm__("FUN_086e53a4");
    bool writeLine(const CSwdlString &text) __asm__("FUN_086e5958");
    bool writeValue(int value) __asm__("FUN_086e48cc");
    bool writeValue(long long value) __asm__("FUN_086e4944");
    bool writeBlock(const char *data, unsigned size) __asm__("FUN_086e4a60");
    bool close() __asm__("FUN_086e5ac0");
    bool remove(const CSwdlString &name) __asm__("FUN_086e4b88");
    bool removeFiles(const CSwdlString &pattern) __asm__("FUN_086e5d24");
    bool removeDirectory(const CSwdlString &name) __asm__("FUN_086e4ed8");
    bool emptyDirectory(const CSwdlString &name) __asm__("FUN_086e4ffc");
    bool renameDirectory(const CSwdlString &from, const CSwdlString &to) __asm__("FUN_086e4e48");
    bool rename(const CSwdlString &from, const CSwdlString &to) __asm__("FUN_086e4ce4");

private:
    const int m_4;
    char m_8[152];
};

#endif
