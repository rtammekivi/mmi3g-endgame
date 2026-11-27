/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct graph_funcs;

extern const struct graph_funcs nvaudio_graph __asm__("d_0829bae4");
extern const struct graph_funcs a2dp_graph __asm__("d_0829bb1c");
extern const struct graph_funcs mixer_graph __asm__("d_0829bb6c");
extern const struct graph_funcs encoder_graph __asm__("d_0829bba8");

int graph_register(void *dll, const struct graph_funcs *funcs, void *opts) __asm__("FUN_08078b00");

int nvaudio_register_graphs(void *dll, void *opts) __asm__("FUN_08051c64");

int nvaudio_register_graphs(void *dll, void *opts)
{
    if (graph_register(dll, &nvaudio_graph, opts) || graph_register(dll, &a2dp_graph, opts)
        || graph_register(dll, &mixer_graph, opts) || graph_register(dll, &encoder_graph, opts))
        return -1;
    return 0;
}
