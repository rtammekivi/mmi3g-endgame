/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

static inline int findCodes(const short *codes, int last, const short *pattern, int count, int pos)
{
    short first = *pattern++;

    count--;
    if (first > 31) {
        for (; pos <= last; pos++) {
            if (codes[pos] == first && (count == 0 || StarRecCodes_Match(codes, pattern, count, pos + 1)))
                return pos;
        }
        return -10;
    }
    for (; pos <= last; pos++) {
        if (StarRecPhone_IsClass(codes[pos], first) > 0) {
            if (count == 0)
                return pos;
            if (StarRecCodes_Match(codes, pattern, count, pos + 1))
                return pos;
        }
    }
    return -10;
}

static inline void insertCode(short *a, short *b, short *c, int len, int count, int pos)
{
    int i;

    for (i = len; i >= pos; i--) {
        a[i + count] = a[i];
        b[i + count] = b[i];
        c[i + count] = c[i];
    }
}

int StarRecPhone_ToModels(struct LexCols *cols, const short *from, short *to, int count, int *max, int mode)
{
    short *right;
    short *mid;
    short *left;
    unsigned char *marks;
    struct PhoneGroup *group;
    struct PhoneRule *rule;
    int pos;
    int k;
    int total;
    int ncode;
    int i;
    const short *codes;
    const short *middle;
    const short *after;
    const short *pattern;
    int newRight;
    int code;
    int newLeft;
    const short *text;
    int ntext;
    int nmid;
    int npost;
    int len;
    int span;
    int changed;
    int flags;
    int limit;
    int npre;
    int j;
    int n;
    int at;
    int value;
    int err;
    int first;
    int length;

    middle = 0;
    newRight = 0;
    newLeft = 0;
    nmid = 0;
    limit = *max - 1;
    marks = cols->marks;
    length = count;
    if (LexCols_Grow(cols, count + 64) == 0xc910)
        return 0xc910;
    right = cols->right;
    mid = cols->mid;
    left = cols->left;
    mid[0] = cols->boundary;
    StarRec_PAL_memcpy(mid + 1, from, count * 2);
    mid[count + 1] = cols->boundary;
    length += 2;
    mid[length] = 0;
    StarRec_PAL_memcpy(right, mid, length * 2 + 2);
    StarRec_PAL_memcpy(left, mid, length * 2 + 2);
    *to = 0;
    StarRec_PAL_memset(marks, 0, 256);
    for (i = 0; i < length; i++)
        marks[mid[i]] = 7;
    marks[0] = 7;
    StarRecCodes_MarkContexts(marks, length, right, mid, left);
    total = cols->nrules;
    first = mode ? cols->firstRule : 0;
    if (mode)
        group = cols->altGroups;
    else
        group = cols->groups;
    ncode = mode ? cols->firstCode : 0;
    for (k = first; k < total; ncode += group->ncodes, k += group->nrules, group++) {
        if (group->code > 31 && (marks[group->code] & group->mask) == 0)
            continue;
        codes = cols->codes + ncode;
        rule = cols->rules + k;
        len = rule->len;
        flags = group->mask & 128;
        if (flags) {
            int nafter;

            npre = rule->context;
            nafter = npre >> 4;
            npre &= 15;
            nmid = len - (npre + nafter) - 3;
            newRight = *codes++;
            newLeft = *codes++;
            middle = codes;
            codes += nmid;
            len -= nmid + 2;
        }
        for (i = 0; i < group->nrules; i++, codes += len, rule++) {
            if (i > 0)
                len = rule->len;
            if ((marks[rule->code] & rule->mask) == 0)
                continue;
            npre = rule->context;
            npost = npre >> 4;
            npre &= 15;
            if (flags) {
                pattern = codes;
                if (npre > 0 && *pattern > 31 && (~marks[(unsigned char)*pattern] & 1))
                    continue;
            } else {
                nmid = len - (npost + npre) - 3;
                newRight = codes[0];
                newLeft = codes[1];
                middle = codes + 2;
                pattern = middle + nmid;
            }
            after = pattern + npre;
            if (npost > 0 && *after > 31 && (marks[(unsigned char)*after] & 4) == 0)
                continue;
            if (npre != 0) {
                text = left;
                ntext = npre;
            } else if (nmid != 0) {
                text = mid;
                pattern = middle;
                ntext = nmid;
            } else {
                text = right;
                ntext = npost;
            }
            code = after[npost];
            span = nmid + npre + npost;
            changed = 0;
            for (pos = 0;; pos++) {
                pos = findCodes(text, length - span, pattern, ntext, pos);
                if (pos < 0)
                    break;
                at = pos + npre;
                if (npost > 0 && !StarRecCodes_Match(right, after, npost, at + nmid))
                    continue;
                if (nmid == 0 && ((mid[at] > 255 && mid[at] < cols->nlanguages + 256)
                                  || (mid[at - 1] > 255 && mid[at - 1] < cols->nlanguages + 256)))
                    continue;
                if (npre > 0 && !StarRecCodes_Match(mid, middle, nmid, at))
                    continue;
                if ((right[at] == 1 || left[at] == 1) && !((middle == 0 || *middle == 11) && nmid == 1) && nmid != 0)
                    continue;
                changed = 1;
                if (code == 0) {
                    StarRecCodes_Delete(right, mid, left, length, nmid, at);
                    length -= nmid;
                    pos--;
                } else {
                    value = code;
                    if (nmid == 0) {
                        err = LexCols_Grow(cols, length + 5);
                        if (err != 0) {
                            if (err != 18822)
                                return 0xc910;
                            right = cols->right;
                            mid = cols->mid;
                            left = cols->left;
                            text = right;
                            if (npre != 0)
                                text = left;
                        }
                        insertCode(right, mid, left, length, 1, at);
                        length++;
                    } else if (code < 32 && middle != 0) {
                        for (n = 0; n < nmid; n++) {
                            if (middle[n] == code) {
                                value = mid[at + n];
                                break;
                            }
                        }
                    }
                    mid[at] = value;
                    right[at] = newRight == 11 ? value : newRight;
                    left[at] = newLeft == 11 ? value : newLeft;
                    if (nmid > 1) {
                        StarRecCodes_Delete(right, mid, left, length, nmid - 1, at + 1);
                        length = length - nmid + 1;
                    }
                }
            }
            if (changed) {
                StarRec_PAL_memset(marks, 0, 256);
                for (j = 0; j < length; j++) {
                    marks[(unsigned char)right[j]] |= 4;
                    marks[(unsigned char)mid[j]] |= 2;
                    marks[(unsigned char)left[j]] |= 1;
                }
                marks[0] = 7;
                StarRecCodes_MarkContexts(marks, length, right, mid, left);
                if (group->code > 31 && (marks[group->code] & group->mask) == 0)
                    break;
            }
        }
    }
    len = 0;
    j = 0;
    for (i = 1; i < length - 1 && j < limit; i++, j++) {
        if (mid[i] > 256) {
            to[j] = mid[i] - 256;
        } else {
            if (cols->models[mid[i]] < 0) {
                *to = mid[i];
                return 18823;
            }
            to[j] = cols->models[mid[i]];
        }
        len++;
    }
    to[j] = 0;
    *max = len;
    return 0;
}
