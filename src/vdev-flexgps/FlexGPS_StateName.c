const char *FlexGPS_StateName(unsigned int state)
{
    switch (state) {
    case 0:
        return "RESET";
    case 1:
        return "PREPARE";
    case 2:
        return "CONFIG";
    case 3:
        return "PREPARE_OBSERVER";
    case 4:
        return "RUN";
    case 5:
        return "GPSUPDATE";
    case 6:
        return "GPSERROR";
    case 7:
        return "WAIT_STARTUP";
    case 8:
        return "SWUPLOAD";
    case 9:
        return "UPDATE_FAILED";
    case 10:
        return "FLASH_ERROR";
    case 11:
        return "HW_DEFECT";
    case 12:
        return "FLASH_DEFECT";
    case 13:
        return "UPDATE_FINISHED";
    }
    return "MODE UNKNOWN";
}
