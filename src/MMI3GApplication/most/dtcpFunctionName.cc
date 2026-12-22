/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

extern const char startProcessName[] __asm__("d_095db5ac");
extern const char controlName[] __asm__("d_095db590");
extern const char statusName[] __asm__("d_095db5a0");
extern const char cipherStatusName[] __asm__("d_095db57c");
extern const char infoName[] __asm__("d_095db5d8");
extern const char contentKeyProcessName[] __asm__("d_095db5c0");
extern const char verifyCertificateName[] __asm__("d_095db5e4");
extern const char keysLoadName[] __asm__("d_095db5f8");
extern const char sourceMuteName[] __asm__("d_095db564");
extern const char triggerAkeName[] __asm__("d_095db624");
extern const char paramsLoadName[] __asm__("d_095db618");
extern const char paramsStoreName[] __asm__("d_095db63c");
extern const char contentKeyDataName[] __asm__("d_095db648");
extern const char mostParamsExName[] __asm__("d_095db604");
extern const char internalInfoName[] __asm__("d_095db668");
extern const char deviceDetachName[] __asm__("d_095db658");
extern const char streamMappingName[] __asm__("d_095db678");
extern const char channelAllocationName[] __asm__("d_095db688");
extern const char unknownFunctionName[] __asm__("d_095db69c");

const char *dtcpFunctionName(int function) __asm__("FUN_0873cc40");

const char *dtcpFunctionName(int function)
{
    switch (function) {
    case 288:
        return startProcessName;
    case 289:
        return controlName;
    case 290:
        return statusName;
    case 291:
        return cipherStatusName;
    case 292:
        return infoName;
    case 293:
        return contentKeyProcessName;
    case 3840:
        return verifyCertificateName;
    case 3841:
        return keysLoadName;
    case 3842:
        return sourceMuteName;
    case 3843:
        return triggerAkeName;
    case 3845:
        return paramsLoadName;
    case 3846:
        return paramsStoreName;
    case 3847:
        return contentKeyDataName;
    case 4000:
        return mostParamsExName;
    case 4001:
        return internalInfoName;
    case 4002:
        return deviceDetachName;
    case 4004:
        return streamMappingName;
    case 4005:
        return channelAllocationName;
    default:
        return unknownFunctionName;
    }
}
