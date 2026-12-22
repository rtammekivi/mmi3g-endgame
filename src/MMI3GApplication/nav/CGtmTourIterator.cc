/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#pragma interface
#include "CNavTrace.h"

extern const char s_seekTo[] __asm__("s_09424dd4");

class CGtmChunkReader;

class IGtmEntry {
public:
    virtual void init();
    virtual void clear();
    virtual void reset();
    virtual int getId();
};

class CGtmEntryHolder {
public:
    IGtmEntry *getEntry() __asm__("FUN_08233e68");
    void clear() __asm__("FUN_0822fd48");

private:
    int m_value;
};

class CGtmTourFile {
public:
    int getIdentifier() __asm__("FUN_0822fc1a");
    void close() __asm__("FUN_0822fbc8");
    int open(int entry) __asm__("FUN_0823109c");

private:
    int m_values[1053];
};

class CGtmTourList {
public:
    int reset() __asm__("FUN_0822fcd8");
    int getCurrent() __asm__("FUN_082341a8");
    void open(void *source, int mode) __asm__("FUN_08234170");

private:
    int m_values[792];
};

class CGtmGuidedTour {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned int getFirst();
    virtual unsigned int getNext();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual unsigned int getFirstDestination();
    virtual unsigned int getNextDestination();

    unsigned int findDestination(unsigned int id) __asm__("FUN_082309c8");
    int getCurrentId() __asm__("FUN_08230a6c");
    unsigned int seekTo(unsigned int id) __asm__("FUN_082305b8");
    int openFirst() __asm__("FUN_08230644");
    int openNext() __asm__("FUN_082306d0");

private:
    int m_header[271];
    char m_source[8280];
    CGtmTourFile m_file;
    CGtmTourList m_list;
    CGtmEntryHolder m_entry;
};

int CGtmGuidedTour::getCurrentId()
{
    int id = 0;
    if (m_file.getIdentifier() && m_entry.getEntry())
        id = m_entry.getEntry()->getId();
    return id;
}

unsigned int CGtmGuidedTour::findDestination(unsigned int id)
{
    unsigned int found = 0;
    if (m_file.getIdentifier()) {
        unsigned int current = m_entry.getEntry() ? m_entry.getEntry()->getId() : id + 1;
        if (current == id) {
            found = current;
        } else {
            if (current > id)
                current = getFirstDestination();
            while (((current != 0) & (current != id)) != 0)
                current = getNextDestination();
            if (current == id)
                found = current;
        }
    }
    return found;
}

int CGtmGuidedTour::openFirst()
{
    int identifier = 0;
    m_entry.clear();
    m_file.close();
    CGtmTourList *list = &m_list;
    if (list)
        list->open(m_source, 1);
    if (list->getCurrent()) {
        m_file.open(list->getCurrent());
        identifier = m_file.getIdentifier();
    }
    return identifier;
}

int CGtmGuidedTour::openNext()
{
    int id = 0;
    m_entry.clear();
    m_file.close();
    m_list.reset();
    if (m_list.getCurrent()) {
        m_file.open(m_list.getCurrent());
        id = m_file.getIdentifier();
    }
    return id;
}

unsigned int CGtmGuidedTour::seekTo(unsigned int id)
{
    unsigned int current = 0;
    navTrace(guidedTourTrace, s_seekTo, id);
    if (id) {
        current = id;
        if (m_file.getIdentifier() != id) {
            current = getFirst();
            while (((current != 0) & (current != id)) != 0)
                current = getNext();
            if (current != id)
                current = 0;
        }
    }
    return current;
}
