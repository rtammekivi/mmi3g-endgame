const char *FlexGPS_NMEA_TxtPrefix(int mode)
{
    const char *p;

    switch (mode) {
    case 0:
        p = "GPTXT,";
        break;
    default:
        p = "?????";
        break;
    case 1:
        p = "GP";
        break;
    }
    return p;
}
