typedef struct {
    char pad[124];
    struct {
        char pad[32];
        void *f32;
    } sub;
    char pad2[0xc8 - 124 - 36];
    void *fc8;
} Obj;

int clear_vec2(void *b);
void clear_flags(void *o);

int clear_bufs(Obj *o)
{
    int ret = 0;

    if (o == 0)
        ret = 0x102;
    else {
        clear_vec2(o->sub.f32);
        clear_vec2(o->fc8);
        clear_flags(o);
    }
    return ret;
}
