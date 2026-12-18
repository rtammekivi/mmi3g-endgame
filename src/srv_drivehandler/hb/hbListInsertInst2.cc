/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _Znaj=0x080550c8 _ZdaPv=0x08055104 __movstrSI12_i4=0x08074460 _ZN9I0804d380C1Ev=0x0804cedc _ZN9I0804d380D1Ev=0x08043f44 _Z10hbListCopyI9I0804d380EvPT_PKS1_i=0x0804d304 _ZN7CHBListI9I0804d380E6insertEiiPKS0_=0x0804d380 _ZN9I0804d6a4C1Ev=0x0804cdb8 _ZN9I0804d6a4D1Ev=0x08043e14 _Z10hbListCopyI9I0804d6a4EvPT_PKS1_i=0x0804d628 _ZN7CHBListI9I0804d6a4E6insertEiiPKS0_=0x0804d6a4 _ZN9I08053dd0C1Ev=0x08053984 _ZN9I08053dd0D1Ev=0x08053962 _Z10hbListCopyI9I08053dd0EvPT_PKS1_i=0x08053d54 _ZN7CHBListI9I08053dd0E6insertEiiPKS0_=0x08053dd0 _ZN9I0805aba4C1Ev=0x0805a794 _ZN9I0805aba4D1Ev=0x0805a7c4 _Z10hbListCopyI9I0805aba4EvPT_PKS1_i=0x0805a99c _ZN7CHBListI9I0805aba4E6insertEiiPKS0_=0x0805aba4 _ZN9I0806b440C1Ev=0x0806a840 _ZN9I0806b440D1Ev=0x0806a72c _Z10hbListCopyI9I0806b440EvPT_PKS1_i=0x0806b3c4 _ZN7CHBListI9I0806b440E6insertEiiPKS0_=0x0806b440 _ZN9I0806bfd8C1Ev=0x0806a90c _ZN9I0806bfd8D1Ev=0x0806a782 _Z10hbListCopyI9I0806bfd8EvPT_PKS1_i=0x0806bf5c _ZN7CHBListI9I0806bfd8E6insertEiiPKS0_=0x0806bfd8 _ZN9I0804bad0C1ERK10CHBChanneli=0x0804ae20 _Z10hbListCopyI9I0804bad0EvPT_PKS1_i=0x0804ba54 _ZN7CHBListI9I0804bad0E6insertEiiPKS0_=0x0804bad0 */
#include "CHBList.h"

template <class T> void CHBList<T>::append(const T &value)
{
    insert(m_count, 1, &value);
}


struct I0804d380 {
    I0804d380();
    ~I0804d380();
    I0804d380 &operator=(const I0804d380 &e) __asm__("FUN_0804d2e8");
    char m_d[8];
};
template void CHBList<I0804d380>::insert(int index, int n, const I0804d380 *values);

struct I0804d6a4 {
    I0804d6a4();
    ~I0804d6a4();
    I0804d6a4 &operator=(const I0804d6a4 &e) __asm__("FUN_0804d60c");
    char m_d[8];
};
template void CHBList<I0804d6a4>::insert(int index, int n, const I0804d6a4 *values);

struct I08053dd0 {
    I08053dd0();
    ~I08053dd0();
    I08053dd0 &operator=(const I08053dd0 &e) __asm__("FUN_08053d38");
    char m_d[8];
};
template void CHBList<I08053dd0>::insert(int index, int n, const I08053dd0 *values);

struct I0805aba4 {
    I0805aba4();
    ~I0805aba4();
    I0805aba4 &operator=(const I0805aba4 &e) __asm__("FUN_0805a7f4");
    char m_d[24];
};
template void CHBList<I0805aba4>::insert(int index, int n, const I0805aba4 *values);

struct I0806b440 {
    I0806b440();
    ~I0806b440();
    I0806b440 &operator=(const I0806b440 &e) __asm__("FUN_0806b064");
    char m_d[16];
};
template void CHBList<I0806b440>::insert(int index, int n, const I0806b440 *values);

struct I0806bfd8 {
    I0806bfd8();
    ~I0806bfd8();
    I0806bfd8 &operator=(const I0806bfd8 &e) __asm__("FUN_0806bdbc");
    char m_d[8];
};
template void CHBList<I0806bfd8>::insert(int index, int n, const I0806bfd8 *values);

struct CHBChannel;
extern const CHBChannel hbInvalidChannel __asm__("d_08080504");

struct I0804bad0 {
    I0804bad0(const CHBChannel &channel = hbInvalidChannel, int id = -1);
    ~I0804bad0() {}
    I0804bad0 &operator=(const I0804bad0 &e) __asm__("FUN_0804ae44");
    char m_d[12];
};
template void CHBList<I0804bad0>::insert(int index, int n, const I0804bad0 *values);
