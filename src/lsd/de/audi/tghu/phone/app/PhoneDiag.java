// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.phone.app;

import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.metrics.DateMetric;
import de.audi.tghu.phone.app.common.PhoneServiceImpl;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.phone.app.adb.AddressBookHandler;
import de.audi.tghu.phone.app.sds.PhoneSDSProxy;
import de.audi.tghu.phone.app.common.PhoneUtils;
import org.dsi.ifc.telephone.NetworkProvider;
import org.dsi.ifc.telephone.SuppServiceResponseStruct;
import org.dsi.ifc.telephone.FACData2;
import org.dsi.ifc.telephone.CFData2;
import org.dsi.ifc.telephone.CWResult;
import de.audi.tghu.phone.app.common.PhoneBTGateway;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.sds.GCFContainer;
import de.audi.atip.sds.SDSCallContainer;
import de.audi.tghu.phone.app.sds.PhoneSDSHandler;
import org.dsi.ifc.telephone.ServiceCodeTypeStruct;
import org.dsi.ifc.telephone.NetworkProviderName;
import org.dsi.ifc.telephone.NetworkIdentifiers;
import org.dsi.ifc.telephone.RegisterStateStruct;
import org.dsi.ifc.telephone.ActivationStateStruct;
import org.dsi.ifc.telephone.LockStateStruct;
import org.dsi.ifc.calllists.ListEntry;
import org.dsi.ifc.telephone.CallInformation;
import de.audi.atip.sds.GCFList;
import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.tghu.phone.app.AudioHandler;
import de.audi.tghu.phone.app.CallListListener;
import de.audi.tghu.phone.app.CallStateHandler;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.PhoneActivator;
import de.audi.tghu.phone.app.PhoneApplication;
import de.audi.tghu.phone.app.PhoneHMIApplication;
import de.audi.tghu.phone.app.PhoneModelBank;
import de.audi.tghu.phone.app.SetupListener;
import de.audi.tghu.phone.app.TelephoneListener;
import org.osgi.framework.ServiceReference;

