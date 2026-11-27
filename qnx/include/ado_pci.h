
















#ifndef _ADO_PCI_H_INCLUDED_
#define _ADO_PCI_H_INCLUDED_



struct ado_pci
{
	int32_t 	index;
	int32_t 	id;
	void   		*handle;
	uint16_t	vendor;
	uint16_t	device;
	uint16_t	subsystem;
	uint16_t	subsysvendor;
	uint8_t		devfunc;
	uint8_t		revision;
	uint8_t		class_protocol;
	uint8_t		busnumber;
	uint32_t	irq;
	uint64_t	bmstr;
	uint64_t	iobase[6];
	uint32_t	iolen[6];
	uint32_t	class;
	uint32_t	spare[3];
};





struct ado_pci *ado_pci_device ( int32_t vendor , int32_t device , char *args );
void ado_pci_release ( struct ado_pci *pci );

#endif
