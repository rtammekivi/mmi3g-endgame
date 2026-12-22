/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacTrace.h"

typedef struct {
    unsigned m_vector;
    char m_reserved4[50];
    signed char m_direction;
    char m_reserved55;
} SXacTreeBranch;

typedef struct {
    int m_reserved0[3];
    int m_root[14];
    short m_count;
    SXacTreeBranch m_branches[12];
} SXacVectorTree;

typedef int (*XacBranchFilter)(void *context, const SXacTreeBranch *branch, const void *entry);
typedef int (*XacRootFilter)(void *context, const int *root);

extern const char s_scanLocked[] __asm__("s_09432214");
extern const char s_scanError[] __asm__("s_09432250");
extern const char s_scanChanged[] __asm__("s_09432284");
extern const char s_scanTooMany[] __asm__("s_094322c0");

int xacGetVectorTree(unsigned vector, int direction, SXacVectorTree *tree, int maxClass, int mode,
                     SXacGlobals *state) __asm__("FUN_0826ffe8");
int xacScanFarTree(unsigned vector, int direction, int maxClass, int mode, XacBranchFilter branchFilter,
                   XacRootFilter rootFilter, void *context, unsigned *vectors,
                   unsigned size) __asm__("FUN_08270158");

static inline int contains(const unsigned *vectors, unsigned count, unsigned vector)
{
    unsigned i = 0;

    if (count) {
        do {
            if (vector == vectors[i])
                return 1;
            i++;
        } while (i < count);
    }
    return 0;
}

int xacScanFarTree(unsigned vector, int direction, int maxClass, int mode, XacBranchFilter branchFilter,
                   XacRootFilter rootFilter, void *context, unsigned *vectors, unsigned size)
{
    SXacVectorTree tree;
    unsigned next;
    int isFull = 0;
    SXacGlobals *state;
    unsigned count;

    if (!vectors)
        return -1;
    state = xacState();
    if (!state)
        return -1;
    int mark;
    int through;
    int i;
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_scanLocked, vector, direction);
        return -1;
    }
    next = 0;
    if (direction < 0) {
        if (size <= 1)
            return -1;
        vectors[0] = vector | 1;
        vectors[1] = vector;
        count = 2;
    } else {
        if (!size)
            return -1;
        vectors[0] = vector | (direction == 1);
        count = 1;
    }
    switch (mode & 7) {
    case 0:
        through = 2;
        break;
    case 1:
        through = 1;
        break;
    default:
        through = -1;
        break;
    }
    for (; next != count; next++) {
        vector = vectors[next] & 0xffff7ffe;
        direction = vectors[next] & 1;
    follow:
        if (xacGetVectorTree(vector, direction, &tree, maxClass, mode, state))
            return -1;
        for (i = 0; i < tree.m_count; i++) {
            const SXacTreeBranch *branch = &tree.m_branches[i];
            unsigned other = branch->m_vector;
            int otherDirection = tree.m_branches[i].m_direction;
            int result = 0;
            unsigned found;

            if (branchFilter)
                result = branchFilter(context, branch, branch);
            else if (rootFilter)
                result = rootFilter(context, tree.m_root);
            switch (result) {
            case 1:
                goto done;
            case 0:
                xacTrace(s_scanError, vector, direction);
                return -1;
            case 3:
                if (other == vector)
                    break;
                if (tree.m_count == through) {
                    vector = other;
                    direction = otherDirection;
                    goto follow;
                }
                found = other | (otherDirection == 1);
                if (contains(vectors, count, found))
                    break;
                if (count < size)
                    vectors[count++] = found;
                else
                    isFull = 1;
                break;
            }
        }
    }
done:
    if (mark != xacCheckMark()) {
        xacTrace(s_scanChanged, vector, direction);
        return -1;
    }
    if (isFull == 1)
        xacTrace(s_scanTooMany, vector, direction);
    return 0;
}
