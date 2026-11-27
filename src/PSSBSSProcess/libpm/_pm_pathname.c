/* cflags: -gcc=nto2.95 -O -fno-function-cse -nopad */
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <sys/pm.h>

char *_pm_pathname(const char *name)
{
	char *path;

	if (name == NULL)
		name = "";
	if (*name == '/') {
		errno = EINVAL;
		return NULL;
	}
	if ((path = malloc(strlen(name) + 10)) == NULL) {
		errno = ENOMEM;
		return NULL;
	}
	strcat(memcpy(path, "/dev/pmm/", 10), name);
	return path;
}
