#ifndef CTMCCARRESOLVER_H
#define CTMCCARRESOLVER_H

#pragma interface
#include "CTmcServiceTable.h"

struct STmcServiceKey {
    unsigned char m_country;
    unsigned char m_table;
    unsigned char m_service;
};

struct STmcRdsGroup {
    unsigned short m_code;
    unsigned char m_service;
    unsigned char m_table;
    unsigned char m_kind;
    char m_data[5];
};

struct STmcResolvedKey {
    void set(const STmcRdsGroup *group)
    {
        m_country = (group->m_code >> 12) & 15;
        m_table = group->m_table;
        m_service = group->m_service;
        m_number = -1;
    }

    unsigned char m_country;
    unsigned char m_table;
    unsigned char m_service;
    unsigned short m_number;
};

struct STmcRecentGroup {
    int m_time;
    unsigned short m_code;
    unsigned char m_service;
    char m_data[5];
};

struct STmcServiceMapping {
    unsigned m_kind : 7;
    unsigned char m_country;
    unsigned char m_table;
    unsigned char m_service;
    unsigned char m_toCountry;
    unsigned char m_toTable;
    unsigned char m_toService;
    unsigned char m_state;
    unsigned char m_number;
};

class CTmcCarResolver : public CTmcServiceTable {
public:
    CTmcCarResolver();

    void restore() __asm__("FUN_0826e334");
    int map(unsigned key, STmcResolvedKey *result) __asm__("FUN_0826df84");
    int decode(const STmcRdsGroup *group, int time, STmcResolvedKey *result) __asm__("FUN_0826d430");
    int isStored(int key) __asm__("FUN_0826d534");
    int serviceNumber(int code, int service, short *number) __asm__("FUN_0826d3fc");
    int number(unsigned key, short *number) __asm__("FUN_0826e0a4");
    unsigned table(int key) __asm__("FUN_0826d58c");
    unsigned mappedTable(unsigned key) __asm__("FUN_0826e1e0");
    int age(unsigned key, int time) __asm__("FUN_0826e148");
    int encode(unsigned key, const char *data, int time, STmcResolvedKey *result) __asm__("FUN_0826da04");
    int resolve(unsigned key, const char *data, int time, STmcResolvedKey *result) __asm__("FUN_0826dd14");
    int resolveTime(unsigned key, const char *data, int time, STmcResolvedKey *result) __asm__("FUN_0826de20");

    int m_4;
    STmcRecentGroup m_recent[16];
};

#endif
