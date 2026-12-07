/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct Inner {
    int m_[64];
};

int check09140228(char *p) __asm__("FUN_0913fa94");
int set09140228(char *p, const void *a) __asm__("FUN_0913f9b8");
void notify09140228(char *self, unsigned mask) __asm__("FUN_0914002c");
void f09140228(char *self, const void *a) __asm__("FUN_09140228");

void f09140228(char *self, const void *a)
{
    int *state = (int *)(self + 124);
    if (state[7] == 2 && check09140228(self + 112))
        return;
    set09140228(self + 112, a);
    notify09140228(self, 0xc0000001);
}

int check09171b30(char *p) __asm__("FUN_09171068");
int set09171b30(char *p, const void *a) __asm__("FUN_09170fb0");
void notify09171b30(char *self, unsigned mask) __asm__("FUN_0917173c");
void f09171b30(char *self, const void *a) __asm__("FUN_09171b30");

void f09171b30(char *self, const void *a)
{
    int *state = (int *)(self + 124);
    if (state[13] == 2 && check09171b30(self + 112))
        return;
    set09171b30(self + 112, a);
    notify09171b30(self, 0xc0000001);
}

int check0917df30(char *p) __asm__("FUN_09061dbc");
int set0917df30(char *p, const void *a) __asm__("FUN_081153c4");
void notify0917df30(char *self, unsigned mask) __asm__("FUN_0917ddf0");
void f0917df30(char *self, const void *a) __asm__("FUN_0917df30");

void f0917df30(char *self, const void *a)
{
    int *state = (int *)(self + 124);
    if (state[4] == 2 && check0917df30(self + 108))
        return;
    set0917df30(self + 108, a);
    notify0917df30(self, 0xc0000000);
}

int check09181014(char *p) __asm__("FUN_088cb49c");
int set09181014(char *p, const void *a) __asm__("FUN_08444368");
void notify09181014(char *self, unsigned mask) __asm__("FUN_09180f90");
void f09181014(char *self, const void *a) __asm__("FUN_09181014");

void f09181014(char *self, const void *a)
{
    int *state = (int *)(self + 64);
    if (state[15] == 2 && check09181014(self + 108))
        return;
    set09181014(self + 108, a);
    notify09181014(self, 0xc0000000);
}

int check09194bc8(char *p) __asm__("FUN_091945ba");
int set09194bc8(char *p, const void *a) __asm__("FUN_09194580");
void notify09194bc8(char *self, unsigned mask) __asm__("FUN_09194aa0");
void f09194bc8(char *self, const void *a) __asm__("FUN_09194bc8");

void f09194bc8(char *self, const void *a)
{
    int *state = (int *)(self + 124);
    if (state[1] == 2 && check09194bc8(self + 116))
        return;
    set09194bc8(self + 116, a);
    notify09194bc8(self, 0xc0000002);
}

int check091afe20(char *p) __asm__("FUN_081d7d04");
int set091afe20(char *p, const void *a) __asm__("FUN_080b1208");
void notify091afe20(char *self, unsigned mask) __asm__("FUN_091afd50");
void f091afe20(char *self, const void *a) __asm__("FUN_091afe20");

void f091afe20(char *self, const void *a)
{
    int *state = (int *)(self + 124);
    if (state[2] == 2 && check091afe20(self + 112))
        return;
    set091afe20(self + 112, a);
    notify091afe20(self, 0xc0000001);
}

int check091bd61c(char *p) __asm__("FUN_0806d7e8");
int set091bd61c(char *p, const void *a) __asm__("FUN_080641d0");
void notify091bd61c(char *self, unsigned mask) __asm__("FUN_091bd4b8");
void f091bd61c(char *self, const void *a) __asm__("FUN_091bd61c");

void f091bd61c(char *self, const void *a)
{
    int *state = (int *)(self + 124);
    if (state[2] == 2 && check091bd61c(self + 116))
        return;
    set091bd61c(self + 116, a);
    notify091bd61c(self, 0xc0000003);
}

int check0870fd10(char *p) __asm__("FUN_085ccaf4");
int set0870fd10(char *p, const void *a) __asm__("FUN_0856bac4");
void notify0870fd10(char *self, unsigned mask) __asm__("FUN_0870ea00");
void f0870fd10(char *self, const void *a) __asm__("FUN_0870fd10");

void f0870fd10(char *self, const void *a)
{
    int *state = (int *)(self + 0);
    if (state[469] == 2 && check0870fd10(self + 1616))
        return;
    set0870fd10(self + 1616, a);
    notify0870fd10(self, 0xc000003a);
}

int check0870fd70(char *p) __asm__("FUN_0806d7e8");
int set0870fd70(char *p, const void *a) __asm__("FUN_080641d0");
void notify0870fd70(char *self, unsigned mask) __asm__("FUN_0870ea00");
void f0870fd70(char *self, const void *a) __asm__("FUN_0870fd70");

void f0870fd70(char *self, const void *a)
{
    int *state = (int *)(self + 0);
    if (state[468] == 2 && check0870fd70(self + 1612))
        return;
    set0870fd70(self + 1612, a);
    notify0870fd70(self, 0xc0000039);
}

int check0870fe34(char *p) __asm__("FUN_0870cfb0");
int set0870fe34(char *p, const void *a) __asm__("FUN_0870d9b8");
void notify0870fe34(char *self, unsigned mask) __asm__("FUN_0870ea00");
void f0870fe34(char *self, const void *a) __asm__("FUN_0870fe34");

void f0870fe34(char *self, const void *a)
{
    int *state = (int *)(self + 0);
    if (state[466] == 2 && check0870fe34(self + 1540))
        return;
    set0870fe34(self + 1540, a);
    notify0870fe34(self, 0xc0000037);
}

int check0870fed0(char *p) __asm__("FUN_0806d7e8");
int set0870fed0(char *p, const void *a) __asm__("FUN_080641d0");
void notify0870fed0(char *self, unsigned mask) __asm__("FUN_0870ea00");
void f0870fed0(char *self, const void *a) __asm__("FUN_0870fed0");

void f0870fed0(char *self, const void *a)
{
    int *state = (int *)(self + 0);
    if (state[464] == 2 && check0870fed0(self + 1532))
        return;
    set0870fed0(self + 1532, a);
    notify0870fed0(self, 0xc0000035);
}

int check0870ff30(char *p) __asm__("FUN_081d7d04");
int set0870ff30(char *p, const void *a) __asm__("FUN_080b1208");
void notify0870ff30(char *self, unsigned mask) __asm__("FUN_0870ea00");
void f0870ff30(char *self, const void *a) __asm__("FUN_0870ff30");

void f0870ff30(char *self, const void *a)
{
    int *state = (int *)(self + 0);
    if (state[463] == 2 && check0870ff30(self + 1516))
        return;
    set0870ff30(self + 1516, a);
    notify0870ff30(self, 0xc0000034);
}

int check0870ff90(char *p) __asm__("FUN_081d7d04");
int set0870ff90(char *p, const void *a) __asm__("FUN_080b1208");
void notify0870ff90(char *self, unsigned mask) __asm__("FUN_0870ea00");
void f0870ff90(char *self, const void *a) __asm__("FUN_0870ff90");

void f0870ff90(char *self, const void *a)
{
    int *state = (int *)(self + 0);
    if (state[462] == 2 && check0870ff90(self + 1500))
        return;
    set0870ff90(self + 1500, a);
    notify0870ff90(self, 0xc0000033);
}