public class PhoneDiag implements SwDiagnosisGateway
{
    private static final String MODEL_BANK = "ModelBank";
    private static final String ACTIVE_NUMBER = "activeNumber";
    private static final String ACTIVE_NAME = "activeName";
    private static final String CALLSTATE = "callState";
    private static final String DREASON = "disconnectReason";
    private static final String LOCKSTATE = "lockState";
    private static final String SEL_NUMBER = "selectedNumber";
    private static final String AUTO_REDIAL_COUNTER = "autoRedialCount";
    private static final String PIN_RETRY_COUNTER = "pinRetryCount";
    private static final String HFP_VERSION = "hfpVersion";
    private static final String PHONECALLS = "phoneCalls";
    private static final String NUMBERSDIALED = "numbersDialed";
    private static final String NUMBERSMISSED = "numbersMissed";
    private static final String NUMBERSRECEIVED = "numbersReceived";
    private static final String CSFLAGS = "callStateFlags";
    private static final String TEL_FEAT = "telFeat";
    private static final String SIGNAL_QUALITY = "signalQuality";
    private static final String NUMBER_TYPE = "numberType";
    private static String[] keys;
    private static final String UPDATE_ACTIVATIONSTATE = "updateActivationState";
    private static final String UPDATE_LOCKSTATE = "updateLockState";
    private static final String UPDATE_REGISTERSTATE = "updateRegisterState";
    private static final String UPDATE_CALLLIST = "updateCallList";
    private static final String UPDATE_CALLLIST_DISCONNECTING = "updateCallList_Disconnecting";
    private static final String UPDATE_CALLLIST_INCOMING = "updateCallList_Incoming";
    private static final String UPDATE_CALLLIST_INC_DISC = "updateCallList_Inc+Disc";
    private static final String UPDATE_CALLLIST_INC_DIAL = "updateCallList_Inc+Dial";
    private static final String UPDATE_CALLLIST_ACT_DIAL = "updateCallList_Act+Dial";
    private static final String UPDATE_CALLLIST_DIALING = "updateCallList_Dialing";
    private static final String UPDATE_CALLLIST_ACTIVE = "updateCallList_Active";
    private static final String UPDATE_CALLLIST_EMPTY = "updateCallListEmpty";
    private static final String UPDATE_DREASON = "updateDisconnectReason";
    private static final String UPDATE_SIGNALQUALITY = "updateSignalQuality";
    private static final String UPDATE_CLAMP15STATE = "updateClamp15State";
    private static final String UPDATE_CLAMPSSTATE = "updateClampSState";
    private static final String UPDATE_ERRORSTATE = "updateErrorState";
    private static final String UPDATE_HFMODE = "updateHandsFreeMode";
    private static final String UPDATE_MICMUTESTATE = "updateMicMuteState";
    private static final String UPDATE_NETWORKIDENTIFIERS = "updateNetworkIdentifiers";
    private static final String UPDATE_NETWORKPROVIDER = "updateNetworkProvider";
    private static final String UPDATE_SERVICECODETYPE = "updateServiceCodeType( 0: Normal 1: USSD 2: SSD)";
    private static final String UPDATE_TELFEAT = "updateTelFeatures";
    private static final String UPDATE_NAD_STATE = "updateNADState";
    private static final String UPDATE_LD_HU_WITH_ME = "updateLastDialedNumbersHU_withME";
    private static final String UPDATE_LD_HU_DUMMY = "updateLastDialedNumbersHU_Dummy";
    private static final String UPDATE_LD_ME_NAME_NUM = "updateLastDialedNumbersME_NameNumber";
    private static final String UPDATE_LD_ME_NUM_TIME = "updateLastDialedNumbersME_NumberTimeStamp";
    private static final String UPDATE_LD_ME_TIME = "updateLastDialedNumbersME_TimeStamp";
    private static final String UPDATE_LD_ME_NO_INFO = "updateLastDialedNumbersME_NoInfo";
    private static final String UPDATE_LD_ME = "updateLastDialedNumbersME";
    private static final String UPDATE_RC_HU = "updateReceivedNumbersHU";
    private static final String UPDATE_LD_HU_1ST = "updateLastDialedNumbersHU_1stEntry";
    private static final String UPDATE_CALL_STACK_SORT = "updateCallStackSorting";
    private static final String UPDATE_CDMA_THREE_WAY_CALLING_SETTING_ON = "updateCDMAThreeWayCallingSettingOn";
    private static final String UPDATE_CDMA_THREE_WAY_CALLING_SETTING_OFF = "updateCDMAThreeWayCallingSettingOff";
    private static final String RESPONSE_DIALNUMBER = "responseDialNumber";
    private static final String RESPONSE_FACILITYLOCK = "responseFacilityLock";
    private static final String RESPONSE_CALL_FORWARD_ERROR = "responseCallForward_Error";
    private static final String RESPONSE_CALL_FORWARD_OK = "responseCallForward_OK";
    private static final String RESPONSE_CALL_FORWARD_ALL = "responseCallForward_All";
    private static final String RESPONSE_NETWORK_SEARCH_EMPTY = "responseNetworkSearch_Empty";
    private static final String RESPONSE_NETWORK_REGISTRATION = "responseNetworkRegistration";
    private static final String REMOVE_NETWORK = "removeNetwork";
    private static final String AUTO_REDIAL = "autoRedial";
    private static final String RESET_FACTORY_SETTINGS = "resetFactorySettings";
    private static final String AUDIO_ADDING_SERVICE = "audioAddingService";
    private static final String AUDIO_REMOVE_SERVICE = "audioRemovedService";
    private static final String SET_NUMBER_SPELLER = "setNumberSpeller";
    private static final String SET_SIMCARD_ID = "setSIMCardID";
    private static final String SET_TELMODE = "setTelMode";
    private static final String SET_PHONE_STATE = "setPhoneState";
    private static final String HOLD_CALL = "holdCall";
    private static final String ENABLE_PIN = "enable";
    private static final String START_CONNECTION = "startConnection";
    private static final String STOP_CONNECTION = "stopConnection";
    private static final String SET_TEL_ENTERED = "setPhoneEntered";
    private static final String SET_MFL_PRESENT = "setMFLPresent";
    private static final String SET_DUMMY_BTHS = "setUseDummyBTHSDevices";
    private static final String ADB_DL_FINISHED = "adb_downloadFinished";
    private static final String MODIFY_LD_ENTRY = "modifyLastDialedEntry";
    private static final String DIAL_NUMBER_PHONE_SERVICE = "dialNumber_PhoneService";
    private static final String SWITCH_METRIC = "switchMetric(boolean:monthFirst boolean:AMPM)";
    private static final String SDS_NUMBER_ADD = "sdsNumberAdd";
    private static final String SDS_NUMBER_DEL = "sdsNumberDelete";
    private static final String SDS_NUMBER_GET = "sdsNumberGet";
    private static final String SDS_LIST_NUMBER_GET = "sdsListNumberGet";
    private static final String SDS_REDIAL_NUMBER = "sdsRedialNumber";
    private static final String SDS_NUMBER_DIAL = "sdsNumberDial";
    private static final String SDS_ENTER_PIN = "sdsEnterPIN";
    private static final String SDS_PIN_ADD = "sdsPINAdd";
    private static final String SDS_PIN_DEL = "sdsPINDelete";
    private static final String SDS_PIN_GET = "sdsPINGet";
    private static String[] commands;
    private PhoneActivator activator;
    
    public PhoneDiag(final PhoneActivator activator) {
        this.activator = activator;
    }
    
    public int getId() {
        return PhoneHMIApplication.getInstance().getId();
    }
    
    public String[] getKeys() {
        return PhoneDiag.keys;
    }
    
    public String getName() {
        return "AppPhone";
    }
    
    public String[] getCommands() {
        return PhoneDiag.commands;
    }
    
