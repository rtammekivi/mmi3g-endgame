// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.phone.app;

import de.audi.atip.sds.GCFList;
import org.dsi.ifc.telephone.CFData1;
import org.dsi.ifc.telephone.FACData1;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIFatalException;
import de.audi.tghu.phone.app.common.PhoneUtils;
import de.audi.atip.log.LogChannel;
import org.dsi.ifc.calllists.DSICallLists;
import org.dsi.ifc.telephone.DSITelephone;

public class PhoneApplication
{
    private static PhoneApplication instance;
    private DSITelephone telephone;
    private DSICallLists callLists;
    private LogChannel app;
    private LogChannel phone;
    private LogChannel list;
    private DialingHandler dialingHandler;
    private int hangupID;
    private int acceptID;
    private boolean accepting;
    private int networkRegMode;
    private boolean callRelatedActionInProgress;
    
    static PhoneApplication getInstance(final LogChannel logChannel, final LogChannel logChannel2, final LogChannel logChannel3, final LogChannel logChannel4, final LogChannel logChannel5) {
        if (PhoneApplication.instance == null) {
            PhoneApplication.instance = new PhoneApplication(logChannel, logChannel2, logChannel3, logChannel4, logChannel5);
        }
        return PhoneApplication.instance;
    }
    
    public static PhoneApplication getInstance() {
        return PhoneApplication.instance;
    }
    
    private PhoneApplication(final LogChannel app, final LogChannel phone, final LogChannel list, final LogChannel logChannel, final LogChannel logChannel2) {
        this.hangupID = -1;
        this.acceptID = -1;
        this.accepting = false;
        this.callRelatedActionInProgress = false;
        this.app = app;
        this.phone = phone;
        this.list = list;
        new ModelAccess(logChannel, logChannel2);
        this.dialingHandler = new DialingHandler(app, phone);
        this.initSetupSpellers();
        this.app.log(10000000, 196973);
    }
    
    void initSetupSpellers() {
        this.app.log(10000000, "initSetupSpellers: called");
        ModelAccess.initSpellerModel(30046, 0, 40);
        ModelAccess.initSpellerModel(30073, 0, 40);
        ModelAccess.initSpellerModel(30120, 4, 8);
        ModelAccess.initSpellerModel(30121, 4, 8);
        ModelAccess.initSpellerModel(30122, 4, 8);
        ModelAccess.initSpellerModel(30149, 4, 8);
        ModelAccess.initSpellerModel(30179, 0, 40);
        ModelAccess.initCodeSpeller();
    }
    
    void initCallRelatedSpellers() {
        this.app.log(10000000, "initCallRelatedSpellers: called");
        ModelAccess.initNumberSpeller();
        ModelAccess.initSpellerModel(30156, 0, 40);
    }
    
    void stop() {
        this.unsetCallLists();
        this.unsetTelephone();
        PhoneApplication.instance = null;
    }
    
