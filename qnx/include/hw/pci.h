


















#ifndef __PCI_H_INCLUDED

#include <_pack1.h>

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#ifndef _INTTYPES_H_INCLUDED
 #include <inttypes.h>
#endif

#ifndef __TYPES_H_INCLUDED
 #include <sys/types.h>
#endif

__BEGIN_DECLS

struct _pci_config_regs
{
        uint16_t          Vendor_ID;
        uint16_t          Device_ID;
        uint16_t          Command;
        uint16_t          Status;
        uint8_t           Revision_ID;
        uint8_t           Class_Code[3];
        uint8_t           Cache_Line_Size;
        uint8_t           Latency_Timer;
        uint8_t           Header_Type;
        uint8_t           BIST;
        uint32_t          Base_Address_Regs[6];
        uint32_t          CardBus_CIS;
		uint16_t          Sub_Vendor_ID;
		uint16_t          Sub_System_ID;
        uint32_t          ROM_Base_Address;
		uint8_t           Capabilities_Pointer;
		uint8_t           Reserved2 [3];
        uint32_t          Reserved3;
        uint8_t           Interrupt_Line;
        uint8_t           Interrupt_Pin;
        uint8_t           Min_Gnt;
        uint8_t           Max_Lat;
        uint8_t           Device_Dependent_Regs[192];
};

struct _pci_bridge_config_regs
{
        uint16_t          Vendor_ID;
        uint16_t          Device_ID;
        uint16_t          Command;
        uint16_t          Status;
        uint8_t           Revision_ID;
        uint8_t           Class_Code[3];
        uint8_t           Cache_Line_Size;
        uint8_t           Latency_Timer;
        uint8_t           Header_Type;
        uint8_t           BIST;
        uint32_t          Base_Address_Regs[2];
		uint8_t           Primary_Bus_Number;
		uint8_t           Secondary_Bus_Number;
		uint8_t           Subordinate_Bus_Number;
        uint8_t           Secondary_Latency_Timer;
		uint8_t           IO_Base;
		uint8_t           IO_Limit;
		uint16_t          Secondary_Status;
		uint16_t          Memory_Base;
		uint16_t          Memory_Limit;
		uint16_t          Prefetchable_Memory_Base;
		uint16_t          Prefetchable_Memory_Limit;
		uint32_t          Prefetchable_Base_Upper32;
		uint32_t          Prefetchable_Limit_Upper32;
		uint16_t          IO_Base_Upper16;
		uint16_t          IO_Limit_Upper16;
		uint8_t           Capabilities_Pointer;
        uint8_t           Reserved1 [3];
        uint32_t          ROM_Base_Address;
        uint8_t           Interrupt_Line;
        uint8_t           Interrupt_Pin;
		uint16_t          Bridge_Control;
        uint8_t           Device_Dependent_Regs[192];
};

struct _pci_cardbus_config_regs
{
        uint16_t           Vendor_ID;
        uint16_t           Device_ID;
        uint16_t           Command;
        uint16_t           Status;
        uint8_t            Revision_ID;
        uint8_t            Class_Code[3];
        uint8_t            Cache_Line_Size;
        uint8_t            Latency_Timer;
        uint8_t            Header_Type;
        uint8_t            BIST;
        uint32_t           Socket_Exca_Base_Reg;
		uint8_t            Capabilities_Pointer;
        uint8_t            reserved1;
        uint16_t           Secondary_Status;
        uint8_t            Pci_Bus_Num;
        uint8_t            Cardbus_Bus_Num;
        uint8_t            Sub_Bus_Num;
        uint8_t            Cardbus_Latency_Timer;
        uint32_t           Mem_Base_Reg_0;
        uint32_t           Mem_Limit_Reg_0;
        uint32_t           Mem_Base_Reg_1;
        uint32_t           Mem_Limit_Reg_1;
        uint32_t           Io_Base_Reg_0;
        uint32_t           Io_Limit_Reg_0;
        uint32_t           Io_Base_Reg_1;
        uint32_t           Io_Limit_Reg_1;
        uint8_t            Interrupt_Line;
        uint8_t            Interrupt_Pin;
        uint16_t           Bridge_Control;
        uint16_t           Subsystem_Vendor_Id;
        uint16_t           Subsystem_Id;
        uint32_t           If_Legacy_Base_Reg;
        uint8_t            reserved2[56];
        uint32_t           System_Control;
        uint8_t            reserved3[8];
		uint32_t           Multifunction_Routing;
        uint8_t            Retry_Status;
        uint8_t            Card_Control;
        uint8_t            Device_Control;
        uint8_t            Buffer_Control;
        uint32_t           Dma_Reg_0;
        uint32_t           Dma_Reg_1;
        uint8_t            Device_Dependent_Regs[100];
};

