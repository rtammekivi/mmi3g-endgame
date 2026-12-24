/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
#include "mmiMost.h"

typedef struct SMemStack SMemStack;
struct SMemStack {
    char *m_base;
    char *m_top;
    int m_size;
};

enum EMemStackFree { FREE_LAST, FREE_BLOCK, FREE_FROM };

extern const char s_stackLine[] __asm__("s_09a1efa0");

void *memStackAllocate(SMemStack *stack, int size) __asm__("FUN_09390028");
int memStackFree(SMemStack *stack, void *block, int mode) __asm__("FUN_0939009c");

void *memStackAllocate(SMemStack *stack, int size)
{
    char *block = stack->m_top;
    if (!stack) {
        navTrace(&mostError, s_stackLine, 46, 0);
        return 0;
    }
    if (!size) {
        navTrace(&mostError, s_stackLine, 47, size);
        return 0;
    }
    size = (size + 3) & ~3;
    char *top = block + size;
    if (top + 4 > stack->m_base + stack->m_size) {
        navTrace(&mostError, s_stackLine, 51, size);
        return 0;
    }
    stack->m_top = top;
    *(char **)top = block;
    stack->m_top += 4;
    return block;
}

int memStackFree(SMemStack *stack, void *block, int mode)
{
    if (!stack) {
        navTrace(&mostError, s_stackLine, 85, 0);
        return -1;
    }
    if (stack->m_top == stack->m_base) {
        navTrace(&mostError, s_stackLine, 86, 0);
        return -1;
    }
    if (!block)
        return 0;
    switch (mode) {
    case FREE_FROM: {
        if (block == stack->m_base) {
            stack->m_top = (char *)block;
            break;
        }
        char *previous = ((char **)stack->m_top)[-1];
        while (previous != stack->m_base && previous != block)
            previous = ((char **)previous)[-1];
        if (previous == stack->m_base) {
            navTrace(&mostError, s_stackLine, 103, previous);
            return -1;
        }
        stack->m_top = previous;
        break;
    }
    case FREE_BLOCK: {
        if ((int)block & 3) {
            navTrace(&mostError, s_stackLine, 110, block);
            return -1;
        }
        char *previous = ((char **)stack->m_top)[-1];
        if (block < previous || block >= stack->m_top - 4) {
            navTrace(&mostError, s_stackLine, 111, block);
            return -1;
        }
        *(char **)block = previous;
        stack->m_top = (char *)block + 4;
        break;
    }
    case FREE_LAST:
        if (((char **)stack->m_top)[-1] != block) {
            navTrace(&mostError, s_stackLine, 117, block);
            return -1;
        }
        stack->m_top = (char *)block;
        break;
    default:
        navTrace(&mostError, s_stackLine, 122, 0);
        return -1;
    }
    return 0;
}
