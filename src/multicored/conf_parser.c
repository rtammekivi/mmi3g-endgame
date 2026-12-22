#include <ctype.h>
#include <stdlib.h>
#include "conf_parser.h"
#include "mc_log.h"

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
            p->first->next = starter_create(NULL);
            p->first = p->first->next;
        } else {
            p->first = starter_create(NULL);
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
    starter_t *e;

    if (starters.first == NULL) {
        starters.first = p->current;
        return;
    }
    for (e = starters.first; e->next != NULL; e = e->next)
        ;
    e->next = p->current;
}
