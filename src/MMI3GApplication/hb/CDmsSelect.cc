/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN14CDmsStringListC1ERKS_=0x0806c508 _ZN9CDmsWhereC1ERKS_=0x08328cd8 _ZN9CDmsOrderC1ERKS_=0x08113928 _ZN10CDmsSelectC1ERKS_=0x083184b4 */
#include "CHBString.h"

struct CDmsStringList {
    CDmsStringList(const CDmsStringList &list);
    CDmsStringList &operator=(const CDmsStringList &list) __asm__("FUN_080b1208");
    int m_0[4];
};

struct CDmsWhere {
    CDmsWhere(const CDmsWhere &where);
    CDmsWhere &operator=(const CDmsWhere &where) __asm__("FUN_0832900c");
    int m_0[2];
};

struct CDmsOrder {
    CDmsOrder(const CDmsOrder &order);
    CDmsOrder &operator=(const CDmsOrder &order) __asm__("FUN_081153c4");
    int m_0[4];
};

class CDmsSelect {
public:
    CDmsSelect(const CDmsSelect &select);
    CDmsSelect &operator=(const CDmsSelect &select) __asm__("FUN_083185d0");

private:
    unsigned m_flags;
    CHBString m_query;
    CDmsStringList m_columns;
    CDmsWhere m_where;
    CDmsOrder m_order;
    int m_count;
};

CDmsSelect::CDmsSelect(const CDmsSelect &select)
    : m_flags(select.m_flags), m_query(select.m_query), m_columns(select.m_columns), m_where(select.m_where),
      m_order(select.m_order), m_count(select.m_count)
{
}

CDmsSelect &CDmsSelect::operator=(const CDmsSelect &select)
{
    if (this != &select) {
        m_flags = select.m_flags;
        m_query = select.m_query;
        m_columns = select.m_columns;
        m_where = select.m_where;
        m_order = select.m_order;
        m_count = select.m_count;
    }
    return *this;
}
