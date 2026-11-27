





#include <inttypes.h>
#include <sys/types.h>
#include <sys/usb100.h>

#ifndef __USBDI_H_INCLUDED
#define __USBDI_H_INCLUDED

#define USBD_VERSION				0x0101
#define USBD_CONNECT_WAIT			60

#define USBD_CONNECT_WILDCARD		0xffffffff

#define URB_DIR_IN					0x00000001
#define URB_DIR_OUT					0x00000002
#define URB_DIR_NONE				0x00000003
#define URB_SHORT_XFER_OK			0x00000004
#define URB_ENQUEUE_HEAD			0x00000008
#define URB_ENQUEUE_TAIL			0x00000000
#define URB_ISOCH_ASAP				0x00000010

#define USBD_URB_STATUS_MASK		0xFF000000
#define USBD_STATUS_INPROG			0x00000000
#define USBD_STATUS_CMP				0x01000000
#define USBD_STATUS_CMP_ERR			0x02000000
#define USBD_STATUS_TIMEOUT			0x04000000
#define USBD_STATUS_ABORTED			0x08000000

#define USBD_USB_STATUS_MASK		0x00FFFFFF
#define	USBD_STATUS_CRC_ERR			0x00000001
#define	USBD_STATUS_BITSTUFFING		0x00000002
#define	USBD_STATUS_TOGGLE_MISMATCH	0x00000003
#define	USBD_STATUS_STALL			0x00000004
#define	USBD_STATUS_DEV_NOANSWER	0x00000005
#define	USBD_STATUS_PID_FAILURE		0x00000006
#define	USBD_STATUS_BAD_PID			0x00000007
#define	USBD_STATUS_DATA_OVERRUN	0x00000008
#define	USBD_STATUS_DATA_UNDERRUN	0x00000009
#define	USBD_STATUS_BUFFER_OVERRUN	0x0000000C
#define	USBD_STATUS_BUFFER_UNDERRUN	0x0000000E
#define	USBD_STATUS_NOT_ACCESSED	0x0000000F

#define USBD_TIME_DEFAULT			0x00000000
#define USBD_TIME_INFINITY			0xFFFFFFFF

#define USBD_MAX_LINK_URB			1

#define USBD_HCD_CAP_CNTL			0x0001
#define USBD_HCD_CAP_INTR			0x0002
#define USBD_HCD_CAP_BULK			0x0004
#define USBD_HCD_CAP_ISOCH			0x0008
#define USBD_HCD_CAP_LOW_SPEED		0x0010
#define USBD_HCD_CAP_FULL_SPEED		0x0020
#define USBD_HCD_CAP_HIGH_SPEED		0x0040

__BEGIN_DECLS

struct usbd_connection;
struct usbd_desc_node;
struct usbd_device;
struct usbd_pipe;
struct usbd_urb;

typedef struct usbd_device_descriptor {
	_uint8					bLength;
	_uint8					bDescriptorType;
	_uint16					bcdUSB;
	_uint8					bDeviceClass;
	_uint8					bDeviceSubClass;
	_uint8					bDeviceProtocol;
	_uint8					bMaxPacketSize0;
	_uint16					idVendor;
	_uint16					idProduct;
	_uint16					bcdDevice;
	_uint8					iManufacturer;
	_uint8					iProduct;
	_uint8					iSerialNumber;
	_uint8					bNumConfigurations;
} usbd_device_descriptor_t;

typedef struct usbd_configuration_descriptor {
	_uint8					bLength;
	_uint8					bDescriptorType;
	_uint16					wTotalLength;
	_uint8					bNumInterfaces;
	_uint8					bConfigurationValue;
	_uint8					iConfiguration;
	_uint8					bmAttributes;
	_uint8					MaxPower;
} usbd_configuration_descriptor_t;

typedef struct usbd_string_descriptor {
	_uint8					bLength;
	_uint8					bDescriptorType;
	_uint16					bString[1];
} usbd_string_descriptor_t;

typedef struct usbd_interface_descriptor {
	_uint8					bLength;
	_uint8					bDescriptorType;
	_uint8					bInterfaceNumber;
	_uint8					bAlternateSetting;
	_uint8					bNumEndpoints;
	_uint8					bInterfaceClass;
	_uint8					bInterfaceSubClass;
	_uint8					bInterfaceProtocol;
	_uint8					iInterface;
} usbd_interface_descriptor_t;