    public Object getValue(final String s) {
        final CallListListener instance = CallListListener.getInstance();
        final TelephoneListener instance2 = TelephoneListener.getInstance();
        final CallStateHandler csHandler = instance2.getCSHandler();
        final PhoneModelBank models = ModelAccess.getModels();
        if (s.equalsIgnoreCase("ModelBank")) {
            return ModelAccess.getModels();
        }
        if (s.equals("activeNumber")) {
            return models.activeNumberLabel.getText();
        }
        if (s.equals("activeName")) {
            return models.activeNameLabel.getText();
        }
        if (s.equals("callState")) {
            return new Integer(models.callStateChoice.getValue());
        }
        if (s.equals("disconnectReason")) {
            return new Integer(models.errorChoice.getValue());
        }
        if (s.equals("lockState")) {
            return new Integer(models.lockStateChoice.getValue());
        }
        if (s.equals("selectedNumber")) {
            return models.selectedNumberLabel.getText();
        }
        if (s.equals("autoRedialCount")) {
            return new Integer(csHandler.getAutoRedialCount());
        }
        if (s.equals("pinRetryCount")) {
            return new Integer(instance2.getRetryCounter());
        }
        if (s.equals("hfpVersion")) {
            return instance2.getHfpVersion();
        }
        if (s.equals("phoneCalls")) {
            return GCFList.arrayToString(csHandler.getCalls(), true);
        }
        if (s.equals("numbersDialed")) {
            return GCFList.arrayToString(instance.getLastDialedNumbers(), true);
        }
        if (s.equals("numbersMissed")) {
            return GCFList.arrayToString(instance.getMissedNumbers(), true);
        }
        if (s.equals("numbersReceived")) {
            return GCFList.arrayToString(instance.getReceivedNumbers(), true);
        }
        if (s.equals("callStateFlags")) {
            return csHandler.displayCallStateFlags();
        }
        if (s.equals("telFeat")) {
            return new Short(instance2.getFeatureHandler().getTelFeat());
        }
        if (s.equals("signalQuality")) {
            return new Integer(instance2.getSignalQuality());
        }
        if (s.equals("numberType")) {
            return new Integer(instance2.getNumberType());
        }
        System.err.println("Unhandled key '" + s + "'!");
        return null;
    }
    
    private int processCommandUpdateCallList(String string, String[] stringArray, PhoneApplication phoneApplication, TelephoneListener telephoneListener) {
        if (string.equals((Object)UPDATE_CALLLIST)) {
            short s = Short.parseShort((String)stringArray[0]);
            int n = Integer.parseInt((String)stringArray[1]);
            int n2 = Integer.parseInt((String)stringArray[2]);
            String string2 = stringArray[3];
            String string3 = stringArray[4];
            short s2 = Short.parseShort((String)stringArray[5]);
            int n3 = Integer.parseInt((String)stringArray[6]);
            CallInformation[] callInformationArray = new CallInformation[]{new CallInformation((short)s, (int)n, (int)n2, (String)string2, (String)string3, (short)s2, (int)n3)};
            telephoneListener.updateCallList(callInformationArray, (int)1);
        } else if (string.equals((Object)UPDATE_CALLLIST_DISCONNECTING)) {
            int n = stringArray.length > 0 ? Integer.parseInt((String)stringArray[0]) : 0;
            CallInformation[] callInformationArray = new CallInformation[]{new CallInformation((short)1, (int)5, (int)n, (String)"Disconnecting", (String)"5678", (short)145, (int)0)};
            telephoneListener.updateCallList(callInformationArray, (int)1);
        } else if (string.equals((Object)UPDATE_CALLLIST_INCOMING)) {
            int n = stringArray.length > 0 ? Integer.parseInt((String)stringArray[0]) : 0;
            CallInformation[] callInformationArray = new CallInformation[]{new CallInformation((short)1, (int)3, (int)n, (String)"Incoming", (String)"01234", (short)145, (int)0)};
            telephoneListener.updateCallList(callInformationArray, (int)1);
        } else if (string.equals((Object)UPDATE_CALLLIST_DIALING)) {
            CallInformation[] callInformationArray = new CallInformation[]{new CallInformation((short)1, (int)1, (int)0, (String)"Dialing", (String)"01234", (short)145, (int)0)};
            telephoneListener.updateCallList(callInformationArray, (int)1);
        } else if (string.equals((Object)UPDATE_CALLLIST_ACTIVE)) {
            CallInformation[] callInformationArray = new CallInformation[]{new CallInformation((short)1, (int)4, (int)0, (String)"Active", (String)"01234", (short)145, (int)0)};
            telephoneListener.updateCallList(callInformationArray, (int)1);
        } else if (string.equals((Object)UPDATE_CALLLIST_INC_DISC)) {
            int n = 0;
            short s = 145;
            int n4 = 0;
            CallInformation[] callInformationArray = new CallInformation[]{new CallInformation((short)1, (int)3, (int)n, (String)"Incoming", (String)"01234", (short)s, (int)n4), new CallInformation((short)2, (int)5, (int)n, (String)"Disconnecting", (String)"5678", (short)s, (int)n4)};
            telephoneListener.updateCallList(callInformationArray, (int)1);
        } else if (string.equals((Object)UPDATE_CALLLIST_INC_DIAL)) {
            int n = 0;
            short s = 145;
            int n5 = 0;
            CallInformation[] callInformationArray = new CallInformation[]{new CallInformation((short)1, (int)3, (int)n, (String)"Incoming", (String)"01234", (short)s, (int)n5), new CallInformation((short)2, (int)1, (int)n, (String)"Disconnecting", (String)"5678", (short)s, (int)n5)};
            telephoneListener.updateCallList(callInformationArray, (int)1);
        } else if (string.equals((Object)UPDATE_CALLLIST_ACT_DIAL)) {
            int n = 0;
            short s = 145;
            int n6 = 0;
            CallInformation[] callInformationArray = new CallInformation[]{new CallInformation((short)1, (int)4, (int)n, (String)"Active", (String)"01234", (short)s, (int)n6), new CallInformation((short)2, (int)1, (int)n, (String)"Dialing", (String)"5678", (short)s, (int)n6)};
            telephoneListener.updateCallList(callInformationArray, (int)1);
        } else if (string.equals((Object)UPDATE_CALLLIST_EMPTY)) {
            telephoneListener.updateCallList(new CallInformation[0], (int)1);
        }
        return 0;
    }
    
