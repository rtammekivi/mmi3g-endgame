/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 _ZN14CHBSqlJobEventC2ERKS_=0x083180ec _ZTV14CHBSqlJobEvent=0x09488798 */
#pragma interface

#include "CHBSqlJob.h"

CHBSqlJobEvent::CHBSqlJobEvent(const CHBSqlJobEvent &event)
    : m_client(event.m_client), m_id(event.m_id), m_result(event.m_result), m_message(event.m_message)
{
}
