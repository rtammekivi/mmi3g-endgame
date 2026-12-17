/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _Znaj=0x080550c8 _ZdaPv=0x08055104 __movstrSI12_i4=0x08074460 _Z10hbListCopyI9I08046f00EvPT_PKS1_i=0x08046bac _ZN7CHBListI9I08046f00E6insertEiiPKS0_=0x08046f00 _Z10hbListCopyI9I08049650EvPT_PKS1_i=0x080490b8 _ZN7CHBListI9I08049650E6insertEiiPKS0_=0x08049650 _Z10hbListCopyI9I0804b938EvPT_PKS1_i=0x0804adac _ZN7CHBListI9I0804b938E6insertEiiPKS0_=0x0804b938 _Z10hbListCopyI9I08052960EvPT_PKS1_i=0x080527b4 _ZN7CHBListI9I08052960E6insertEiiPKS0_=0x08052960 _Z10hbListCopyI9I080580b8EvPT_PKS1_i=0x08057bb8 _ZN7CHBListI9I080580b8E6insertEiiPKS0_=0x080580b8 */
#include "CHBList.h"


struct I08046f00 { short m[1]; };
template void CHBList<I08046f00>::insert(int index, int n, const I08046f00 *values);

struct I08049650 { int m[1]; };
template void CHBList<I08049650>::insert(int index, int n, const I08049650 *values);

struct I0804b938 { int m[1]; };
template void CHBList<I0804b938>::insert(int index, int n, const I0804b938 *values);

struct I08052960 { int m[3]; };
template void CHBList<I08052960>::insert(int index, int n, const I08052960 *values);

struct I080580b8 { int m[7]; };
template void CHBList<I080580b8>::insert(int index, int n, const I080580b8 *values);
