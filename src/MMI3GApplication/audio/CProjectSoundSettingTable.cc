/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceProjectSoundRange __asm__("d_09cd9238");
extern const char msgGetRange[] __asm__("s_0949a628");
extern const char msgGetRangeBad[] __asm__("s_0949a658");
extern const char msgClampMin[] __asm__("s_0949a680");
extern const char msgClampMax[] __asm__("s_0949a6a8");
extern const char msgClampBad[] __asm__("s_0949a6d0");
extern const char msgSetRange[] __asm__("s_0949a598");
extern const char msgSetRangeInv[] __asm__("s_0949a5c8");
extern const char msgSetRangeBad[] __asm__("s_0949a600");
extern const CHBTraceInfo traceProjectSoundSet __asm__("d_09cd922c");
extern const char msgInvert[] __asm__("s_0949a528");
extern const char msgKind[] __asm__("s_0949a560");
extern const CHBTraceInfo traceProjectSoundMap __asm__("d_09cd9244");
extern const char msgMapIn[] __asm__("s_0949a6f4");
extern const char msgMapBad[] __asm__("s_0949a738");
extern const char msgMapOut[] __asm__("s_0949a788");
extern const char msgToHmiIn[] __asm__("s_0949a7cc");
extern const char msgToHmiBad[] __asm__("s_0949a810");
extern const char msgToHmiOut[] __asm__("s_0949a860");

struct PSMgr;
extern PSMgr *g_psCheck __asm__("d_09a33538");
extern PSMgr *g_psNotify __asm__("d_09a3353c");
int psCheck(PSMgr *) __asm__("FUN_083681ac");
void psNotify(PSMgr *, int, unsigned short, void *, int) __asm__("FUN_08368ce0");

struct PSRange {
    short min;
    short max;
    short *table;
    int count;
};

struct PSTable {
    char pad[0x24c];
    PSRange range[36];
};

void psGetRange(PSTable *self, int id, short &min, short &max) __asm__("FUN_08377298");
void psGetRange(PSTable *self, int id, short &min, short &max)
{
    CHBTrace trace(&traceProjectSoundRange);
    if (id < 36) {
        min = self->range[id].min;
        max = self->range[id].max;
        trace.info(msgGetRange, id, min, max);
    } else {
        trace.error(msgGetRangeBad);
    }
}

short psClamp(PSTable *self, int id, short value) __asm__("FUN_08377324");
short psClamp(PSTable *self, int id, short value)
{
    CHBTrace trace(&traceProjectSoundRange);
    short result = value;
    if (id < 36) {
        if (self->range[id].min > value) {
            result = self->range[id].min;
            trace.info(msgClampMin, result, id);
        } else if (self->range[id].max < value) {
            result = self->range[id].max;
            trace.info(msgClampMax, result, id);
        }
    } else {
        trace.error(msgClampBad);
    }
    return result;
}

void psSetRange(PSTable *self, int id, short min, short max) __asm__("FUN_083771e8");
void psSetRange(PSTable *self, int id, short min, short max)
{
    CHBTrace trace(&traceProjectSoundRange);
    if (id < 36) {
        trace.info(msgSetRange, id, min, max);
        if (self->range[id].min < min)
            self->range[id].min = min;
        if (self->range[id].max > max)
            self->range[id].max = max;
        if (self->range[id].min > self->range[id].max)
            trace.error(msgSetRangeInv);
    } else {
        trace.error(msgSetRangeBad);
    }
}

struct PSValue {
    int kind;
    short *values;
};

struct PSEntry {
    short value;
    short pad[7];
};

struct PSSet {
    char pad[16];
    PSEntry entry[1];
};

void psApply(PSSet *self, const PSValue &v, int idx) __asm__("FUN_08377134");
void psApply(PSSet *self, const PSValue &v, int idx)
{
    CHBTrace trace(&traceProjectSoundSet);
    if (v.kind == 3) {
        if (g_psCheck && psCheck(g_psCheck)) {
            trace.info(msgInvert);
            v.values[idx] = -v.values[idx];
        }
    } else {
        trace.info(msgKind, v.kind);
    }
    psNotify(g_psNotify, v.kind, self->entry[v.kind].value, self, idx);
}

short psToAmp(PSTable *self, short value, int id) __asm__("FUN_083773f0");
short psToAmp(PSTable *self, short value, int id)
{
    CHBTrace trace(&traceProjectSoundMap);
    short result = value;
    trace.info(msgMapIn, id, value);
    if (self->range[id].table) {
        int n = self->range[id].count;
        if (value >= (short)n)
            result = self->range[id].table[n - 1];
        else if (value >= 0)
            result = self->range[id].table[(unsigned char)value];
        else
            result = self->range[id].table[0];
    } else {
        switch (id) {
        case 11:
        case 20:
        case 35:
            if (value != 0)
                result = 1;
            break;
        case 13:
        case 33:
        case 34:
            break;
        default:
            trace.error(msgMapBad);
        }
    }
    if (id == 3)
        result = -result;
    if (self->range[id].min > result)
        result = self->range[id].min;
    else if (self->range[id].max < result)
        result = self->range[id].max;
    trace.info(msgMapOut, id, result);
    return result;
}

short psToHmi(PSTable *self, short value, int id) __asm__("FUN_08377508");
short psToHmi(PSTable *self, short value, int id)
{
    CHBTrace trace(&traceProjectSoundMap);
    short result = value;
    trace.info(msgToHmiIn, id, value);
    unsigned char i = 0;
    if (id == 3)
        value = -value;
    if (self->range[id].table) {
        for (; i < (unsigned)self->range[id].count; i++) {
            result = i;
            if (self->range[id].table[i] >= value)
                break;
        }
    } else {
        switch (id) {
        case 11:
        case 20:
        case 35:
            if (value != 0)
                result = 1;
            else
                result = 0;
            break;
        case 13:
        case 14:
        case 15:
        case 33:
        case 34:
            result = value;
            break;
        default:
            result = value;
            trace.error(msgToHmiBad);
        }
    }
    trace.info(msgToHmiOut, id, result);
    return result;
}
