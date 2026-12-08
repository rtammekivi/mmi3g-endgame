/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN7CHBListI9E08680630E7reserveEi=0x08680564 _ZN7CHBListI9E08680630E6resizeEiRKS0_=0x08680630 _ZN7CHBListI9E0868b5acE7reserveEi=0x0868b4e0 _ZN7CHBListI9E0868b5acE6resizeEiRKS0_=0x0868b5ac _ZN7CHBListI9E0868ba08E7reserveEi=0x0868b938 _ZN7CHBListI9E0868ba08E6resizeEiRKS0_=0x0868ba08 _ZN7CHBListI9E0869cb28E7reserveEi=0x0869cab4 _ZN7CHBListI9E0869cb28E6resizeEiRKS0_=0x0869cb28 _ZN7CHBListI9E086a356cE7reserveEi=0x086a34a0 _ZN7CHBListI9E086a356cE6resizeEiRKS0_=0x086a356c _ZN7CHBListI9E086c7fd0E7reserveEi=0x086c7f00 _ZN7CHBListI9E086c7fd0E6resizeEiRKS0_=0x086c7fd0 _ZN7CHBListI9E086ca904E7reserveEi=0x086ca838 _ZN7CHBListI9E086ca904E6resizeEiRKS0_=0x086ca904 _ZN7CHBListI9E086d3594E7reserveEi=0x086d34c4 _ZN7CHBListI9E086d3594E6resizeEiRKS0_=0x086d3594 _ZN7CHBListI9E086eadbcE7reserveEi=0x086eacf0 _ZN7CHBListI9E086eadbcE6resizeEiRKS0_=0x086eadbc _ZN7CHBListI9E086f6a30E7reserveEi=0x086f698c _ZN7CHBListI9E086f6a30E6resizeEiRKS0_=0x086f6a30 */
#include "CHBList.h"

struct E08680630 {
    E08680630 &operator=(const E08680630 &e) __asm__("FUN_08648190");
    char m_d[80];
};
template <> void CHBList<E08680630>::reserve(int n);
template void CHBList<E08680630>::resize(int n, const E08680630 &fill);

struct E0868b5ac {
    E0868b5ac &operator=(const E0868b5ac &e) __asm__("FUN_0860cf8c");
    char m_d[16];
};
template <> void CHBList<E0868b5ac>::reserve(int n);
template void CHBList<E0868b5ac>::resize(int n, const E0868b5ac &fill);

struct E0868ba08 {
    E0868ba08 &operator=(const E0868ba08 &e) __asm__("FUN_0868b7f0");
    char m_d[20];
};
template <> void CHBList<E0868ba08>::reserve(int n);
template void CHBList<E0868ba08>::resize(int n, const E0868ba08 &fill);

struct E0869cb28 { long long v; };
template <> void CHBList<E0869cb28>::reserve(int n);
template void CHBList<E0869cb28>::resize(int n, const E0869cb28 &fill);

struct E086a356c {
    E086a356c &operator=(const E086a356c &e) __asm__("FUN_0861dab8");
    char m_d[8];
};
template <> void CHBList<E086a356c>::reserve(int n);
template void CHBList<E086a356c>::resize(int n, const E086a356c &fill);

struct E086c7fd0 {
    E086c7fd0 &operator=(const E086c7fd0 &e) __asm__("FUN_086c7e54");
    char m_d[24];
};
template <> void CHBList<E086c7fd0>::reserve(int n);
template void CHBList<E086c7fd0>::resize(int n, const E086c7fd0 &fill);

struct E086ca904 {
    E086ca904 &operator=(const E086ca904 &e) __asm__("FUN_086ca784");
    char m_d[32];
};
template <> void CHBList<E086ca904>::reserve(int n);
template void CHBList<E086ca904>::resize(int n, const E086ca904 &fill);

struct E086d3594 {
    E086d3594 &operator=(const E086d3594 &e) __asm__("FUN_086d31a4");
    char m_d[28];
};
template <> void CHBList<E086d3594>::reserve(int n);
template void CHBList<E086d3594>::resize(int n, const E086d3594 &fill);

struct E086eadbc {
    E086eadbc &operator=(const E086eadbc &e) __asm__("FUN_0861da88");
    char m_d[8];
};
template <> void CHBList<E086eadbc>::reserve(int n);
template void CHBList<E086eadbc>::resize(int n, const E086eadbc &fill);

struct E086f6a30 {
    E086f6a30 &operator=(const E086f6a30 &e) __asm__("FUN_086f5f9c");
    char m_d[16];
};
template <> void CHBList<E086f6a30>::reserve(int n);
template void CHBList<E086f6a30>::resize(int n, const E086f6a30 &fill);
