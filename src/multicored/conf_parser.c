#include <ctype.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include "cmd_args.h"
#include "conf_parser.h"
#include "mc_log.h"

int conf_options(conf_parser_t *p, const char *text, int size) __asm__("FUN_08044580");

int conf_value(conf_parser_t *p, char c)
{
    int i;
    int eol;

    if (c == '\n' || c == '\r') {
        p->eol = eol = 1;
        return 0;
    }
    if (c == '#') {
        p->eol = eol = 1;
        p->state = conf_comment;
    } else {
        eol = p->eol;
        if (c == '$')
            p->first->flags |= 0x2000000;
    }
    if (eol == 1 || c == '}') {
        p->eol = 0;
        if (p->text_len != 0) {
            if (strncmp("cmd", p->key, p->key_len) == 0) {
                if (p->first->argv == NULL)
                    p->first->argv = cmd_parser(NULL, p->text, p->text_len);
                else
                    MC_DEBUG(1, 2, "more than one cmd!\n");
            } else if (strncmp("env", p->key, p->key_len) == 0) {
                if (p->first->env == NULL)
                    p->first->env = cmd_parser(NULL, p->text, p->text_len);
                else
                    MC_DEBUG(1, 2, "more than one env!\n");
            } else if (strncmp("opts", p->key, p->key_len) == 0) {
                conf_options(p, p->text, p->text_len);
            } else if (strncmp("need", p->key, p->key_len) == 0) {
                if (p->first->after == NULL) {
                    p->first->after = cmd_parser(NULL, p->text, p->text_len);
                    for (i = 0; p->first->after[i] != NULL; i++) {
                        if (*p->first->after[i] == '\0')
                            break;
                        if (*p->first->after[i] == '/') {
                            p->first->flags |= 0x2008;
                            break;
                        }
                    }
                } else {
                    MC_DEBUG(1, 2, "more than one need!\n");
                }
            } else if (strncmp("provide", p->key, p->key_len) == 0) {
                if (p->first->names == NULL) {
                    p->first->names = cmd_parser(NULL, p->text, p->text_len);
                    for (i = 0; p->first->names[i] != NULL; i++) {
                        if (*p->first->names[i] == '\0')
                            break;
                        if (*p->first->names[i] == '/') {
                            p->first->flags |= 0x80;
                            break;
                        }
                    }
                } else {
                    MC_DEBUG(1, 2, "more than one provide!\n");
                }
            } else if (strncmp("wdir", p->key, p->key_len) == 0) {
                p->first->cwd = malloc(p->text_len + 1);
                strncpy(p->first->cwd, p->text, p->text_len);
                p->first->cwd[p->text_len] = '\0';
            } else if (strncmp("wait", p->key, p->key_len) == 0) {
                if (p->first->f30 == 0) {
                    p->text[p->text_len] = '\0';
                    if ((p->first->f30 = strtoul(p->text, NULL, 10)) == -1) {
                        MC_DEBUG(0, 2, "%s\n", strerror(errno));
                        p->first->f30 = 0;
                    }
                } else {
                    MC_DEBUG(1, 2, "wait already set!\n");
                }
            }
            p->text_len = 0;
        }
        p->state = conf_entry;
        return p->state(p, c);
    }
    p->text[p->text_len++] = c;
    return 0;
}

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
