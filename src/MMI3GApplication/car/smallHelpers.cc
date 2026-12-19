/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct SLookupOwner;

struct SChime;

struct SSender {
    int pad[5];
    int handle;
    int enabled;
    int connected;
    char pad2[6];
    unsigned char flags[7];
};

struct SMsgBody {
    short pad[3];
    unsigned short id;
    int pad2;
    int value;
};
struct SMsg {
    int pad[5];
    SMsgBody body;
};
struct SDispatch5 {
    int pad[5];
    int enabled;
};
struct SDispatch {
    int pad[6];
    int enabled;
};
struct SFlags36 {
    char pad[36];
    unsigned char flags[7];
};

struct SFlags44 {
    char pad[44];
    unsigned char flags[7];
};

struct SFlags68 {
    char pad[68];
    unsigned char flags[7];
};

struct SValue36 {
    int pad[9];
    int value;
};

struct SPostTarget {
};

struct SPostOwner {
    char pad[0xa8];
    SPostTarget target;
};

struct SHandle {
    SHandle(const SHandle &other) : value(other.value) {}
    int value;
};

struct SHandleOwner {
    char pad[440];
    int id;
};

extern const unsigned char codeTable1[] __asm__("d_0966add8");
extern const unsigned char codeTable2[] __asm__("d_096775ec");
extern const unsigned char codeTable3[] __asm__("d_096786d4");
extern const unsigned char codeTable4[] __asm__("d_0967c250");
extern const unsigned char codeTable5[] __asm__("d_0967c258");
struct SState {
    char pad[60];
    int state;
    char pad2[36];
    int value;
};

extern const char modeName0[] __asm__("s_096696d0");
extern const char modeName1[] __asm__("s_096696c0");
extern const char modeName2[] __asm__("s_096696e0");
extern const char modeNameUnknown[] __asm__("s_096696ec");
struct SDirty {
    int pad[2];
    int a;
    int b;
    int c;
    int pad2[7];
    int d;
    int e;
    int f;
};

struct SDirtyTarget {
    char pad[200];
    SDirty dirty;
};

struct SDirtyOwner {
    int pad[4];
    SDirtyTarget *target;
    int pad2[4];
    int enabled;
};

extern const char unitText0[] __asm__("s_0966f240");
extern const char unitText1[] __asm__("d_0966f294");
extern const char unitText2[] __asm__("d_0966f298");
extern const char unitText3[] __asm__("d_0966f29c");
extern const char unitText4[] __asm__("d_0966f2a0");
extern const char *const unitTextUnknown __asm__("d_09a3bb10");
extern const char levelText0[] __asm__("s_09671c34");
extern const char levelText1[] __asm__("s_09671c40");
extern const char levelText2[] __asm__("s_09671bc8");
extern const char levelText3[] __asm__("s_09671c48");
extern const char levelText4[] __asm__("s_09671c50");
extern const char *const levelTextUnknown __asm__("d_09a3bb14");
extern const char sourceName0[] __asm__("s_09680178");
extern const char sourceName1[] __asm__("s_09680180");
extern const char sourceName2[] __asm__("s_09680188");
extern const char sourceName3[] __asm__("s_09680194");
extern const char sourceName4[] __asm__("s_0968019c");
extern const char sourceName5[] __asm__("d_096801a8");
extern const char sourceName6[] __asm__("s_096801ac");
extern const char sourceName7[] __asm__("s_096801b4");
extern const char sourceName8[] __asm__("s_096801bc");
extern const char sourceName9[] __asm__("s_096801c4");
extern const char sourceName10[] __asm__("s_096801cc");
extern const char sourceName11[] __asm__("s_096801d4");
extern const char sourceName12[] __asm__("s_096801dc");
extern const char *const sourceNameUnknown __asm__("d_09a3bb80");
extern int lastSendContext __asm__("d_09a3babc");
extern int chimeMode __asm__("d_09a3bb68");
extern unsigned char sequenceCounter __asm__("d_09a3bb00");

