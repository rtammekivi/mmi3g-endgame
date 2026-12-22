/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 */
#include "navSignPosts.h"

struct CSignPostContext {
    int m_first;
    int m_last;
    int m_8[4];
    short m_index;
    int m_1c;
    int m_20;
    char m_route[312];
    char m_maneuver[1160];
    int m_5e4;
    int m_owner[1];
};

struct CRGSignPostDescription {
    int m_0;
    int m_4;
    char m_text[512];
    short m_length;
    int m_20c;
    int m_210;
    short m_214;
    char m_buffer[512];
    int m_reader[126];
    int m_state[1];
};

extern int s_signPostTrace[] __asm__("d_09cb7b74");
extern int s_isDescriptionCreated __asm__("d_09a32f3c");

extern const char crgsignpostdescriptionInstancedASecondTime[] __asm__("s_09467328");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
int initOwner(void *owner, int value) __asm__("FUN_0821eb28");
void initReader(void *reader, void *buffer, int size) __asm__("FUN_08e9e8a0");
void initState(void *state) __asm__("FUN_0828a594");

void initSignPostContext(CSignPostContext *self, const void *route, const void *maneuver, int owner) __asm__("FUN_082c0358");
void initSignPostDescription(CRGSignPostDescription *self) __asm__("FUN_082c1744");

void initSignPostContext(CSignPostContext *self, const void *route, const void *maneuver, int owner)
{
    initOwner(self->m_owner, owner);
    if (route)
        memcpy(self->m_route, route, 312);
    else
        memset(self->m_route, 0, 312);
    if (maneuver)
        memcpy(self->m_maneuver, maneuver, 1160);
    else
        memset(self->m_maneuver, 0, 1160);
    self->m_first = -1;
    self->m_last = -1;
    self->m_index = -1;
    self->m_1c = 0;
}

void initSignPostDescription(CRGSignPostDescription *self)
{
    self->m_0 = 0;
    self->m_4 = 0;
    memset(self->m_text, 0, 512);
    self->m_length = 0;
    self->m_214 = 0;
    self->m_20c = 0;
    self->m_210 = 0;
    memset(self->m_buffer, 0, 512);
    initReader(self->m_reader, self->m_buffer, 512);
    initState(self->m_state);
    if (s_isDescriptionCreated)
        rgTrace(s_signPostTrace, crgsignpostdescriptionInstancedASecondTime);
    s_isDescriptionCreated = 1;
}