typedef struct usbd_endpoint_descriptor {
	_uint8					bLength;
	_uint8					bDescriptorType;
	_uint8					bEndpointAddress;
	_uint8					bmAttributes;
	_uint16					wMaxPacketSize;
	_uint8					bInterval;
} usbd_endpoint_descriptor_t;

typedef struct usbd_audio_endpoint_descriptor {
	_uint8					bLength;
	_uint8					bDescriptorType;
	_uint8					bEndpointAddress;
	_uint8					bmAttributes;
	_uint16					wMaxPacketSize;
	_uint8					bInterval;
	_uint8					bRefresh;
	_uint8					bSyncAddress;
} usbd_audio_endpoint_descriptor_t;

typedef struct usbd_hid_descriptor {
	_uint8					bLength;
	_uint8					bDescriptorType;
	_uint16					bcdHID;
	_uint8					bCountryCode;
	_uint8					bNumDescriptors;
	_uint8					bReportDescriptorType;
	_uint16					wDescriptorLength;
} usbd_hid_descriptor_t;

typedef struct usbd_hub_descriptor {
	_uint8					bLength;
	_uint8					bDescriptorType;
	_uint8					bNbrPorts;
	_uint16					wHubCharacteristics;
	_uint8					bPwrOn2PwrGood;
	_uint8					bHubContrCurrent;
	_uint8					DeviceRemovable[1];
	_uint8					PortPwrCtrlMask[1];
} usbd_hub_descriptor_t;

typedef union usbd_descriptors {
	usb100_generic_descriptor_t			generic;
	usbd_device_descriptor_t			device;
	usbd_configuration_descriptor_t		configuration;
	usbd_string_descriptor_t			string;
	usbd_interface_descriptor_t			interface;
	usbd_endpoint_descriptor_t			endpoint;
	usbd_audio_endpoint_descriptor_t	audio;
	usbd_hid_descriptor_t				hid;
	usbd_hub_descriptor_t				hub;
} usbd_descriptors_t;

typedef struct usbd_device_ident {
	_uint32					vendor;
	_uint32					device;
	_uint32					dclass;
	_uint32					subclass;
	_uint32					protocol;
} usbd_device_ident_t;

typedef struct usbd_device_instance {
	_uint8					path;
	_uint8					devno;
	_uint16					generation;
	usbd_device_ident_t		ident;
	_uint32					config;
	_uint32					iface;
	_uint32					alternate;
} usbd_device_instance_t;

typedef struct usbd_funcs {
	_uint32			nentries;
	void			(*insertion)(struct usbd_connection *, usbd_device_instance_t *instance);
	void			(*removal)(struct usbd_connection *, usbd_device_instance_t *instance);
	void			(*event)(struct usbd_connection *, usbd_device_instance_t *instance, _uint16 type);
} usbd_funcs_t;

#define _USBDI_NFUNCS ((sizeof(usbd_funcs_t) - sizeof(_uint32)) / sizeof(void *))

typedef struct usbd_hcd_info {
	_uint16					vusb;
	_uint16					vusbd;
	char					controller[8];
	_uint32					capabilities;
	_uint8					ndev;
	_uint8					cindex;
	_uint16					vhcd;
	_uint32					max_td_io;
	_uint8					_reserved[12];
} usbd_hcd_info_t;

typedef struct usbd_port_attachment {
	_uint8					upstream_devno;
	_uint8					upstream_port;
	_uint8					upstream_port_speed;
	_uint8					upstream_hc;
	_uint8					_reserved[4];
} usbd_port_attachment_t;

typedef struct usbd_bus_topology {
	usbd_port_attachment_t	ports[64];
} usbd_bus_topology_t;

typedef struct usbd_connect_parm {
	const char					*path;
	_uint16						vusb;
	_uint16						vusbd;
	_uint32						flags;
	_int32						argc;
	char						**argv;
	_uint32						evtbufsz;
	usbd_device_ident_t			*ident;
	usbd_funcs_t				*funcs;
	_uint16						connect_wait;
	_uint8						evtprio;
	_uint8						_reserved[13];
} usbd_connect_parm_t;

extern int					usbd_connect(usbd_connect_parm_t *parm, struct usbd_connection **connection);
extern int					usbd_disconnect(struct usbd_connection *connection);
extern int					usbd_hcd_ext_info(struct usbd_connection *connection, _uint32 cindex, usbd_hcd_info_t *info);
extern int					usbd_hcd_info(struct usbd_connection *connection, usbd_hcd_info_t *info);
extern int					usbd_topology(struct usbd_connection *connection, usbd_bus_topology_t *tp);
extern int					usbd_topology_ext(struct usbd_connection *connection, _uint8 busno, usbd_bus_topology_t *tp);

