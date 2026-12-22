#ifndef CGMAPSTYLEFILEMAPPER_H
#define CGMAPSTYLEFILEMAPPER_H

#pragma interface
#include "CGMapStyleResourceParser.h"
#include "CHBString.h"

class CGMapStyleFileMapper {
public:
    CGMapStyleFileMapper(const CHBString &fileName);
    virtual ~CGMapStyleFileMapper();
    virtual void map();
    const void *data() __asm__("FUN_08d1fad4");
    unsigned size() const __asm__("FUN_08d1fafc");
    void unmap();

private:
    CHBString m_fileName;
    int m_isMapped;
    void *m_data;
    unsigned m_size;
    int m_isCopied;
};

struct CGMapStylePage;

class CGMapStylePages {
public:
    CGMapStylePages(unsigned capacity);
    ~CGMapStylePages();
    void clear();
    int reserve(unsigned capacity);

private:
    CGMapStylePage **m_pages;
    unsigned short m_pageCount;
    CGMapStyleMutex m_mutex;
};

#endif