struct  _pci_capability_pointer_32
{
		uint8_t                 Capability_ID;
		uint8_t                 Next_Pointer;
		uint16_t				Message_Control;
		uint32_t				Message_Address;
		uint16_t				Message_Data;
};

struct  _pci_capability_pointer_64
{
		uint8_t                 Capability_ID;
		uint8_t                 Next_Pointer;
		uint16_t				Message_Control;
		uint32_t				Message_Address;
		uint32_t                Message_Upper_Address;
		uint16_t				Message_Data;
};

struct pci_dev_info {
		uint16_t		DeviceId;
		uint16_t		VendorId;
		uint16_t		SubsystemId;
		uint16_t		SubsystemVendorId;
		uint8_t			BusNumber;
		uint8_t			DevFunc;
		uint8_t			Revision;
		uint8_t			Rsvd[5];
		uint32_t		Class;
		uint32_t		Irq;

		uint64_t		CpuIoTranslation;
		uint64_t		CpuMemTranslation;
		uint64_t		CpuIsaTranslation;
		uint64_t		CpuBmstrTranslation;

		uint64_t		PciBaseAddress[6];
		uint64_t		CpuBaseAddress[6];
		uint32_t		BaseAddressSize[6];
		uint64_t		PciRom;
		uint64_t		CpuRom;
		uint32_t		RomSize;
		uint32_t		Rsvd1[3];
};

typedef struct _pci_route_buffer {
		uint16_t		BufferSize;
		uint16_t		DataBufferOffset;
		uint16_t		DataBufferSeg;
		} IRQRoutingOptionsBuffer;



#define PCI_CLASS_PRE						0x00000000
	#define PCI_SUBCLASS_PRE_ALL			0x00000000
	#define PCI_SUBCLASS_PRE_VGA			0x00000100
#define PCI_CLASS_STORAGE					0x00010000
	#define PCI_SUBCLASS_STORAGE_SCSI		0x00000000
	#define PCI_SUBCLASS_STORAGE_IDE		0x00000100
	#define PCI_SUBCLASS_STORAGE_FLOPPY		0x00000200
	#define PCI_SUBCLASS_STORAGE_IPI		0x00000300
	#define PCI_SUBCLASS_STORAGE_RAID		0x00000400
	#define PCI_SUBCLASS_STORAGE_OTHER		0x00008000
#define PCI_CLASS_NETWORK					0x00020000
	#define PCI_SUBCLASS_NETWORK_ETHERNET	0x00000000
	#define PCI_SUBCLASS_NETWORK_TOKENRING	0x00000100
	#define PCI_SUBCLASS_NETWORK_FDDI		0x00000200
	#define	PCI_SUBCLASS_NETWORK_ATM		0x00000300
	#define	PCI_SUBCLASS_NETWORK_ISDN		0x00000400
	#define PCI_SUBCLASS_NETWORK_OTHER		0x00008000
#define PCI_CLASS_DISPLAY					0x00030000
	#define PCI_SUBCLASS_DISPLAY_VGA		0x00000000
	#define PCI_SUBCLASS_DISPLAY_XGA		0x00000100
	#define	PCI_SUBCLASS_DISPLAY_3D			0x00000200
	#define PCI_SUBCLASS_DISPLAY_OTHER		0x00008000
#define PCI_CLASS_MULTIMEDIA				0x00040000
	#define PCI_SUBCLASS_MULTIMEDIA_VIDEO	0x00000000
	#define PCI_SUBCLASS_MULTIMEDIA_AUDIO	0x00000100
	#define	PCI_SUBCLASS_TELEPHONY			0x00000200
	#define PCI_SUBCLASS_MULTIMEDIA_OTHER	0x00008000
#define PCI_CLASS_MEMORY					0x00050000
	#define PCI_SUBCLASS_MEMORY_RAM			0x00000000
	#define PCI_SUBCLASS_MEMORY_FLASH		0x00000100
	#define PCI_SUBCLASS_MEMORY_OTHER		0x00008000
#define PCI_CLASS_BRIDGE					0x00060000
	#define PCI_SUBCLASS_BRIDGE_HOST		0x00000000
	#define PCI_SUBCLASS_BRIDGE_ISA			0x00000100
	#define PCI_SUBCLASS_BRIDGE_EISA		0x00000200
	#define PCI_SUBCLASS_BRIDGE_MC			0x00000300
	#define PCI_SUBCLASS_BRIDGE_PCI			0x00000400
	#define PCI_SUBCLASS_BRIDGE_PCMCIA		0x00000500
	#define	PCI_SUBCLASS_BRIDGE_CARDBUS		0x00000700
	#define PCI_SUBCLASS_BRIDGE_OTHER		0x00008000
