#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <sys/dispatch.h>
#include "mediabt.h"

static int iofsmediabt_sendcmdGCF(struct mediabt_dev *dev, int cmd, void *data, int nbytes) __asm__("FUN_00005b08");
static int iofsmediabt_pulse(message_context_t *ctp, int code, unsigned flags, void *handle) __asm__("FUN_00008894");

#line 340
static int iofsmediabt_checkConnectedDevice(struct mediabt_dev *dev)
{
	int ret = 0;
	int *state;
	int *conn;
	struct media_role *role;
	struct device_info *info;
	int i;

	info = malloc(sizeof(*info));
	conn = malloc(sizeof(*conn));
	state = malloc(sizeof(*state));
	*conn = 0;
	*state = 0;
#line 348
	wms_log(dev, 5, __FUNCTION__, __LINE__, "iofsmediabt_checkConnectedDevice: BEGIN");
	if (iofsmediabt_sendcmdGCF(dev, 26, dev->bt->instance, 4) != 0) {
#line 354
		wms_log(dev, 2, __FUNCTION__, __LINE__, "GCF_HBWMS_GET_INSTANCIES: error, GetMediaInstance %08X returned %d", 26, ret);
		free(info);
		free(conn);
		free(state);
		return ENOTSUP;
	}
	if (iofsmediabt_sendcmdGCF(dev, 27, 0, 0) != 0) {
		dev->bt->connected = 0;
#line 367
		wms_log(dev, 2, __FUNCTION__, __LINE__, "GCF_HBWMS_SET_EVENT_DESTINATION: error, dcmd %08X returned %d", 27, ret);
		free(info);
		free(conn);
		free(state);
		return ENOTSUP;
	}
	if (iofsmediabt_sendcmdGCF(dev, 14, conn, 4) != 0) {
		dev->bt->conn_state = 0;
		dev->bt->connected = 0;
#line 382
		wms_log(dev, 2, __FUNCTION__, __LINE__, "GCF_HBWMS_GET_CONNECTIONSTATE: error, dcmd %08X returned %d", 14, ret);
		free(info);
		free(conn);
		free(state);
		return ENOTSUP;
	}
	if (dev->bt->connected != 0) {
		dev->bt->conn_state = *conn;
		role = malloc(sizeof(*role));
		role->role = -1;
#line 395
		wms_log(dev, 5, __FUNCTION__, __LINE__, "connectionstate: is CONNECTED.");
		if (iofsmediabt_sendcmdGCF(dev, 22, role, 4) != 0) {
#line 399
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCF_HBWMS_GET_ROLE: Command GetRole was not succesfully.");
			dev->bt->connected = 0;
			free(info);
			free(role);
			free(conn);
			free(state);
			return ENOTSUP;
		}
		free(role);
		if (iofsmediabt_sendcmdGCF(dev, 13, state, 4) != 0) {
#line 424
			wms_log(dev, 2, __FUNCTION__, __LINE__, "GCF_HBWMS_GET_ROLE: Command GetMediaState was not succesfully.");
			dev->bt->connected = 0;
			free(info);
			free(conn);
			free(state);
			return ENOTSUP;
		}
		dev->bt->media_state = *state;
	} else {
		dev->bt->conn_state = 0;
		dev->bt->connected = 0;
#line 442
		wms_log(dev, 5, __FUNCTION__, __LINE__, "Connectionstate: is DISCONNECTED");
		free(info);
		free(conn);
		free(state);
		return 0;
	}
	if (iofsmediabt_sendcmdGCF(dev, 20, info, sizeof(*info)) != 0) {
		dev->bt->connected = 0;
#line 457
		wms_log(dev, 2, __FUNCTION__, __LINE__, "GCF_HBWMS_GET_DEVICE_INFO: error, dcmd %08X returned %d", 20, ret);
		free(info);
		free(conn);
		free(state);
		return ENOTSUP;
	}
	dev->bt->version = info->version;
	strcpy(dev->bt->address, info->address);
	strcpy(dev->bt->device_name, info->name);
#line 473
	wms_log(dev, 5, __FUNCTION__, __LINE__, "version=%d address=%s devName=%s ", dev->bt->version, dev->bt->address,
		dev->bt->device_name);
	dev->bt->connected = 1;
	free(info);
	free(conn);
	free(state);
	for (i = 0; i < 4; i++) {
		struct mediabt_dev *d = dev->bt->devs[i];

		d->player_name[0] = 0;
		d->player_id[0] = 0;
		d->present = 0;
	}
	if (dev->bt->version > 0x103) {
		if (mediaBt_GetPlayerList(dev) != 3) {
#line 497
			wms_log(dev, 2, __FUNCTION__, __LINE__, "mediaBt_GetPlayerList failed");
			dev->bt->version = 0x103;
			dev->bt->devs[0]->present = 1;
		} else if (mediaBt_GetAddressedPlayer(dev, dev->bt->addressed, sizeof(dev->bt->addressed)) != 3) {
#line 507
			wms_log(dev, 2, __FUNCTION__, __LINE__, "mediaBt_GetAddressedPlayer failed");
		}
	} else {
		dev->bt->devs[0]->present = 1;
	}
	dev->bt->browsed = -1;
	return 0;
}

