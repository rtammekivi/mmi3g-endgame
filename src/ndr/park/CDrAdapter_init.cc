void setParamF(int id, float v) __asm__("FUN_08071a0c");
void setParamI(int id, int v) __asm__("FUN_08071c04");

static inline float cfgFloat(int id, float def)
{
    CValue v(rootObject()->member(id)->value(-1));
    if (v.type() == 8)
        return v.floatValue();
    return def;
}

static inline int cfgInt(int id, int def)
{
    CValue v(rootObject()->member(id)->value(-1));
    if (v.type() == 6)
        return v.intValue();
    return def;
}

void CDrAdapter::Init()
{
    float p100 = cfgFloat(0x205c6, 2.0f);
    int p101 = cfgInt(0x205c7, 0);
    int p200 = cfgInt(0x205c8, 2);
    int p201 = cfgInt(0x205c9, 0);
    int p202 = cfgInt(0x205ca, 90);
    int p203 = cfgInt(0x205cb, 15);
    int p204 = cfgInt(0x205cc, 0);
    int p300 = cfgInt(0x205cd, 1);
    int p301 = cfgInt(0x205ce, 0);
    int p302 = cfgInt(0x205cf, 25);
    int p303 = cfgInt(0x205d0, 20);
    int p304 = cfgInt(0x205d1, 5);
    int p400 = cfgInt(0x205d2, 5);
    int p401 = cfgInt(0x205d3, 3);
    float p305 = cfgFloat(0x205d4, 0.0f);
    int p306 = cfgInt(0x205d5, 0);
    float p307 = cfgFloat(0x205d6, 25.0f);
    int p308 = cfgInt(0x205d7, 0);
    int p309 = cfgInt(0x205d8, 0);
    float p402 = cfgFloat(0x205d9, 0.0f);
    float p403 = cfgFloat(0x205da, 1.0f);
    float p404 = cfgFloat(0x205db, 1.0f);
    setParamF(100, p100);
    setParamI(101, p101);
    setParamI(200, p200);
    setParamI(201, p201);
    setParamI(202, p202);
    setParamI(203, p203);
    setParamI(204, p204);
    setParamI(300, p300);
    setParamI(301, p301);
    setParamI(302, p302);
    setParamI(303, p303);
    setParamI(304, p304);
    setParamF(305, p305);
    setParamI(306, p306);
    setParamF(307, p307);
    setParamI(308, p308);
    setParamI(309, p309);
    setParamI(400, p400);
    setParamI(401, p401);
    setParamF(402, p402);
    setParamF(403, p403);
    setParamF(404, p404);
}
