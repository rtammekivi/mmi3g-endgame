#ifndef _PS_PS_H_INCLUDED
#define _PS_PS_H_INCLUDED

#include <stdio.h>
#include <sys/types.h>
#include <sys/neutrino.h>
#include <inttypes.h>
#include <hw/pci.h>
#include <sys/usbdi.h>



struct ps_handle;
typedef struct ps_handle ps_handle_t;


typedef struct ps_objid {
  uint64_t header;
  uint64_t objid;
} ps_objid_t;



#define PS_OBJ_NOREMOVE       0x00000001

#define PS_OBJ_SIZE_EMPTY     0x00000010



ps_objid_t *drv_ps_obj_id_from_pci_values(uint16_t did,
                                          uint16_t vid,
                                          uint8_t bus,
                                          uint8_t func,
                                          ps_objid_t *objid);









ps_objid_t *drv_ps_obj_id_from_pci(void *handle,
                                   ps_objid_t *objid);






ps_objid_t *drv_ps_obj_id_from_usb(struct usbd_device *device,
                                   ps_objid_t *objid);






ps_objid_t *drv_ps_obj_id_from_addr32(uint32_t addr,
                                     ps_objid_t *objid);







ps_objid_t *drv_ps_obj_id_from_io32(uint32_t addr,
                                    ps_objid_t *objid);







ps_objid_t *drv_ps_obj_id_from_io64(uint64_t addr,
                                    ps_objid_t *objid);

ps_objid_t *drv_ps_obj_id_from_addr64(uint64_t addr,
                                      ps_objid_t *objid);











ps_handle_t *ps_obj_open(ps_objid_t *objid, uint32_t instance, size_t size,
			void *options, unsigned flags);




























































int ps_obj_close(ps_handle_t *hdl, unsigned flags);














int ps_obj_unlink(ps_objid_t *objid, uint32_t instance, unsigned flags);




















size_t ps_obj_read(ps_handle_t *hdl, void *buffer, size_t size,
               off_t offset, unsigned flags);




























size_t ps_obj_write(ps_handle_t *hdl, void *buffer, size_t size,
                off_t offset, unsigned flags);












size_t ps_obj_load(ps_handle_t *hdl, void *buffer, size_t size,
                unsigned flags);





size_t ps_obj_store(ps_handle_t *hdl, void *buffer, size_t size,
                unsigned flags);





int ps_obj_loadable(ps_handle_t *hdl, unsigned flags);




int ps_store_num();

















int ps_store_sel(int st_type, int st_inst);



int ps_store_del(int st_type, int st_inst);


int ps_store_add(int init_store, int st_type, int st_instance,
                 char *prefix, uint32_t size, uint32_t addr,
                 uint32_t offset);






















#endif
