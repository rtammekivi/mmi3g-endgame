#ifndef USBD_H
#define USBD_H

struct usbd_connection;
struct usbd_device;

struct usbd_connect_parm_t {
    int m_data[12];
};

struct usbd_port_attachment_t {
    unsigned char upstream_devno;
    unsigned char upstream_port;
    unsigned char upstream_port_speed;
    unsigned char m_3[5];
};

struct usbd_bus_topology_t {
    usbd_port_attachment_t ports[64];
};

struct usbd_device_instance_t {
    unsigned char path;
    unsigned char devno;
    unsigned char m_2[34];
};

struct usbd_device_descriptor_t {
    unsigned char bLength;
    unsigned char bDescriptorType;
    unsigned short bcdUSB;
    unsigned char bDeviceClass;
    unsigned char bDeviceSubClass;
    unsigned char bDeviceProtocol;
    unsigned char bMaxPacketSize0;
    unsigned short idVendor;
    unsigned short idProduct;
    unsigned short bcdDevice;
    unsigned char iManufacturer;
    unsigned char iProduct;
    unsigned char iSerialNumber;
    unsigned char bNumConfigurations;
};

struct usbd_configuration_descriptor_t {
    unsigned char bLength;
    unsigned char bDescriptorType;
    unsigned short wTotalLength;
    unsigned char bNumInterfaces;
    unsigned char bConfigurationValue;
    unsigned char iConfiguration;
    unsigned char bmAttributes;
    unsigned char MaxPower;
};

struct usbd_interface_descriptor_t {
    unsigned char bLength;
    unsigned char bDescriptorType;
    unsigned char bInterfaceNumber;
    unsigned char bAlternateSetting;
    unsigned char bNumEndpoints;
    unsigned char bInterfaceClass;
    unsigned char bInterfaceSubClass;
};

extern "C" {
int usbd_connect(usbd_connect_parm_t *parm, usbd_connection **connection) __asm__("FUN_08049fd8");
int usbd_disconnect(usbd_connection *connection) __asm__("FUN_0804c3d4");
int usbd_topology(usbd_connection *connection, unsigned char bus, usbd_bus_topology_t *topology) __asm__("FUN_0804a144");
int usbd_attach(usbd_connection *connection, usbd_device_instance_t *instance, unsigned extra, usbd_device **device) __asm__("FUN_0804a780");
int usbd_detach(usbd_device *device) __asm__("FUN_0804a4c4");
usbd_device_descriptor_t *usbd_device_descriptor(usbd_device *device, void *node) __asm__("FUN_08048c7c");
usbd_configuration_descriptor_t *usbd_configuration_descriptor(usbd_device *device, unsigned char configuration, void *node) __asm__("FUN_0804bd7c");
usbd_interface_descriptor_t *usbd_interface_descriptor(usbd_device *device, unsigned char configuration, unsigned char interface, unsigned char alternate, void *node) __asm__("FUN_0804b83c");
const char *usbd_string(usbd_device *device, unsigned char index, int language) __asm__("FUN_08049130");
}

extern const usbd_connect_parm_t defaultConnectParameters __asm__("d_09592fa0");

#endif
