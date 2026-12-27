/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-cse-skip-blocks -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: memcpy=0x08049910 */
#include "CLwtLitAccess.h"
#include "CLwtNameList.h"

extern "C" {
void *memcpy(void *target, const void *source, unsigned size);
}

void CLwtNameList::searchAll(CISLitColumns *columns, unsigned amount)
{
    CISLitSearchPool *pool = getLwtLitAccess()->getPool();
    if (!getLwtLitAccess()->search(columns, 1))
        return;
    if (amount > PageSize)
        amount = PageSize;
    if (m_isBackward) {
        memcpy(&m_columns, columns, sizeof m_columns);
        int last = pool->openTexts(&m_columns, amount - 1);
        if (last < 0)
            return;
        amount = last + 1;
    }
    if (!amount)
        return;
    int isMore = 0;
    unsigned found = getLwtLitAccess()->find(0, amount, 0, 0, m_results, &isMore, m_query, 0);
    if ((int)found <= 0)
        return;
    m_amount = found;
    if (found == amount + 1) {
        m_amount = amount;
        m_hasNext = 1;
    } else {
        m_hasNext = 0;
    }
    if (m_isBackward) {
        m_isReverse = 1;
        m_position = m_amount;
    }
    m_hasPrevious = isMore ^ 1;
}
