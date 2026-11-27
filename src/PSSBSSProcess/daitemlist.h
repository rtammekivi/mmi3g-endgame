struct DA_ListItem {
    void *cb;
    void *ctx;
    char pad08[4];
    int id;
};

int DA_List_GetCount(void *list, unsigned int *n) __asm__("FUN_08090298");
int DA_List_Get(void *list, unsigned int i, void *out) __asm__("FUN_080901ec");
int DA_List_Remove(void *list, unsigned int i) __asm__("FUN_080902cc");
int DA_List_Add(void *list, void *item, int (*free)(struct DA_ListItem **)) __asm__("FUN_08090180");
int DA_ItemList_FreeItem(struct DA_ListItem **p) __asm__("FUN_080c0bfc");