    void switchPhone(final boolean b) {
        this.app.log(10000000, 196978, PhoneUtils.toOnOffLogOutput(b));
        final TelephoneListener instance = TelephoneListener.getInstance();
        if (instance.isSwitchingPower()) {
            this.app.log(100000, 196979);
        }
        instance.setSwitchingPower(true);
        try {
            if (b) {
                this.telephone.requestTelPower(1);
            }
            else {
                this.app.log(10000000, 196980);
                ModelAccess.setPowerStateModel(14);
                this.initSetupSpellers();
                this.telephone.requestTelPower(0);
            }
        }
        catch (final DSIFatalException ex) {
            this.phone.log(10000, 196981, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.phone.log(10000, 196982, ex2);
        }
        catch (final NullPointerException ex3) {
            this.phone.log(10000, 196983);
        }
    }
    
    void switchMuteState(final int n) {
        this.app.log(10000000, 196984, n);
        int micMuteState = 1;
        switch (n) {
            case 1: {
                micMuteState = 1;
                break;
            }
            case 0: {
                micMuteState = 0;
                break;
            }
            default: {
                this.phone.log(10000, 196985, n);
                break;
            }
        }
        this.app.log(10000000, 196986, micMuteState);
        try {
            this.telephone.setMICMuteState(micMuteState);
        }
        catch (final DSIFatalException ex) {
            this.phone.log(10000, 196987, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.phone.log(10000, 196988, ex2);
        }
        catch (final NullPointerException ex3) {
            this.phone.log(10000, 196989);
        }
    }
    
    void holdCall() {
        this.app.log(10000000, 196990);
        this.handleCallRelatedAudio(false);
        try {
            this.telephone.swapCalls();
        }
        catch (final DSIFatalException ex) {
            this.phone.log(10000, 196992, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.phone.log(10000, 196993, ex2);
        }
        catch (final NullPointerException ex3) {
            this.phone.log(10000, 196994);
        }
    }
    
    void resumeCall() {
        this.app.log(10000000, 196995);
        this.handleCallRelatedAudio(false);
        try {
            this.telephone.swapCalls();
        }
        catch (final DSIFatalException ex) {
            this.phone.log(10000, 196997, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.phone.log(10000, 196998, ex2);
        }
        catch (final NullPointerException ex3) {
            this.phone.log(10000, 196999);
        }
    }
    
    void swapCalls() {
        this.app.log(10000000, 197000);
        this.handleCallRelatedAudio(false);
        try {
            this.telephone.swapCalls();
        }
        catch (final DSIFatalException ex) {
            this.phone.log(10000, 197002, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.phone.log(10000, 197003, ex2);
        }
        catch (final NullPointerException ex3) {
            this.phone.log(10000, 197004);
        }
    }
    
    void joinCalls() {
        this.app.log(10000000, 197005);
        this.handleCallRelatedAudio(false);
        try {
            this.telephone.joinCalls();
        }
        catch (final DSIFatalException ex) {
            this.phone.log(10000, 197007, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.phone.log(10000, 197008, ex2);
        }
        catch (final NullPointerException ex3) {
            this.phone.log(10000, 197009);
        }
    }
    
    void splitCall(final int n) {
        this.app.log(10000000, 197010, n);
        this.handleCallRelatedAudio(false);
        try {
            this.telephone.splitCall((short)n);
        }
        catch (final DSIFatalException ex) {
            this.phone.log(10000, 197012, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.phone.log(10000, 197013, ex2);
        }
        catch (final NullPointerException ex3) {
            this.phone.log(10000, 197014);
        }
    }
    
    void hangup(final int hangupID) {
        this.app.log(10000000, 197015, hangupID);
        if (hangupID == this.hangupID) {
            this.app.log(100000, 197016, this.hangupID);
            return;
        }
        if (this.acceptID != -1) {
            this.app.log(100000, 197017, this.acceptID);
            return;
        }
        this.hangupID = hangupID;
        try {
            this.telephone.hangupCall(hangupID);
        }
        catch (final DSIFatalException ex) {
            this.phone.log(10000, 197018, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.phone.log(10000, 197019, ex2);
        }
        catch (final NullPointerException ex3) {
            this.phone.log(10000, 197020);
        }
    }
    
    void accept(final int acceptID) {
        this.app.log(10000000, 197021, acceptID);
        if (acceptID == this.acceptID) {
            this.app.log(100000, 197022, this.acceptID);
            return;
        }
        if (this.hangupID != -1) {
            this.app.log(100000, 197023, this.hangupID);
            return;
        }
        this.acceptID = acceptID;
        this.setAccepting(true);
        this.handleCallRelatedAudio(true);
        try {
            this.telephone.acceptCall(acceptID);
        }
        catch (final DSIFatalException ex) {
            this.phone.log(10000, 197026, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.phone.log(10000, 197027, ex2);
        }
        catch (final NullPointerException ex3) {
            this.phone.log(10000, 197028);
        }
    }
    
    private void handleCallRelatedAudio(final boolean b) {
        this.app.log(10000000, "handleCallRelatedAudio: updateAudio=%1", b);
        this.setCallRelatedActionInProgress(true);
        final int value = ModelAccess.getModels().callStateChoice.getValue();
        if (value != 0) {
            this.app.log(10000000, "handleCallRelatedAudio: callState=%1, setting handsFreeMode!", value);
            this.setHandsFreeMode(0);
        }
        if (!b) {
            this.app.log(10000000, "handleCallRelatedAudio: updateAudio=false, NOT requesting audio connections in advance!");
            return;
        }
        this.app.log(10000000, "handleCallRelatedAudio: Requesting audio connections in advance!");
        final TelephoneListener instance = TelephoneListener.getInstance();
        AudioHandler.getInstance().updateAudioScenario(instance.getTelMode(), 0, instance.getFeatureHandler().supportsInbandRinging(), ModelAccess.getModels().muteMicrophoneChoice.getValue(), 1, 1);
    }
    
    void changeCode(final int codeType, final String s, final String s2) {
        this.app.log(10000000, 197029, this.getTypeFromCode(codeType), s, s2);
        SetupListener.getInstance().setCodeType(codeType);
        try {
            this.telephone.changeCode(codeType, s, s2);
        }
        catch (final DSIFatalException ex) {
            this.phone.log(10000, 197030, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.phone.log(10000, 197031, ex2);
        }
        catch (final NullPointerException ex3) {
            this.phone.log(10000, 197032);
        }
    }
    
    public void enable(final int codeType, final String s, final String s2) {
        this.app.log(10000000, 197033, this.getTypeFromCode(codeType), s, s2);
        SetupListener.getInstance().setCodeType(codeType);
        ModelAccess.setTelPINPUKUnlockModel(0);
        try {
            this.telephone.startPhoneEnable(codeType, s, s2);
        }
        catch (final DSIFatalException ex) {
            this.phone.log(10000, 197034, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.phone.log(10000, 197035, ex2);
        }
        catch (final NullPointerException ex3) {
            this.phone.log(10000, 197036);
        }
    }
    
    private String getTypeFromCode(final int n) {
        String s = null;
        switch (n) {
            case 0: {
                s = "PIN";
                break;
            }
            case 1: {
                s = "PIN2";
                break;
            }
            case 2: {
                s = "PUK";
                break;
            }
            case 3: {
                s = "PUK2";
                break;
            }
            case 4: {
                s = "SECCO";
                break;
            }
            default: {
                this.app.log(10000, 197037, n);
                break;
            }
        }
        return s;
    }
    
    void setHandsFreeMode(final int handsFreeMode) {
        this.app.log(10000000, 197038, handsFreeMode);
        try {
            this.telephone.setHandsFreeMode(handsFreeMode);
        }
        catch (final DSIFatalException ex) {
            this.phone.log(10000, 197039, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.phone.log(10000, 197040, ex2);
        }
        catch (final NullPointerException ex3) {
            this.phone.log(10000, 197041);
        }
    }
    
    void requestEmergencyNumbers() {
        this.app.log(10000000, 197042);
        try {
            this.telephone.requestEmergencyNumbers();
        }
        catch (final DSIFatalException ex) {
            this.phone.log(10000, 197043, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.phone.log(10000, 197044, ex2);
        }
        catch (final NullPointerException ex3) {
            this.phone.log(10000, 197045);
        }
    }
    
    void requestAbortNetworkRegistration() {
        this.app.log(10000000, 197046);
        try {
            this.telephone.requestAbortNetworkRegistration();
        }
        catch (final DSIFatalException ex) {
            this.phone.log(10000, 197047, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.phone.log(10000, 197048, ex2);
        }
        catch (final NullPointerException ex3) {
            this.phone.log(10000, 197049);
        }
    }
    
    void requestAbortNetworkSearch() {
        this.app.log(10000000, 197050);
        try {
            this.telephone.requestAbortNetworkSearch();
        }
        catch (final DSIFatalException ex) {
            this.phone.log(10000, 197051, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.phone.log(10000, 197052, ex2);
        }
        catch (final NullPointerException ex3) {
            this.phone.log(10000, 197053);
        }
    }
    
    void requestAbortServiceCode() {
        this.app.log(10000000, 197054);
        try {
            this.telephone.requestServiceCodeAbort();
        }
        catch (final DSIFatalException ex) {
            this.phone.log(10000, 197055, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.phone.log(10000, 197056, ex2);
        }
        catch (final NullPointerException ex3) {
            this.phone.log(10000, 197057);
        }
    }
    
    void requestCallBarring(final String s, final int n, final int n2, final short n3) {
        this.app.log(10000000, 197058, n3);
        this.app.log(10000000, 197059, s, n, n2);
        final FACData1 facData1 = new FACData1(n2, n, s, n3);
        try {
            this.telephone.requestFacilityLock(new FACData1[] { facData1 });
        }
        catch (final DSIFatalException ex) {
            this.phone.log(10000, 197060, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.phone.log(10000, 197061, ex2);
        }
        catch (final NullPointerException ex3) {
            this.phone.log(10000, 197062);
        }
    }
    
    void requestCallForwarding(final CFData1[] array) {
        this.app.log(10000000, 197063, GCFList.arrayToString(array, false));
        try {
            this.telephone.requestCallForward(array);
        }
        catch (final DSIFatalException ex) {
            this.phone.log(10000, 197064, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.phone.log(10000, 197065, ex2);
        }
        catch (final NullPointerException ex3) {
            this.phone.log(10000, 197066);
        }
    }
    
    void requestCallWaiting(final int n, final short n2) {
        this.app.log(10000000, 197067, n, n2);
        try {
            this.telephone.requestCallWaiting(n, n2);
        }
        catch (final DSIFatalException ex) {
            this.phone.log(10000, 197068, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.phone.log(10000, 197069, ex2);
        }
        catch (final NullPointerException ex3) {
            this.phone.log(10000, 197070);
        }
    }
    
    void requestCLIR(final int n) {
        this.app.log(10000000, 197071, n);
        try {
            this.telephone.requestCLIR(n);
        }
        catch (final DSIFatalException ex) {
            this.phone.log(10000, 197072, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.phone.log(10000, 197073, ex2);
        }
        catch (final NullPointerException ex3) {
            this.phone.log(10000, 197074);
        }
    }
    
    void activatePIN(final String s, final int n) {
        this.app.log(10000000, 197075, s, n);
        final FACData1 facData1 = new FACData1(n, 10, s, (short)1);
        try {
            this.telephone.requestFacilityLock(new FACData1[] { facData1 });
        }
        catch (final DSIFatalException ex) {
            this.phone.log(10000, 197076, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.phone.log(10000, 197077, ex2);
        }
        catch (final NullPointerException ex3) {
            this.phone.log(10000, 197078);
        }
    }
    
    void requestNetworkRegistration(final String s, final int networkRegMode) {
        this.app.log(10000000, 197079, s, networkRegMode);
        this.networkRegMode = networkRegMode;
        try {
            this.telephone.requestNetworkRegistration(s, networkRegMode);
        }
        catch (final DSIFatalException ex) {
            this.phone.log(10000, 197080, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.phone.log(10000, 197081, ex2);
        }
        catch (final NullPointerException ex3) {
            this.phone.log(10000, 197082);
        }
    }
    
    void requestNetworkSearch() {
        this.app.log(10000000, 197083);
        try {
            this.telephone.requestNetworkSearch();
        }
        catch (final DSIFatalException ex) {
            this.phone.log(10000, 197084, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.phone.log(10000, 197085, ex2);
        }
        catch (final NullPointerException ex3) {
            this.phone.log(10000, 197086);
        }
    }
    
    void restoreFactorySettings() {
        this.app.log(10000000, 197087);
        final TelephoneListener instance = TelephoneListener.getInstance();
        if (instance.isRestoringFactorySettings()) {
            this.app.log(100000, 197088);
        }
        instance.setRestoringFactorySettings(true);
        try {
            this.telephone.restoreFactorySettings();
        }
        catch (final DSIFatalException ex) {
            this.list.log(10000, 197089, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.list.log(10000, 197090, ex2);
        }
        catch (final NullPointerException ex3) {
            this.list.log(10000, 197091);
        }
    }
    
    void switchPowerDownDelay(final int powerDownDelay) {
        this.app.log(10000000, 197092, powerDownDelay);
        try {
            this.telephone.setPowerDownDelay(powerDownDelay);
        }
        catch (final DSIFatalException ex) {
            this.list.log(10000, 197093, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.list.log(10000, 197094, ex2);
        }
        catch (final NullPointerException ex3) {
            this.list.log(10000, 197095);
        }
    }
    
    void switchUser3WayCalling(final boolean b) {
        this.app.log(10000000, "[PhoneApplication#switchUser3WayCalling] value=%1", b);
        try {
            this.app.log(10000000, "[PhoneApplication#switchUser3WayCalling] Call DSI.");
            this.telephone.requestSetCDMAThreeWayCallingSetting(b);
        }
        catch (final DSIFatalException ex) {
            this.list.log(10000, "[PhoneApplication#switchUser3WayCalling] failed", ex);
        }
        catch (final DSINonFatalException ex2) {
            this.list.log(10000, "[PhoneApplication#switchUser3WayCalling] failed and recovered", ex2);
        }
        catch (final NullPointerException ex3) {
            this.list.log(10000, "[PhoneApplication#switchUser3WayCalling] No DSI telephone available!");
        }
    }
    
    void setLanguage(final String language) {
        this.app.log(10000000, 197096, language);
        try {
            this.telephone.setLanguage(language);
        }
        catch (final DSIFatalException ex) {
            this.list.log(10000, 197097, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.list.log(10000, 197098, ex2);
        }
        catch (final NullPointerException ex3) {
            this.list.log(10000, 197099);
        }
    }
    
    void deleteCallStackEntry(final int n, final int n2) {
        this.app.log(10000000, 197100, n, n2);
        try {
            this.callLists.deleteEntry(n, n2);
        }
        catch (final DSIFatalException ex) {
            this.app.log(10000, 197101, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.app.log(10000, 197102, ex2);
        }
        catch (final NullPointerException ex3) {
            this.app.log(10000, 197103);
        }
    }
    
    void deleteCallStack(final int n) {
        this.app.log(10000000, 197104, n);
        try {
            this.callLists.deleteAll(n);
        }
        catch (final DSIFatalException ex) {
            this.list.log(10000, 197105, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.list.log(10000, 197106, ex2);
        }
        catch (final NullPointerException ex3) {
            this.list.log(10000, 197107);
        }
    }
    
    void resetMissedCallsIndicator() {
        this.app.log(10000000, 197108);
        try {
            this.callLists.resetMissedCallIndicator();
        }
        catch (final DSIFatalException ex) {
            this.list.log(10000, 197109, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.list.log(10000, 197110, ex2);
        }
        catch (final NullPointerException ex3) {
            this.list.log(10000, 197111);
        }
    }
    
    void revertCallstacks(final boolean b) {
        this.app.log(10000000, 197112, b);
        try {
            this.callLists.revertCallstacks(b);
        }
        catch (final DSIFatalException ex) {
            this.list.log(10000, 197113, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.list.log(10000, 197114, ex2);
        }
        catch (final NullPointerException ex3) {
            this.list.log(10000, 197115);
        }
    }
    
    void setTelephone(final DSITelephone dsiTelephone) {
        if (dsiTelephone == null) {
            this.app.log(10000, 197116);
            return;
        }
        this.telephone = dsiTelephone;
        this.dialingHandler.setTelephone(dsiTelephone);
    }
    
    void unsetTelephone() {
        this.telephone = null;
        this.dialingHandler.unsetTelephone();
    }
    
    void setCallLists(final DSICallLists callLists) {
        if (callLists != null) {
            this.callLists = callLists;
        }
    }
    
    void unsetCallLists() {
        this.callLists = null;
    }
    
    public DialingHandler getDialingHandler() {
        return this.dialingHandler;
    }
    
    int getHangupID() {
        return this.hangupID;
    }
    
    void resetHangupID() {
        this.app.log(10000000, 197117);
        this.hangupID = -1;
    }
    
    int getAcceptID() {
        return this.acceptID;
    }
    
    void resetAcceptID() {
        this.acceptID = -1;
    }
    
    boolean isAccepting() {
        return this.accepting;
    }
    
    void setAccepting(final boolean accepting) {
        this.accepting = accepting;
        this.app.log(10000000, 197118, this.accepting);
    }
    
    boolean isCallRelatedActionInProgress() {
        return this.callRelatedActionInProgress;
    }
    
    void setCallRelatedActionInProgress(final boolean callRelatedActionInProgress) {
        this.callRelatedActionInProgress = callRelatedActionInProgress;
        this.app.log(10000000, "setCallRelatedActionInProgress: callRelatedActionInProgress=%1", this.callRelatedActionInProgress);
    }
    
    int getNetworkRegMode() {
        return this.networkRegMode;
    }
    
    static {
        PhoneApplication.instance = null;
    }
}
