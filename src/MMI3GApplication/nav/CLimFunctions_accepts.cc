/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CLimLocationDescriptionTransform {
public:
    int accepts(int function) __asm__("FUN_08efc334");
};

class CLimNewTrip {
public:
    int accepts(int function) __asm__("FUN_08f00b84");
};

class CLimSDSPrepareList {
public:
    int accepts(int function) __asm__("FUN_08eff494");
};

class CLimTryBestMatch {
public:
    int accepts(int function) __asm__("FUN_08effe74");
};

class CLimListGet {
public:
    int accepts(int function) __asm__("FUN_08f037c0");
};

class CLimDetailGet {
public:
    int accepts(int function) __asm__("FUN_08f01d68");
};

int CLimLocationDescriptionTransform::accepts(int function)
{
    return function == 383 || function == 121;
}

int CLimNewTrip::accepts(int function)
{
    return function == 383 || function == 121;
}

int CLimSDSPrepareList::accepts(int function)
{
    return function == 513 || function == 518 || function == 519;
}

int CLimTryBestMatch::accepts(int function)
{
    return function == 20480 || function == 8 || function == 257;
}

int CLimListGet::accepts(int function)
{
    return function == 267 || function == 513 || function == 383 || function == 515;
}

int CLimDetailGet::accepts(int function)
{
    return function == 385 || function == 271 || function == 383 || function == 263 || function == 262
        || function == 279 || function == 283 || function == 280 || function == 518 || function == 519;
}
