/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

#define CODE_KIND(code) ((code) & 0xf00000)
#define CODE_VALUE(code) ((code) & 0xff0fffff)
#define CODE_IS_ACTION(code) ((code) >> 22 & 1)

#define TAG_TRY(chart, call) \
    do { \
        call; \
        if ((chart)->error != 0) \
            return 0; \
    } while (chart_once)

extern int chart_once __asm__("d_0817fe68");

struct Rule {
    int f0;
    int count;
    unsigned int symbols[1];
};

struct ParseNode {
    unsigned int *pos;
    struct Rule *rule;
    int symbol;
    int f12;
    int f16;
    int f20;
    struct ParseNode *left;
    struct ParseNode *right;
};

struct Tag *Tag_Find(struct Tag *tag, unsigned int code) __asm__("FUN_08110880");
struct Tag *Tag_JoinLists(struct Chart *chart, struct Tag *list, struct Tag *other) __asm__("FUN_08110dcc");
struct Tag *Tag_Build(struct Chart *chart, struct ParseNode *node) __asm__("FUN_08111018");

static inline struct Tag *Tag_BuildPath(struct Chart *chart, unsigned int **pos, int score)
{
    struct Tag *head = 0;
    struct Tag **link = &head;
    struct Tag *tag;

    while (CODE_KIND(**pos) != 0x500000) {
        TAG_TRY(chart, *link = tag = Tag_New(chart, 5, CODE_VALUE(**pos), score));
        (*pos)++;
        link = &tag->u.child;
    }
    TAG_TRY(chart, *link = tag = Tag_New(chart, 3, CODE_VALUE(**pos), score));
    (*pos)++;
    tag->u.range = CODE_VALUE(**pos);
    (*pos)++;
    return head;
}

static inline struct Tag *Tag_ApplyRule(struct Chart *chart, struct Tag *list, struct ParseNode *node)
{
    int mark = list->f20;
    unsigned int *pos;
    unsigned int *last;
    struct Tag *score;
    struct Tag *tag;
    struct Tag *item;

    if (list == 0)
        return 0;
    TAG_TRY(chart, score = Tag_Copy(chart, Tag_Find(list, 0)));
    Tag_RemoveEmpty(chart, &list);
    if (node->pos == 0)
        pos = &node->rule->symbols[node->rule->count - 1];
    else
        pos = node->pos - 1;
    last = pos;
    while (pos > node->rule->symbols && CODE_IS_ACTION(*pos))
        pos--;
    pos++;
    if (CODE_IS_ACTION(*pos)) {
        if (CODE_KIND(*pos) == 0x400000) {
            TAG_TRY(chart, tag = Tag_New(chart, 5, CODE_VALUE(*pos), 0));
            if (mark >= 0) {
                TAG_TRY(chart, item = Tag_New(chart, 3, 1, score->f8));
                item->u.range = mark;
                item->f20 = mark;
                tag->u.child = item;
            } else
                tag->u.child = list;
        } else {
            tag = list;
            while (pos < last && CODE_IS_ACTION(*pos)) {
                TAG_TRY(chart, item = Tag_BuildPath(chart, &pos, score->f8));
                tag = Tag_JoinLists(chart, tag, item);
            }
            if (mark >= 0) {
                TAG_TRY(chart, item = Tag_New(chart, 3, 0, score->f8));
                item->u.range = mark;
                tag = Tag_JoinLists(chart, tag, item);
            }
        }
    } else {
        tag = list;
        if (mark >= 0) {
            TAG_TRY(chart, item = Tag_New(chart, 3, 1, score->f8));
            item->u.range = mark;
            tag = Tag_JoinLists(chart, tag, item);
        }
    }
    TAG_TRY(chart, tag = Tag_JoinLists(chart, score, tag));
    return tag;
}

static inline const unsigned int *Grammar_GetActions(struct GrammarInfo *info, int symbol)
{
    const unsigned int *actions = info->actions;

    if (symbol > info->lastSymbol)
        return 0;
    while (symbol--)
        actions += *actions + 1;
    return actions;
}