unsigned char lookupCode1(SLookupOwner *self, unsigned char *out, unsigned char v) __asm__("FUN_0884a1c8");
unsigned char lookupCode2(SLookupOwner *self, unsigned char *out, unsigned char v) __asm__("FUN_08869880");
unsigned char lookupCode3(SLookupOwner *self, unsigned char *out, unsigned char v) __asm__("FUN_0886c0b8");
unsigned char lookupCode4(SLookupOwner *self, unsigned char *out, unsigned char v) __asm__("FUN_0886f81c");
unsigned char lookupCode5(SLookupOwner *self, unsigned char *out, unsigned char v) __asm__("FUN_0886fae4");
const char *modeName(void *self, int mode) __asm__("FUN_0884a398");
void notifyState(SState *self, int a, int b) __asm__("FUN_088551e4");
void setValue(SState *self, const int &v) __asm__("FUN_08856b8c");
unsigned char stepOf(const unsigned char *value, const unsigned char *maxStep) __asm__("FUN_0886f7bc");
int combineFlags(void *self, int a, int b, int c) __asm__("FUN_0884ae14");
int toCode(unsigned int v) __asm__("FUN_08844404");
int mapIndex(void *self, unsigned int v) __asm__("FUN_088762fc");
void requestUpdate(SDirtyTarget *t, unsigned int mask) __asm__("FUN_09163cc4");
void markAllDirty(SDirtyOwner *self) __asm__("FUN_088776e4");
int remapCode(void *self, unsigned int v) __asm__("FUN_08845c5c");
const char *unitText(unsigned int v) __asm__("FUN_088576dc");
const char *levelText(unsigned int v) __asm__("FUN_0885c56c");
int remapMode(void *self, int v) __asm__("FUN_08876004");
bool isWideRange(void *self, const unsigned char *v) __asm__("FUN_08877998");
void splitFlags(void *self, unsigned char *a, unsigned char *b, unsigned char *c, unsigned int code) __asm__("FUN_08849784");
bool isKnownRange(void *self, const unsigned char *v) __asm__("FUN_0885a554");
int sameIndex(void *self, unsigned int v) __asm__("FUN_088765cc");
const char *sourceText(unsigned int v) __asm__("FUN_0887988c");
const char *sourceTextLong(unsigned int v) __asm__("FUN_088798f4");
int clearSetting1(int target, int value) __asm__("FUN_088479a8");
int clearSetting2(int target, int value) __asm__("FUN_08847a00");
int clearSetting3(int target, int value) __asm__("FUN_08847a58");
int clearSetting4(int target, int value) __asm__("FUN_08847ab0");
int clearSetting5(int target, int value) __asm__("FUN_08847b08");
int clearSetting6(int target, int value) __asm__("FUN_08847b60");
int clearSetting7(int target, int value) __asm__("FUN_08847bb8");
int clearSetting8(int target, int value) __asm__("FUN_08847c10");
int clearSetting9(int target, int value) __asm__("FUN_08847c68");
int clearSetting10(int target, int value) __asm__("FUN_08847cc0");
int clearSetting11(int target, int value) __asm__("FUN_08847d18");
int clearSetting12(int target, int value) __asm__("FUN_08847d70");
int clearSetting13(int target, int value) __asm__("FUN_08847dc8");
int clearSetting14(int target, int value) __asm__("FUN_08847e20");
int clearSetting15(int target, int value) __asm__("FUN_08847e78");
int clearSetting16(int target, int value) __asm__("FUN_08847ed0");
int clearSetting17(int target, int value) __asm__("FUN_08847f28");
int clearSetting18(int target, int value) __asm__("FUN_08847f80");
int clearSetting19(int target, int value) __asm__("FUN_08847fd8");
int clearSetting20(int target, int value) __asm__("FUN_08848030");
int clearSetting21(int target, int value) __asm__("FUN_08848088");
int clearSetting22(int target, int value) __asm__("FUN_088480e0");
int clearSetting23(int target, int value) __asm__("FUN_08848138");
int clearSetting24(int target, int value) __asm__("FUN_08848190");
int clearSetting25(int target, int value) __asm__("FUN_088481e8");
int clearSetting26(int target, int value) __asm__("FUN_08848240");
int clearSetting27(int target, int value) __asm__("FUN_08848298");
int clearSetting28(int target, int value) __asm__("FUN_088482f0");
int clearSetting29(int target, int value) __asm__("FUN_08848348");
int clearSetting30(int target, int value) __asm__("FUN_088483a0");
int clearSetting31(int target, int value) __asm__("FUN_088483f8");
int clearSetting32(int target, int value) __asm__("FUN_08848450");
int clearSetting33(int target, int value) __asm__("FUN_088484a8");
int clearSetting34(int target, int value) __asm__("FUN_08848500");
int clearSetting35(int target, int value) __asm__("FUN_08848558");
int clearSetting36(int target, int value) __asm__("FUN_088485b0");
int clearSetting37(int target, int value) __asm__("FUN_08848608");
int clearSetting38(int target, int value) __asm__("FUN_08848660");
int clearSetting39(int target, int value) __asm__("FUN_088486b8");
int clearSetting40(int target, int value) __asm__("FUN_08848710");
int clearSetting41(int target, int value) __asm__("FUN_08848768");
int clearSetting42(int target, int value) __asm__("FUN_088487c0");
int clearSetting43(int target, int value) __asm__("FUN_08848818");
int clearSetting44(int target, int value) __asm__("FUN_08848870");
int clearSetting45(int target, int value) __asm__("FUN_088488c8");
int clearSetting46(int target, int value) __asm__("FUN_08848920");
int clearSetting47(int target, int value) __asm__("FUN_08848978");
int clearSetting48(int target, int value) __asm__("FUN_088489d0");
int clearSetting49(int target, int value) __asm__("FUN_08848a28");
int clearSetting50(int target, int value) __asm__("FUN_08848a80");
int clearSetting51(int target, int value) __asm__("FUN_08848ad8");
int clearSetting52(int target, int value) __asm__("FUN_08848b30");
int clearSetting53(int target, int value) __asm__("FUN_08848b88");
int clearSetting54(int target, int value) __asm__("FUN_08848be0");
int clearSetting55(int target, int value) __asm__("FUN_08848c38");
int clearSetting56(int target, int value) __asm__("FUN_08848c90");
void handleA(SDispatch *self, int v) __asm__("FUN_0884cd2c");
void handleB(SDispatch *self, int v) __asm__("FUN_0884c4e8");
void dispatch(SDispatch *self, const SMsg &m) __asm__("FUN_0884d364");
void handle40d(SDispatch5 *self, int v) __asm__("FUN_08859ff0");
void handle435(SDispatch5 *self, int v) __asm__("FUN_0885a7d4");
void handle437(SDispatch5 *self, int v) __asm__("FUN_08859bb4");
void handle439(SDispatch5 *self, int v) __asm__("FUN_0885995c");
void handle445(SDispatch5 *self, int v) __asm__("FUN_0885a6b8");
void dispatch5(SDispatch5 *self, const SMsg &m) __asm__("FUN_0885adbc");
int isChimeAvailable(SChime *self) __asm__("FUN_0886eae8");
void playChimeOn(SChime *self, const unsigned char &v) __asm__("FUN_0886f24c");
void playChimeOff(SChime *self, const unsigned char &v) __asm__("FUN_0886f54c");
bool playChime(SChime *self, int on) __asm__("FUN_0886fb1c");
void clearSenderFlags(SSender *self) __asm__("FUN_0884b770");
int isSenderReady(SSender *self) __asm__("FUN_0884bc18");
int resolveHandle(int handle) __asm__("FUN_091e43c6");
void setKind(int target, int kind) __asm__("FUN_08848c38");
void commitTarget(int target, int a, int b) __asm__("FUN_08c5c738");
void sendKind(SSender *self, unsigned int kind, int a, int b, int c, int d) __asm__("FUN_0884a064");
void sendKind0(SSender *self, int a, int b, int c, int d, const int &context) __asm__("FUN_0884bf90");
void sendKind3(SSender *self, int a, int b, int c, int d) __asm__("FUN_0884bef8");
void sendKind2(SSender *self, int a, int b, int c, int d) __asm__("FUN_0884bf44");
void sendKind1(SSender *self, int a, int b, int c, int d) __asm__("FUN_0884bff8");
void clearFlags68(SFlags68 *self) __asm__("FUN_08854cd0");
void nextSequence() __asm__("FUN_08854d58");
void clearFlags44(SFlags44 *self) __asm__("FUN_08861f10");
void clearFlags36(SFlags36 *self) __asm__("FUN_088692e8");
bool hasValue(const SValue36 *self) __asm__("FUN_0886e188");
void handle(SHandleOwner *self, SHandle h) __asm__("FUN_0887c664");
void forwardIfOwner(SHandleOwner *self, int id, const SHandle &h) __asm__("FUN_0887cc6c");
void postTarget(SPostTarget *target, const int &a, const int &b) __asm__("FUN_091219c8");
void postDefault(SPostOwner *self) __asm__("FUN_0887cce8");

