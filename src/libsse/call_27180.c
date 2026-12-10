typedef struct {
    char pad[12];
    int f0c;
} Obj;

extern void fn_27180(Obj *o, void *b) __asm__("FUN_00027180");

void call_27180(Obj *o, void *b)
{
    if (o != 0 && o->f0c == 0)
        fn_27180(o, b);
}
