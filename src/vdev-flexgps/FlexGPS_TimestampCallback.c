extern int (*FlexGPS_TimestampCb)(void) __asm__("d_08092a84");

void FlexGPS_setTimestampCallback(int (*cb)(void))
{
    FlexGPS_TimestampCb = cb;
}
