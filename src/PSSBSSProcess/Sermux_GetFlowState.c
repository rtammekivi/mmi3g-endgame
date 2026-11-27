/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void Sermux_GetFlowState(void *p, unsigned int len, int cmd, unsigned char *out) __asm__("FUN_0815e66a");

void Sermux_GetFlowState(void *p, unsigned int len, int cmd, unsigned char *out)
{
    if ((cmd != 0 && len <= 5) || (cmd == 0 && len <= 3))
        *out = 0;
    else
        *out = 0;
}
