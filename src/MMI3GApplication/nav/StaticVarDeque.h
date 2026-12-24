#ifndef STATICVARDEQUE_H
#define STATICVARDEQUE_H

class StaticVarDequeIterator {
public:
    StaticVarDequeIterator(char *data) __asm__("FUN_09389730");
    StaticVarDequeIterator(char *data, int size);
    StaticVarDequeIterator(const StaticVarDequeIterator &other);
    StaticVarDequeIterator &operator++() __asm__("FUN_093c9c78");
    int size() const __asm__("FUN_09389752");
    char *data() const __asm__("FUN_09389766");

private:
    char *m_data;
};

class StaticVarDeque {
public:
    StaticVarDeque(char *buffer, unsigned bufferSize, int count);
    StaticVarDequeIterator pushBack(unsigned size) __asm__("FUN_093c9d5c");
    StaticVarDequeIterator erase(StaticVarDequeIterator position, int *offset) __asm__("FUN_093c9e0c");
    void popFront() __asm__("FUN_093c9f0c");

private:
    void setBegin(char *begin) __asm__("FUN_093c9df4");

    char *m_buffer;
    unsigned m_bufferSize;
    int m_count;
    char *m_begin;
    char *m_end;
};

#endif
