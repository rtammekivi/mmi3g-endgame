/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CISPosHitC1Eiiff=0x08ee232c _ZN17CISPosPathPointerC1Eii=0x08ee254c _ZN17CISPosPathPointerD1Ev=0x08ee2590 _ZN10CISPosHitsC1Eiiiiiii=0x08ee238c memcpy=0x08049910 __fpscr_values=0x09a61230 __movstrSI12_i4=0x0804d180 */
#include "CISPos.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);

extern SPosTrace posDetailTrace __asm__("d_09d2ab18");
extern const char s_file[] __asm__("s_09917660");
extern const char s_full[] __asm__("s_099176b0");

void assertFailed(int level, const char *file, int line) __asm__("FUN_08e8ba78");

class CISPosPathPointer {
public:
    CISPosPathPointer(int vid, int isReverse);
    ~CISPosPathPointer();
    IPath *operator->() const __asm__("FUN_08ee25ac");
    int isValid() const __asm__("FUN_08ee25bc");

private:
    IPath *m_path;
};

int compareDistances(const CISPosHit *left, const CISPosHit *right) __asm__("FUN_08ee2630");
int compareHits(const CISPosHit *left, const CISPosHit *right) __asm__("FUN_08ee2690");

CISPosHit::CISPosHit(int vid, int isReverse, float offset, float distance)
    : m_vid(vid), m_isReverse(isReverse), m_offset(offset), m_distance(distance)
{
}

CISPosHits::CISPosHits(int radius, int angle, int minimumLength, int maximumClass, int minimumSpeed, int isForced, int isNew)
    : m_radius(radius), m_angle(angle), m_minimumLength(minimumLength), m_maximumClass(maximumClass), m_minimumSpeed(minimumSpeed), m_isForced(isForced), m_isNew(isNew), m_amount(0)
{
}

CISPosHit &CISPosHits::operator[](int index)
{
    if (index < 0 || index >= m_amount)
        assertFailed(0, s_file, 141);
    return m_hits[index];
}

int CISPosMainObj::hasFix() const
{
    return m_car.getFixState() > 1;
}

void CISPosHits::add(const CISPosHit &hit)
{
    if (m_amount < MaximumAmount) {
        memcpy(&m_hits[m_amount], &hit, sizeof(hit));
        m_amount++;
        if (m_amount >= MaximumAmount)
            navTrace(&posDetailTrace, s_full);
    }
}

int compareDistances(const CISPosHit *left, const CISPosHit *right)
{
    if (!left)
        return 1;
    if (!right)
        return -1;
    float leftDistance = left->getDistance();
    float rightDistance = right->getDistance();
    if (leftDistance == rightDistance)
        return 0;
    if (leftDistance > rightDistance)
        return 1;
    return -1;
}

int compareHits(const CISPosHit *left, const CISPosHit *right)
{
    if (!left)
        return 1;
    if (!right)
        return -1;
    CISPosPathPointer leftPath(left->getVid(), left->isReverse());
    CISPosPathPointer rightPath(right->getVid(), right->isReverse());
    if (leftPath.isValid() && rightPath.isValid()) {
        if (leftPath->getAttributes()->isTunnel()) {
            if (rightPath->getAttributes()->isTunnel())
                return compareDistances(left, right);
            return -1;
        }
        if (rightPath->getAttributes()->isTunnel())
            return 1;
        return compareDistances(left, right);
    }
    return compareDistances(left, right);
}

void CISPosCallback::call(CISPosGeo position, int radius, int amount)
{
    if (m_function)
        m_function(m_argument, position, radius, amount);
}
