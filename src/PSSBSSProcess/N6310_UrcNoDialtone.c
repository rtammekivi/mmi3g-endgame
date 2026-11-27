/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct N6310 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x384 - 0x8];
    char ind[4];
};

int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");

void N6310_UrcNoDialtone(struct N6310 *h, char **line, int *status) __asm__("FUN_08177d40");

void N6310_UrcNoDialtone(struct N6310 *h, char **line, int *status)
{
    GPhoneSrv_SelectLine(h->srv, 3);
    GPhoneInd_AtStart(h->ind);
}