extern int					usbd_attach(struct usbd_connection *connection, usbd_device_instance_t *instance, size_t extra, struct usbd_device **device);
extern int					usbd_detach(struct usbd_device *device);
extern int					usbd_select_config(struct usbd_device *device, _uint8 config);
extern int					usbd_select_interface(struct usbd_device *device, _uint8 iface, _uint8 alternate);
extern int					usbd_hub_event(struct usbd_device *device, _uint8 port, _uint32 dir, _uint8 speed);

extern int					usbd_open_pipe(struct usbd_device *device, usbd_descriptors_t *desc, struct usbd_pipe **pipe);
extern int					usbd_close_pipe(struct usbd_pipe *pipe);
extern int					usbd_reset_pipe(struct usbd_pipe *pipe);
extern int					usbd_abort_pipe(struct usbd_pipe *pipe);
extern int					usbd_reset_device(struct usbd_device *device);

extern struct usbd_urb		*usbd_alloc_urb(struct usbd_urb *link);
extern struct usbd_urb		*usbd_free_urb(struct usbd_urb *urb);
extern void					*usbd_alloc(size_t size);
extern void					usbd_free(void *ptr);
extern paddr_t				usbd_mphys(const void *ptr);

extern int					usbd_descriptor(struct usbd_device *device, int set, _uint8 type, _uint16 rtype, _uint8 index, _uint16 langid, _uint8 *desc, size_t len);
extern int					usbd_feature(struct usbd_device *device, int set, _uint16 feature, _uint16 rtype, _uint16 index);
extern int					usbd_status(struct usbd_device *device, _uint16 rtype, _uint16 index, void *addr, _uint32 len);

extern int					usbd_setup_vendor(struct usbd_urb *urb, _uint32 flags, _uint16 request, _uint16 rtype, _uint16 value, _uint16 index, void *addr, _uint32 len);
extern int					usbd_setup_isochronous(struct usbd_urb *urb, _uint32 flags, _int32 frame, void *addr, _uint32 len);
extern int					usbd_setup_bulk(struct usbd_urb *urb, _uint32 flags, void *addr, _uint32 len);
extern int					usbd_setup_interrupt(struct usbd_urb *urb, _uint32 flags, void *addr, _uint32 len);
extern int					usbd_io(struct usbd_urb *urb, struct usbd_pipe *pipe, void (*func)(struct usbd_urb *, struct usbd_pipe *, void *), void *handle, _uint32 timeout);
extern int					usbd_urb_status(struct usbd_urb *urb, _uint32 *status, _uint32 *length);

extern int					usbd_get_frame(struct usbd_device *device, _int32 *fnum, _int32 *flen);

extern usbd_descriptors_t	*usbd_parse_descriptors(struct usbd_device *device, struct usbd_desc_node *root, _uint8 type, int index, struct usbd_desc_node **node);
extern char					*usbd_string(struct usbd_device *device, _uint8 index, int langid);

extern void								usbd_args_lookup(struct usbd_connection *connection, int *argc, char ***argv);
extern const char						*usbd_args_module(struct usbd_connection *connection, char *module);
extern struct usbd_device				*usbd_device_lookup(struct usbd_connection *connection, usbd_device_instance_t *instance);
extern void								*usbd_device_extra(struct usbd_device *device);
extern _uint8							usbd_pipe_endpoint(struct usbd_pipe *pipe);
extern struct usbd_device				*usbd_pipe_device(struct usbd_pipe *pipe);
extern usbd_device_descriptor_t			*usbd_device_descriptor(struct usbd_device *device, struct usbd_desc_node **node);
extern usbd_hub_descriptor_t			*usbd_hub_descriptor(struct usbd_device *device, struct usbd_desc_node **node);
extern usbd_string_descriptor_t			*usbd_languages_descriptor(struct usbd_device *device, struct usbd_desc_node **node);
extern usbd_configuration_descriptor_t	*usbd_configuration_descriptor(struct usbd_device *device, _uint8 config, struct usbd_desc_node **node);
extern usbd_interface_descriptor_t		*usbd_interface_descriptor(struct usbd_device *device, _uint8 config, _uint8 iface, _uint8 alternate, struct usbd_desc_node **node);
extern usbd_endpoint_descriptor_t		*usbd_endpoint_descriptor(struct usbd_device *device, _uint8 config, _uint8 iface, _uint8 alternate, _uint8 endpoint, struct usbd_desc_node **node);

__END_DECLS

#endif