#define PCI_CLASS_COMMUNICATIONS			0x00070000
	#define	PCI_SUBCLASS_COMMS_SERIAL		0x00000000
	#define	PCI_SUBCLASS_COMMS_PARALLEL		0x00000100
	#define	PCI_SUBCLASS_COMMS_MULTIPORT	0x00000200
	#define	PCI_SUBCLASS_COMMS_MODEM		0x00000300
	#define	PCI_SUBCLASS_COMMS_OTHER		0x00008000
#define PCI_CLASS_SYSTEM					0x00080000
#define PCI_CLASS_INPUT						0x00090000
	#define PCI_SUBCLASS_INPUT_KBD			0x00000100
	#define PCI_SUBCLASS_INPUT_DIGITIZER	0x00000200
	#define PCI_SUBCLASS_INPUT_MOUSE		0x00000300
	#define PCI_SUBCLASS_INPUT_OTHER		0x00008000
#define PCI_CLASS_STATION					0x000a0000
#define PCI_CLASS_PROCESSOR					0x000b0000
#define PCI_CLASS_SERIAL					0x000c0000
	#define PCI_SUBCLASS_SERIAL_FIREWIRE	0x00000000
	#define PCI_SUBCLASS_SERIAL_ACCESS		0x00000100
	#define PCI_SUBCLASS_SERIAL_SSA			0x00000200
	#define PCI_SUBCLASS_SERIAL_USB			0x00000300
	#define PCI_SUBCLASS_SERIAL_FIBRECHNL	0x00000400

#define PCI_CLASS_UNDEFINED					0xFF0000


#define PCI_IS_IO(address)              ((address) & 1)
#define PCI_IS_MEM(address)             (!PCI_IS_IO(address))
#define PCI_IO_ADDR(address)            ((address) & ~0x3)
#define PCI_MEM_ADDR(address)           ((address) & ~0xf)
#define PCI_ROM_ADDR(address)           ((address) & ~1)
#define PCI_IS_MMAP20(address)          ((address) & 0x2)
#define PCI_IS_MMAP32(address)          (!((address) & 0x6))
#define PCI_IS_MMAP64(address)          ((address) & 0x4)
#define	PCI_IS_PREFETCH(address)		((address) & 0x8)
#define	PCI_IS_MULTIFUNC(address)		((address) & 0x80)
#define	PCI_DEVNO(address)				((address) >> 3)
#define	PCI_FUNCNO(address)				((address) & 7)
#define	PCI_DEVFUNC(dev,func)			((dev<<3)|(func))
#define PCI_CLASS(class)				(((class) & 0xff0000) >> 16)
#define PCI_SUBCLASS(class)				(((class) & 0xff00) >> 8)
#define PCI_INTERFACE(class)			((class) & 0xff)


#define	PCI_COMMAND_IO_ENABLE			0x0001
#define	PCI_COMMAND_MEM_ENABLE			0x0002
#define	PCI_COMMAND_MASTER_ENABLE		0x0004
#define	PCI_COMMAND_SPECIAL_ENABLE		0x0008
#define	PCI_COMMAND_INVALIDATE_ENABLE	0x0010
#define	PCI_COMMAND_PALETTE_ENABLE		0x0020
#define	PCI_COMMAND_PARITY_ENABLE		0x0040
#define	PCI_COMMAND_STEPPING_ENABLE		0x0080
#define	PCI_COMMAND_SERR_ENABLE			0x0100
#define	PCI_COMMAND_BACKTOBACK_ENABLE	0x0200

#define	PCI_STATUS_CAPABILITIES			0x0010
#define	PCI_STATUS_66MHZ_OKAY			0x0020
#define	PCI_STATUS_UDF_SUPPORTED		0x0040
#define	PCI_STATUS_BACKTOBACK_OKAY		0x0080
#define	PCI_STATUS_PARITY_ERROR			0x0100
#define	PCI_STATUS_DEVSEL_FAST			0x0000
#define	PCI_STATUS_DEVSEL_MEDIUM		0x0200
#define	PCI_STATUS_DEVSEL_SLOW			0x0400
#define	PCI_STATUS_DEVSEL_MASK			0x0600
#define	PCI_STATUS_DEVSEL_SHIFT			9
#define	PCI_STATUS_TARGET_TARGET_ABORT	0x0800
#define	PCI_STATUS_MASTER_TARGET_ABORT	0x1000
#define	PCI_STATUS_MASTER_ABORT			0x2000
#define	PCI_STATUS_SPECIAL_ERROR		0x4000
#define	PCI_STATUS_PARITY_DETECT		0x8000

