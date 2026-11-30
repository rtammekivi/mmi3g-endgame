/* asmtree-cflags: -gcc=2.95 -O2 */
struct graph {
    char pad[0x58];
    unsigned params;
};

int MmSetGraphParams(struct graph *g, unsigned params)
{
    if (g == 0 || (params & ~1))
        return 22;
    g->params = params;
    return 0;
}
