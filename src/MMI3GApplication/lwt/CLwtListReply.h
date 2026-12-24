#ifndef CLWTLISTREPLY_H
#define CLWTLISTREPLY_H

#pragma interface

class CLwtListReply {
public:
    void init(unsigned short job, unsigned short handle) __asm__("FUN_0938b3e0");
    void *reserveEntry(int *space) __asm__("FUN_0938b424");
    void commitEntry(int size) __asm__("FUN_0938b474");
    void setHasNext(int hasNext) __asm__("FUN_08f0dd24");
    void setHasPrevious(int hasPrevious) __asm__("FUN_08f0dd34");
    int getSize() const __asm__("FUN_08f0723c");
    static int getMaximumSize() __asm__("FUN_08f07224");

    int m_queue;
    unsigned short m_job;
    unsigned short m_handle;
    int m_error;
    int m_amount;
    int m_16;
    int m_20;
    int m_used;
    int m_space;
    char *m_entry;
    int m_entrySize;
    char *m_firstEntry;
    char m_entries[4];
};

class CLwtListEntry {
public:
    CLwtListEntry(const char *text, unsigned short flags);

    void *operator new(unsigned size, void *place) throw() { return place; }

private:
    char m_text[120];
    unsigned m_flags;
    int m_values[4];
};

#endif