    private int processCommandUpdateCallStack(String string, String[] stringArray) {
        CallListListener callListListener = CallListListener.getInstance();
        if (string.equals(UPDATE_LD_ME)) {
            int n3 = Integer.parseInt(stringArray[0]);
            ListEntry[] listEntryArray = callListListener.getLcME();
            int n2 = listEntryArray.length - 1;
            if (n3 > n2) {
                n3 = n2;
            }
            ListEntry[] listEntryArray2 = new ListEntry[n2];
            int n;
            for (n = 0; n < n3; ++n) {
                listEntryArray2[n] = listEntryArray[n];
            }
            for (n = n3; n < n2; ++n) {
                listEntryArray2[n] = listEntryArray[n + 1];
            }
            callListListener.updateLastDialedNumbersME(listEntryArray2, 1);
        } else if (string.equals(UPDATE_LD_ME_NAME_NUM)) {
            ListEntry listEntry = callListListener.getLcME()[0];
            listEntry.clYear = 0;
            listEntry.clMonth = 0;
            listEntry.clDay = 0;
            listEntry.clHour = 0;
            listEntry.clMinute = 0;
            listEntry.clSecond = 0;
            ListEntry[] listEntryArray = new ListEntry[]{listEntry};
            callListListener.updateLastDialedNumbersME(listEntryArray, 1);
        } else if (string.equals(UPDATE_LD_ME_NUM_TIME)) {
            ListEntry listEntry = callListListener.getLcME()[0];
            listEntry.clName = "";
            ListEntry[] listEntryArray = new ListEntry[]{listEntry};
            callListListener.updateLastDialedNumbersME(listEntryArray, 1);
        } else if (string.equals(UPDATE_LD_ME_TIME)) {
            ListEntry listEntry = callListListener.getLcME()[0];
            listEntry.clName = "";
            listEntry.clNumber = "";
            ListEntry[] listEntryArray = new ListEntry[]{listEntry};
            callListListener.updateLastDialedNumbersME(listEntryArray, 1);
        } else if (string.equals(UPDATE_LD_ME_NO_INFO)) {
            ListEntry listEntry = callListListener.getLcME()[0];
            listEntry.clYear = 0;
            listEntry.clMonth = 0;
            listEntry.clDay = 0;
            listEntry.clHour = 0;
            listEntry.clMinute = 0;
            listEntry.clSecond = 0;
            listEntry.clName = "";
            ListEntry[] listEntryArray = new ListEntry[]{listEntry};
            callListListener.updateLastDialedNumbersME(listEntryArray, 1);
        } else if (string.equals(UPDATE_LD_HU_WITH_ME)) {
            callListListener.updateLastDialedNumbersHU(callListListener.getLcME(), 1);
        } else if (string.equals(UPDATE_LD_HU_DUMMY)) {
            short s = 0;
            String string2 = "09131-7701149";
            String string3 = "Martin Klarner";
            ListEntry[] listEntryArray = new ListEntry[] { new ListEntry(16767L, string2, string3, 0L, s, s, s, s, s, s), new ListEntry(16777L, string2, "", 1L, s, s, s, s, s, s) };
            callListListener.updateLastDialedNumbersHU(listEntryArray, 1);
        } else if (string.equals(UPDATE_RC_HU)) {
            callListListener.updateLastAnsweredNumbersHU(callListListener.getRcME(), 1);
        } else if (string.equals(UPDATE_LD_HU_1ST)) {
            ListEntry listEntry = callListListener.getLcME()[0];
            listEntry.clYear = Short.parseShort(stringArray[0]);
            listEntry.clMonth = Short.parseShort(stringArray[1]);
            listEntry.clDay = Short.parseShort(stringArray[2]);
            listEntry.clHour = Short.parseShort(stringArray[3]);
            listEntry.clMinute = Short.parseShort(stringArray[4]);
            listEntry.clSecond = Short.parseShort(stringArray[5]);
            ListEntry[] listEntryArray = new ListEntry[]{listEntry};
            callListListener.updateLastDialedNumbersHU(listEntryArray, 1);
        }
        return 0;
    }
    