void clearSenderFlags(SSender *self)
{
    for (unsigned int i = 1; i < 7; i++)
        self->flags[i] = 0;
}

void clearFlags68(SFlags68 *self)
{
    for (unsigned int i = 1; i < 7; i++)
        self->flags[i] = 0;
}

void nextSequence()
{
    sequenceCounter = (sequenceCounter + 1) % 16;
}

void clearFlags44(SFlags44 *self)
{
    for (unsigned int i = 1; i < 7; i++)
        self->flags[i] = 0;
}

void clearFlags36(SFlags36 *self)
{
    for (unsigned int i = 1; i < 7; i++)
        self->flags[i] = 0;
}

bool hasValue(const SValue36 *self)
{
    if (self->value)
        return true;
    return false;
}

void forwardIfOwner(SHandleOwner *self, int id, const SHandle &h)
{
    if (id == self->id)
        handle(self, h);
}

void postDefault(SPostOwner *self)
{
    postTarget(&self->target, 1, 0);
}

unsigned char lookupCode1(SLookupOwner *self, unsigned char *out, unsigned char v)
{
    for (unsigned char i = 0; i < 8; i++) {
        if (codeTable1[i] == v) {
            *out = codeTable1[i];
            return *out;
        }
    }
    return *out;
}

unsigned char lookupCode2(SLookupOwner *self, unsigned char *out, unsigned char v)
{
    for (unsigned char i = 0; i < 8; i++) {
        if (codeTable2[i] == v) {
            *out = codeTable2[i];
            return *out;
        }
    }
    return *out;
}

