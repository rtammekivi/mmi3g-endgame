/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN12ch_hash_elemC1Ev=0x08c7be44 _ZN12ch_hash_elemC1EPvS0_PS_=0x08c7be30 _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c */
#include "ch_hash.h"

ch_hash_elem *ch_hash::insert(ch_hash_elem *p, void *x, void *y)
{
    if (p) {
        if (!p->succ) {
            p->k = x;
            p->i = y;
            p->succ = &STOP;
        } else {
            ch_hash_elem *q = new ch_hash_elem(x, y, p->succ);
            p->succ = q;
            p = q;
        }
    }
    return p;
}

void ch_hash::init_table(const unsigned T)
{
    table_size = T;
    table_size_1 = T - 1;
    low_table = T > 1024 ? T >> 1 : 0;
    unsigned high = T;
    high_table = high << 1;
    table = new ch_hash_elem[table_size];
    ch_hash_elem *stop = table + table_size;
    for (ch_hash_elem *p = table; p < stop; ++p)
        p->succ = 0;
    count = 0;
}

void ch_hash::clear_table()
{
    if (table) {
        for (unsigned i = 0; i < table_size; ++i) {
            ch_hash_elem *p = table + i;
            if (p->succ) {
                do {
                    clear_key(p->k);
                    clear_inf(p->i);
                    ch_hash_elem *q = p;
                    p = p->succ;
                    if (q != table + i)
                        delete q;
                } while (p != &STOP);
            }
        }
        delete[] table;
        table = 0;
    }
}

void ch_hash::rehash(unsigned T)
{
    ch_hash_elem *old_table = table;
    if (old_table) {
        unsigned old_table_size = table_size;
        unsigned old_count = count;
        init_table(T);
        count = old_count;
        ch_hash_elem *stop = old_table + old_table_size;
        for (ch_hash_elem *p = old_table; p < stop; ++p) {
            ch_hash_elem *next = p->succ;
            if (next) {
                ch_hash_elem *q = p;
                do {
                    ch_hash_elem *r = HASH(q->k);
                    if (!r->succ) {
                        r->k = q->k;
                        r->i = q->i;
                        r->succ = &STOP;
                    } else {
                        r->succ = new ch_hash_elem(q->k, q->i, r->succ);
                    }
                    if (q != p)
                        delete[] q;
                    q = next;
                    next = next->succ;
                } while (q != &STOP);
            }
        }
        delete[] old_table;
        old_table = 0;
    }
}

ch_hash_elem *ch_hash::insert(void *x, void *y)
{
    ch_hash_elem *p = HASH(x);
    if (++count == high_table) {
        rehash(high_table);
        p = HASH(x);
    }
    copy_key(x);
    copy_inf(y);
    return insert(p, x, y);
}

ch_hash_elem *ch_hash::lookup(void *x)
{
    ch_hash_elem *p = HASH(x);
    if (!p->succ)
        return 0;
    STOP.k = x;
    if (key_type_id() == INT_TYPE_ID) {
        while (p->k != x) {
            p = p->succ;
            if (p == &STOP)
                return 0;
        }
    } else {
        while (!equals(p->k, x)) {
            p = p->succ;
            if (p == &STOP)
                return 0;
        }
    }
    return p == &STOP ? 0 : p;
}

void ch_hash::del_item(ch_hash_elem *p)
{
    if (!p)
        return;
    ch_hash_elem *q = HASH(p->k);
    if (!q)
        return;
    clear_key(p->k);
    clear_inf(p->i);
    if (q == p) {
        ch_hash_elem *next = p->succ;
        if (next == &STOP) {
            p->succ = 0;
        } else {
            p->k = next->k;
            p->i = next->i;
            p->succ = next->succ;
            delete next;
        }
    } else {
        while (q->succ != p)
            q = q->succ;
        q->succ = p->succ;
        delete p;
    }
    --count;
    if (count == low_table && count)
        rehash(low_table);
}

ch_hash_elem *ch_hash::next_item(ch_hash_elem *p)
{
    if (!p || !table)
        return 0;
    ch_hash_elem *q = p->succ;
    if (q && q != &STOP)
        return q;
    ch_hash_elem *stop = table + table_size;
    while (iterator < stop) {
        ++iterator;
        if (iterator == stop)
            return 0;
        if (iterator->succ)
            return iterator;
    }
    return 0;
}

ch_hash_elem *ch_hash::first_item()
{
    ch_hash_elem *p = 0;
    if (table) {
        iterator = table;
        p = table->succ ? table : next_item(table);
    }
    return p;
}
