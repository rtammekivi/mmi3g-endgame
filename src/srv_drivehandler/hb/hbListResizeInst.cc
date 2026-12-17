/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: __movstrSI12_i4=0x08074460 _ZN7CHBListI9E0804a658E7reserveEi=0x0804a598 _ZN7CHBListI9E0804a658E6resizeEiRKS0_=0x0804a658 _ZN7CHBListI9E08052898E7reserveEi=0x08052824 _ZN7CHBListI9E08052898E6resizeEiRKS0_=0x08052898 _ZN7CHBListI9E08058000E7reserveEi=0x08057c34 _ZN7CHBListI9E08058000E6resizeEiRKS0_=0x08058000 _ZN7CHBListI9E0805aae8E7reserveEi=0x0805aa18 _ZN7CHBListI9E0805aae8E6resizeEiRKS0_=0x0805aae8 _ZN7CHBListI9E0806b910E7reserveEi=0x0806b844 _ZN7CHBListI9E0806b910E6resizeEiRKS0_=0x0806b910 */
#include "CHBList.h"


struct E0804a658 {
    E0804a658 &operator=(const E0804a658 &e) __asm__("FUN_08049e48");
    char m_d[12];
};
template <> void CHBList<E0804a658>::reserve(int n);
template void CHBList<E0804a658>::resize(int n, const E0804a658 &fill);

struct E08052898 { int m[3]; };
template <> void CHBList<E08052898>::reserve(int n);
template void CHBList<E08052898>::resize(int n, const E08052898 &fill);

struct E08058000 { int m[7]; };
template <> void CHBList<E08058000>::reserve(int n);
template void CHBList<E08058000>::resize(int n, const E08058000 &fill);

struct E0805aae8 {
    E0805aae8 &operator=(const E0805aae8 &e) __asm__("FUN_0805a7f4");
    char m_d[24];
};
template <> void CHBList<E0805aae8>::reserve(int n);
template void CHBList<E0805aae8>::resize(int n, const E0805aae8 &fill);

struct E0806b910 {
    E0806b910 &operator=(const E0806b910 &e) __asm__("FUN_0806b064");
    char m_d[16];
};
template <> void CHBList<E0806b910>::reserve(int n);
template void CHBList<E0806b910>::resize(int n, const E0806b910 &fill);
