#ifndef CTMCCARRESOLVER_H
#define CTMCCARRESOLVER_H

#pragma interface

struct STmcServiceKey {
    unsigned char m_country;
    unsigned char m_table;
    unsigned char m_service;
};

struct STmcRdsGroup;
struct STmcRdsTime;

struct STmcServiceStore {
    int m_0[320];
};

class CTmcCarResolver {
public:
    CTmcCarResolver();

    void open(STmcServiceStore *store) __asm__("FUN_0826e684");
    void reset() __asm__("FUN_0826e648");
    void restore() __asm__("FUN_0826e334");
    int find(int key, STmcServiceKey *result) __asm__("FUN_0826df84");

    int decode(const STmcRdsGroup *group, int time, STmcRdsTime *result) __asm__("FUN_0826d430");
    int isKnown(int key) __asm__("FUN_0826e6ec");
    int isStored(int key) __asm__("FUN_0826d534");

    int number(int code, int service, short *number) __asm__("FUN_0826d3fc");
    unsigned table(int key) __asm__("FUN_0826d58c");
    int age(int key, int time) __asm__("FUN_0826e148");

    int m_0[50];
};

#endif
