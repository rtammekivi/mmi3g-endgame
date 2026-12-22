/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct TreeNode {
    int first;
    int f4;
    int child;
    int next;
};

struct WordTree {
    int f0[3];
    int nnodes;
    struct TreeNode *nodes;
    int f20;
    int root;
    int f28[2];
    int *words;
    int f40[2];
    short *syms;
};

int StarRecTree_Find(struct WordTree *tree, int count, int *phones) __asm__("FUN_08104216");

int StarRecTree_Find(struct WordTree *tree, int count, int *phones)
{
    struct TreeNode *nodes = tree->nodes;
    short *syms = tree->syms;
    int i = 0;
    int node;
    int pos;
    int last;
    short sym;

    if (tree->nnodes > 0) {
        node = tree->root;
        while (node >= 0) {
            pos = nodes[node].first;
            sym = syms[pos];
            last = sym < 0;
            if (last)
                sym = ~sym;
            if (sym == (short)phones[i]) {
                pos++;
                i++;
                while (!last && i < count) {
                    sym = syms[pos];
                    last = sym < 0;
                    if (last)
                        sym = ~sym;
                    if (sym != phones[i]) {
                        last = 0;
                        break;
                    }
                    i++;
                    pos++;
                }
                if (last && count == i && tree->words[node] >= 0)
                    return node;
                if (!last || nodes[node].child < 0)
                    return -1;
                node = nodes[node].child;
            } else {
                if (sym > (short)phones[i])
                    break;
                node = nodes[node].next;
            }
        }
    }
    return -1;
}
