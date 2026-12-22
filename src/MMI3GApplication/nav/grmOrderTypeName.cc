/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern const char s_rpDeviationcalculatestart[] __asm__("s_0941adcc");
extern const char s_riGetrouteinfoStart[] __asm__("s_0941adec");
extern const char s_riGetrouteinfoResult[] __asm__("s_0941adb0");
extern const char s_riGetavailablerouteinfoStart[] __asm__("s_0941b0b8");
extern const char s_riGetavailablerouteinfoResult[] __asm__("s_0941ae08");
extern const char s_riGetrouteinfodescriptionStart[] __asm__("s_0941ae2c");
extern const char s_riGetrouteinfodescriptionResult[] __asm__("s_0941ad88");
extern const char s_riRouteinfochangedResult[] __asm__("s_0941ae9c");
extern const char s_riTripdestinationinfoResult[] __asm__("s_0941ae78");
extern const char s_riTripdestinationdetailinfoResult[] __asm__("s_0941aebc");
extern const char s_rpDeviationsegmentsgetStart[] __asm__("s_0941ae54");
extern const char s_rpDeviationsegmentsgetResult[] __asm__("s_0941b0dc");
extern const char s_rpRoutecalculateStart[] __asm__("s_0941aee4");
extern const char s_rpRoutecalculateResult[] __asm__("s_0941af00");
extern const char s_riGetroutesectionsStart[] __asm__("s_0941ad68");
extern const char s_riGetroutesectionsResult[] __asm__("s_0941b100");
extern const char s_riNewroutesectionenteredStart[] __asm__("s_0941af64");
extern const char s_riNewroutesectionenteredResult[] __asm__("s_0941af88");
extern const char s_riRoutesectionchangedStart[] __asm__("s_0941af40");
extern const char s_riRoutesectionchangedResult[] __asm__("s_0941b120");
extern const char s_rpReordertripdefinitionStart[] __asm__("s_0941afb0");
extern const char s_rpReordertripdefinitionResult[] __asm__("s_0941afd4");
extern const char s_rpDistancetimeinfoStart[] __asm__("s_0941af20");
extern const char s_rpDistancetimeinfoResult[] __asm__("s_0941b144");
extern const char s_mrdGetsegmentsStart[] __asm__("s_0941b018");
extern const char s_mrdGetsegmentsResult[] __asm__("s_0941b034");
extern const char s_mrdSegmentchangedStart[] __asm__("s_0941aff8");
extern const char s_mrdSegmentchangedResult[] __asm__("s_0941b074");
extern const char s_posVicinitydescriptionstart[] __asm__("s_0941b050");
extern const char s_posVicinitydescriptionresult[] __asm__("s_0941b094");
extern const char s_unknown[] __asm__("s_0941b164");

const char *orderTypeName(int type) __asm__("FUN_08201dac");

const char *orderTypeName(int type)
{
    switch (type) {
    case 59:
        return s_rpDeviationcalculatestart;
    case 60:
        return s_rpDeviationcalculatestart;
    case 61:
        return s_riGetrouteinfoStart;
    case 62:
        return s_riGetrouteinfoResult;
    case 63:
        return s_riGetavailablerouteinfoStart;
    case 64:
        return s_riGetavailablerouteinfoResult;
    case 65:
        return s_riGetrouteinfodescriptionStart;
    case 66:
        return s_riGetrouteinfodescriptionResult;
    case 67:
        return s_riRouteinfochangedResult;
    case 68:
        return s_riTripdestinationinfoResult;
    case 69:
        return s_riTripdestinationdetailinfoResult;
    case 96:
        return s_rpDeviationsegmentsgetStart;
    case 97:
        return s_rpDeviationsegmentsgetResult;
    case 98:
        return s_rpRoutecalculateStart;
    case 99:
        return s_rpRoutecalculateResult;
    case 100:
        return s_riGetroutesectionsStart;
    case 101:
        return s_riGetroutesectionsResult;
    case 102:
        return s_riNewroutesectionenteredStart;
    case 103:
        return s_riNewroutesectionenteredResult;
    case 104:
        return s_riRoutesectionchangedStart;
    case 105:
        return s_riRoutesectionchangedResult;
    case 106:
        return s_rpReordertripdefinitionStart;
    case 107:
        return s_rpReordertripdefinitionResult;
    case 108:
        return s_rpDistancetimeinfoStart;
    case 109:
        return s_rpDistancetimeinfoResult;
    case 110:
        return s_mrdGetsegmentsStart;
    case 111:
        return s_mrdGetsegmentsResult;
    case 112:
        return s_mrdSegmentchangedStart;
    case 113:
        return s_mrdSegmentchangedResult;
    case 806:
        return s_posVicinitydescriptionstart;
    case 807:
        return s_posVicinitydescriptionresult;
    default:
        return s_unknown;
    }
}
