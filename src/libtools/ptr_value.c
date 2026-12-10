extern int *get_a(void *p) __asm__("FUN_00016fdc");

int ptr_value_a(void *p) __asm__("FUN_00017184");

int ptr_value_a(void *p)
{
    int *q = 0;

    if (p != 0)
        q = get_a(p);
    return q ? *q : 0;
}