unsigned char lookupCode3(SLookupOwner *self, unsigned char *out, unsigned char v)
{
    for (unsigned char i = 0; i < 7; i++) {
        if (codeTable3[i] == v) {
            *out = codeTable3[i];
            return *out;
        }
    }
    return *out;
}

unsigned char lookupCode4(SLookupOwner *self, unsigned char *out, unsigned char v)
{
    for (unsigned char i = 0; i < 7; i++) {
        if (codeTable4[i] == v) {
            *out = codeTable4[i];
            return *out;
        }
    }
    return *out;
}

unsigned char lookupCode5(SLookupOwner *self, unsigned char *out, unsigned char v)
{
    for (unsigned char i = 0; i < 3; i++) {
        if (codeTable5[i] == v) {
            *out = codeTable5[i];
            return *out;
        }
    }
    return *out;
}

const char *modeName(void *self, int mode)
{
    switch (mode) {
    case 0:
        return modeName0;
    case 1:
        return modeName1;
    case 2:
        return modeName2;
    default:
        return modeNameUnknown;
    }
}

void setValue(SState *self, const int &v)
{
    self->value = v;
    if (self->state == 1)
        notifyState(self, -1, 0);
}

unsigned char stepOf(const unsigned char *value, const unsigned char *maxStep)
{
    if (*value == 0)
        return 1;
    int step = (*value - 1) / 15;
    if (step <= *maxStep)
        return step + 1;
    return 0xff;
}

int combineFlags(void *self, int a, int b, int c)
{
    if (a) {
        if (b)
            return c ? 7 : 3;
        return c ? 1 : 2;
    }
    if (b)
        return c ? 5 : 4;
    return c ? 6 : 0;
}

int toCode(unsigned int v)
{
    switch (v) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        return 6;
    case 7:
        return 7;
    default:
        return 0;
    }
}

int mapIndex(void *self, unsigned int v)
{
    switch (v) {
    case 0:
        return 1;
    case 1:
        return 2;
    case 2:
        return 3;
    case 3:
        return 4;
    case 4:
        return 6;
    case 5:
        return 7;
    case 6:
        return 5;
    default:
        return 0;
    }
}