#line 1740
static int iofsmediabt_init_dev(struct mediabt_dev *dev)
{
	char name[0x401];

	name[0x400] = 0;
#line 1743
	wms_log(dev, 5, __FUNCTION__, __LINE__, "iofsmediabt_init_dev playerNum=%d", dev->player_num);
	pthread_mutex_lock(&dev->bt->reader);
	dev->proto = "file";
	dev->unit = dev->driver->module->cfg->flags & 0x3ff;
	dev->x20 = dev->bt->x5c;
	pthread_mutex_unlock(&dev->bt->reader);
	return 0;
}

#line 1770
static int iofsmediabt_timer(struct mediabt_dev *dev) __attribute__((used));
static int iofsmediabt_timer(struct mediabt_dev *dev)
{
	struct mediabt_module *module = dev->driver->module;
	int changed = 0;
	int mounted = dev->flags & 2;

#line 1779
	wms_log(dev, 7, __FUNCTION__, __LINE__, "dep %d 0x%08x isMounted = %d, canPlay= %d", dev->player_num, dev, mounted,
		dev->bt->connected);
	if (!dev->initialized)
		dev->initialized = iofsmediabt_init_dev(dev) == 0;
	if (dev->bt->conn_changed) {
		changed = 1;
		dev->bt->address[0] = 0;
		dev->bt->device_name[0] = 0;
		if (iofsmediabt_checkConnectedDevice(dev) == 0)
			dev->bt->conn_changed = 0;
	}
	if ((mounted && !dev->bt->connected) || (mounted && changed)) {
		iofsmediabt_devio_umount(dev);
#line 1818
		wms_log(dev, 5, __FUNCTION__, __LINE__, "UNMOUNTED playerNum=%d media_devio_umount(0x%x)", dev->player_num, dev);
		free_uid_strings(dev);
		pulse_detach(module->dpp, dev->pulse_code, 0);
	} else if (!mounted && dev->bt->connected && dev->present) {
		dev->pulse_code = pulse_attach(module->dpp, MSG_FLAG_ALLOC_PULSE, 0, iofsmediabt_pulse, dev);
		if (dev->pulse_code == -1) {
#line 1826
			wms_log(dev, 2, __FUNCTION__, __LINE__, "iofsmediabt: error attaching notifying pulse (%d)", errno);
			return errno;
		}
		iofsmediabt_devio_mount(dev);
#line 1832
		wms_log(dev, 5, __FUNCTION__, __LINE__, "MOUNTED playerNum=%d playerId=%s media_devio_mount(0x%x)",
			dev->player_num, dev->player_id, dev);
	}
	return dev->bt->poll;
}

#line 2000
static int iofsmediabt_test(struct mediabt_dev *dev) __attribute__((used));
static int iofsmediabt_test(struct mediabt_dev *dev)
{
#line 2003
	wms_log(dev, 5, __FUNCTION__, __LINE__, "test function called");
	return 0;
}
