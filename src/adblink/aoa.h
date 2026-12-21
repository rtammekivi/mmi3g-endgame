#ifndef ADBLINK_AOA_H
#define ADBLINK_AOA_H

#define AOA_VENDOR 0x18d1
#define AOA_GET_PROTOCOL 51
#define AOA_SEND_STRING 52
#define AOA_START 53

static const char *const aoa_strings[] = {
	"Android", "Android Auto", "Android Auto", "2.0.1", "https://github.com", "mmi3g-aa",
};

#define AOA_REQUEST "/tmp/aad.aoa"
#define AA_OFF "/HBpersistence/aa_off"

#define AOA_IS_ACCESSORY(vendor, device) ((vendor) == AOA_VENDOR && ((device) & 0xfffe) == 0x2d00)

#endif
