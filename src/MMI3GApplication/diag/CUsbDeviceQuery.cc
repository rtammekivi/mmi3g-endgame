/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CUsbDeviceC1Ev=0x085f97b4 _ZN10CUsbDeviceD1Ev=0x085f9810 _ZN14CUsbDeviceListC1Ev=0x085dfad0 _ZN14CUsbDeviceListD1Ev=0x085e00cc _ZN17CUsbDeviceDetailsC1Ev=0x085f9820 _ZN17CUsbDeviceDetailsD1Ev=0x085f9974 memcpy=0x08049910 */
#include "CUsbDeviceQuery.h"
#include "usbd.h"

extern "C" void *fillMemory(void *destination, int value, unsigned size) __asm__("FUN_0804b7cc");
extern "C" int formatText(char *text, const char *format, ...) __asm__("FUN_0804bf58");

extern const CHBTraceInfo traceDeviceDetails __asm__("d_09ce1d58");
extern const CHBTraceInfo traceDevices __asm__("d_09ce1d64");
extern const char sConnectFailed[] __asm__("s_09592fd0");
extern const char sNoInfo[] __asm__("s_09592ffc");
extern const char sAudio[] __asm__("s_09593010");
extern const char sCdcControl[] __asm__("s_09593020");
extern const char sHid[] __asm__("s_0959302c");
extern const char sPhysical[] __asm__("s_09593030");
extern const char sImage[] __asm__("s_09593040");
extern const char sPrinter[] __asm__("s_09593050");
extern const char sMassStorage[] __asm__("s_09593058");
extern const char sHub[] __asm__("s_09593068");
extern const char sCdcData[] __asm__("s_0959306c");
extern const char sSmartCard[] __asm__("s_09593078");
extern const char sContentSecurity[] __asm__("s_09593084");
extern const char sVideo[] __asm__("s_09593098");
extern const char sDiagnostic[] __asm__("s_095930a8");
extern const char sWireless[] __asm__("s_095930bc");
extern const char sMisc[] __asm__("s_095930d0");
extern const char sApplicationSpecific[] __asm__("s_095930d8");
extern const char sVendorSpecific[] __asm__("s_095930f0");
extern const char sOtherClass[] __asm__("s_09593100");
extern const char sDetachFailed[] __asm__("s_0959312c");
extern const char sNoDevice[] __asm__("s_09593140");
extern const char sDeviceError[] __asm__("s_09593170");
extern const char sDisconnectFailed[] __asm__("s_095931b0");
extern const char sFoundDevice[] __asm__("s_095931e0");

void CUsbDeviceQuery::requestDeviceDetails(const CUsbDevice &device)
{
    CHBTrace trace(&traceDeviceDetails);
    char text[64];
    usbd_bus_topology_t topology;
    usbd_device_instance_t instance;
    CUsbDeviceDetails details;
    usbd_connect_parm_t parameters = defaultConnectParameters;
    details.m_address = device.m_address;
    details.m_bus = device.m_bus;
    usbd_connection *connection;
    int result = usbd_connect(&parameters, &connection);
    if (result) {
        trace.error(sConnectFailed, result);
        responseDeviceDetails(details, USB_CONNECT_FAILED);
        return;
    }
    usbd_device *usbDevice;
    int error;
    result = usbd_topology(connection, device.m_bus, &topology);
    if (result) {
        error = USB_TOPOLOGY_FAILED;
    } else if (topology.ports[device.m_address].upstream_devno == 0xff) {
        error = USB_NO_DEVICE;
    } else {
        fillMemory(&instance, -1, sizeof(instance));
        instance.path = device.m_bus;
        instance.devno = device.m_address;
        result = usbd_attach(connection, &instance, 0, &usbDevice);
        if (result) {
            error = USB_ATTACH_FAILED;
        } else {
            usbd_device_descriptor_t *descriptor = usbd_device_descriptor(usbDevice, 0);
            if (!descriptor) {
                error = USB_NO_DEVICE_DESCRIPTOR;
            } else {
                usbd_configuration_descriptor_t *configuration = usbd_configuration_descriptor(usbDevice, 1, 0);
                if (!configuration) {
                    error = USB_NO_CONFIGURATION_DESCRIPTOR;
                } else {
                    usbd_interface_descriptor_t *interface =
                        usbd_interface_descriptor(usbDevice, configuration->bConfigurationValue, 0, 0, 0);
                    if (!interface) {
                        error = USB_NO_INTERFACE_DESCRIPTOR;
                    } else {
                        if (descriptor->bDeviceClass) {
                            details.m_class = descriptor->bDeviceClass;
                            details.m_subClass = descriptor->bDeviceSubClass;
                        } else {
                            details.m_class = interface->bInterfaceClass;
                            details.m_subClass = interface->bInterfaceSubClass;
                        }
                        details.m_upstreamPort = topology.ports[device.m_address].upstream_port;
                        details.m_upstreamAddress = topology.ports[device.m_address].upstream_devno;
                        details.m_vendor = descriptor->idVendor;
                        details.m_product = descriptor->idProduct;
                        details.m_protocol = descriptor->bDeviceProtocol;
                        details.m_speed = topology.ports[device.m_address].upstream_port_speed;
                        details.m_configurations = descriptor->bNumConfigurations;
                        details.m_interfaces = configuration->bNumInterfaces;
                        details.m_attributes = configuration->bmAttributes;
                        details.m_maxPower = configuration->MaxPower;
                        details.m_manufacturer = usbd_string(usbDevice, descriptor->iManufacturer, 0);
                        details.m_productName = usbd_string(usbDevice, descriptor->iProduct, 0);
                        details.m_serialNumber = usbd_string(usbDevice, descriptor->iSerialNumber, 0);
                        switch (details.m_class) {
                        case 0:
                            details.m_className = sNoInfo;
                            break;
                        case 1:
                            details.m_className = sAudio;
                            break;
                        case 2:
                            details.m_className = sCdcControl;
                            break;
                        case 3:
                            details.m_className = sHid;
                            break;
                        case 5:
                            details.m_className = sPhysical;
                            break;
                        case 6:
                            details.m_className = sImage;
                            break;
                        case 7:
                            details.m_className = sPrinter;
                            break;
                        case 8:
                            details.m_className = sMassStorage;
                            break;
                        case 9:
                            details.m_className = sHub;
                            break;
                        case 10:
                            details.m_className = sCdcData;
                            break;
                        case 11:
                            details.m_className = sSmartCard;
                            break;
                        case 13:
                            details.m_className = sContentSecurity;
                            break;
                        case 14:
                            details.m_className = sVideo;
                            break;
                        case 220:
                            details.m_className = sDiagnostic;
                            break;
                        case 224:
                            details.m_className = sWireless;
                            break;
                        case 239:
                            details.m_className = sMisc;
                            break;
                        case 254:
                            details.m_className = sApplicationSpecific;
                            break;
                        case 255:
                            details.m_className = sVendorSpecific;
                            break;
                        default:
                            formatText(text, sOtherClass, descriptor->bDeviceClass);
                            details.m_className = text;
                            break;
                        }
                        error = USB_NO_ERROR;
                    }
                }
            }
            result = usbd_detach(usbDevice);
            if (result) {
                trace.error(sDetachFailed);
                error = USB_DETACH_FAILED;
            }
        }
    }
    if (error) {
        if (error == USB_NO_DEVICE)
            trace.info(sNoDevice, device.m_address, device.m_bus);
        else
            trace.info(sDeviceError, error, device.m_address, device.m_bus);
    }
    responseDeviceDetails(details, error);
    result = usbd_disconnect(connection);
    if (result) {
        trace.error(sDisconnectFailed, result);
        return;
    }
}

