/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.bluetooth;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSIBluetooth
extends DSIGlobal {
    public static final int VERSION_MAJOR = 4;
    public static final int VERSION_MINOR = 3;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_ACCESSIBLEMODE = 1;
    public static final int ATTR_BTSTATE = 2;
    public static final int ATTR_DISCOVEREDDEVICES = 3;
    public static final int ATTR_TRANSLATE = 4;
    public static final int ATTR_TRUSTEDDEVICES = 5;
    public static final int ATTR_PASSKEYSTATE = 6;
    public static final int ATTR_SERVICEREQUESTSTATE = 7;
    public static final int ATTR_USERFRIENDLYNAME = 8;
    public static final int ATTR_RECONNECTINDICATOR = 9;
    public static final int ATTR_INCOMINGSERVICEREQUEST = 10;
    public static final int ATTR_SUPPORTEDBTPROFILES = 11;
    public static final int ATTR_CURRENTSDPRECORD = 12;
    public static final int ATTR_MASTERROLEREQUESTERROR = 13;
    public static final int AM_UNSPECIFIED = 0;
    public static final int AM_NOT_ACCESSIBLE = 1;
    public static final int AM_DISCOVERABLE_ONLY = 2;
    public static final int AM_CONNECTABLE_ONLY = 3;
    public static final int AM_GENERAL_ACCESSIBLE = 4;
    public static final int AM_AUTO_DISCOVERABLE_FULL_ACCESSIBLE = 5;
    public static final int AUTHENTICATION_REJECT = 0;
    public static final int AUTHENTICATION_ACCEPT = 1;
    public static final int CONNECTION_REJECT = 0;
    public static final int CONNECTION_ACCEPT = 1;
    public static final int PS_NO_PASSKEY_REQUIRED = 0;
    public static final int PS_WAITING_FOR_PASSKEY = 1;
    public static final int PS_DISPLAY_PASSKEY = 2;
    public static final int PS_PASSKEY_ERROR = 3;
    public static final int SERVICE_REQUEST_NOT_ACTIVE = 0;
    public static final int SERVICE_REQUEST_ACTIVE = 1;
    public static final int BT_ON = 0;
    public static final int BT_OFF = 1;
    public static final int BT_NOT_FUNCTIONAL = 2;
    public static final int BT_SWITCHING_ON = 3;
    public static final int BT_SWITCHING_OFF = 4;
    public static final int BT_DIAGNOSE_NOT_ON_ALLOWED = 5;
    public static final int BT_TARGET_ON = 0;
    public static final int BT_TARGET_OFF = 1;
    public static final int BT_TARGET_ON_PERSIST = 2;
    public static final int BT_TARGET_OFF_PERSIST = 3;
    public static final int IM_UNSPECIFIED = 0;
    public static final int IM_DEVICE_DISCOVERY_ONLY = 1;
    public static final int IM_INCL_NAME_DISCOVERY = 2;
    public static final int IM_INCL_SERVICE_DISCOVERY = 3;
    public static final int IM_INCL_NAME_AND_SERVICE_DISCOVERY = 4;
    public static final int RESULT_OK = 0;
    public static final int RESULT_INTERMEDIATE = 1;
    public static final int RESULT_ABORTED = 2;
    public static final int ERROR_GENERAL = 3;
    public static final int ERROR_PAIRING_GENERAL = 4;
    public static final int ERROR_PAIRING_TIMEOUT = 5;
    public static final int ERROR_PAIRING_WRONG_PASSKEY = 6;
    public static final int ERROR_SERVICE_NOT_SUPPORTED = 7;
    public static final int TM_REVOKE_TRUST = 0;
    public static final int TM_GRANT_TRUST = 1;
    public static final int ST_NONE = 0;
    public static final int ST_UNSPECIFIED = 1;
    public static final int ST_TELEPHONY_HFP = 2;
    public static final int ST_TELEPHONY_SIMAP = 4;
    public static final int ST_TELEPHONY_HEADSET = 8;
    public static final int ST_TELEPHONY_HANDSET = 16;
    public static final int ST_PHONEBOOK = 32;
    public static final int ST_OBJECTPUSH_CLIENT = 64;
    public static final int ST_SYNCML = 128;
    public static final int ST_DUN_CLIENT = 256;
    public static final int ST_DUN_SERVER = 512;
    public static final int ST_AUDIO_SOURCE = 1024;
    public static final int ST_AUDIO_SINK = 2048;
    public static final int ST_HID = 4096;
    public static final int ST_BIP = 8192;
    public static final int ST_FTP = 16384;
    public static final int ST_PAN = 32768;
    public static final int ST_OBJECTPUSH_SERVER = 65536;
    public static final int ST_SPP = 131072;
    public static final int ST_AVRCP_TARGET = 262144;
    public static final int ST_ACRCP_CONTROLLER = 524288;
    public static final int ST_TELEPHONY_HFP_HF = 0x100000;
    public static final int ST_ALL = 0x1FFFFF;
    public static final int DC_UNSPECIFIED = 0;
    public static final int DC_NOT_CONNECTED = 1;
    public static final int DC_PHYSICAL_LINK_ESTABLISHED = 2;
    public static final int DC_SERVICE_CONNECTED = 3;
    public static final int LM_UNSPECIFIED = 0;
    public static final int LM_ACTIVE = 1;
    public static final int LM_HOLD = 2;
    public static final int LM_SNIFF = 3;
    public static final int LM_PARK = 4;
    public static final int SA_UNSPECIFIED = 0;
    public static final int SA_SERVICE_NOT_CONNECTED = 1;
    public static final int SA_SERVICE_CONNECTED = 2;
    public static final short RT_SETACCESSIBLEMODE = 1000;
    public static final short RT_REQUESTCONNECTSERVICE = 1001;
    public static final short RT_ABORTCONNECTSERVICE = 1002;
    public static final short RT_REQUESTDISCONNECTSERVICE = 1003;
    public static final short RT_REQUESTGETSERVICES = 1004;
    public static final short RT_REQUESTINQUIRY = 1005;
    public static final short RT_ABORTINQUIRY = 1006;
    public static final short RT_REQUESTPASSKEYRESPONSE = 1007;
    public static final short RT_REQUESTREMOVEAUTHENTICATION = 1008;
    public static final short RT_SETUSERFRIENDLYNAME = 1009;
    public static final short RT_REQUESTSWITCHBTSTATE = 1010;
    public static final short RT_REQUESTRECONNECTABORT = 1011;
    public static final short RT_REQUESTRECONNECTCONTINUE = 1012;
    public static final short RT_REQUESTRESTOREFACTORYSETTINGS = 1013;
    public static final short RT_REQUESTACCEPTINCOMINGSERVICEREQUEST = 1014;
    public static final short RT_REQUESTSETCURRENTSDPRECORD = 1015;
    public static final short RP_RESPONSECONNECTSERVICE = 2000;
    public static final short RP_RESPONSEABORTCONNECTSERVICE = 2001;
    public static final short RP_RESPONSEDISCONNECTSERVICE = 2002;
    public static final short RP_RESPONSEGETSERVICES = 2003;
    public static final short RP_RESPONSEINQUIRY = 2004;
    public static final short RP_RESPONSEABORTINQUIRY = 2005;
    public static final short RP_RESPONSEPASSKEYRESPONSE = 2006;
    public static final short RP_RESPONSEREMOVEAUTHENTICATION = 2007;
    public static final short RP_RESPONSESWITCHBTSTATE = 2008;
    public static final short RP_RESPONSERECONNECTABORT = 2009;
    public static final short RP_RESPONSERECONNECTCONTINUE = 2010;
    public static final short RP_RESPONSERESTOREFACTORYSETTINGS = 2011;
    public static final short RP_RESPONSEACCEPTINCOMINGSERVICEREQUEST = 2012;
    public static final short RP_RESPONSESETCURRENTSDPRECORD = 2013;

    public void setAccessibleMode(int var1) throws DSINonFatalException, DSIFatalException;

    public void requestConnectService(String var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void abortConnectService(String var1) throws DSINonFatalException, DSIFatalException;

    public void requestDisconnectService(String var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void requestGetServices(String var1) throws DSINonFatalException, DSIFatalException;

    public void requestInquiry(int var1, int var2, int var3) throws DSINonFatalException, DSIFatalException;

    public void abortInquiry() throws DSINonFatalException, DSIFatalException;

    public void requestPasskeyResponse(String var1, String var2, int var3, int var4) throws DSINonFatalException, DSIFatalException;

    public void requestRemoveAuthentication(String var1) throws DSINonFatalException, DSIFatalException;

    public void setUserFriendlyName(String var1) throws DSINonFatalException, DSIFatalException;

    public void requestSwitchBTState(int var1) throws DSINonFatalException, DSIFatalException;

    public void requestReconnectAbort() throws DSINonFatalException, DSIFatalException;

    public void requestReconnectContinue() throws DSINonFatalException, DSIFatalException;

    public void requestRestoreFactorySettings() throws DSINonFatalException, DSIFatalException;

    public void requestAcceptIncomingServiceRequest(String var1, int var2, boolean var3) throws DSINonFatalException, DSIFatalException;

    public void requestSetCurrentSDPRecord(long var1) throws DSINonFatalException, DSIFatalException;
}