void markAllDirty(SDirtyOwner *self)
{
    if (self->enabled && self->target) {
        SDirty &t = self->target->dirty;
        t.a = 1;
        t.b = 1;
        t.c = 1;
        t.d = 1;
        t.e = 1;
        t.f = 1;
        requestUpdate(self->target, 0xc0000006);
    }
}

int remapCode(void *self, unsigned int v)
{
    switch (v) {
    case 0:
        return 0;
    case 1:
        return 5;
    case 2:
        return 1;
    case 3:
        return 3;
    case 4:
        return 2;
    case 5:
        return 6;
    case 6:
        return 4;
    case 7:
        return 7;
    default:
        return 0;
    }
}

const char *unitText(unsigned int v)
{
    switch (v) {
    case 0:
        return unitText0;
    case 1:
        return unitText1;
    case 2:
        return unitText2;
    case 3:
        return unitText3;
    case 4:
        return unitText4;
    default:
        return unitTextUnknown;
    }
}

const char *levelText(unsigned int v)
{
    switch (v) {
    case 0:
        return levelText0;
    case 1:
        return levelText1;
    case 2:
        return levelText2;
    case 3:
        return levelText3;
    case 4:
        return levelText4;
    default:
        return levelTextUnknown;
    }
}

int remapMode(void *self, int v)
{
    switch (v) {
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        return 2;
    case 4:
        return 3;
    case 5:
        return 6;
    case 6:
        return 4;
    case 7:
        return 5;
    case 8:
    case 9:
    case 10:
        return 0;
    default:
        return 0;
    }
}

bool isWideRange(void *self, const unsigned char *v)
{
    switch (*v) {
    case 0:
        return true;
    case 1:
        return true;
    case 2:
        return true;
    case 3:
        return true;
    case 13:
        return true;
    case 14:
        return true;
    case 15:
        return true;
    default:
        return false;
    }
}

void splitFlags(void *self, unsigned char *a, unsigned char *b, unsigned char *c, unsigned int code)
{
    switch (code) {
    case 0:
        *a = 0;
        *b = 0;
        *c = 0;
        break;
    case 1:
        *a = 1;
        *b = 0;
        *c = 1;
        break;
    case 2:
        *a = 1;
        *b = 0;
        *c = 0;
        break;
    case 3:
        *a = 1;
        *b = 1;
        *c = 0;
        break;
    case 4:
        *a = 0;
        *b = 1;
        *c = 0;
        break;
    case 5:
        *a = 0;
        *b = 1;
        *c = 1;
        break;
    case 6:
        *a = 0;
        *b = 0;
        *c = 1;
        break;
    case 7:
        *a = 1;
        *b = 1;
        *c = 1;
        break;
    }
}

bool isKnownRange(void *self, const unsigned char *v)
{
    switch (*v) {
    case 0:
        return true;
    case 1:
        return true;
    case 2:
        return true;
    case 3:
        return true;
    case 16:
        return true;
    case 17:
        return true;
    case 18:
        return true;
    case 13:
        return true;
    case 14:
        return true;
    case 15:
        return true;
    default:
        return false;
    }
}

int sameIndex(void *self, unsigned int v)
{
    switch (v) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    default:
        return 0;
    }
}

const char *sourceText(unsigned int v)
{
    switch (v) {
    case 0:
        return sourceName0;
    case 1:
        return sourceName1;
    case 2:
        return sourceName2;
    case 3:
        return sourceName3;
    case 4:
        return sourceName4;
    case 5:
        return sourceName5;
    default:
        return sourceNameUnknown;
    }
}

const char *sourceTextLong(unsigned int v)
{
    switch (v) {
    case 0:
        return sourceName0;
    case 1:
        return sourceName3;
    case 2:
        return sourceName2;
    case 3:
        return sourceName1;
    case 4:
        return sourceName6;
    case 5:
        return sourceName7;
    case 6:
        return sourceName8;
    case 7:
        return sourceName9;
    case 8:
        return sourceName10;
    case 9:
        return sourceName11;
    case 10:
        return sourceName12;
    default:
        return sourceNameUnknown;
    }
}

void sendKind3(SSender *self, int a, int b, int c, int d)
{
    if (isSenderReady(self) == 1)
        sendKind(self, 3, a, b, c, d);
}