#define PCI_ISPACEEN					0x00000001
#define PCI_MSPACEEN					0x00000002
#define PCI_MASTEREN					0x00000004



#define	PCI_CAP_POWER_MANAGEMENT        0x01
#define	PCI_CAP_AGP                     0x02
#define	PCI_CAP_VPD                     0x03
#define PCI_CAP_SLOT_ID                 0x04
#define PCI_CAP_MSI                     0x05
#define PCI_CAP_CPCI_HOT_SWAP           0x06



#define PCI_SHARE			0x000000001
#define PCI_PERSIST			0x000000002
#define	PCI_SEARCH_VEND		0x000000010
#define	PCI_SEARCH_VENDEV	0x000000020
#define	PCI_SEARCH_CLASS	0x000000040
#define	PCI_SEARCH_BUSDEV	0x000000080
#define	PCI_SEARCH_MASK		0x0000000f0
#define	PCI_MASK_VENDDEV	0x000000100
#define PCI_INIT_IRQ		0x000010000
#define PCI_INIT_ROM		0x000020000
#define PCI_INIT_BASE0		0x000040000
#define PCI_INIT_BASE1		0x000080000
#define PCI_INIT_BASE2		0x000100000
#define PCI_INIT_BASE3		0x000200000
#define PCI_INIT_BASE4		0x000400000
#define PCI_INIT_BASE5		0x000800000
#define	PCI_MASTER_ENABLE	0x001000000
#define	PCI_FASTB2B			0x002000000
#define	PCI_MGR_ATTACH		0x004000000
#define PCI_INIT_ALL		0x000fd0000
#define	PCI_HW_INIT			0x000fe0000



#define PCI_SUCCESS                     0x00
#define PCI_UNSUPPORTED_FUNCT           0x81
#define PCI_BAD_VENDOR_ID               0x83
#define PCI_DEVICE_NOT_FOUND            0x86
#define PCI_BAD_REGISTER_NUMBER         0x87
#define PCI_SET_FAILED                  0x88
#define PCI_BUFFER_TOO_SMALL            0x89



extern int pci_attach(unsigned flags);
extern int pci_detach(unsigned handle);
extern int pci_find_device(unsigned devid, unsigned venid, unsigned index,
                                unsigned *busnum, unsigned *devfuncnum);
extern int pci_read_config(void *handle, unsigned offset, unsigned cnt,
								size_t size, void *bufptr);
extern int pci_write_config(void *handle, unsigned offset, unsigned cnt,
								size_t size, const void *bufptr);
extern void *pci_attach_device(void *handle, uint32_t flags, uint16_t idx, void *bufptr);
extern int pci_detach_device(void *handle);

extern int pci_read_config_bus(unsigned busnum, unsigned devfuncnum,
                    unsigned offset, unsigned cnt, size_t size, void *bufptr);
#define pci_read_config8(_a, _b, _c, _d, _e) pci_read_config_bus((_a), (_b), (_c), (_d), 1, (_e))
#define pci_read_config16(_a, _b, _c, _d, _e) pci_read_config_bus((_a), (_b), (_c), (_d), 2, (_e))
#define pci_read_config32(_a, _b, _c, _d, _e) pci_read_config_bus((_a), (_b), (_c), (_d), 4, (_e))


extern int pci_write_config_bus(unsigned busnum, unsigned devfuncnum,
                     unsigned offset, unsigned cnt, size_t size, const void *bufptr);
#define pci_write_config8(_a, _b, _c, _d, _e) pci_write_config_bus((_a), (_b), (_c), (_d), 1, (_e))
#define pci_write_config16(_a, _b, _c, _d, _e) pci_write_config_bus((_a), (_b), (_c), (_d), 2, (_e))
#define pci_write_config32(_a, _b, _c, _d, _e) pci_write_config_bus((_a), (_b), (_c), (_d), 4, (_e))

extern int pci_generate_special_cycle(unsigned Busnum,
                                unsigned long SpecialCycleData);
extern int pci_find_class(unsigned long ClassCode, unsigned index,
                                unsigned *busnum, unsigned *devfuncnum);
extern int pci_present(unsigned *lastbus, unsigned *version,
                                unsigned *hardware);
extern int pci_map_irq (unsigned busnum, unsigned devfuncnum, short intno, short intpin);

extern int pci_rescan_bus (void);

extern int pci_irq_routing_options (IRQRoutingOptionsBuffer *, uint32_t *);

__END_DECLS

#include <_packpop.h>

#define __PCI_H_INCLUDED
#endif
