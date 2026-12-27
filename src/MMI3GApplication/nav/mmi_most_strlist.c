/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: memcpy=0x08049910 strcpy=0x08048cd0 strncpy=0x0804b1ac strlen=0x0804cc08 strncmp=0x0804b0cc */
#include "mmiMostOrder.h"

void *memcpy(void *target, const void *source, unsigned size);
char *strcpy(char *target, const char *source);
char *strncpy(char *target, const char *source, unsigned size);
unsigned strlen(const char *text);
int strncmp(const char *first, const char *second, unsigned size);

enum { LIST_AFTER = 32, LIST_BEFORE = 64 };

extern const char s_file[] __asm__("s_09919590");
extern const char s_noName[] __asm__("s_099195fc");
extern const char s_noListName[] __asm__("s_09919618");
extern const char s_two[] __asm__("s_09919634");

void toScreen(const STmcPosition *position, int *x, int *y) __asm__("FUN_08ed8134");
int formatText(char *buffer, unsigned size, const char *format, ...) __asm__("FUN_08e85840");

void mostClearText(SMostText *text)
{
    if (!text) {
        navTrace(&mostError, s_file, 79, 0);
        return;
    }
    text->m_4 = 0;
    text->m_flags = 0;
    text->m_size = 0;
    text->m_value = 0;
    text->m_previous = 0;
    text->m_kind = 0;
    text->m_text[0] = 0;
}

void mostCopyText(SMostText *text, const SMostText *source, int size)
{
    if (!text || !source) {
        navTrace(&mostError, s_file, 96, 0);
        return;
    }
    text->m_4 = source->m_4;
    text->m_flags = source->m_flags;
    text->m_size = source->m_size;
    text->m_value = source->m_value;
    text->m_previous = source->m_previous;
    text->m_kind = source->m_kind;
    if (size > 0)
        strcpy(text->m_text, source->m_text);
    else
        memcpy(text->m_text, source->m_text, size);
}

int mostInitIterator(SMostTextIterator *iterator, FMostNextText next, int context, const char *prefix, FMostNextText step)
{
    if (!iterator || !next) {
        navTrace(&mostError, s_file, 173, 0);
        return -1;
    }
    SMostText *text = &iterator->m_texts[0];
    mostClearText(text);
    iterator->m_next = step;
    iterator->m_context = context;
    iterator->m_state = 0;
    iterator->m_current = 0;
    if (prefix) {
        strncpy(iterator->m_prefix, prefix, 127);
        iterator->m_prefix[127] = 0;
        iterator->m_length = strlen(iterator->m_prefix);
        strncpy(text->m_text, prefix, 127);
        iterator->m_texts[0].m_text[127] = 0;
    } else {
        iterator->m_prefix[0] = 0;
        iterator->m_length = 0;
    }
    iterator->m_size = ((int (*)(SMostText *, char *, SMostTextIterator *))next)(text, text->m_text, iterator);
    if (iterator->m_size < 0) {
        iterator->m_current = -1;
        return -1;
    }
    return 0;
}

int mostFindText(char *data, int size, int amount, const char *name, int (*read)(const char *data, SMostText *text))
{
    SMostText text;
    if (!read) {
        navTrace(&mostError, s_file, 564, 0);
        return -1;
    }
    if (!name || !*name)
        return -1;
    int length = strlen(name);
    for (int i = 0; i < amount; i++) {
        if (read(data + i * size, &text) < 0) {
            navTrace(&mostWarning, s_noName, i);
            continue;
        }
        if (!strncmp(name, text.m_text, length))
            return i;
    }
    return -2;
}

int mostFillTexts(SMostTextList *list, char *data, int size, int amount, int first, int maximum, int direction,
    int (*read)(const char *data, SMostText *text))
{
    SMostText text;
    int i;
    if (!list | !read) {
        navTrace(&mostError, s_file, 608, 0);
        return 0;
    }
    SMostText *next = (SMostText *)list->m_data;
    int space = sizeof(list->m_data) - 12;
    next->m_previous = 0;
    list->m_amount = 0;
    list->m_flags = 0;
    if (direction > 0) {
        if (first < 0)
            first = 0;
        else if (first > amount - 1)
            return 0;
        if (first > 0)
            list->m_flags |= LIST_BEFORE;
        for (i = first; (list->m_amount < maximum) & (i < amount); i++) {
            mostClearText(&text);
            int length = read(data + size * i, &text);
            if (length < 0) {
                navTrace(&mostWarning, s_noListName);
                continue;
            }
            int used = (length + 15) & ~3;
            if ((space -= used) <= 0)
                break;
            mostCopyText(next, &text, length);
            list->m_amount++;
            next->m_size = used;
            next = (SMostText *)((char *)next + used);
            next->m_size = 0;
            next->m_previous = used;
        }
        if (i < amount)
            list->m_flags |= LIST_AFTER;
    } else {
        if (first > amount - 1)
            first = amount - 1;
        else if (first < 0)
            return 0;
        if (first < amount - 1)
            list->m_flags |= LIST_AFTER;
        for (i = first; (list->m_amount < maximum) & (i >= 0); i--) {
            mostClearText(&text);
            int length = read(data + size * i, &text);
            if (length < 0) {
                navTrace(&mostWarning, s_noListName);
                continue;
            }
            int used = (length + 15) & ~3;
            if ((space -= used) <= 0)
                break;
            mostCopyText(next, &text, length);
            list->m_amount++;
            next->m_size = used;
            next = (SMostText *)((char *)next + used);
            next->m_size = 0;
            next->m_previous = used;
        }
        if (i >= 0)
            list->m_flags |= LIST_BEFORE;
    }
    return list->m_amount;
}

SMostText *mostAddText(SMostTextList *list, const char *name, int kind, int value, SMostText *text)
{
    if (!list) {
        navTrace(&mostError, s_file, 1055, 0);
        return 0;
    }
    SMostText *previous;
    int space;
    if (!text) {
        text = (SMostText *)list->m_data;
        space = 896;
        previous = 0;
        list->m_amount = 0;
        list->m_flags = 0;
    } else {
        previous = text;
        text = (SMostText *)((char *)text + text->m_size);
        space = (char *)list + sizeof(*list) - (char *)text;
    }
    text->m_kind = kind;
    text->m_previous = previous ? previous->m_size : 0;
    text->m_4 = 0;
    text->m_size = 0;
    text->m_flags = 0;
    text->m_value = value;
    if (space <= 12) {
        navTrace(&mostError, s_file, 1082, space);
        return previous;
    }
    if (name) {
        int used = (strlen(name) + 16) & ~3;
        if (used > space) {
            navTrace(&mostError, s_file, 1087, used);
            return previous;
        }
        strcpy(text->m_text, name);
        text->m_size = used;
        list->m_amount++;
        return text;
    }
    return previous;
}

SMostText *mostAddPosition(SMostTextList *list, const STmcPosition *position, SMostText *previous)
{
    if (!list) {
        navTrace(&mostError, s_file, 1108, -1);
        return 0;
    }
    if (!position) {
        navTrace(&mostError, s_file, 1109, -2);
        return 0;
    }
    char text[128];
    int x;
    int y;
    toScreen(position, &x, &y);
    formatText(text, sizeof(text), s_two, x, y);
    return mostAddText(list, text, 124, 0, previous);
}
