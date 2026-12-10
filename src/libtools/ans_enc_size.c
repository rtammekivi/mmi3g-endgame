int StarRec_ANS_Encoder_GetMaxInputDataBlockSize(void *h)
{
    int n = 0;
    if (h != 0)
        n = 256;
    return n;
}

int StarRec_ANS_Encoder_GetHeaderSize(void *h)
{
    int n = 0;
    if (h != 0)
        n = 8;
    return n;
}
