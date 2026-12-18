/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct E080442a4 {
    int a;
    int b;
    E080442a4 *next;
};

struct Q080442a4 {
    int count;
    E080442a4 *head;
    E080442a4 *volatile tail;
};

void push080442a4(Q080442a4 *q, E080442a4 *e) __asm__("FUN_080442a4");

void push080442a4(Q080442a4 *q, E080442a4 *e)
{
    if (e) {
        if (q->count == 0)
            q->head = e;
        else
            q->tail->next = e;
        q->tail = e;
        q->count++;
        q->tail->next = (E080442a4 *)-1;
    }
}

struct E08049fd4 {
    int m[7];
    E08049fd4 *next;
};

struct Q08049fd4 {
    int count;
    E08049fd4 *head;
    E08049fd4 *volatile tail;
};

void push08049fd4(Q08049fd4 *q, E08049fd4 *e) __asm__("FUN_08049fd4");

void push08049fd4(Q08049fd4 *q, E08049fd4 *e)
{
    if (e) {
        if (q->count == 0)
            q->head = e;
        else
            q->tail->next = e;
        q->tail = e;
        q->count++;
        q->tail->next = (E08049fd4 *)-1;
    }
}
