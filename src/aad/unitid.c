#include "unitid.h"

#include <devctl.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>

#include "mbedtls/sha256.h"

#define ADJ_DEVICE "/dev/adjmanager"
#define FLASH_DEVICE "/dev/fs0"
#define ADJ_MIN 24
#define ADJ_MAX 8192

struct adj_info {
	unsigned start;
	unsigned length;
	unsigned access_mode;
	int error;
};

#define DCMD_ADJ_GET_INFO __DIOTF(_DCMD_MISC, 1, struct adj_info)

int unit_id(char id[UNIT_ID_LEN + 1])
{
	static const unsigned char salt[] = "mmi3g-aa vehicle";
	static unsigned char data[ADJ_MAX];
	struct adj_info info = { 0, 0, 0, -1 };
	mbedtls_sha256_context sha;
	unsigned char hash[32];
	unsigned got = 0;
	int fd, i, rc;

	fd = open(ADJ_DEVICE, O_RDONLY);
	if (fd < 0)
		return -1;
	rc = devctl(fd, DCMD_ADJ_GET_INFO, &info, sizeof(info), NULL);
	close(fd);
	if (rc || info.error || info.length < ADJ_MIN || info.length > ADJ_MAX)
		return -1;
	fd = open(FLASH_DEVICE, O_RDONLY);
	if (fd < 0)
		return -1;
	if (lseek(fd, info.start, SEEK_SET) == (off_t)info.start)
		while (got < info.length && (rc = read(fd, data + got, info.length - got)) > 0)
			got += rc;
	close(fd);
	if (got != info.length)
		return -1;
	mbedtls_sha256_init(&sha);
	rc = mbedtls_sha256_starts(&sha, 0);
	if (!rc)
		rc = mbedtls_sha256_update(&sha, salt, sizeof(salt));
	if (!rc)
		rc = mbedtls_sha256_update(&sha, data, got);
	if (!rc)
		rc = mbedtls_sha256_finish(&sha, hash);
	mbedtls_sha256_free(&sha);
	if (rc)
		return -1;
	for (i = 0; i < UNIT_ID_LEN / 2; i++)
		sprintf(id + 2 * i, "%02x", hash[i]);
	return 0;
}
