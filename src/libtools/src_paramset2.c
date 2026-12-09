extern char low0[] __asm__("d_00081d4c");
extern char low1[] __asm__("d_00081d2c");
extern char low2[] __asm__("d_00081d0c");
extern char low3[] __asm__("d_00081cec");
extern char fir[] __asm__("d_00081dac");
extern char hf[] __asm__("d_00081d8c");
extern char triv[] __asm__("d_00081d6c");

void *StarRec_SRC_AddrOfLowFilterParamSet(void)
{
    return low0;
}

void *StarRec_SRC_AddrOfLowFilterIIR1ParamSet(void)
{
    return low1;
}

void *StarRec_SRC_AddrOfLowFilterIIR2ParamSet(void)
{
    return low2;
}

void *StarRec_SRC_AddrOfLowFilterIIR3ParamSet(void)
{
    return low3;
}

void *StarRec_SRC_AddrOfFIR1144FilterParamSet(void)
{
    return fir;
}

void *StarRec_SRC_AddrOfHandsfreeFIR1144FilterParamSet(void)
{
    return hf;
}

void *StarRec_SRC_AddrOfTrivialFIR1144FilterParamSet(void)
{
    return triv;
}
