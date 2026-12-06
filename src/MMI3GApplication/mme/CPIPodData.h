#ifndef CPIPODDATA_H
#define CPIPODDATA_H

#pragma interface

class CPIPodData {
public:
    static const char *statusName(unsigned status) __asm__("FUN_0878f27c");
    void setStatus(int status) __asm__("FUN_0878f2c8");
    void setActive(int active) __asm__("FUN_0878f34c");

    int m_0;
    int m_status;
    char m_pad8[136];
    int m_ready;
    int m_active;
};

#endif
