/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct CHddPair {
    int m_0;
    int m_4;
    int m_8;
};

struct CHddResult {
    char m_0[56];
    int m_state;
    int m_value;
};

void setPair(CHddPair *self, const int *a, int b) __asm__("FUN_08533930");
int pairIndex(CHddPair *self) __asm__("FUN_0853d258");
void takeResult(char *self, int *out) __asm__("FUN_08532df8");

void setPair(CHddPair *self, const int *a, int b)
{
    self->m_0 = *a;
    self->m_4 = b;
}

int pairIndex(CHddPair *self)
{
    if (self->m_4 < 0 || self->m_8 < 0)
        return -1;
    return self->m_8;
}

void takeResult(char *self, int *out)
{
    CHddResult *r = (CHddResult *)(self + 64);
    int state = r->m_state;
    r->m_state = 0;
    if (state == 1)
        *out = r->m_value;
}
