#include <errno.h>
#include "mediabt.h"

static int iofsmediabt_readdir(struct mediabt_dev *dev, unsigned *handpath, struct mediabt_dirpos *pos, unsigned count)
	__attribute__((used));

static int iofsmediabt_readdir(struct mediabt_dev *dev, unsigned *handpath, struct mediabt_dirpos *pos, unsigned count)
{
	int n = 0;
	int more = 0;
	int ret = -1;
	unsigned depth;
	unsigned i = 0;

	if (dev->bt->version > 0x103) {
		if (dev->bt->browsed != dev->player_num && mediaBt_SetBrowsedPlayer(dev) != 3) {
			errno = ENOENT;
			return ret;
		}
		depth = handpath[0];
		if (depth != 0 && handpath[depth] == 0)
			return 0;
		while (dev->depth > 32) {
			if (mediaBt_ChangePath(dev, 1, "") != 3) {
				dev->bt->browsed = -1;
				errno = ENOENT;
				return -1;
			}
		}
		for (; i <= depth && i <= dev->depth; i++) {
			unsigned wanted = i ? handpath[depth - i + 1] : 0;
			unsigned current = i ? dev->path[i] : 0;

			if (wanted != current)
				break;
		}
		i--;
		while (dev->depth > i) {
			if (mediaBt_ChangePath(dev, 1, "") != 3) {
				dev->bt->browsed = -1;
				errno = ENOENT;
				return -1;
			}
		}
		while (i < depth) {
			i++;
			if (mediaBt_ChangePath(dev, 0, (char *)handpath[depth - i + 1]) != 3) {
				dev->bt->browsed = -1;
				errno = ENOENT;
				return -1;
			}
		}
		ret = 0;
		if (dev->nitems > pos->offset) {
			if (count + pos->offset > dev->nitems)
				count = dev->nitems - pos->offset;
			if (mediaBt_BrowseFolder(dev, pos, 0, pos->offset, count, &n, &more) != 3) {
#line 683
				wms_log(dev, 2, __FUNCTION__, __LINE__, "mediaBt_BrowseFolder failed");
				ret = -1;
				errno = ENOENT;
			} else {
				ret = n;
			}
		}
		return ret;
	}
	return 0;
}
