#ifndef CHBSERVICEREFERENCE_H
#define CHBSERVICEREFERENCE_H

#pragma interface

class CHBServiceObject {
public:
    virtual ~CHBServiceObject();
    void retain() { m_references++; }
    void release() __asm__("FUN_08c74ec4");

private:
    int m_4[10];
    int m_references;
};

extern CHBServiceObject emptyService __asm__("d_09d0ad18");

class CHBServiceReference {
public:
    CHBServiceReference(CHBServiceObject *object);
    ~CHBServiceReference();
    CHBServiceReference &operator=(const CHBServiceReference &other) __asm__("FUN_08c74f38");

private:
    CHBServiceObject *m_object;
};

#endif
