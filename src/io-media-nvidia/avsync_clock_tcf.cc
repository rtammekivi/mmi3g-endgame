/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdaPv=0x08045984 */
struct gt_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern gt_trace gt_trace_obj __asm__("d_083807ac");
extern char gt_mutex_obj __asm__("d_08380ee0");

extern "C" void _ZdaPv(void *p);
void gt_mutex_destroy(void *m) __asm__("FUN_08165400");

void gt_trace_tcf(void) __asm__("FUN_082267e0");
void gt_trace_tcf(void)
{
    if (gt_trace_obj.buf)
        _ZdaPv(gt_trace_obj.buf);
}

void gt_mutex_tcf(void) __asm__("FUN_08226820");
void gt_mutex_tcf(void)
{
    gt_mutex_destroy(&gt_mutex_obj);
}
