/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListIyE6appendERKy=0x083fb8d8 _ZN7CHBListIyEC1Ei=0x087dbd48 _ZN7CHBListIyE6removeEii=0x087dbde0 _ZN21CPMMEDefaultSourceIdsC1Ev=0x087dbd94 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

class CPMMEDefaultSourceIds {
public:
    CPMMEDefaultSourceIds();

private:
    CHBList<unsigned long long> m_ids;
};

template <> void CHBList<unsigned long long>::remove(int first, int last)
{
    if (!hbListCheckRemove(this, first, last, 779))
        return;
    for (int j = first, i = last + 1; i < m_count; ++i, ++j)
        this->m_data[j] = this->m_data[i];
    m_count += first - last - 1;
}

template <> void CHBList<unsigned long long>::append(const unsigned long long &value);

template CHBList<unsigned long long>::CHBList(int capacity);

CPMMEDefaultSourceIds::CPMMEDefaultSourceIds() : m_ids(2)
{
    m_ids.append(1);
    m_ids.append(2);
}