void CUsbDeviceQuery::requestDevices()
{
    CHBTrace trace(&traceDevices);
    usbd_bus_topology_t topology;
    usbd_device_instance_t instance;
    int error = USB_NO_ERROR;
    CUsbDeviceList devices;
    usbd_connect_parm_t parameters = defaultConnectParameters;
    usbd_connection *connection;
    int result = usbd_connect(&parameters, &connection);
    if (result) {
        trace.error(sConnectFailed, result);
        responseDevices(devices, USB_CONNECT_FAILED);
        return;
    }
    unsigned char bus = 0;
    do {
        result = usbd_topology(connection, bus, &topology);
        if (result) {
            error = USB_TOPOLOGY_FAILED;
        } else {
            for (unsigned address = 0; address < 64; address++) {
                if (topology.ports[address].upstream_devno == 0xff)
                    continue;
                CUsbDevice device;
                device.m_bus = bus;
                device.m_address = address;
                fillMemory(&instance, -1, sizeof(instance));
                instance.path = bus;
                instance.devno = address;
                usbd_device *usbDevice;
                result = usbd_attach(connection, &instance, 0, &usbDevice);
                if (result) {
                    error = USB_ATTACH_FAILED;
                    break;
                }
                usbd_device_descriptor_t *descriptor = usbd_device_descriptor(usbDevice, 0);
                if (!descriptor) {
                    error = USB_NO_DEVICE_DESCRIPTOR;
                    break;
                }
                if (descriptor->bDeviceClass) {
                    device.m_class = descriptor->bDeviceClass;
                } else {
                    usbd_configuration_descriptor_t *configuration = usbd_configuration_descriptor(usbDevice, 1, 0);
                    if (!configuration) {
                        error = USB_NO_CONFIGURATION_DESCRIPTOR;
                        break;
                    }
                    usbd_interface_descriptor_t *interface =
                        usbd_interface_descriptor(usbDevice, configuration->bConfigurationValue, 0, 0, 0);
                    if (!interface) {
                        error = USB_NO_INTERFACE_DESCRIPTOR;
                        break;
                    }
                    device.m_class = interface->bInterfaceClass;
                }
                devices.append(device);
                error = USB_NO_ERROR;
                trace.info(sFoundDevice, device.m_bus, device.m_address, device.m_class);
                result = usbd_detach(usbDevice);
                if (result) {
                    trace.error(sDetachFailed);
                    error = USB_DETACH_FAILED;
                    break;
                }
            }
        }
        bus++;
    } while (bus <= 8);
    responseDevices(devices, error);
    result = usbd_disconnect(connection);
    if (result) {
        trace.error(sDisconnectFailed, result);
        return;
    }
}
