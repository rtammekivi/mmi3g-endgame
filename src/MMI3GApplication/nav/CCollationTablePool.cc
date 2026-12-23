/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: atexit=0x0804bfac _ZN16CCollationTablesC1Ev=0x08e807b4 _ZN16CCollationTablesD1Ev=0x08e807cc __tcf_0=0x08e80518 _ZGVZN19CCollationTablePool9getTablesEvE6tables=0x09d117ec _ZZN19CCollationTablePool9getTablesEvE6tables=0x09d117f4 */
#pragma interface
#include "CCollationTables.h"

CCollationTables *CCollationTablePool::getTables()
{
    static CCollationTables tables[SlotAmount];
    return tables;
}
