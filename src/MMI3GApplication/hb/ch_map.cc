/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN6ch_mapC1Ej=0x08c7ba44 _ZN6ch_mapC1ERKS_=0x08c7b99c _ZTV6ch_map=0x09808088 memset=0x0804b7cc _ZdaPv=0x0807e79c */
#include "ch_map.h"

ch_map &ch_map::operator=(const ch_map &D)
{
    if (this != &D) {
        clear_entries();
        delete[] table;
        init_table(D.table_size);
        for (ch_map_elem *p = D.table + 1; p < D.free; ++p) {
            if (p->k != NULLKEY || p >= D.table + D.table_size) {
                insert(p->k, p->i);
                copy_entry(p->i);
            }
        }
    }
    return *this;
}

ch_map::ch_map(const ch_map &D)
    : NONNULLKEY(1), NULLKEY(0), min_size(128), STOP(), table(0), table_end(0), free(0), table_size(0), table_size_1(0), old_table(0), old_table_end(0), old_free(0), old_table_size(0), old_table_size_1(0), old_index(0)
{
    init_table(D.table_size);
    for (ch_map_elem *p = D.table + 1; p < D.free; ++p) {
        if (p->k != NULLKEY || p >= D.table + D.table_size) {
            insert(p->k, p->i);
            D.copy_entry(p->i);
        }
    }
}

ch_map::ch_map(unsigned n)
    : NONNULLKEY(1), NULLKEY(0), min_size(128), STOP(), table(0), table_end(0), free(0), table_size(0), table_size_1(0), old_table(0), old_table_end(0), old_free(0), old_table_size(0), old_table_size_1(0), old_index(0)
{
    if (n < min_size) {
        init_table(min_size);
    } else {
        unsigned T = 1;
        while (T < n)
            T <<= 1;
        init_table(T);
    }
}

void ch_map::insert(unsigned x, void *y)
{
    ch_map_elem *q = HASH(x);
    if (!q)
        return;
    if (q->k == NULLKEY) {
        q->k = x;
        q->i = y;
    } else {
        free->k = x;
        free->i = y;
        free->succ = q->succ;
        q->succ = free++;
    }
}

void ch_map::rehash()
{
    old_table = table;
    old_table_end = table_end;
    old_table_size = table_size;
    old_table_size_1 = table_size_1;
    old_free = free;
    ch_map_elem *old_table_mid = table + table_size;
    init_table(2 * table_size);
    ch_map_elem *p;
    for (p = old_table + 1; p < old_table_mid; ++p) {
        unsigned x = p->k;
        if (x != NULLKEY) {
            ch_map_elem *q = HASH(x);
            q->k = x;
            q->i = p->i;
        }
    }
    while (p < old_table_end) {
        insert(p->k, p->i);
        ++p;
    }
}

void *&ch_map::access(ch_map_elem *p, unsigned x)
{
    STOP.k = x;
    ch_map_elem *q = p->succ;
    while (q->k != x)
        q = q->succ;
    if (q != &STOP) {
        old_index = x;
        return q->i;
    }
    if (free == table_end) {
        rehash();
        p = HASH(x);
    }
    if (p->k == NULLKEY) {
        p->k = x;
        init_entry(p->i);
        return p->i;
    }
    q = free++;
    q->k = x;
    init_entry(q->i);
    q->succ = p->succ;
    p->succ = q;
    return q->i;
}

void *&ch_map::access(unsigned x)
{
    ch_map_elem *p = HASH(x);
    if (old_table)
        del_old_table();
    if (p->k == x) {
        old_index = x;
        return p->i;
    }
    if (p->k == NULLKEY) {
        p->k = x;
        init_entry(p->i);
        old_index = x;
        return p->i;
    }
    return access(p, x);
}

void ch_map::del_old_table()
{
    ch_map_elem *s_table = table;
    ch_map_elem *s_table_end = table_end;
    ch_map_elem *s_free = free;
    unsigned s_table_size = table_size;
    unsigned s_table_size_1 = table_size_1;
    table = old_table;
    table_end = old_table_end;
    table_size = old_table_size;
    table_size_1 = old_table_size_1;
    free = old_free;
    old_table = 0;
    void *p = access(old_index);
    delete[] table;
    table = s_table;
    table_end = s_table_end;
    table_size = s_table_size;
    table_size_1 = s_table_size_1;
    free = s_free;
    access(old_index) = p;
}

ch_map_elem *ch_map::lookup(unsigned x)
{
    ch_map_elem *p = HASH(x);
    if (p) {
        STOP.k = x;
        while (p->k != x) {
            p = p->succ;
            if (p == &STOP)
                return 0;
        }
    }
    return p;
}

ch_map_elem *ch_map::next_item(ch_map_elem *it) const
{
    if (!it)
        return 0;
    do {
        ++it;
    } while (it < table + table_size && it->k == NULLKEY);
    return it < free ? it : 0;
}

int ch_map::size() const
{
    int n = 0;
    for (ch_map_elem *p = table + 1; p < free; ++p) {
        if (p->k != NULLKEY || p >= table + table_size)
            ++n;
    }
    return n;
}
