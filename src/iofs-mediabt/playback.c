#include <string.h>
#include "mediafs.h"

int iofsmediabt_playback_current(struct fs_mount *mnt, char *buf, unsigned size)
{
	return straddstr("playback", 0, &buf, &size);
}
