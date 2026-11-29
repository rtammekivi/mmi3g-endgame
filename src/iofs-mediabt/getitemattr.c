#include <errno.h>
#include "mediabt.h"

static int iofsmediabt_sendcmdGCF(struct mediabt_dev *dev, int cmd, void *data, int nbytes) __asm__("FUN_00005b08");
int iofsmediabt_getItemAttr(struct mediabt_dev *dev, unsigned *handpath, struct item_attributes **attr)
	__asm__("FUN_000061b0");
__asm__("\t.hidden\tFUN_000061b0");

int iofsmediabt_getItemAttr(struct mediabt_dev *dev, unsigned *handpath, struct item_attributes **attr)
{
	int ret = 0;
	unsigned i;
	int scope;
	const char *uid;
	struct item_attributes *item;
	int result;

	(void)&ret;
	i = ret;
	do {
#line 785
		wms_log(dev, 6, __FUNCTION__, __LINE__, "handpath[%d]: 0x%x", i, handpath[i]);
		i++;
	} while (i <= handpath[0]);
	if (dev->bt->version <= 0x100) {
#line 790
		wms_log(dev, 2, __FUNCTION__, __LINE__, "no metadata for avrcp version 0x%x", dev->bt->version);
		ret = ENOTSUP;
	} else {
		if (dev->track_changed) {
			dev->current.uid = 0;
			dev->track_changed = 0;
		}
		if (handpath[0] == 0 || handpath[1] == 0) {
			uid = dev->uid;
			scope = 1;
			item = &dev->current;
		} else if (handpath[handpath[0]] == 0) {
			scope = 1;
			uid = (char *)handpath[1];
			item = &dev->item;
		} else {
			scope = 0;
			uid = (char *)handpath[1];
			item = &dev->item;
		}
		if (item->scope == scope && item->uid == uid) {
#line 833
			wms_log(dev, 5, __FUNCTION__, __LINE__, "attributes up to date scope=%s uid=%s", scope2GCF(scope), uid);
			*attr = item;
		} else {
			if (dev->bt->version > 0x103 && dev->bt->browsed != dev->player_num) {
				result = mediaBt_SetBrowsedPlayer(dev);
				if (result != 3 && (scope != 1 || result != 2))
					ret = ENOTSUP;
			}
			if (ret == 0) {
				item->scope = scope;
				item->uid = uid;
				ret = iofsmediabt_sendcmdGCF(dev, 17, item, 0x400);
				if (ret != 0) {
#line 865
					wms_log(dev, 2, __FUNCTION__, __LINE__, "error getting attributes scope=%s uid=%s",
						scope2GCF(scope), uid);
				} else {
					*attr = item;
				}
			}
		}
	}
	return ret;
}
