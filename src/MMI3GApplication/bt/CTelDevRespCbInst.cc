/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CTelPostMsg4 {
public:
    virtual ~CTelPostMsg4();
    char m_4[0];
    int m_f;
};

void telSetHandle(char *handle, int v) __asm__("FUN_0806f7f0");

typedef void (*TelCbFn)(char *handle, int *value, int a);
typedef void (*TelCbFn2)(char *handle, int *value);

extern const char f0848f574[] __asm__("s_095244e4");
void resp0848f574(char *self, int a, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_0848f574");

void resp0848f574(char *self, int a, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(240, f0848f574);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 188;
    int value = flag ? 5 : *p;
    (*(TelCbFn *)(cbs + 52))(self + 20, &value, a);
    if (m)
        delete m;
}

extern const char f0848f670[] __asm__("s_095244e4");
void resp0848f670(char *self, int a, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_0848f670");

void resp0848f670(char *self, int a, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(297, f0848f670);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 188;
    int value = flag ? 5 : *p;
    (*(TelCbFn *)(cbs + 60))(self + 20, &value, a);
    if (m)
        delete m;
}

extern const char f0848f870[] __asm__("s_095244e4");
void resp0848f870(char *self, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_0848f870");

void resp0848f870(char *self, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(345, f0848f870);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 252;
    int value = flag ? 5 : *p;
    (*(TelCbFn2 *)(cbs + 4))(self + 20, &value);
    if (m)
        delete m;
}

extern const char f0848f964[] __asm__("s_095244e4");
void resp0848f964(char *self, int a, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_0848f964");

void resp0848f964(char *self, int a, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(369, f0848f964);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 252;
    int value = flag ? 5 : *p;
    (*(TelCbFn *)(cbs + 8))(self + 20, &value, a);
    if (m)
        delete m;
}

extern const char f0848fa60[] __asm__("s_095244e4");
void resp0848fa60(char *self, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_0848fa60");

void resp0848fa60(char *self, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(393, f0848fa60);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 252;
    int value = flag ? 5 : *p;
    (*(TelCbFn2 *)(cbs + 12))(self + 20, &value);
    if (m)
        delete m;
}

extern const char f0848fb4c[] __asm__("s_095244e4");
void resp0848fb4c(char *self, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_0848fb4c");

void resp0848fb4c(char *self, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(417, f0848fb4c);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 252;
    int value = flag ? 5 : *p;
    (*(TelCbFn2 *)(cbs + 16))(self + 20, &value);
    if (m)
        delete m;
}

extern const char f0848fc40[] __asm__("s_095244e4");
void resp0848fc40(char *self, int a, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_0848fc40");

void resp0848fc40(char *self, int a, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(441, f0848fc40);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 252;
    int value = flag ? 5 : *p;
    (*(TelCbFn *)(cbs + 20))(self + 20, &value, a);
    if (m)
        delete m;
}

extern const char f0848fe5c[] __asm__("s_095244e4");
void resp0848fe5c(char *self, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_0848fe5c");

void resp0848fe5c(char *self, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(522, f0848fe5c);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 252;
    int value = flag ? 5 : *p;
    (*(TelCbFn2 *)(cbs + 32))(self + 20, &value);
    if (m)
        delete m;
}

extern const char f0848ff64[] __asm__("s_095244e4");
void resp0848ff64(char *self, int a, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_0848ff64");

void resp0848ff64(char *self, int a, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(546, f0848ff64);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 252;
    int value = flag ? 5 : *p;
    (*(TelCbFn *)(cbs + 36))(self + 20, &value, a);
    if (m)
        delete m;
}

extern const char f08490060[] __asm__("s_095244e4");
void resp08490060(char *self, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_08490060");

void resp08490060(char *self, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(570, f08490060);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 252;
    int value = flag ? 5 : *p;
    (*(TelCbFn2 *)(cbs + 40))(self + 20, &value);
    if (m)
        delete m;
}

extern const char f08490154[] __asm__("s_095244e4");
void resp08490154(char *self, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_08490154");

void resp08490154(char *self, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(594, f08490154);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 252;
    int value = flag ? 5 : *p;
    (*(TelCbFn2 *)(cbs + 44))(self + 20, &value);
    if (m)
        delete m;
}

extern const char f08490248[] __asm__("s_095244e4");
void resp08490248(char *self, int a, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_08490248");

void resp08490248(char *self, int a, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(618, f08490248);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 252;
    int value = flag ? 5 : *p;
    (*(TelCbFn *)(cbs + 48))(self + 20, &value, a);
    if (m)
        delete m;
}

extern const char f0849044c[] __asm__("s_095244e4");
void resp0849044c(char *self, int a, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_0849044c");

void resp0849044c(char *self, int a, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(699, f0849044c);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 252;
    int value = flag ? 5 : *p;
    (*(TelCbFn *)(cbs + 60))(self + 20, &value, a);
    if (m)
        delete m;
}

extern const char f08490658[] __asm__("s_095244e4");
void resp08490658(char *self, int a, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_08490658");

void resp08490658(char *self, int a, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(747, f08490658);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 316;
    int value = flag ? 5 : *p;
    (*(TelCbFn *)(cbs + 4))(self + 20, &value, a);
    if (m)
        delete m;
}

extern const char f08490754[] __asm__("s_095244e4");
void resp08490754(char *self, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_08490754");

void resp08490754(char *self, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(771, f08490754);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 316;
    int value = flag ? 5 : *p;
    (*(TelCbFn2 *)(cbs + 8))(self + 20, &value);
    if (m)
        delete m;
}

extern const char f08490848[] __asm__("s_095244e4");
void resp08490848(char *self, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_08490848");

void resp08490848(char *self, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(795, f08490848);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 316;
    int value = flag ? 5 : *p;
    (*(TelCbFn2 *)(cbs + 12))(self + 20, &value);
    if (m)
        delete m;
}

extern const char f08490934[] __asm__("s_095244e4");
void resp08490934(char *self, int a, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_08490934");

void resp08490934(char *self, int a, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(819, f08490934);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 316;
    int value = flag ? 5 : *p;
    (*(TelCbFn *)(cbs + 16))(self + 20, &value, a);
    if (m)
        delete m;
}

extern const char f08490a30[] __asm__("s_095244e4");
void resp08490a30(char *self, int a, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_08490a30");

void resp08490a30(char *self, int a, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(876, f08490a30);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 316;
    int value = flag ? 5 : *p;
    (*(TelCbFn *)(cbs + 24))(self + 20, &value, a);
    if (m)
        delete m;
}

extern const char f08490b34[] __asm__("s_095244e4");
void resp08490b34(char *self, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_08490b34");

void resp08490b34(char *self, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(900, f08490b34);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 316;
    int value = flag ? 5 : *p;
    (*(TelCbFn2 *)(cbs + 28))(self + 20, &value);
    if (m)
        delete m;
}

extern const char f08490c28[] __asm__("s_095244e4");
void resp08490c28(char *self, int a, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_08490c28");

void resp08490c28(char *self, int a, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(924, f08490c28);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 316;
    int value = flag ? 5 : *p;
    (*(TelCbFn *)(cbs + 32))(self + 20, &value, a);
    if (m)
        delete m;
}

extern const char f08490d24[] __asm__("s_095244e4");
void resp08490d24(char *self, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_08490d24");

void resp08490d24(char *self, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(948, f08490d24);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 316;
    int value = flag ? 5 : *p;
    (*(TelCbFn2 *)(cbs + 36))(self + 20, &value);
    if (m)
        delete m;
}

extern const char f08490e10[] __asm__("s_095244e4");
void resp08490e10(char *self, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_08490e10");

void resp08490e10(char *self, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(972, f08490e10);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 316;
    int value = flag ? 5 : *p;
    (*(TelCbFn2 *)(cbs + 40))(self + 20, &value);
    if (m)
        delete m;
}

extern const char f08490f0c[] __asm__("s_095244e4");
void resp08490f0c(char *self, int a, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_08490f0c");

void resp08490f0c(char *self, int a, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(996, f08490f0c);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 316;
    int value = flag ? 5 : *p;
    (*(TelCbFn *)(cbs + 44))(self + 20, &value, a);
    if (m)
        delete m;
}

extern const char f0849112c[] __asm__("s_095244e4");
void resp0849112c(char *self, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_0849112c");

void resp0849112c(char *self, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(1077, f0849112c);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 316;
    int value = flag ? 5 : *p;
    (*(TelCbFn2 *)(cbs + 56))(self + 20, &value);
    if (m)
        delete m;
}

extern const char f08491238[] __asm__("s_095244e4");
void resp08491238(char *self, int a, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_08491238");

void resp08491238(char *self, int a, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(1101, f08491238);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 316;
    int value = flag ? 5 : *p;
    (*(TelCbFn *)(cbs + 60))(self + 20, &value, a);
    if (m)
        delete m;
}

extern const char f08491430[] __asm__("s_095244e4");
void resp08491430(char *self, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_08491430");

void resp08491430(char *self, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(1149, f08491430);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 380;
    int value = flag ? 5 : *p;
    (*(TelCbFn2 *)(cbs + 4))(self + 20, &value);
    if (m)
        delete m;
}

extern const char f08491728[] __asm__("s_095244e4");
void resp08491728(char *self, int a, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_08491728");

void resp08491728(char *self, int a, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(1227, f08491728);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 380;
    int value = flag ? 5 : *p;
    (*(TelCbFn *)(cbs + 16))(self + 20, &value, a);
    if (m)
        delete m;
}

extern const char f0849191c[] __asm__("s_095244e4");
void resp0849191c(char *self, int a, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_0849191c");

void resp0849191c(char *self, int a, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(1275, f0849191c);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 380;
    int value = flag ? 5 : *p;
    (*(TelCbFn *)(cbs + 24))(self + 20, &value, a);
    if (m)
        delete m;
}

extern const char f08491a20[] __asm__("s_095244e4");
void resp08491a20(char *self, int a, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_08491a20");

void resp08491a20(char *self, int a, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(1299, f08491a20);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 380;
    int value = flag ? 5 : *p;
    (*(TelCbFn *)(cbs + 28))(self + 20, &value, a);
    if (m)
        delete m;
}

extern const char f08491b24[] __asm__("s_095244e4");
void resp08491b24(char *self, int a, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_08491b24");

void resp08491b24(char *self, int a, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(1323, f08491b24);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 380;
    int value = flag ? 5 : *p;
    (*(TelCbFn *)(cbs + 32))(self + 20, &value, a);
    if (m)
        delete m;
}

extern const char f08491d38[] __asm__("s_095244e4");
void resp08491d38(char *self, int a, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_08491d38");

void resp08491d38(char *self, int a, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(1396, f08491d38);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 380;
    int value = flag ? 5 : *p;
    (*(TelCbFn *)(cbs + 36))(self + 20, &value, a);
    if (m)
        delete m;
}

extern const char f08491e48[] __asm__("s_095244e4");
void resp08491e48(char *self, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_08491e48");

void resp08491e48(char *self, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(1420, f08491e48);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 380;
    int value = flag ? 5 : *p;
    (*(TelCbFn2 *)(cbs + 40))(self + 20, &value);
    if (m)
        delete m;
}

extern const char f08491f54[] __asm__("s_095244e4");
void resp08491f54(char *self, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_08491f54");

void resp08491f54(char *self, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(1444, f08491f54);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 380;
    int value = flag ? 5 : *p;
    (*(TelCbFn2 *)(cbs + 44))(self + 20, &value);
    if (m)
        delete m;
}

extern const char f0849205c[] __asm__("s_095244e4");
void resp0849205c(char *self, int a, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_0849205c");

void resp0849205c(char *self, int a, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(1468, f0849205c);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 380;
    int value = flag ? 5 : *p;
    (*(TelCbFn *)(cbs + 48))(self + 20, &value, a);
    if (m)
        delete m;
}

extern const char f08492160[] __asm__("s_095244e4");
void resp08492160(char *self, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_08492160");

void resp08492160(char *self, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(1492, f08492160);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 380;
    int value = flag ? 5 : *p;
    (*(TelCbFn2 *)(cbs + 52))(self + 20, &value);
    if (m)
        delete m;
}

extern const char f0849225c[] __asm__("s_095244e4");
void resp0849225c(char *self, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_0849225c");

void resp0849225c(char *self, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(1516, f0849225c);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 380;
    int value = flag ? 5 : *p;
    (*(TelCbFn2 *)(cbs + 56))(self + 20, &value);
    if (m)
        delete m;
}

extern const char f08492350[] __asm__("s_095244e4");
void resp08492350(char *self, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_08492350");

void resp08492350(char *self, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(1541, f08492350);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 380;
    int value = flag ? 5 : *p;
    (*(TelCbFn2 *)(cbs + 60))(self + 20, &value);
    if (m)
        delete m;
}

extern const char f0849254c[] __asm__("s_095244e4");
void resp0849254c(char *self, int a, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_0849254c");

void resp0849254c(char *self, int a, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(1589, f0849254c);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 444;
    int value = flag ? 5 : *p;
    (*(TelCbFn *)(cbs + 4))(self + 20, &value, a);
    if (m)
        delete m;
}

extern const char f0849265c[] __asm__("s_095244e4");
void resp0849265c(char *self, int a, const int *p, int flag, CTelPostMsg4 *m) __asm__("FUN_0849265c");

void resp0849265c(char *self, int a, const int *p, int flag, CTelPostMsg4 *m)
{
    if (m == 0)
        hbAssertFailed(1612, f0849265c);
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + 444;
    int value = flag ? 5 : *p;
    (*(TelCbFn *)(cbs + 8))(self + 20, &value, a);
    if (m)
        delete m;
}
