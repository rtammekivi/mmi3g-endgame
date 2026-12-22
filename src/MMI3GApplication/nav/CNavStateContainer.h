#ifndef CNAVSTATECONTAINER_H
#define CNAVSTATECONTAINER_H

#pragma interface
#include "CHBString.h"

class CNavStateBytes {
public:
    CNavStateBytes();
    ~CNavStateBytes();

private:
    int m_0[4];
};

class CLocation;
class CNavStateContainer;

class CNavStateWriter {
public:
    CNavStateWriter &write(const int &value) __asm__("FUN_0805edb2");
    int write(const CLocation &location) __asm__("FUN_08344ab0");
    int write(const CNavStateContainer &container) __asm__("FUN_0807d92c");

private:
    int m_0[5];
};

class CNavStateContainer {
public:
    CNavStateContainer();
    CNavStateContainer(const CNavStateContainer &other);
    ~CNavStateContainer();
    CNavStateContainer &operator=(const CNavStateContainer &other) __asm__("FUN_0807d6b4");
    CNavStateWriter &writer() { return m_writer; }
    void write(const int &value) { m_writer.write(value); }
    void read(int &value) __asm__("FUN_0805ed94");
    int readRest(CNavStateContainer &rest) __asm__("FUN_0807daf4");

private:
    int m_0;
    CNavStateWriter m_writer;
};

class CNavStateTextEncoder {
public:
    CNavStateTextEncoder();
    ~CNavStateTextEncoder();
    void encode(const CNavStateContainer &container, CHBString &text) __asm__("FUN_085ce958");

private:
    int m_0;
};

#endif
