#ifndef CIOSTRACENAME_H
#define CIOSTRACENAME_H

class CIOSTraceName {
public:
    void set(const char *name) __asm__("FUN_08f588ec");
    void clear() __asm__("FUN_08f588fc");

    const char *m_name;
};

#endif
