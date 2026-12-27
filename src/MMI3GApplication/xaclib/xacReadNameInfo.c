/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: strncpy=0x0804b1ac */

#include "xacTrace.h"

extern const char s_nameSource[] __asm__("s_09433b14");
extern const char s_noNameId[] __asm__("s_09434144");
#define XAC_SOURCE_FILE s_nameSource

typedef struct {
    unsigned m_name;
    int m_type;
    int m_language;
    short m_parts[16];
    char m_text[224];
} SXacNameInfo;

char *strncpy(char *to, const char *from, unsigned size);
int xacIsNameId(unsigned name) __asm__("FUN_08282790");
SXacNameBlock *xacReadNameBlock(SXacGlobals *state, void *chunk, unsigned name, int parts) __asm__("FUN_08279190");
int xacReadNameInfo(SXacGlobals *state, unsigned name, SXacNameInfo *info) __asm__("FUN_082798e8");

static inline int xacHasLinks(unsigned name)
{
    unsigned kind = name & 0xf0000000;
    return kind == 0 || kind == 0x10000000;
}

static inline SXacNameBlock *xacNameBlock(SXacGlobals *state, unsigned name)
{
    if (xacHasLinks(name))
        return xacReadNameBlock(state, 0, name, 391);
    return xacReadNameBlock(state, 0, name, 7);
}

static inline int xacCopyNameInfo(const SXacNameBlock *block, unsigned name, SXacNameInfo *info, short index)
{
    short i;
    info->m_name = name;
    info->m_type = block->m_types[index];
    info->m_language = block->m_languages[index];
    for (i = 0; i < 16; i++) {
        info->m_parts[i] = block->m_links[index][i];
        if (info->m_parts[i] == -1)
            break;
    }
    strncpy(info->m_text, block->m_texts[index], 224);
    return 0;
}

int xacReadNameInfo(SXacGlobals *state, unsigned name, SXacNameInfo *info)
{
    SXacNameBlock *block;
    if (!info) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 2288);
    } else if (!xacIsNameId(name)) {
        xacTrace(s_noNameId, name);
    } else {
        block = xacNameBlock(state, name);
        if (block)
            return xacCopyNameInfo(block, name, info, name & 15);
    }
    return -1;
}
