/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

extern const char setStart[] __asm__("d_095db6b8");
extern const char get[] __asm__("d_095db6c4");
extern const char setGet[] __asm__("d_095db6c8");
extern const char statusResult[] __asm__("d_095db6dc");
extern const char errorName[] __asm__("d_095db6ec");
extern const char startResultAck[] __asm__("d_095db6f4");
extern const char abortAck[] __asm__("d_095db704");
extern const char startAck[] __asm__("d_095db710");
extern const char errorAck[] __asm__("d_095db71c");
extern const char resultAck[] __asm__("d_095db728");
extern const char unknownOpType[] __asm__("d_095db734");
extern const char unknownName[] __asm__("d_095dbc0c");
extern const char controlName[] __asm__("d_095dbc14");
extern const char statusName[] __asm__("d_095dbc1c");
extern const char challengeName[] __asm__("d_095dbc24");
extern const char responseName[] __asm__("d_095dbc30");
extern const char exchangeKeyName[] __asm__("d_095dbc3c");
extern const char srmName[] __asm__("d_095dbc4c");
extern const char contentKeyName[] __asm__("d_095dbc50");
extern const char setModeName[] __asm__("d_095dbc60");
extern const char akeCancelName[] __asm__("d_095dbc70");

const char *opTypeName(int type) __asm__("FUN_0873cd58");
const char *commandTypeName(int type) __asm__("FUN_0873d3b4");
const char *subfunctionName(int type) __asm__("FUN_0873d3ec");

const char *opTypeName(int type)
{
    switch (type) {
    case 0:
        return setStart;
    case 1:
        return get;
    case 2:
        return setGet;
    case 12:
        return statusResult;
    case 15:
        return errorName;
    case 6:
        return startResultAck;
    case 7:
        return abortAck;
    case 8:
        return startAck;
    case 9:
        return errorAck;
    case 13:
        return resultAck;
    default:
        return unknownOpType;
    }
}

const char *commandTypeName(int type)
{
    const char *name = unknownName;
    switch (type) {
    case 0:
        name = controlName;
        break;
    case 9:
        name = statusName;
        break;
    }
    return name;
}

const char *subfunctionName(int type)
{
    const char *name = unknownName;
    switch (type) {
    case 1:
        name = challengeName;
        break;
    case 2:
        name = responseName;
        break;
    case 3:
        name = exchangeKeyName;
        break;
    case 4:
        name = srmName;
        break;
    case 128:
        name = contentKeyName;
        break;
    case 129:
        name = setModeName;
        break;
    case 192:
        name = akeCancelName;
        break;
    }
    return name;
}
