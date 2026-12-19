/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN9E080d756cC1Ev=0x080f7d0c _Z10hbListCopyI9E080d756cEvPT_PKS1_i=0x080d7300 _ZN9M080d756cD1Ev=0x08077774 _ZN7CHBListI9E080d756cE6insertEiiPKS0_=0x080d756c _ZN9E080e4f4cC1Ev=0x080e3ae8 _Z10hbListCopyI9E080e4f4cEvPT_PKS1_i=0x080e4ed0 _ZN9M080e4f4cD1Ev=0x08077774 _ZN7CHBListI9E080e4f4cE6insertEiiPKS0_=0x080e4f4c _ZN9E080e91d4C1Ev=0x080f7c6c _Z10hbListCopyI9E080e91d4EvPT_PKS1_i=0x080d6928 _ZN9M080e91d4D1Ev=0x08077774 _ZN7CHBListI9E080e91d4E6insertEiiPKS0_=0x080e91d4 _ZN9E08154c88C1Ev=0x08151aa8 _Z10hbListCopyI9E08154c88EvPT_PKS1_i=0x08154c0c _ZN9M08154c88D1Ev=0x0807d524 _ZN7CHBListI9E08154c88E6insertEiiPKS0_=0x08154c88 _ZN9E08341600C1Ev=0x08340b1c _Z10hbListCopyI9E08341600EvPT_PKS1_i=0x08163914 _ZN9M08341600D1Ev=0x08077774 _ZN7CHBListI9E08341600E6insertEiiPKS0_=0x08341600 _ZN9E083c5888C1Ev=0x0839b20c _Z10hbListCopyI9E083c5888EvPT_PKS1_i=0x0839e800 _ZN9M083c5888D1Ev=0x08077774 _ZN7CHBListI9E083c5888E6insertEiiPKS0_=0x083c5888 _ZN9E083e0bb4C1Ev=0x083e0748 _Z10hbListCopyI9E083e0bb4EvPT_PKS1_i=0x083e0b38 _ZN9M083e0bb4D1Ev=0x08077774 _ZN7CHBListI9E083e0bb4E6insertEiiPKS0_=0x083e0bb4 _ZN9E0859087cC1Ev=0x08590264 _Z10hbListCopyI9E0859087cEvPT_PKS1_i=0x08590800 _ZN9M0859087cD1Ev=0x08077774 _ZN7CHBListI9E0859087cE6insertEiiPKS0_=0x0859087c _ZN9E08592060C1Ev=0x08591b10 _Z10hbListCopyI9E08592060EvPT_PKS1_i=0x08591fe4 _ZN9M08592060D1Ev=0x08077774 _ZN7CHBListI9E08592060E6insertEiiPKS0_=0x08592060 _ZN9E087b08acC1Ev=0x087aea00 _Z10hbListCopyI9E087b08acEvPT_PKS1_i=0x087b0660 _ZN9M087b08acD1Ev=0x08077774 _ZN7CHBListI9E087b08acE6insertEiiPKS0_=0x087b08ac _ZN9E0882d870C1Ev=0x0907bd8c _Z10hbListCopyI9E0882d870EvPT_PKS1_i=0x08732af8 _ZN9M0882d870D1Ev=0x08077774 _ZN7CHBListI9E0882d870E6insertEiiPKS0_=0x0882d870 _ZN9E0882db9cC1Ev=0x0907c05c _Z10hbListCopyI9E0882db9cEvPT_PKS1_i=0x08732c8c _ZN9M0882db9cD1Ev=0x08077774 _ZN7CHBListI9E0882db9cE6insertEiiPKS0_=0x0882db9c _ZN9E088b9844C1Ev=0x090766f4 _Z10hbListCopyI9E088b9844EvPT_PKS1_i=0x088b9638 _ZN9M088b9844D1Ev=0x08077774 _ZN7CHBListI9E088b9844E6insertEiiPKS0_=0x088b9844 _ZN9E08965000C1Ev=0x08962030 _Z10hbListCopyI9E08965000EvPT_PKS1_i=0x08963dac _ZN9M08965000D1Ev=0x08077774 _ZN7CHBListI9E08965000E6insertEiiPKS0_=0x08965000 _ZN9E0898215cC1Ev=0x0907bef4 _Z10hbListCopyI9E0898215cEvPT_PKS1_i=0x08733358 _ZN9M0898215cD1Ev=0x08077774 _ZN7CHBListI9E0898215cE6insertEiiPKS0_=0x0898215c _ZN9E08db57f8C1Ev=0x08daf47c _Z10hbListCopyI9E08db57f8EvPT_PKS1_i=0x08db577c _ZN9M08db57f8D1Ev=0x08077774 _ZN7CHBListI9E08db57f8E6insertEiiPKS0_=0x08db57f8 _ZN9E08dbe734C1Ev=0x08dbbbac _Z10hbListCopyI9E08dbe734EvPT_PKS1_i=0x08dbe6b8 _ZN9M08dbe734D1Ev=0x08077774 _ZN7CHBListI9E08dbe734E6insertEiiPKS0_=0x08dbe734 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c */

