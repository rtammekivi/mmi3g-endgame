#include <errno.h>
#include <string.h>
#include "mediabt.h"

static int iofsmediabt_readnowplaying(struct mediabt_dev *dev, unsigned *handpath, struct mediabt_dirpos *pos,
	unsigned count) __attribute__((used));
static int iofsmediabt_stat(struct mediabt_dev *dev, unsigned *handpath, struct mediabt_stat *st)
	__attribute__((used));

static int iofsmediabt_readnowplaying(struct mediabt_dev *dev, unsigned *handpath, struct mediabt_dirpos *pos,
	unsigned count)
{
	int n = 0;
	int more = 0;
	int ret = -1;
	int result;

	if (dev->bt->version <= 0x103)
		return 0;
	if (dev->bt->addressed[0] != 0 && strcmp(dev->player_id, dev->bt->addressed) != 0) {
#line 716
		wms_log(dev, 2, __FUNCTION__, __LINE__, "now playing requested for playerId=%s but current playerId=%s",
			dev->player_id, dev->bt->addressed);
		errno = ENOENT;
		return -1;
	}
	if (dev->bt->browsed != dev->player_num) {
		result = mediaBt_SetBrowsedPlayer(dev);
		if (result != 3 && result != 2) {
			errno = ENOENT;
			return ret;
		}
	}
	if (pos->offset + count > 0x100)
		return 0;
	if (mediaBt_BrowseFolder(dev, pos, 1, pos->offset, count, &n, &more) != 3) {
		do {
#line 748
			wms_log(dev, 5, __FUNCTION__, __LINE__, "no more entries in now playing");
		} while (0);
		return 0;
	}
	return n;
}

static int iofsmediabt_stat(struct mediabt_dev *dev, unsigned *handpath, struct mediabt_stat *st)
{
	if (handpath[0] != 0)
		return 0;
	st->mode = 0x416d;
	return 0;
}
