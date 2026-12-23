#include "scp.h"

typedef struct PaCoSlot {
    void *pkg;
    unsigned int *samples;
    int state;
} PaCoSlot;

typedef struct PaCo {
    StarRec_PAL_Mutex mutex;
    void (*cb)(void *pkg, void *arg);
    void *cbArg;
    unsigned int count;
    unsigned int channels;
    unsigned int head;
    unsigned int tail;
    unsigned int *open;
    unsigned int *stored;
    unsigned int *scratch;
    int a40;
    PaCoSlot *slots;
} PaCo;

int PaCo_Next(PaCo *paco, unsigned int *index) __asm__("FUN_00024ad0");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n);
void *StarRec_PAL_memset(void *d, int c, unsigned int n);
int PaCo_StoreSamplePackage(PaCo *p, void *pkg, unsigned int *samples);

int PaCo_StoreSamplePackage(PaCo *p, void *pkg, unsigned int *samples)
{
    int ret = 0;
    unsigned int sum = 0;
    int *pret = &ret;
    unsigned int used;
    unsigned int i;
    unsigned int *s;

    if (p == NULL || pkg == NULL || samples == p->scratch) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(p->mutex) != 0) {
        ret = 7;
    } else {
        s = samples;
        if (samples == NULL) {
            s = p->scratch;
        }
        for (i = 0; i < p->channels; i++) {
            sum += s[i];
        }
        if (sum == 0) {
            ret = 4;
        } else if (p->slots[p->head].state != 0) {
            ret = 5;
        } else {
            used = 0;
            for (i = 0; i < p->channels; i++) {
                if (p->open[i] < s[i]) {
                    s[i] -= p->open[i];
                    p->open[i] = 0;
                    used += s[i];
                    p->stored[i] += s[i];
                } else {
                    p->open[i] -= s[i];
                    s[i] = 0;
                }
            }
            if (used != 0 || p->cb == NULL) {
                StarRec_PAL_memcpy(p->slots[p->head].samples, s, p->channels * 4);
                p->slots[p->head].pkg = pkg;
                p->slots[p->head].state = 1;
                PaCo_Next(p, &p->head);
            } else {
                p->cb(pkg, p->cbArg);
            }
            StarRec_PAL_memset(s, 0, p->channels * 4);
        }
        if (StarRec_PAL_MutexSignal(p->mutex) != 0) {
            ret = 7;
        }
    }
    return *pret;
}