    private int processCommandUpdate(String string, String[] stringArray, PhoneApplication phoneApplication, TelephoneListener telephoneListener) {
        if (string.equals(UPDATE_LOCKSTATE)) {
            int n = Integer.parseInt(stringArray[0]);
            int n2 = Integer.parseInt(stringArray[1]);
            LockStateStruct lockStateStruct = new LockStateStruct(n, n2);
            telephoneListener.updateLockState(lockStateStruct, 1);
        } else if (string.equals(UPDATE_ACTIVATIONSTATE)) {
            int n = Integer.parseInt(stringArray[0]);
            int n3 = Integer.parseInt(stringArray[1]);
            short s = Short.parseShort(stringArray[2]);
            String string2 = stringArray[3];
            ActivationStateStruct activationStateStruct = new ActivationStateStruct(n, n3, s, string2);
            telephoneListener.updateActivationState(activationStateStruct, 1);
        } else if (string.equals(UPDATE_REGISTERSTATE)) {
            int n = Integer.parseInt(stringArray[0]);
            int n4 = Integer.parseInt(stringArray[1]);
            String string3 = stringArray.length > 2 ? stringArray[2] : "Provider";
            telephoneListener.updateRegisterState(new RegisterStateStruct(n, string3, string3, n4), 1);
        } else if (string.equals(UPDATE_NAD_STATE)) {
            int n = Integer.parseInt(stringArray[0]);
            telephoneListener.updateNADState(n, 1);
        } else if (string.equals(UPDATE_SIGNALQUALITY)) {
            int n = Integer.parseInt(stringArray[0]);
            telephoneListener.updateSignalQuality(n, 1);
        } else if (string.equals(UPDATE_DREASON)) {
            int n = Integer.parseInt(stringArray[0]);
            telephoneListener.updateDisconnectReason(n, 1);
        } else if (string.equals(UPDATE_ERRORSTATE)) {
            int n = Integer.parseInt(stringArray[0]);
            telephoneListener.handleResult(n);
        } else if (string.equals(UPDATE_CLAMP15STATE)) {
            telephoneListener.updateClamp15State(!telephoneListener.getClamp15State());
        } else if (string.equals(UPDATE_CLAMPSSTATE)) {
            telephoneListener.updateClampSState(!telephoneListener.getClampSState());
        } else if (string.equals(UPDATE_MICMUTESTATE)) {
            int n = Integer.parseInt(stringArray[0]);
            telephoneListener.updateMICMuteState(n, 1);
        } else if (string.equals(UPDATE_NETWORKIDENTIFIERS)) {
            int n = stringArray.length > 0 ? 2 : 1;
            String string4 = stringArray.length > 0 ? stringArray[0] : "";
            NetworkIdentifiers networkIdentifiers = new NetworkIdentifiers(null, SetupListener.getInstance().getSIMCardID(), string4, "12345", null, 1, 2, n, 2, 1);
            telephoneListener.updateNetworkIdentifiers(networkIdentifiers, 1);
        } else if (string.equals(UPDATE_NETWORKPROVIDER)) {
            NetworkProviderName networkProviderName = new NetworkProviderName(stringArray[0], "1234", 1);
            telephoneListener.updateNetworkProvider(networkProviderName, 1);
        } else if (string.equals(UPDATE_SERVICECODETYPE)) {
            int n = Integer.parseInt(stringArray[0]);
            phoneApplication.getDialingHandler().setCallInitiated(true);
            ServiceCodeTypeStruct serviceCodeTypeStruct = new ServiceCodeTypeStruct(n, "SuppService", 3);
            telephoneListener.updateServiceCodeType(serviceCodeTypeStruct, 1);
        } else if (string.equals(UPDATE_TELFEAT)) {
            short s = Short.parseShort(stringArray[0]);
            telephoneListener.getFeatureHandler().updateTelFeat(s, 1);
        } else if (string.equals(UPDATE_CALL_STACK_SORT)) {
            boolean bl = stringArray.length != 0 && stringArray[0].equalsIgnoreCase("true");
            CallListListener.getInstance().updateIsReverted(bl, 1);
        } else if (string.equals(UPDATE_CDMA_THREE_WAY_CALLING_SETTING_OFF)) {
            telephoneListener.updateCDMAThreeWayCallingSetting(false, 1);
        } else if (string.equals(UPDATE_CDMA_THREE_WAY_CALLING_SETTING_ON)) {
            telephoneListener.updateCDMAThreeWayCallingSetting(true, 1);
        } else if (string.equals(UPDATE_HFMODE)) {
            int n = Integer.parseInt(stringArray[0]);
            telephoneListener.updateHandsFreeMode(n, 1);
        }
        return 0;
    }
    
