/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
extern "C" void _ZdlPv(void *p);

struct CNvmRenderManager {
    const void *vt;
    const void *vt2;
};

struct CNvmRenderManagerIpc;

extern CNvmRenderManagerIpc ipc_inst __asm__("d_08381be4");
extern const char irm_vt[] __asm__("d_082b1cd4");
extern const char cb_vt[] __asm__("d_082b1cb8");

void ipc_dtor1(CNvmRenderManagerIpc *p) __asm__("FUN_0810ef60");
int rm_set_callback(char *p, int x) __asm__("FUN_0810ee20");
void vipc_dtor1(char *p) __asm__("FUN_08110380");
void vipc_dtor0(char *p) __asm__("FUN_081106a0");
int vipc_run(char *p) __asm__("FUN_081109c0");

void ipc_inst_tcf(void) __asm__("FUN_081126c0");
void ipc_inst_tcf(void)
{
    ipc_dtor1(&ipc_inst);
}

void cb_nop2(void *p) __asm__("FUN_081126e0");
void cb_nop2(void *p)
{
}

void cb_nop4(void *p) __asm__("FUN_08112700");
void cb_nop4(void *p)
{
}

void rm_dtor1(CNvmRenderManager *p) __asm__("FUN_08112720");
void rm_dtor1(CNvmRenderManager *p)
{
    p->vt2 = cb_vt;
    p->vt = irm_vt;
}

void rm_dtor1_thunk(char *p) __asm__("FUN_08112740");
void rm_dtor1_thunk(char *p)
{
    rm_dtor1((CNvmRenderManager *)(p - 4));
}

void rm_dtor0(CNvmRenderManager *p) __asm__("FUN_08112760");
void rm_dtor0(CNvmRenderManager *p)
{
    p->vt2 = cb_vt;
    p->vt = irm_vt;
    _ZdlPv(p);
}

void rm_dtor0_thunk(char *p) __asm__("FUN_08112780");
void rm_dtor0_thunk(char *p)
{
    rm_dtor0((CNvmRenderManager *)(p - 4));
}

int rm_set_callback_thunk(char *p, int x) __asm__("FUN_081127a0");
int rm_set_callback_thunk(char *p, int x)
{
    return rm_set_callback(p - 4, x);
}

void vipc_dtor1_thunk(char *p) __asm__("FUN_081127c0");
void vipc_dtor1_thunk(char *p)
{
    vipc_dtor1(p - 4);
}

void vipc_dtor0_thunk(char *p) __asm__("FUN_081127e0");
void vipc_dtor0_thunk(char *p)
{
    vipc_dtor0(p - 4);
}

int vipc_run_thunk(char *p) __asm__("FUN_08112800");
int vipc_run_thunk(char *p)
{
    return vipc_run(p - 4);
}
