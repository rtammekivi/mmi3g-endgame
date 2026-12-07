/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct Ref;
struct Owner {
    char m_0[12];
    int m_12;
    char m_16[4];
    int m_20;
};

int use2(Ref *r) __asm__("FUN_08c6d43a");

Ref *refOf0835ba5c(int v) __asm__("FUN_084ec59c");
int use0835ba5c(Ref *r) __asm__("FUN_084e70f4");
void chain0835ba5c(Owner *self) __asm__("FUN_0835ba5c");

void chain0835ba5c(Owner *self)
{
    use0835ba5c(refOf0835ba5c(self->m_20));
    use2(refOf0835ba5c(self->m_20));
}

Ref *refOf0835f284(int v) __asm__("FUN_084ec36c");
int use0835f284(Ref *r) __asm__("FUN_084e308c");
void chain0835f284(Owner *self) __asm__("FUN_0835f284");

void chain0835f284(Owner *self)
{
    use0835f284(refOf0835f284(self->m_12));
    use2(refOf0835f284(self->m_12));
}

Ref *refOf0835f2c0(int v) __asm__("FUN_084ec380");
int use0835f2c0(Ref *r) __asm__("FUN_084e35a4");
void chain0835f2c0(Owner *self) __asm__("FUN_0835f2c0");

void chain0835f2c0(Owner *self)
{
    use0835f2c0(refOf0835f2c0(self->m_12));
    use2(refOf0835f2c0(self->m_12));
}
