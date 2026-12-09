int StarRec_ANS_Decoder_GetHeaderSize(void *h)
{
    int n = 0;
    if (h != 0)
        n = 8;
    return n;
}

int StarRec_ANS_Decoder_ReadHeader(void *h, const char *hdr)
{
    int rc = 0;
    if (h == 0)
        rc = 1;
    else if (hdr == 0)
        rc = 1;
    else if (hdr[0] != 'A' || hdr[1] != 'N' || hdr[2] != 'S')
        rc = 3;
    return rc;
}