static inline struct Tag *Tag_ApplyActions(struct Chart *chart, struct Tag *list, struct ParseNode *node)
{
    const unsigned int *pos = Grammar_GetActions(chart->info, node->symbol);
    struct Tag *result;
    const unsigned int *end;
    int f8;
    struct Tag *score;
    const unsigned int *next;
    struct Tag *item;
    struct Tag **link;
    struct Tag *tag;

    if (pos == 0) {
        if (node->symbol < chart->info->f20[4]) {
            TAG_TRY(chart, result = Tag_Copy(chart, Tag_Find(list, 0)));
            Tag_FreeList(chart, list);
        } else
            result = list;
    } else {
        end = pos + *pos;
        pos++;
        TAG_TRY(chart, score = Tag_Copy(chart, Tag_Find(list, 0)));
        f8 = score->f8;
        result = 0;
        while (pos <= end) {
            item = 0;
            next = pos;
            while (CODE_KIND(*next) != 0x400000 && CODE_KIND(*next) != 0x500000 && next <= end)
                next++;
            if (CODE_KIND(*next) == 0x400000) {
                tag = list;
                for (;;) {
                    tag = Tag_Find(tag, *pos);
                    if (tag == 0 || tag->type != 5) {
                        tag = 0;
                        break;
                    }
                    tag = tag->u.child;
                    if (CODE_KIND(*pos) == 0x400000)
                        break;
                    pos++;
                }
                if (tag != 0)
                    TAG_TRY(chart, item = Tag_CopyList(chart, tag));
                pos = next + 1;
            } else {
                link = &item;
                item = 0;
                while (CODE_KIND(*pos) != 0x500000) {
                    TAG_TRY(chart, *link = Tag_New(chart, 5, CODE_VALUE(*pos++), f8));
                    link = &(*link)->u.child;
                }
                TAG_TRY(chart, *link = Tag_New(chart, 6, CODE_VALUE(*pos++), f8));
                if (*pos == 0x400000) {
                    pos++;
                    (*link)->u.child = score->u.child;
                    (*link)->type = 0;
                } else if (chart->f92 != 0 && *pos == 0x400002) {
                    pos++;
                    (*link)->u.child = score->u.child;
                    (*link)->type = 1;
                } else if (chart->f92 != 0 && *pos == 0x400003) {
                    pos++;
                    (*link)->u.child = 0;
                    (*link)->type = 2;
                } else if (CODE_KIND(*pos) == 0x600000) {
                    (*link)->u.range = CODE_VALUE(*pos++);
                    (*link)->type = 3;
                } else {
                    tag = list;
                    while (CODE_KIND(*pos) == 0x700000) {
                        tag = Tag_Find(tag, CODE_VALUE(*pos++));
                        if (tag != 0 && tag->type == 5)
                            tag = tag->u.child;
                        else
                            tag = 0;
                    }
                    tag = Tag_Find(tag, CODE_VALUE(*pos++));
                    if (tag != 0) {
                        (*link)->type = tag->type;
                        if (tag->type == 4 || tag->type == 5) {
                            TAG_TRY(chart, (*link)->u.child = Tag_CopyList(chart, tag->u.child));
                        } else {
                            (*link)->u.child = tag->u.child;
                            if (tag->f4 == 1)
                                (*link)->f20 = 1;
                        }
                    } else {
                        Tag_FreeList(chart, item);
                        item = 0;
                    }
                }
            }
            TAG_TRY(chart, result = Tag_JoinLists(chart, result, item));
        }
        Tag_FreeList(chart, list);
        TAG_TRY(chart, result = Tag_JoinLists(chart, score, result));
    }
    return result;
}

struct Tag *Tag_Build(struct Chart *chart, struct ParseNode *node)
{
    struct Tag *left = 0;
    struct Tag *right = 0;
    struct Tag *tag;
    struct Tag *item;
    char text[64];
    const int *weight;
    int range;
    int from;
    int to;
    int score;
    int i;

    if (node->left == 0 && node->right == 0 && node->pos == 0) {
        if (node->symbol == chart->info->emptySymbol)
            return 0;
        ((int *)chart->f84)[chart->f88] = node->f20;
        if (node->f16 > -1)
            chart->symbolIds[chart->f88++] = node->f12;
        else
            chart->symbolIds[chart->f88++] = node->symbol;
        TAG_TRY(chart, tag = Tag_New(chart, 0, 0, node->f20));
        tag->u.range = (chart->f88 - 1) << 8 | chart->f88;
        tag->f20 = node->f16;
        return tag;
    }
    if (node->pos == 0 && node->left != 0 && node->left->symbol == chart->info->emptySymbol) {
        TAG_TRY(chart, tag = Tag_Build(chart, node->right));
        return tag;
    }
    if (node->pos == 0 && node->right != 0 && node->right->symbol == chart->info->emptySymbol) {
        TAG_TRY(chart, tag = Tag_Build(chart, node->left));
        return tag;
    }
    if (node->left != 0)
        TAG_TRY(chart, left = Tag_Build(chart, node->left));
    if (node->right != 0) {
        TAG_TRY(chart, right = Tag_Build(chart, node->right));
        TAG_TRY(chart, right = Tag_ApplyRule(chart, right, node));
    }
    TAG_TRY(chart, tag = Tag_JoinLists(chart, left, right));
    if (node->pos == 0) {
        range = Tag_GetRange(tag);
        from = range >> 8 & 0xffu;
        to = range & 0xff;
        weight = &((int *)chart->f84)[from];
        score = *weight++;
        for (i = from + 1; i < to; i++)
            score = (score * *weight++ + 500) / 1000;
        TAG_TRY(chart, item = Tag_New(chart, 0, 0, score));
        item->next = tag;
        item->u.range = from << 8 | to;
        TAG_TRY(chart, tag = Tag_ApplyActions(chart, tag, node));
    }
    return tag;
}
