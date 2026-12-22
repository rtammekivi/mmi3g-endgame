/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc */
extern "C" void *memset(void *to, int value, unsigned int size);
struct SSignMessage {
    int m_number;
    int m_id;
    int m_count;
    signed char m_signs[33][8];
};
struct CRGLaneSigns {
    int m_0;
    char m_lanes[200];
    int m_way;
    int m_from;
    int m_to;
    char m_wayKind[4];
    char m_signs[800];
    int m_number;
    short m_id;
};

unsigned int signCount(const void *signs) __asm__("FUN_082d181c");
int *signAt(void *signs, unsigned int index) __asm__("FUN_082ed2c0");
char flagBits(const void *flags) __asm__("FUN_082d180c");
unsigned int arrowCount(const void *arrows) __asm__("FUN_082d1844");
const char *arrowAt(void *arrows, unsigned int index) __asm__("FUN_082ed2d8");
unsigned int arrowCapacity(const void *arrows) __asm__("FUN_082ed2ec");

void writeSigns(CRGLaneSigns *self, SSignMessage *message) __asm__("FUN_082ed2fc");

void writeSigns(CRGLaneSigns *self, SSignMessage *message)
{
    memset(message, 0, 276);
    message->m_number = self->m_number;
    message->m_id = (unsigned char)self->m_id;
    message->m_count = signCount(self->m_signs);
    for (unsigned int i = 0; i < signCount(self->m_signs); i++) {
        message->m_signs[i][0] = *signAt(self->m_signs, i);
        signed char *row = message->m_signs[i];
        message->m_signs[i][1] = flagBits(signAt(self->m_signs, i) + 1);
        unsigned int j = 0, to;
        for (to = 2; j < arrowCount(signAt(self->m_signs, i) + 2); j++) {
            row[to] = *arrowAt(signAt(self->m_signs, i) + 2, j);
            to++;
        }
        if (to < arrowCapacity(signAt(self->m_signs, i) + 2) - 1)
            row[to] = -1;
    }
}
