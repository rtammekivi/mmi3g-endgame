/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

extern char vt0835aa40[] __asm__("d_09492b5c");
void fbase0835aa40(char *self) __asm__("FUN_08365184");
void dtor0835aa40(char *self) __asm__("FUN_0835aa40");

void dtor0835aa40(char *self)
{
    *(int *)self = (int)vt0835aa40;
    *(int *)(self + 20) = 0;
    fbase0835aa40(self);
}

extern char vt0835ed20[] __asm__("d_09493670");
void fbase0835ed20(char *self) __asm__("FUN_08365394");
void dtor0835ed20(char *self) __asm__("FUN_0835ed20");

void dtor0835ed20(char *self)
{
    *(int *)self = (int)vt0835ed20;
    *(int *)(self + 12) = 0;
    fbase0835ed20(self);
}

extern char vt083601b8[] __asm__("d_094938d0");
void fbase083601b8(char *self) __asm__("FUN_08365330");
void dtor083601b8(char *self) __asm__("FUN_083601b8");

void dtor083601b8(char *self)
{
    *(int *)self = (int)vt083601b8;
    *(int *)(self + 16) = 0;
    fbase083601b8(self);
}

extern char vt08361cc0[] __asm__("d_09493a30");
void fbase08361cc0(char *self) __asm__("FUN_083651f8");
void dtor08361cc0(char *self) __asm__("FUN_08361cc0");

void dtor08361cc0(char *self)
{
    *(int *)self = (int)vt08361cc0;
    *(int *)(self + 16) = 0;
    fbase08361cc0(self);
}

extern char vt086f9350[] __asm__("d_095d3060");
void fbase086f9350(char *self) __asm__("FUN_086f5ef8");
void dtor086f9350(char *self) __asm__("FUN_086f9350");

void dtor086f9350(char *self)
{
    *(int *)self = (int)vt086f9350;
    *(int *)(self + 4) = 0;
    fbase086f9350(self);
}
