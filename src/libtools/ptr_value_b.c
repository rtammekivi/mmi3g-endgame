extern int *get_b(void *p) __asm__("FUN_000170a4");

int ptr_value_b(void *p) __asm__("FUN_00017588");

int ptr_value_b(void *p)
{
    int *q = 0;

    if (p != 0)
        q = get_b(p);
    return q ? *q : 0;
}
