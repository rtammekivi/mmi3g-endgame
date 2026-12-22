#ifndef CH_HASH_H
#define CH_HASH_H

#pragma interface

struct ch_hash_elem {
    ch_hash_elem();
    ch_hash_elem(void *key, void *inf, ch_hash_elem *next);

    void *k;
    void *i;
    ch_hash_elem *succ;
};

class ch_hash {
public:
    explicit ch_hash(int T);

    ch_hash_elem *insert(void *x, void *y) __asm__("FUN_08c7c1bc");
    ch_hash_elem *lookup(void *x) __asm__("FUN_08c7c230");
    void del_item(ch_hash_elem *p) __asm__("FUN_08c7c2b8");
    ch_hash_elem *next_item(ch_hash_elem *p) __asm__("FUN_08c7c3a0");
    ch_hash_elem *first_item() __asm__("FUN_08c7c3fc");

private:
    enum { INT_TYPE_ID = 3 };

    virtual int hash_fct(void *x) const;
    virtual int key_type_id() const;
    virtual int equals(void *x, void *y) const;
    virtual void clear_key(void *&x) const;
    virtual void clear_inf(void *&x) const;
    virtual void copy_key(void *&x) const;
    virtual void copy_inf(void *&x) const;

public:
    virtual ~ch_hash();

private:
    ch_hash_elem *insert(ch_hash_elem *p, void *x, void *y) __asm__("FUN_08c7be5c");
    ch_hash_elem *HASH(void *x) const __asm__("FUN_08c7bf94");
    void init_table(unsigned T) __asm__("FUN_08c7bebc");
    void clear_table() __asm__("FUN_08c7bfbc");
    void rehash(unsigned T) __asm__("FUN_08c7c0e8");

    ch_hash_elem STOP;
    ch_hash_elem *table;
    ch_hash_elem *iterator;
    unsigned table_size;
    unsigned table_size_1;
    unsigned low_table;
    unsigned high_table;
    unsigned count;
};

#endif
