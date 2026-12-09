extern char med0[] __asm__("d_00081c90");
extern char med1[] __asm__("d_00081c70");
extern char med2[] __asm__("d_00081c50");
extern char med3[] __asm__("d_00081c30");

void *StarRec_SRC_AddrOfMedFilterParamSet(void)
{
    return med0;
}

void *StarRec_SRC_AddrOfMedFilterIIR1ParamSet(void)
{
    return med1;
}

void *StarRec_SRC_AddrOfMedFilterIIR2ParamSet(void)
{
    return med2;
}

void *StarRec_SRC_AddrOfMedFilterIIR3ParamSet(void)
{
    return med3;
}
