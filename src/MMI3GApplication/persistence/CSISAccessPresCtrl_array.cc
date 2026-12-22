/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CSISItemC1ERK9CSISValue=0x08f52770 _ZN8CSISItemD1Ev=0x08f51b00 _ZN20CPersistenceIntArrayC1Ev=0x08099b5c _ZN20CPersistenceIntArrayD1Ev=0x080728e0 */
#include "CSISAccessPresCtrl.h"

void CSISAccessPresCtrl::responseArray(const CSISStatus &status)
{
    bool failed = false;
    CSISItem array(status.value());
    CPersistenceIntArray values;
    for (unsigned i = 0; i < array.size(); i++) {
        CSISItem item(array.at(i));
        switch (item.type()) {
        case 1:
            values.append(item.boolValue());
            break;
        case 2:
            values.append(item.byteValue());
            break;
        case 3:
            values.append(item.charValue());
            break;
        case 4:
            values.append(item.shortValue());
            break;
        case 5:
            values.append(item.wordValue());
            break;
        case 6:
            values.append(item.longValue());
            break;
        case 7:
            values.append(item.dwordValue());
            break;
        default:
            failed = true;
            break;
        }
    }
    if (!failed)
        m_stub->responseReadArray(7, status.id(), values, 0);
    else
        m_stub->responseReadArray(7, status.id(), values, 2);
}
