#ifndef CH_MAP_H
#define CH_MAP_H

#pragma interface

struct ch_map_elem {
    unsigned k;
    void *i;
    ch_map_elem *succ;
};

class ch_map {
public:
    explicit ch_map(unsigned n);
    ch_map(const ch_map &D);
    virtual ~ch_map();
    ch_map &operator=(const ch_map &D) __asm__("FUN_08c7b90c");

    void clear_entries() __asm__("FUN_08c7b70c");
    void *&access(unsigned x) __asm__("FUN_08c7bbfc");
    ch_map_elem *lookup(unsigned x) __asm__("FUN_08c7bd40");
    ch_map_elem *next_item(ch_map_elem *it) const __asm__("FUN_08c7bd84");
    int size() const __asm__("FUN_08c7bdf6");

private:
    virtual void copy_entry(void *&x) const;
    virtual void clear_entry(void *&x) const;
    virtual void init_entry(void *&x);

    ch_map_elem *HASH(unsigned x) const __asm__("FUN_08c7b830");
    void insert(unsigned x, void *y) __asm__("FUN_08c7b84c");
    void init_table(unsigned T) __asm__("FUN_08c7b8a0");
    void rehash() __asm__("FUN_08c7bacc");
    void *&access(ch_map_elem *p, unsigned x) __asm__("FUN_08c7bb5c");
    void del_old_table() __asm__("FUN_08c7bc78");

    const unsigned NONNULLKEY;
    const unsigned NULLKEY;
    const unsigned min_size;
    ch_map_elem STOP;
    ch_map_elem *table;
    ch_map_elem *table_end;
    ch_map_elem *free;
    unsigned table_size;
    unsigned table_size_1;
    ch_map_elem *old_table;
    ch_map_elem *old_table_end;
    ch_map_elem *old_free;
    unsigned old_table_size;
    unsigned old_table_size_1;
    unsigned old_index;
};

#endif
