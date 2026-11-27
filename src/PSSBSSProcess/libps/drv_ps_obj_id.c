/* cflags: -gcc=nto2.95 -O -fno-function-cse -nopad */
#include <errno.h>
#include <ps/ps.h>

ps_objid_t *drv_ps_obj_id_from_pci_values(uint16_t did, uint16_t vid, uint8_t bus, uint8_t func, ps_objid_t *objid)
{
	uint64_t id = (uint64_t)did << 32 | (uint64_t)vid << 16 | (uint64_t)bus << 8 | func;

	objid->header = 0;
	objid->header = 0x0410000000000000ULL;
	objid->objid = id;
	return objid;
}

ps_objid_t *drv_ps_obj_id_from_pci(void *handle, ps_objid_t *objid)
{
	struct pci_dev_info info;
	void *hdl;
	uint64_t id;

	if (objid != NULL && (hdl = pci_attach_device(handle, 0, 4, &info)) != NULL) {
		pci_detach_device(hdl);
		id = (uint64_t)info.DeviceId << 32 | (uint64_t)info.VendorId << 16 | (uint64_t)info.BusNumber << 8 | info.DevFunc;
		objid->header = 0;
		objid->header = 0x0410000000000000ULL;
		objid->objid = id;
		return objid;
	}
	errno = EINVAL;
	return NULL;
}

ps_objid_t *drv_ps_obj_id_from_usb(struct usbd_device *device, ps_objid_t *objid)
{
	if (objid == NULL) {
		errno = EINVAL;
		return NULL;
	}
	objid->header = 0;
	objid->header = 0x0420000000000000ULL;
	objid->objid = 0;
	return objid;
}

ps_objid_t *drv_ps_obj_id_from_addr32(uint32_t addr, ps_objid_t *objid)
{
	uint64_t id;

	if (objid == NULL) {
		errno = EINVAL;
		return NULL;
	}
	id = addr;
	objid->header = 0;
	objid->header = 0x0440000000000000ULL;
	objid->objid = id;
	return objid;
}

ps_objid_t *drv_ps_obj_id_from_io64(uint64_t addr, ps_objid_t *objid)
{
	if (objid == NULL) {
		errno = EINVAL;
		return NULL;
	}
	objid->header = 0;
	objid->header = 0x0450000000000000ULL;
	objid->objid = addr;
	return objid;
}

ps_objid_t *drv_ps_obj_id_from_addr64(uint64_t addr, ps_objid_t *objid)
{
	if (objid == NULL) {
		errno = EINVAL;
		return NULL;
	}
	objid->header = 0;
	objid->header = 0x0460000000000000ULL;
	objid->objid = addr;
	return objid;
}

ps_objid_t *drv_ps_obj_id_from_io32(uint32_t addr, ps_objid_t *objid)
{
	uint64_t id;

	if (objid == NULL) {
		errno = EINVAL;
		return NULL;
	}
	id = addr;
	objid->header = 0;
	objid->header = 0x0430000000000000ULL;
	objid->objid = id;
	return objid;
}
