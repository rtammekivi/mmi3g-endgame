/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CGtmTourListC1EPvi=0x08234170 _ZN12CGtmTourListD1Ev=0x0822fcbc _ZN14CGtmSourceFileC1EPv=0x08230fa0 _ZN14CGtmSourceFileD1Ev=0x08230ffc __movstrSI12_i4=0x0804d180 memset=0x0804b7cc strncpy=0x0804b1ac */
#pragma interface
#include "CNavTrace.h"

extern "C" void *memset(void *data, int value, unsigned int size);
extern "C" char *strncpy(char *to, const char *from, unsigned int size);

extern const char s_true[] __asm__("s_09424d44");
extern const char s_false[] __asm__("s_09424d4c");
extern const char s_getTourCount[] __asm__("s_09424d54");
extern const char s_tourFound[] __asm__("s_09424d8c");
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

class CGtmSourceFile;

class CGtmTourFile {
public:
    int getIdentifier() __asm__("FUN_0822fc1a");
    int isReady() __asm__("FUN_0823120c");
    int getSize() __asm__("FUN_0822fc92");
    int getTime() __asm__("FUN_0822fca6");
    int getType() __asm__("FUN_0822fc7e");
    const char *getPath() __asm__("FUN_0822fc56");
    void close() __asm__("FUN_0822fbc8");
    int open(CGtmSourceFile *source) __asm__("FUN_0823109c");
    int open(int entry) __asm__("FUN_0823109c");

private:
    int m_values[790];
};

struct CGtmPosition {
    int m_wayId;
    int m_segment;
    int m_offset;
};

struct CGtmTourInfo {
    int m_size;
    int m_id;
    int m_time;
    int m_type;
    char m_path[1024];
    CGtmPosition m_start;
};

class CGtmPositions {
public:
    CGtmPosition getStart(int id) __asm__("FUN_0823395c");
};

class CGtmTourList {
public:
    CGtmTourList() {}
    CGtmTourList(void *source, int mode);
    ~CGtmTourList();
    int reset() __asm__("FUN_0822fcd8");
    int getCurrent() __asm__("FUN_082341a8");
    void open(void *source, int mode) __asm__("FUN_08234170");

private:
    int m_values[792];
};

class CGtmSourceFile {
public:
    CGtmSourceFile(void *source);
    ~CGtmSourceFile();
    void open(int entry, int mode) __asm__("FUN_08231170");

private:
    int m_values[790];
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
    bool openTour(int entry) __asm__("FUN_0823033c");
    const CGtmTourInfo *getTourInfo() __asm__("FUN_082303e0");
    int getTourCount() __asm__("FUN_082304f4");
    unsigned int seekTo(unsigned int id) __asm__("FUN_082305b8");
    int openFirst() __asm__("FUN_08230644");
    int openNext() __asm__("FUN_082306d0");

private:
    int m_header[271];
    char m_source[8276];
    int m_tourCount;
    CGtmTourFile m_file;
    CGtmTourInfo m_info;
    CGtmTourList m_list;
    CGtmEntryHolder m_entry;
    int m_values[2811];
    int m_needsCount;
    int m_values2[4000];
    CGtmPositions m_positions;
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

int getTourIdentifier(int entry) __asm__("FUN_0822fc1a");

bool CGtmGuidedTour::openTour(int entry)
{
    bool isOpened = true;
    if (m_file.getIdentifier() != entry) {
        CGtmSourceFile file(m_source);
        file.open(entry, 0);
        m_entry.clear();
        m_file.close();
        m_file.open(&file);
        isOpened = m_file.getIdentifier() != 0;
    }
    return isOpened;
}

int CGtmGuidedTour::getTourCount()
{
    int count = 0;
    navTrace(guidedTourTrace, s_getTourCount, m_needsCount ? s_true : s_false);
    if (m_needsCount) {
        CGtmTourList list(m_source, 1);
        if (list.getCurrent() && getTourIdentifier(list.getCurrent()))
            count = 1;
        m_needsCount = 0;
        navTrace(guidedTourTrace, s_tourFound);
        m_tourCount = count;
    } else {
        count = m_tourCount;
    }
    return count;
}

const CGtmTourInfo *CGtmGuidedTour::getTourInfo()
{
    if (m_info.m_id != m_file.getIdentifier()) {
        if (m_file.isReady()) {
            m_info.m_id = m_file.getIdentifier();
            m_info.m_size = m_file.getSize();
            m_info.m_time = m_file.getTime();
            m_info.m_type = m_file.getType();
            strncpy(m_info.m_path, m_file.getPath(), sizeof(m_info.m_path));
            m_info.m_start = m_positions.getStart(m_info.m_id);
        } else {
            memset(&m_info, 0, sizeof(m_info));
        }
    }
    return &m_info;
}
