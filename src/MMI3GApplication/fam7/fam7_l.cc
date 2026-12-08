/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file08416f5c[] __asm__("s_0950bb94");

void f08416f5c(int *self) __asm__("FUN_08416f5c");
void f08416f5c(int *self)
{
    int *o = (int *)self[2];
    if (!o || !self[3])
        hbAssertFailed(189, file08416f5c);
    else {
        (*(void (**)(int *, int))(*o + 8))(o, 4);
        int *p = (int *)self[3];
        (*(void (**)(int *))(*p + 68))(p);
    }
}

void f08416fac(int *self) __asm__("FUN_08416fac");
void f08416fac(int *self)
{
    int *o = (int *)self[2];
    if (!o || !self[3])
        hbAssertFailed(198, file08416f5c);
    else {
        (*(void (**)(int *, int))(*o + 8))(o, 4);
        int *p = (int *)self[3];
        (*(void (**)(int *))(*p + 72))(p);
    }
}

void f08416ffc(int *self) __asm__("FUN_08416ffc");
void f08416ffc(int *self)
{
    int *o = (int *)self[2];
    if (!o || !self[3])
        hbAssertFailed(207, file08416f5c);
    else {
        (*(void (**)(int *, int))(*o + 8))(o, 5);
        int *p = (int *)self[3];
        (*(void (**)(int *))(*p + 76))(p);
    }
}
