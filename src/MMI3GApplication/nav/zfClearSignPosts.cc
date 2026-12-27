/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */

struct CSignPosts {
    int m_state;
    int m_4;
    int m_8;
    char m_c[112];
    int m_group;
    int m_order;
    int m_way;
    int m_88;
    char m_texts[4];
};

void initPool(char *texts) __asm__("FUN_082c3aec");
void clearSignPosts(CSignPosts *self) __asm__("FUN_082c3b04");

void clearSignPosts(CSignPosts *self)
{
    self->m_88 = 0;
    self->m_4 = 0;
    self->m_group = -1;
    self->m_order = -1;
    self->m_state = 0;
    self->m_8 = 0;
    initPool(self->m_texts);
    self->m_way = 0;
}