    private int processCommandSDS(String string, String[] stringArray, PhoneSDSHandler phoneSDSHandler) {
        String string2 = "100";
        if (string.equals(SDS_NUMBER_ADD)) {
            String string3 = GCFContainer.PHONE_NUMBER_SEQUENCE + "='" + stringArray[0] + "' " + GCFContainer.PHONE_NUMBER_TYPE + "=" + GCFContainer.PHONE_NUMBER;
            phoneSDSHandler.processCommand(SDSCallContainer.PHONE_NUMBERADD.id, string2, string3);
        } else if (string.equals(SDS_NUMBER_DEL)) {
            String string4 = GCFContainer.PHONE_DELETE_CMD + "=" + GCFContainer.PHONE_DELETE_SEQUENCE + " " + GCFContainer.PHONE_NUMBER_TYPE + "=" + GCFContainer.PHONE_NUMBER;
            phoneSDSHandler.processCommand(SDSCallContainer.PHONE_NUMBERDELETE.id, string2, string4);
        } else if (string.equals(SDS_NUMBER_GET)) {
            String string5 = GCFContainer.PHONE_NUMBER_TYPE + "=" + GCFContainer.PHONE_NUMBER;
            phoneSDSHandler.processCommand(SDSCallContainer.PHONE_NUMBERGET.id, string2, string5);
        } else if (string.equals(SDS_LIST_NUMBER_GET)) {
            int n = Integer.parseInt(stringArray[0]);
            String string6 = GCFContainer.PHONE_LIST_LINE_NUMBER + "=" + n;
            phoneSDSHandler.processCommand(SDSCallContainer.PHONE_LISTNUMBERGET.id, string2, string6);
        } else if (string.equals(SDS_NUMBER_DIAL)) {
            String string7 = stringArray[0];
            phoneSDSHandler.processCommand(SDSCallContainer.PHONE_NUMBERDIAL.id, string2, GCFContainer.PHONE_NUMBER_TYPE + "=" + GCFContainer.PHONE_NUMBER + " " + GCFContainer.PHONE_NUMBER_STRING + "='" + string7 + "'");
        } else if (string.equals(SDS_REDIAL_NUMBER)) {
            phoneSDSHandler.processCommand(SDSCallContainer.PHONE_NUMBERDIAL.id, string2, "");
        } else if (string.equals(SDS_ENTER_PIN)) {
            phoneSDSHandler.processCommand(SDSCallContainer.PHONE_NUMBERDIAL.id, string2, GCFContainer.PHONE_NUMBER_STRING + "='" + stringArray[0] + "' " + GCFContainer.PHONE_NUMBER_TYPE + "=" + GCFContainer.PIN_NUMBER);
        } else if (string.equals(SDS_PIN_ADD)) {
            String string8 = GCFContainer.PHONE_NUMBER_SEQUENCE + "='" + stringArray[0] + "' " + GCFContainer.PHONE_NUMBER_TYPE + "=" + GCFContainer.PIN_NUMBER;
            phoneSDSHandler.processCommand(SDSCallContainer.PHONE_NUMBERADD.id, string2, string8);
        } else if (string.equals(SDS_PIN_DEL)) {
            String string9 = GCFContainer.PHONE_DELETE_CMD + "=" + GCFContainer.PHONE_DELETE_SEQUENCE + " " + GCFContainer.PHONE_NUMBER_TYPE + "=" + GCFContainer.PIN_NUMBER;
            phoneSDSHandler.processCommand(SDSCallContainer.PHONE_NUMBERDELETE.id, string2, string9);
        } else if (string.equals(SDS_PIN_GET)) {
            String string10 = GCFContainer.PHONE_NUMBER_TYPE + "=" + GCFContainer.PIN_NUMBER;
            phoneSDSHandler.processCommand(SDSCallContainer.PHONE_NUMBERGET.id, string2, string10);
        }
        return 0;
    }
    
    private int processCommandSet(final String s, final String[] array, final TelephoneListener telephoneListener) {
        if (s.equals("setNumberSpeller")) {
            ModelAccess.getModels().numberSpeller.setText(array[0]);
        }
        else if (s.equals("setTelMode")) {
            final int int1 = Integer.parseInt(array[0]);
            final ActivationStateStruct activationStateStruct = new ActivationStateStruct(5, int1, (short)0, "1.50");
            telephoneListener.updateActivationState(activationStateStruct, 1);
        }
        else if (s.equals("setPhoneState")) {
            final int state = Integer.parseInt(array[0]);
            SysApp.getInstance().getModelBank().statePhoneChoice.setValue(state);
        }
        else if (s.equals("setSIMCardID")) {
            final String id = array[0];
            SetupListener.getInstance().setSIMCardID(id);
        }
        else if (s.equals("setPhoneEntered")) {
            ModelAccess.setPhoneActiveModel((array.length == 0) ? 1 : 0);
        }
        else if (s.equals("setMFLPresent")) {
            ModelAccess.setMFLPresent(array.length == 0);
        }
        else if (s.equals("setUseDummyBTHSDevices")) {
            PhoneBTGateway.getInstance().setUseDummyBTHSDevices(array.length == 0);
        }
        return 0;
    }
    
