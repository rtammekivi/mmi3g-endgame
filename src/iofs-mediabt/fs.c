#include <errno.h>
#include <string.h>
#include "mediafs.h"

int iofsmediabt_fs_cpyfname(char *buf, int size, struct fs_dirent *ent)
{
	char *dst = buf;
	const char *name = ent->name;

	if (*name == '.' && size > 3) {
		char *q = buf;
		*q++ = '%';
		*q++ = '2';
		*q = 'E';
		dst += 3;
		size -= 3;
		name++;
	}
	if (copyuri(dst, size, name, "/") >= size)
		return -1;
	return path_sum(buf);
}
