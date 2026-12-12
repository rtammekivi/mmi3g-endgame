extern int (*FlexGPS_TimestampCb)(void) __asm__("d_08092a84");
extern int FlexGPS_TimestampCnt __asm__("d_0808e4b8");

int FlexGPS_Timestamp(void)
{
    FlexGPS_TimestampCnt++;
    if (FlexGPS_TimestampCb != 0)
        return FlexGPS_TimestampCb();
    return FlexGPS_TimestampCnt;
}
