#include <string.h>
#include <sys/netmgr.h>
#include "mediabt.h"

int iofsmediabt_sendcmdGCF(struct mediabt_dev *dev, int cmd, void *data, int nbytes) __asm__("FUN_00005b08");
__asm__("\t.hidden\tFUN_00005b08");
static int iofsmediabt_info(struct mediabt_dev *dev, void *xml) __attribute__((used));

#line 140
int iofsmediabt_sendcmdGCF(struct mediabt_dev *dev, int cmd, void *data, int nbytes)
{
	int ret;

	ret = send_CMD(dev, cmd, data, nbytes, 1);
	if (ret != 0) {
#line 145
		wms_log(dev, 5, __FUNCTION__, __LINE__, "iofsmediabt: error, dcmd %08X returned %d", cmd, ret);
	} else {
		return 0;
	}
	return -1;
}

static int iofsmediabt_info(struct mediabt_dev *dev, void *xml)
{
	char url[0x400];
	char serial[0x40];

	url[sizeof(url) - 1] = 0;
	strcpy(url, "wms:");
	netmgr_ndtostr(ND2S_DIR_SHOW, 0, url + 4, sizeof(url) - 6);
	strcat(url, dev->bt->device);
	xmlbuf_del(xml, "media");
	xmlbuf_add(xml, "media", 0);
	xmlbuf_add(xml, "device", "AVRCP");
	xmlbuf_add(xml, "type", "A2DP");
	if (dev->bt->address[0] == 0) {
		xmlbuf_addf(xml, "serial", "f:%s-d:%d", dev->bt->device, dev->bt->x5c);
	} else if (dev->bt->version > 0x103) {
		serial[0] = 0;
		strncat(serial, dev->bt->address, sizeof(serial));
		strncat(serial, "-", sizeof(serial) - strlen(serial));
		strncat(serial, dev->player_id, sizeof(serial) - strlen(serial));
		xmlbuf_addf(xml, "serial", serial);
	} else {
		xmlbuf_addf(xml, "serial", dev->bt->address);
	}
	if (dev->bt->device_name[0] == 0)
		xmlbuf_addf(xml, "name", "bluetooth");
	else
		xmlbuf_addf(xml, "name", dev->bt->device_name);
	xmlbuf_add(xml, 0, 0);
	return 0;
}
