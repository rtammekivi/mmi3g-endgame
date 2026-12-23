#ifndef SOTVECTORINFO_H
#define SOTVECTORINFO_H

class SotVectorInfo {
public:
    void update(const int *segment) __asm__("FUN_08f42f60");
    int isRestricted() const __asm__("FUN_08f3d144");
    int kind() const __asm__("FUN_08f3d154");

private:
    int m_kind;
    int m_4;
    int m_isKindChanged;
    int m_isRestricted;
    int m_wasRestricted;
};

#endif
