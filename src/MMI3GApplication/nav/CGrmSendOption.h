#ifndef CGRMSENDOPTION_H
#define CGRMSENDOPTION_H

class CTextStream;

class CSectionTypes {
public:
    unsigned count() const __asm__("FUN_08201f88");
    const unsigned &at(unsigned index) const __asm__("FUN_08201f98");
};

class CRouteInfoTypes {
public:
    unsigned count() const __asm__("FUN_08201f64");
    const unsigned &at(unsigned index) const __asm__("FUN_08201f74");
};

struct SOptionWords256 {
    unsigned &at(unsigned index) __asm__("FUN_08202040");
    const unsigned &at(unsigned index) const __asm__("FUN_0820259c");

    int m_0;
    unsigned m_words[8];
};

struct SOptionWords32 {
    unsigned &at(unsigned index) __asm__("FUN_08202130");
    const unsigned &at(unsigned index) const __asm__("FUN_08202614");

    int m_0;
    unsigned m_words[1];
};

class COptionSet256 {
public:
    void write(CTextStream &stream) __asm__("FUN_08202058");
    void set(int option) __asm__("FUN_08202320");
    int isSet(int option) const __asm__("FUN_082025b4");

private:
    int wordIndex(int option) const __asm__("FUN_082022e4");
    int bitMask(int option) const __asm__("FUN_082022f8");

    int m_0;
    SOptionWords256 m_words;
};

class COptionSet32 {
public:
    void write(CTextStream &stream) __asm__("FUN_08202148");
    void set(int option) __asm__("FUN_08202474");
    int isSet(int option) const __asm__("FUN_0820262c");

private:
    int wordIndex(int option) const __asm__("FUN_08202438");
    int bitMask(int option) const __asm__("FUN_0820244c");

    int m_0;
    SOptionWords32 m_words;
};

class CGrmSendOption {
public:
    void set(unsigned type) __asm__("FUN_082024c0");
    int isSet(unsigned type) const __asm__("FUN_08202678");

private:
    void select(const CSectionTypes &types) __asm__("FUN_08202380");
    void select(const CRouteInfoTypes &types) __asm__("FUN_0820250c");
    void setHierarchical(unsigned type) __asm__("FUN_0820236c");
    void trace() __asm__("FUN_082021b8");
    int findRouteInfoOption(unsigned type, int *option) const __asm__("FUN_08201fac");

    COptionSet256 m_hierarchical;
    COptionSet32 m_routeInfo;
};

#endif
