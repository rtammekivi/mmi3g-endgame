#include <ctype.h>
#include <stdlib.h>
#include "mc_log.h"

typedef struct conf_entry {
    char f0[0x6c];
    struct conf_entry *next;
} conf_entry_t;

typedef struct conf_parser {
    int (*begin)(struct conf_parser *p, char c);
    int (*entry)(struct conf_parser *p, char c);
    int (*name)(struct conf_parser *p, char c);
    int (*value)(struct conf_parser *p, char c);
    int (*comment)(struct conf_parser *p, char c);
    int (*saved)(struct conf_parser *p, char c);
    int (*state)(struct conf_parser *p, char c);
    int eol;
    char key[0x80];
    int key_len;
    char text[0x200];
    int text_len;
    int f2a8;
    conf_entry_t *first;
    conf_entry_t *current;
} conf_parser_t;

extern struct { int f0; conf_entry_t *entries; } conf_list __asm__("d_080604fc");

int conf_value(conf_parser_t *p, char c) __asm__("FUN_080449a0");
int conf_comment(conf_parser_t *p, char c) __asm__("FUN_08044ec0");
int conf_name(conf_parser_t *p, char c) __asm__("FUN_08044f00");
int conf_entry(conf_parser_t *p, char c) __asm__("FUN_08045000");
int conf_begin(conf_parser_t *p, char c) __asm__("FUN_080450a0");
conf_parser_t *conf_parser_create(void) __asm__("FUN_08045160");
void conf_parser_commit(conf_parser_t *p) __asm__("FUN_080451c0");
conf_entry_t *conf_entry_create(int id) __asm__("FUN_0804dd60");

int conf_comment(conf_parser_t *p, char c)
{
    if (c == '\n' || c == '\r') {
        p->eol = 1;
        return 0;
    }
    if (p->eol == 1) {
        p->state = p->saved;
        p->eol = 0;
        return p->state(p, c);
    }
    return 0;
}

int conf_name(conf_parser_t *p, char c)
{
    if (c == '=') {
        p->key[p->key_len] = '\0';
        p->text_len = 0;
        if (p->key_len == 0) {
            MC_DEBUG(1, 2, "empty name\n");
            p->saved = conf_entry;
            p->state = conf_comment;
        } else {
            p->state = conf_value;
        }
    } else if (isalpha(c)) {
        p->key[p->key_len] = c;
        p->key_len++;
    } else {
        MC_DEBUG(1, 2, "garbage detected\n");
        p->saved = conf_name;
        p->state = conf_comment;
    }
    return 0;
}

int conf_entry(conf_parser_t *p, char c)
{
    if (isalpha(c)) {
        p->key_len = 0;
        p->state = conf_name;
        return p->state(p, c);
    }
    if (c == '#') {
        p->saved = conf_entry;
        p->state = conf_comment;
    } else if (c == '}') {
        p->state = conf_begin;
        return 1;
    }
    return 0;
}

int conf_begin(conf_parser_t *p, char c)
{
    if (c == '{') {
        p->state = conf_entry;
        if (p->first != NULL) {
            p->first->next = conf_entry_create(0);
            p->first = p->first->next;
        } else {
            p->first = conf_entry_create(0);
            p->current = p->first;
        }
    } else if (c == '#') {
        p->saved = conf_begin;
        p->state = conf_comment;
    }
    return 0;
}

conf_parser_t *conf_parser_create(void)
{
    conf_parser_t *p;

    p = malloc(sizeof(*p));
    if (p == NULL)
        return NULL;
    p->begin = conf_begin;
    p->entry = conf_entry;
    p->name = conf_name;
    p->value = conf_value;
    p->comment = conf_comment;
    p->state = conf_begin;
    p->eol = 0;
    p->f2a8 = 0;
    p->first = NULL;
    return p;
}

void conf_parser_commit(conf_parser_t *p)
{
    conf_entry_t *e;

    if (conf_list.entries == NULL) {
        conf_list.entries = p->current;
        return;
    }
    for (e = conf_list.entries; e->next != NULL; e = e->next)
        ;
    e->next = p->current;
}
