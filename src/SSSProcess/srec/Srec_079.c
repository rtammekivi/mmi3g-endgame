/* asmtree-cflags: -gcc=3.4 -O0 */

void Srec_079(int v0, int v4, int v8, int v12, int v48) __asm__("FUN_080bf344");

void Srec_079(int v0, int v4, int v8, int v12, int v48)
{
    char v16;
    int v20;
    int v24;
    int v28;
    char v32;
    char v33;
    int v36;
    v16 = 0;
    v32 = 47;
    v33 = 95;
    v36 = 0;
    if (*(char *)v0 != v32) goto L80bf494;
    *(char *)v8 = 40;
    v36 = 0;
    v24 = 0;
    v28 = 1;
    v20 = 1;
L80bf398:
    if (*(char *)(v0 + v20) == v16) goto L80bf44c;
    if ((*(char *)(v0 + v20) != v33) && (v36 == 0)) {
        *(char *)(v4 + v24) = *(char *)(v0 + v20);
        v24 = (v24 + 1);
    } else {
        if (*(char *)(v0 + v20) == v33) {
            v36 = (v36 + 1);
            if (v36 == 2) {
                *(char *)(v8 + v28) = *(char *)(v0 + v20);
                v28 = (v28 + 1);
            }
            goto L80bf442;
        }
        if ((v36 > 0) && (v36 <= 2)) {
            *(char *)(v8 + v28) = *(char *)(v0 + v20);
            v28 = (v28 + 1);
        }
    }
L80bf442:
    v20 = (v20 + 1);
    goto L80bf398;
L80bf44c:
    *(char *)(v8 + v28) = 41;
    v28 = (v28 + 1);
    *(int *)v12 = v24++;
    *(int *)v48 = v28++;
    *(char *)(v8 + v28) = 0;
    *(char *)(v4 + v24) = 0;
    return;
L80bf494:
    *(int *)v12 = 0;
    *(int *)v48 = 0;
}