    private int processCommandResponse(final String s, final String[] array, final TelephoneListener telephoneListener) {
        if (s.equals("responseDialNumber")) {
            final int n = Integer.parseInt(array[0]);
            final String number = array[1];
            final SuppServiceResponseStruct suppServiceResponseStruct = new SuppServiceResponseStruct(new CWResult[0], new CFData2[0], new FACData2[0], 0, 0, 0, number);
            telephoneListener.responseDialNumber(n, suppServiceResponseStruct);
        }
        else if (s.equals("responseFacilityLock")) {
            final int n = Integer.parseInt(array[0]);
            final int n2 = Integer.parseInt(array[1]);
            final FACData2[] array2 = new FACData2[] { new FACData2(n, 10, (short)1) };
            telephoneListener.responseFacilityLock(array2, n2);
        }
        else if (s.equals("responseCallForward_Error")) {
            telephoneListener.responseCallForward(new CFData2[0], 4);
        }
        else if (s.equals("responseCallForward_OK")) {
            final int n = Integer.parseInt(array[0]);
            final int n2 = Integer.parseInt(array[1]);
            final short short1 = Short.parseShort(array[2]);
            final CFData2 cfData2 = new CFData2(n, n2, "1234", short1, (short)129, (short)0);
            telephoneListener.responseCallForward(new CFData2[] { cfData2 }, 0);
        }
        else if (s.equals("responseCallForward_All")) {
            int n = 0;
            int n2 = 4;
            short n3 = 129;
            short n4 = 0;
            final CFData2 cfData2 = new CFData2(n, n2, "", (short)1, n3, n4);
            final CFData2 cfData3 = new CFData2(n, n2, "", (short)2, n3, n4);
            final CFData2 cfData4 = new CFData2(n, n2, "", (short)4, n3, n4);
            telephoneListener.responseCallForward(new CFData2[] { cfData2, cfData3, cfData4 }, 0);
        }
        else if (s.equals("responseNetworkRegistration")) {
            final int n = Integer.parseInt(array[0]);
            telephoneListener.responseNetworkRegistration(n);
        }
        else if (s.equals("responseNetworkSearch_Empty")) {
            telephoneListener.responseNetworkSearch(new NetworkProvider[0], 0);
        }
        return 0;
    }
    