#include "CHBList.h"
struct M080d756c {
    ~M080d756c();
};
struct E080d756c {
    E080d756c();
    E080d756c &operator=(const E080d756c &e) __asm__("FUN_080d72d0");
    char m_a[4];
    M080d756c m_m;
    char m_b[3];
};
template void CHBList<E080d756c>::insert(int index, int n, const E080d756c *values);

#include "CHBList.h"
struct M080e4f4c {
    ~M080e4f4c();
};
struct E080e4f4c {
    E080e4f4c();
    E080e4f4c &operator=(const E080e4f4c &e) __asm__("FUN_080f67c4");
    char m_a[4];
    M080e4f4c m_m;
    char m_b[3];
};
template void CHBList<E080e4f4c>::insert(int index, int n, const E080e4f4c *values);

#include "CHBList.h"
struct M080e91d4 {
    ~M080e91d4();
};
struct E080e91d4 {
    E080e91d4();
    E080e91d4 &operator=(const E080e91d4 &e) __asm__("FUN_080d68f8");
    char m_a[4];
    M080e91d4 m_m;
    char m_b[3];
};
template void CHBList<E080e91d4>::insert(int index, int n, const E080e91d4 *values);

#include "CHBList.h"
struct M08154c88 {
    ~M08154c88();
};
struct E08154c88 {
    E08154c88();
    E08154c88 &operator=(const E08154c88 &e) __asm__("FUN_08154be0");
    char m_a[8];
    M08154c88 m_m;
    char m_b[23];
};
template void CHBList<E08154c88>::insert(int index, int n, const E08154c88 *values);

#include "CHBList.h"
struct M08341600 {
    ~M08341600();
};
struct E08341600 {
    E08341600();
    E08341600 &operator=(const E08341600 &e) __asm__("FUN_08340d90");
    char m_a[4];
    M08341600 m_m;
    char m_b[3];
};
template void CHBList<E08341600>::insert(int index, int n, const E08341600 *values);

#include "CHBList.h"
struct M083c5888 {
    ~M083c5888();
};
struct E083c5888 {
    E083c5888();
    E083c5888 &operator=(const E083c5888 &e) __asm__("FUN_0839e754");
    char m_a[4];
    M083c5888 m_m;
    char m_b[11];
};
template void CHBList<E083c5888>::insert(int index, int n, const E083c5888 *values);

#include "CHBList.h"
struct M083e0bb4 {
    ~M083e0bb4();
};
struct E083e0bb4 {
    E083e0bb4();
    E083e0bb4 &operator=(const E083e0bb4 &e) __asm__("FUN_083e0b04");
    char m_a[4];
    M083e0bb4 m_m;
    char m_b[11];
};
template void CHBList<E083e0bb4>::insert(int index, int n, const E083e0bb4 *values);

