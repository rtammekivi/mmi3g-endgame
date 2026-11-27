/* asmtree-cflags: -O2 */
struct graph {
    char pad[0x5c];
    int error;
};

int MmGetGraphError(struct graph *g)
{
    return g->error;
}
