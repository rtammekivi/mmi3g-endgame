/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 */
#include "CPMMEMediaRecorderDMS.h"


void CPMMEMediaRecorderDMS::getSelectionFlags(int &flags, const int &kind, const int &selected)
{
    int mask = 15;
    int index = -1;
    if (kind == 0) {
        mask &= selected;
        flags = mask;
        int all = mask;
        for (int i = 0; i < 7; i++)
            all = (all << 4) | mask;
        flags = all;
    } else {
        for (int i = 0; i < m_folders.size(); i++) {
            if (kind == selectionKind(m_folders[i].kind)) {
                index = i;
                break;
            }
        }
        int valid = index != -1 && index < 8;
        if (valid) {
            int shift = index * 4;
            flags &= ~(mask << shift);
            mask = selected;
            mask &= 15;
            flags |= mask << shift;
        }
    }
}
