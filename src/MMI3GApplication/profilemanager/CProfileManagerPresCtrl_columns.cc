/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: .text.FUN_08894158=0x08894158 _ZGVZ10columnTextP13CHBDmsSqlViewRK9CHBStringE6result=0x09cffe14 _ZN10CHBVariantD1Ev=0x08305d40 _ZN12CHBSqlColumnC1Ev=0x08f5b138 _ZN9CHBSqlRowC1Ev=0x08f5b518 _ZN9CHBSqlRowD1Ev=0x08f5b550 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZZ10columnTextP13CHBDmsSqlViewRK9CHBStringE6result=0x09cffe30 __tcf_0=0x08894158 atexit=0x0804bfac */
#include "CProfileManagerPresCtrl.h"

extern const char s_0968a480[];

extern const char s_0968a49c[];

unsigned columnNumber(CHBDmsSqlView *view, const CHBString &name)
{
    CHBSqlRow row;
    CHBSqlColumn column;
    unsigned result = 0;
    if (view->status() == 1) {
        const CHBSqlColumns *columns = view->columns();
        if (columns == 0) {
            assertionFailed(2577, s_0968a480);
            return 0;
        }
        unsigned count = columns->count();
        view->fetchRow(0, &row);
        for (unsigned i = 0; i < count; i++) {
            if (CHBSqlRowIndex(0) != columns->column(i, &column)) {
                assertionFailed(2589, s_0968a480);
                return result;
            }
            if (column.name() == name)
                result = row.value(i).toUInt();
        }
    }
    return result;
}

const CHBString &columnText(CHBDmsSqlView *view, const CHBString &name)
{
    CHBSqlRow row;
    CHBSqlColumn column;
    static CHBString result(s_0968a49c);
    if (view->status() == 1) {
        const CHBSqlColumns *columns = view->columns();
        if (columns == 0) {
            assertionFailed(2619, s_0968a480);
            return result;
        }
        unsigned count = columns->count();
        view->fetchRow(0, &row);
        for (unsigned i = 0; i < count; i++) {
            if (CHBSqlRowIndex(0) != columns->column(i, &column)) {
                assertionFailed(2631, s_0968a480);
                return result;
            }
            if (column.name() == name)
                result = row.value(i).toPlainString();
        }
    }
    return result;
}