#include "CHBList.h"
struct M0859087c {
    ~M0859087c();
};
struct E0859087c {
    E0859087c();
    E0859087c &operator=(const E0859087c &e) __asm__("FUN_085907dc");
    char m_a[4];
    M0859087c m_m;
    char m_b[3];
};
template void CHBList<E0859087c>::insert(int index, int n, const E0859087c *values);

#include "CHBList.h"
struct M08592060 {
    ~M08592060();
};
struct E08592060 {
    E08592060();
    E08592060 &operator=(const E08592060 &e) __asm__("FUN_08591fc0");
    char m_a[4];
    M08592060 m_m;
    char m_b[3];
};
template void CHBList<E08592060>::insert(int index, int n, const E08592060 *values);

#include "CHBList.h"
struct M087b08ac {
    ~M087b08ac();
};
struct E087b08ac {
    E087b08ac();
    E087b08ac &operator=(const E087b08ac &e) __asm__("FUN_087b04bc");
    char m_a[12];
    M087b08ac m_m;
    char m_b[3];
};
template void CHBList<E087b08ac>::insert(int index, int n, const E087b08ac *values);

#include "CHBList.h"
struct M0882d870 {
    ~M0882d870();
};
struct E0882d870 {
    E0882d870();
    E0882d870 &operator=(const E0882d870 &e) __asm__("FUN_0907bdb8");
    char m_a[8];
    M0882d870 m_m;
    char m_b[7];
};
template void CHBList<E0882d870>::insert(int index, int n, const E0882d870 *values);

#include "CHBList.h"
struct M0882db9c {
    ~M0882db9c();
};
struct E0882db9c {
    E0882db9c();
    E0882db9c &operator=(const E0882db9c &e) __asm__("FUN_0907c07c");
    char m_a[8];
    M0882db9c m_m;
    char m_b[7];
};
template void CHBList<E0882db9c>::insert(int index, int n, const E0882db9c *values);

#include "CHBList.h"
struct M088b9844 {
    ~M088b9844();
};
struct E088b9844 {
    E088b9844();
    E088b9844 &operator=(const E088b9844 &e) __asm__("FUN_09076748");
    char m_a[4];
    M088b9844 m_m;
    char m_b[3];
};
template void CHBList<E088b9844>::insert(int index, int n, const E088b9844 *values);

#include "CHBList.h"
struct M08965000 {
    ~M08965000();
};
struct E08965000 {
    E08965000();
    E08965000 &operator=(const E08965000 &e) __asm__("FUN_08963d04");
    char m_a[12];
    M08965000 m_m;
    char m_b[3];
};
template void CHBList<E08965000>::insert(int index, int n, const E08965000 *values);

#include "CHBList.h"
struct M0898215c {
    ~M0898215c();
};
struct E0898215c {
    E0898215c();
    E0898215c &operator=(const E0898215c &e) __asm__("FUN_0907bf20");
    char m_a[8];
    M0898215c m_m;
    char m_b[7];
};
template void CHBList<E0898215c>::insert(int index, int n, const E0898215c *values);

#include "CHBList.h"
struct M08db57f8 {
    ~M08db57f8();
};
struct E08db57f8 {
    E08db57f8();
    E08db57f8 &operator=(const E08db57f8 &e) __asm__("FUN_08db3b60");
    char m_a[4];
    M08db57f8 m_m;
    char m_b[11];
};
template void CHBList<E08db57f8>::insert(int index, int n, const E08db57f8 *values);

#include "CHBList.h"
struct M08dbe734 {
    ~M08dbe734();
};
struct E08dbe734 {
    E08dbe734();
    E08dbe734 &operator=(const E08dbe734 &e) __asm__("FUN_08dbe694");
    char m_a[4];
    M08dbe734 m_m;
    char m_b[11];
};
template void CHBList<E08dbe734>::insert(int index, int n, const E08dbe734 *values);
