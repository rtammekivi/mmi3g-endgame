/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBMOSTFilterC1ERKtS1_=0x0808b110 */
#include "CHBMOSTFilterList.h"

CHBMOSTFilter::CHBMOSTFilter(const unsigned short &fblockKey, const unsigned short &functionId)
    : m_fblockKey(fblockKey), m_functionId(functionId)
{
}

int hbUpperBound(const CHBMOSTFilter *filters, int count, const CHBMOSTFilter &filter, const CHBMOSTFilterOrder &order)
{
    int low = 0;
    while (count > 0) {
        int half = count / 2;
        int next = half;
        if (order.compare(filters[low + half], filter) >= 0) {
            next++;
            count -= next;
            low += next;
            next = count;
        }
        count = next;
    }
    return low;
}

int hbLowerBound(const CHBMOSTFilter *filters, int count, const CHBMOSTFilter &filter, const CHBMOSTFilterOrder &order)
{
    int low = 0;
    while (count > 0) {
        int half = count / 2;
        int next = half;
        if (order.compare(filters[low + half], filter) > 0) {
            next++;
            count -= next;
            low += next;
            next = count;
        }
        count = next;
    }
    return low;
}