    public int processCommand(final String s, final Object o) {
        final TelephoneListener instance = TelephoneListener.getInstance();
        final PhoneApplication instance2 = PhoneApplication.getInstance();
        try {
            final String[] args = PhoneUtils.parseArgs(o.toString());
            if (s.startsWith("updateCallList")) {
                return this.processCommandUpdateCallList(s, args, instance2, instance);
            }
            if (s.startsWith("updateLast")) {
                return this.processCommandUpdateCallStack(s, args);
            }
            if (s.startsWith("update")) {
                return this.processCommandUpdate(s, args, instance2, instance);
            }
            if (s.startsWith("sds")) {
                return this.processCommandSDS(s, args, PhoneSDSProxy.getInstance().getSDSHandler());
            }
            if (s.startsWith("set")) {
                return this.processCommandSet(s, args, instance);
            }
            if (s.startsWith("response")) {
                return this.processCommandResponse(s, args, instance);
            }
            if (s.equals("autoRedial")) {
                instance.updateDisconnectReason(3, 1);
                final CallInformation[] array = new CallInformation[] { new CallInformation((short)1, 5, 0, "Disconnecting", "5678", (short)145, 0) };
                instance.updateCallList(array, 1);
                final CallStateHandler csHandler = instance.getCSHandler();
                csHandler.setDialingForAutoRedial(true);
                csHandler.triggerAutoRedialTimer();
            }
            else if (s.equals("audioAddingService")) {
                this.activator.addingService(this.activator.getAudioDSIServiceReference());
            }
            else if (s.equals("audioRemovedService")) {
                this.activator.removedService(this.activator.getAudioDSIServiceReference(), null);
            }
            else if (s.equals("resetFactorySettings")) {
                SetupListener.getInstance().restoreFactorySettings();
            }
            else if (s.equals("removeNetwork")) {
                final NetworkProviderName networkProviderName = new NetworkProviderName("", "", 1);
                instance.updateSignalQuality(0, 1);
                instance.updateNetworkProvider(networkProviderName, 1);
                instance.updateRegisterState(new RegisterStateStruct(3, "O2-de", "O2", 1), 1);
            }
            else if (s.equals("holdCall")) {
                instance2.holdCall();
            }
            else if (s.equals("enable")) {
                final String s5 = args[0];
                instance2.enable(0, s5, "");
            }
            else if (s.equals("startConnection")) {
                final int connection = Integer.parseInt(args[0]);
                AudioHandler.getInstance().startConnection(connection);
            }
            else if (s.equals("stopConnection")) {
                final int connection = Integer.parseInt(args[0]);
                AudioHandler.getInstance().stopConnection(connection);
            }
            else if (s.equals("adb_downloadFinished")) {
                AddressBookHandler.getInstance().invalidData(2);
            }
            else if (s.equals("modifyLastDialedEntry")) {
                final int int1 = Integer.parseInt(args[0]);
                final ListModelApp callsLastDialedList = ModelAccess.getModels().callsLastDialedList;
                if (callsLastDialedList == null || callsLastDialedList.getLength() < int1) {
                    System.err.println("No last dialed list entry available!");
                    return -1;
                }
                final String s3 = args[1];
                callsLastDialedList.setCell(int1, 1, new TextListCell(s3));
                final String s4 = args[2];
                callsLastDialedList.setCell(int1, 5, new TextListCell(s4));
                final String s2 = args[3];
                callsLastDialedList.setCell(int1, 3, new TextListCell(s2.equals("0") ? "" : s2));
                final int int2 = Integer.parseInt(args[4]);
                callsLastDialedList.setCell(int1, 8, new IntegerListCell(int2));
            }
            else if (s.equals("dialNumber_PhoneService")) {
                final String number = args[0];
                final boolean b = args.length > 1 && args[1].equalsIgnoreCase("true");
                PhoneServiceImpl.getInstance().dialNumber("", number, b);
            }
            else if (s.equals("switchMetric(boolean:monthFirst boolean:AMPM)")) {
                DateMetric.dateFormat = (args[0].equalsIgnoreCase("true") ? 23 : 20);
                DateMetric.timeFormat = (args[1].equalsIgnoreCase("true") ? 11 : 10);
            }
            else {
                return -10;
            }
        }
        catch (final Exception ex) {
            ex.printStackTrace();
            return -1;
        }
        return 0;
    }
    
    static {
        PhoneDiag.keys = new String[] { "ModelBank", "activeNumber", "activeName", "callState", "disconnectReason", "lockState", "selectedNumber", "autoRedialCount", "pinRetryCount", "hfpVersion", "phoneCalls", "numbersDialed", "numbersMissed", "numbersReceived", "callStateFlags", "telFeat", "signalQuality", "numberType" };
        PhoneDiag.commands = new String[] { "updateActivationState", "updateLockState", "updateRegisterState", "updateCallList", "updateCallListEmpty", "updateCallList_Disconnecting", "updateCallList_Incoming", "updateCallList_Inc+Disc", "updateCallList_Dialing", "updateCallList_Act+Dial", "updateCallList_Inc+Dial", "updateCallList_Active", "updateSignalQuality", "updateDisconnectReason", "updateClamp15State", "updateClampSState", "updateErrorState", "updateMicMuteState", "updateNetworkIdentifiers", "updateNetworkProvider", "updateServiceCodeType( 0: Normal 1: USSD 2: SSD)", "updateTelFeatures", "updateNADState", "updateLastDialedNumbersHU_withME", "updateLastDialedNumbersHU_Dummy", "updateLastDialedNumbersME", "updateReceivedNumbersHU", "updateLastDialedNumbersME_NameNumber", "updateLastDialedNumbersME_NumberTimeStamp", "updateLastDialedNumbersME_TimeStamp", "updateLastDialedNumbersME_NoInfo", "updateLastDialedNumbersHU_1stEntry", "updateCallStackSorting", "updateHandsFreeMode", "removeNetwork", "autoRedial", "resetFactorySettings", "audioAddingService", "audioRemovedService", "setNumberSpeller", "setSIMCardID", "setTelMode", "setPhoneState", "sdsNumberAdd", "sdsNumberDelete", "sdsNumberGet", "sdsRedialNumber", "sdsNumberDial", "sdsEnterPIN", "sdsPINAdd", "sdsPINDelete", "sdsPINGet", "sdsListNumberGet", "holdCall", "enable", "startConnection", "stopConnection", "responseDialNumber", "responseFacilityLock", "responseCallForward_Error", "responseCallForward_OK", "responseCallForward_All", "responseNetworkSearch_Empty", "responseNetworkRegistration", "dialNumber_PhoneService", "setPhoneEntered", "setMFLPresent", "setUseDummyBTHSDevices", "adb_downloadFinished", "modifyLastDialedEntry", "updateCDMAThreeWayCallingSettingOn", "updateCDMAThreeWayCallingSettingOff", "switchMetric(boolean:monthFirst boolean:AMPM)" };
    }
}
