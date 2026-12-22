#ifndef CGSTATICPOINTS_H
#define CGSTATICPOINTS_H

class CGNullRect;

struct CGNullPoint {
    int m_first;
    int m_second;
};

extern long long nullPositionGuard __asm__("d_09a61774");
extern CGNullPoint nullPosition __asm__("d_09a64004");
extern long long nullScreenPointGuard __asm__("d_09a6c50c");
extern CGNullPoint nullScreenPoint __asm__("d_09a6c514");
extern long long nullRectGuard __asm__("d_09d0f290");
extern CGNullRect nullRect __asm__("d_09d0f298");

#endif
