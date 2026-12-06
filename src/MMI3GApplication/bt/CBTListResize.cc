/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN7CHBListI9E084a3888E7reserveEi=0x084a3818 _ZN7CHBListI9E084a3888E6resizeEiRKS0_=0x084a3888 _ZN7CHBListI9E084a3dd4E7reserveEi=0x084a3d64 _ZN7CHBListI9E084a3dd4E6resizeEiRKS0_=0x084a3dd4 _ZN7CHBListI9E084a4210E7reserveEi=0x084a41a0 _ZN7CHBListI9E084a4210E6resizeEiRKS0_=0x084a4210 _ZN7CHBListI9E084b43c0E7reserveEi=0x084b4350 _ZN7CHBListI9E084b43c0E6resizeEiRKS0_=0x084b43c0 _ZN7CHBListI9E084b4860E7reserveEi=0x084b47f0 _ZN7CHBListI9E084b4860E6resizeEiRKS0_=0x084b4860 _ZN7CHBListI9E084b4ad4E7reserveEi=0x084b4a64 _ZN7CHBListI9E084b4ad4E6resizeEiRKS0_=0x084b4ad4 _ZN7CHBListI9E084b4d48E7reserveEi=0x084b4cd8 _ZN7CHBListI9E084b4d48E6resizeEiRKS0_=0x084b4d48 _ZN7CHBListI9E084b4fbcE7reserveEi=0x084b4f4c _ZN7CHBListI9E084b4fbcE6resizeEiRKS0_=0x084b4fbc _ZN7CHBListI9E084b5230E7reserveEi=0x084b51c0 _ZN7CHBListI9E084b5230E6resizeEiRKS0_=0x084b5230 _ZN7CHBListI9E084b5b9cE7reserveEi=0x084b5b2c _ZN7CHBListI9E084b5b9cE6resizeEiRKS0_=0x084b5b9c _ZN7CHBListI9E084b9d30E7reserveEi=0x084b9cc0 _ZN7CHBListI9E084b9d30E6resizeEiRKS0_=0x084b9d30 _ZN7CHBListI9E084bf800E7reserveEi=0x084bf790 _ZN7CHBListI9E084bf800E6resizeEiRKS0_=0x084bf800 _ZN7CHBListI9E084bfd4cE7reserveEi=0x084bfcdc _ZN7CHBListI9E084bfd4cE6resizeEiRKS0_=0x084bfd4c _ZN7CHBListI9E084c0010E7reserveEi=0x084bffa0 _ZN7CHBListI9E084c0010E6resizeEiRKS0_=0x084c0010 _ZN7CHBListI9E0883d6c4E7reserveEi=0x0883d654 _ZN7CHBListI9E0883d6c4E6resizeEiRKS0_=0x0883d6c4 _ZN7CHBListI9E0883ea24E7reserveEi=0x0883e9b4 _ZN7CHBListI9E0883ea24E6resizeEiRKS0_=0x0883ea24 _ZN7CHBListI9E0898b008E7reserveEi=0x0898af94 _ZN7CHBListI9E0898b008E6resizeEiRKS0_=0x0898b008 */
#include "CHBList.h"

struct E084a3888 { int v; };
template <> void CHBList<E084a3888>::reserve(int n);
template void CHBList<E084a3888>::resize(int n, const E084a3888 &fill);

struct E084a3dd4 { int v; };
template <> void CHBList<E084a3dd4>::reserve(int n);
template void CHBList<E084a3dd4>::resize(int n, const E084a3dd4 &fill);

struct E084a4210 { int v; };
template <> void CHBList<E084a4210>::reserve(int n);
template void CHBList<E084a4210>::resize(int n, const E084a4210 &fill);

struct E084b43c0 { int v; };
template <> void CHBList<E084b43c0>::reserve(int n);
template void CHBList<E084b43c0>::resize(int n, const E084b43c0 &fill);

struct E084b4860 { int v; };
template <> void CHBList<E084b4860>::reserve(int n);
template void CHBList<E084b4860>::resize(int n, const E084b4860 &fill);

struct E084b4ad4 { int v; };
template <> void CHBList<E084b4ad4>::reserve(int n);
template void CHBList<E084b4ad4>::resize(int n, const E084b4ad4 &fill);

struct E084b4d48 { int v; };
template <> void CHBList<E084b4d48>::reserve(int n);
template void CHBList<E084b4d48>::resize(int n, const E084b4d48 &fill);

struct E084b4fbc { int v; };
template <> void CHBList<E084b4fbc>::reserve(int n);
template void CHBList<E084b4fbc>::resize(int n, const E084b4fbc &fill);

struct E084b5230 { int v; };
template <> void CHBList<E084b5230>::reserve(int n);
template void CHBList<E084b5230>::resize(int n, const E084b5230 &fill);

struct E084b5b9c { int v; };
template <> void CHBList<E084b5b9c>::reserve(int n);
template void CHBList<E084b5b9c>::resize(int n, const E084b5b9c &fill);

struct E084b9d30 { int v; };
template <> void CHBList<E084b9d30>::reserve(int n);
template void CHBList<E084b9d30>::resize(int n, const E084b9d30 &fill);

struct E084bf800 { int v; };
template <> void CHBList<E084bf800>::reserve(int n);
template void CHBList<E084bf800>::resize(int n, const E084bf800 &fill);

struct E084bfd4c { int v; };
template <> void CHBList<E084bfd4c>::reserve(int n);
template void CHBList<E084bfd4c>::resize(int n, const E084bfd4c &fill);

struct E084c0010 { int v; };
template <> void CHBList<E084c0010>::reserve(int n);
template void CHBList<E084c0010>::resize(int n, const E084c0010 &fill);

struct E0883d6c4 { int v; };
template <> void CHBList<E0883d6c4>::reserve(int n);
template void CHBList<E0883d6c4>::resize(int n, const E0883d6c4 &fill);

struct E0883ea24 { int v; };
template <> void CHBList<E0883ea24>::reserve(int n);
template void CHBList<E0883ea24>::resize(int n, const E0883ea24 &fill);

struct E0898b008 { long long v; };
template <> void CHBList<E0898b008>::reserve(int n);
template void CHBList<E0898b008>::resize(int n, const E0898b008 &fill);