void sendKind2(SSender *self, int a, int b, int c, int d)
{
    if (isSenderReady(self) == 1)
        sendKind(self, 2, a, b, c, d);
}

void sendKind1(SSender *self, int a, int b, int c, int d)
{
    if (isSenderReady(self) == 1)
        sendKind(self, 1, a, b, c, d);
}

void sendKind(SSender *self, unsigned int kind, int a, int b, int c, int d)
{
    int target = resolveHandle(self->handle);
    switch (kind) {
    case 0:
        setKind(target, 0);
        break;
    case 1:
        setKind(target, 1);
        break;
    case 2:
        setKind(target, 2);
        break;
    case 3:
        setKind(target, 3);
        break;
    }
    commitTarget(target, 0, 55);
}

int isSenderReady(SSender *self)
{
    if (!self->enabled || !self->connected)
        return 0;
    int target = resolveHandle(self->handle);
    clearSetting1(target, 0);
    clearSetting2(target, 0);
    clearSetting3(target, 0);
    clearSetting4(target, 0);
    clearSetting5(target, 0);
    clearSetting6(target, 0);
    clearSetting7(target, 0);
    clearSetting8(target, 0);
    clearSetting9(target, 15);
    clearSetting10(target, 0);
    clearSetting11(target, 0);
    clearSetting12(target, 0);
    clearSetting13(target, 0);
    clearSetting14(target, 0);
    clearSetting15(target, 15);
    clearSetting16(target, 0);
    clearSetting17(target, 0);
    clearSetting18(target, 0);
    clearSetting19(target, 0);
    clearSetting20(target, 0);
    clearSetting21(target, 0);
    clearSetting22(target, 0);
    clearSetting23(target, 0);
    clearSetting24(target, 0);
    clearSetting25(target, 0);
    clearSetting26(target, 0);
    clearSetting27(target, 0);
    clearSetting28(target, 0);
    clearSetting29(target, 0);
    clearSetting30(target, 0);
    clearSetting31(target, 0);
    clearSetting32(target, 0);
    clearSetting33(target, 0);
    clearSetting34(target, 0);
    clearSetting35(target, 0);
    clearSetting36(target, 0);
    clearSetting37(target, 0);
    clearSetting38(target, 0);
    clearSetting39(target, 0);
    clearSetting40(target, 0);
    clearSetting41(target, 0);
    clearSetting42(target, 0);
    clearSetting43(target, 0);
    clearSetting44(target, 0);
    clearSetting45(target, 0);
    clearSetting46(target, 0);
    clearSetting47(target, 0);
    clearSetting48(target, 0);
    clearSetting49(target, 0);
    clearSetting50(target, 0);
    clearSetting51(target, 0);
    clearSetting52(target, 0);
    clearSetting53(target, 0);
    clearSetting54(target, 0);
    clearSetting55(target, 0);
    clearSetting56(target, 0);
    clearSenderFlags(self);
    return 1;
}

void dispatch(SDispatch *self, const SMsg &m)
{
    if (self->enabled == 1) {
        const SMsgBody &b = m.body;
        switch (b.id) {
        case 0x0405:
            handleA(self, b.value);
            break;
        case 0x0409:
            handleB(self, b.value);
            break;
        }
    }
}

void sendKind0(SSender *self, int a, int b, int c, int d, const int &context)
{
    lastSendContext = context;
    if (isSenderReady(self) == 1)
        sendKind(self, 0, a, b, c, d);
}

bool playChime(SChime *self, int on)
{
    if (isChimeAvailable(self)) {
        if (chimeMode == 2 || chimeMode == 3) {
            if (on)
                playChimeOn(self, 4);
            else
                playChimeOff(self, 5);
            return true;
        }
    }
    return false;
}

void dispatch5(SDispatch5 *self, const SMsg &m)
{
    if (self->enabled == 1) {
        const SMsgBody &b = m.body;
        switch (b.id) {
        case 0x040d:
            handle40d(self, b.value);
            break;
        case 0x0435:
            handle435(self, b.value);
            break;
        case 0x0437:
            handle437(self, b.value);
            break;
        case 0x0439:
            handle439(self, b.value);
            break;
        case 0x0445:
            handle445(self, b.value);
            break;
        }
    }
}
