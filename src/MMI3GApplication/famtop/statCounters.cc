/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
void signal09264578(char *m, int v) __asm__("FUN_0804992c");
void f09264578(char *self) __asm__("FUN_09264578");
void f09264578(char *self)
{
    int *a = *(int **)(self + 0x178);
    int i = *(int *)(*(char **)(self + 8) + 100);
    a[i + 16]++;
    signal09264578(self + 0x110, 1);
}

void f092645ac(char *self) __asm__("FUN_092645ac");
void f092645ac(char *self)
{
    int *a = *(int **)(self + 0x178);
    int i = *(int *)(*(char **)(self + 8) + 100);
    a[i + 20]++;
    signal09264578(self + 0x114, 1);
}
