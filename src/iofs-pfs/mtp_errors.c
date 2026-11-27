#include "pfs.h"

static const char *mtp_errors[35] = {
	"Result OK (no error).",
	"Already initialized.",
	"Bad pipe",
	"Cancelled",
	"Datatype mismatch",
	"Device not connected",
	"Invalid data",
	"Invalid handle state",
	"IO Device error",
	"IO Pending error",
	"Not ready",
	"Not supported",
	"Read fault",
	"Sem timeout",
	"Transport undefined",
	"Bad length",
	"DS param error",
	"Empty",
	"Insufficient buffer",
	"Invalid block length",
	"Invalid data type",
	"Out of structures",
	"Not implemented",
	"MTP-specific error (see response code)",
	"Invalid argument",
	"Overflow",
	"Out of memory",
	"Fail",
	"Write Fault",
	"TimeOut",
	"Io incomplete",
	"Not found",
	"Invalid datatype",
	"Arithmetic overflow"
};

static const char *ptp_responses[] = {
	"Undefined",
	"OK",
	"General Error",
	"Session Not Open",
	"Invalid TransactionID",
	"Operation Not Supported",
	"Parameter Not Supported",
	"Incomplete Transfer",
	"Invalid StorageID",
	"Invalid ObjectHandle",
	"DeviceProp Not Supported",
	"Invalid ObjectFormatCode",
	"Store Full",
	"Object WriteProtected",
	"Store Read-Only",
	"Access Denied",
	"No Thumbnail Present",
	"SelfTest Failed",
	"Partial Deletion",
	"Store Not Available",
	"Specification By Format Unsupported",
	"No Valid ObjectInfo",
	"Invalid Code Format",
	"Unknown Vendor Code",
	"Capture Already Terminated",
	"Device Busy",
	"Invalid ParentObject",
	"Invalid DeviceProp Format",
	"Invalid DeviceProp Value",
	"Invalid Parameter",
	"Session Already Open",
	"Transaction Cancelled",
	"Specification of Destination Unsupported"
};

static const char *mtp_responses[] = {
	"Invalid_ObjectPropCode",
	"Invalid_ObjectProp_Format",
	"Invalid_ObjectProp_Value",
	"Invalid_ObjectReference",
	"Invalid_ObjectGroupCode",
	"Invalid_Dataset",
	"Specification_By_Group_Unsupported",
	"Specification_By_Depth_Unsupported",
	"Object_Too_Large"
};

const char *mtp_strerror(int hr)
{
	return mtp_errors[hr];
}

const char *mtp_response_name(unsigned short code)
{
	if (code >= 0x2000 && code <= 0x2020)
		return ptp_responses[code - 0x2000];
	if (code >= 0xa801 && code <= 0xa809)
		return mtp_responses[code - 0xa801];
	return "Unknown response code";
}
