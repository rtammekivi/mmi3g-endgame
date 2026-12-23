#ifndef CLWTPOIRESULTWRITER_H
#define CLWTPOIRESULTWRITER_H

#pragma interface

#include "CLwtPoiSearchResult.h"

class CLwtListReply;

class CLwtPoiResultWriter {
public:
    CLwtPoiResultWriter(CLwtListReply *reply, unsigned short maximum, const char *text);

    int getHasNext() const __asm__("FUN_08f25c4e");
    int getHasPrevious() const __asm__("FUN_08f25c5e");
    CLwtPoiResultEntry *findPrevious(CLwtPoiResultCursor *cursor, int length) __asm__("FUN_08f26028");
    CLwtPoiResultEntry *findNext(CLwtPoiResultCursor *cursor, int length) __asm__("FUN_08f26078");
    unsigned short writeList(CLwtPoiResultCursor *cursor, int isBackward) __asm__("FUN_08f260c8");
    static int addEntry(CLwtListReply *reply, const CLwtPoiResultEntry *entry) __asm__("FUN_08f25c70");

private:
    CLwtListReply *m_reply;
    unsigned short m_maximum;
    const char *m_text;
    int m_hasNext;
    int m_hasPrevious;
};

#endif
