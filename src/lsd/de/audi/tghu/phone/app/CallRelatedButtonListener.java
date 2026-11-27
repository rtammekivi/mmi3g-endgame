// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.phone.app;

import de.audi.tghu.addressbook.app.common.ADBPhoneUtils;
import de.audi.atip.hmi.modelaccess.SpellerModelApp;
import de.audi.tghu.phone.app.sds.PhoneSDSProxy;
import org.dsi.ifc.telephone.CallInformation;
import de.audi.tghu.phone.app.common.PhoneUtils;
import de.audi.atip.log.LogChannel;
import de.audi.atip.hmi.model.ButtonListener;

public class CallRelatedButtonListener implements ButtonListener
{
    private LogChannel hmi;
    
    CallRelatedButtonListener(final LogChannel hmi) {
        this.hmi = hmi;
        this.registerListeners();
        this.hmi.log(10000000, 197230);
    }
    
    void registerListeners() {
        final PhoneModelBank models = ModelAccess.getModels();
        models.acceptButton.setButtonListener(this);
        models.answerButton.setButtonListener(this);
        models.cancelAutoRedialButton.setButtonListener(this);
        models.callOptionsDialButton.setButtonListener(this);
        models.callOptionsDeleteButton.setButtonListener(this);
        models.dialButton.setButtonListener(this);
        models.dialOptionsButton.setButtonListener(this);
        models.hangupActiveButton.setButtonListener(this);
        models.hangupButton.setButtonListener(this);
        models.hangupConferenceButton.setButtonListener(this);
        models.hangupDialingButton.setButtonListener(this);
        models.hangupEmergencyButton.setButtonListener(this);
        models.hangupIncomingButton.setButtonListener(this);
        models.hangupOnHoldButton.setButtonListener(this);
        models.holdCallButton.setButtonListener(this);
        models.joinConferenceButton.setButtonListener(this);
        models.replaceActiveCallButton.setButtonListener(this);
        models.resumeCallButton.setButtonListener(this);
        models.sosAbortButton.setButtonListener(this);
        models.sosDialButton.setButtonListener(this);
        models.swapCallsButton.setButtonListener(this);
    }
    
    public void keyTyped(final int n) {
        this.hmi.log(10000000, 197231, n);
        final PhoneApplication instance = PhoneApplication.getInstance();
        switch (n) {
            case 30008: {
                this.keyTypedAccept();
                break;
            }
            case 30037: {
                this.keyTypedAnswer();
                break;
            }
            case 30352: {
                this.keyTypedCancelAutoRedial();
                break;
            }
            case 30092: {
                this.keyTypedCallOptionsDial();
                break;
            }
            case 30091: {
                this.keyTypedCallOptionsDelete();
                break;
            }
            case 30143: {
                this.keyTypedDial(true);
                break;
            }
            case 30145: {
                this.keyTypedDialOptions();
                break;
            }
            case 30164: {
                this.keyTypedHangupActive();
                break;
            }
            case 30163: {
                this.keyTypedHangup();
                break;
            }
            case 30165: {
                this.keyTypedHangupConference();
                break;
            }
            case 30166: {
                this.keyTypedHangupDialing();
                break;
            }
            case 30167: {
                this.keyTypedHangupEmergency();
                break;
            }
            case 30168: {
                this.keyTypedHangupIncoming();
                break;
            }
            case 30169: {
                this.keyTypedHangupOnHold();
                break;
            }
            case 30170: {
                this.keyTypedHoldCall();
                break;
            }
            case 30174: {
                instance.joinCalls();
                break;
            }
            case 30219: {
                this.keyTypedReplace();
                break;
            }
            case 30222: {
                this.keyTypedResumeCall();
                break;
            }
            case 30287: {
                this.keyTypedSOSDial();
                break;
            }
            case 30285: {
                this.keyTypedSOSAbort();
                break;
            }
            case 30297: {
                this.keyTypedSwapCalls();
                break;
            }
            default: {
                this.hmi.log(10000, 197232, n);
                break;
            }
        }
    }
    
    private void keyTypedCancelAutoRedial() {
        this.hmi.log(10000000, 197233);
        TelephoneListener.getInstance().getCSHandler().cancelAutoRedialTimer();
    }
    
    private void keyTypedHoldCall() {
        this.hmi.log(10000000, 197234);
        ModelAccess.setOptionsSyncModel(0);
        PhoneApplication.getInstance().holdCall();
        ModelAccess.getModels().holdCallButton.fireEvent(0);
    }
    
    private void keyTypedResumeCall() {
        this.hmi.log(10000000, 197235);
        ModelAccess.setOptionsSyncModel(0);
        PhoneApplication.getInstance().resumeCall();
        ModelAccess.getModels().resumeCallButton.fireEvent(0);
    }
    
    private void keyTypedSwapCalls() {
        this.hmi.log(10000000, 197236);
        ModelAccess.setOptionsSyncModel(0);
        PhoneApplication.getInstance().swapCalls();
        ModelAccess.getModels().swapCallsButton.fireEvent(0);
    }
    
    private void keyTypedSOSDial() {
        this.hmi.log(10000000, 197237);
        ModelAccess.setSOSNumberModel("112");
        PhoneApplication.getInstance().getDialingHandler().initiateEmergencyCall();
        ModelAccess.getModels().sosDialButton.fireEvent(0);
    }
    
    private void keyTypedCallOptionsDial() {
        final String text = ModelAccess.getModels().selectedNumberLabel.getText();
        this.hmi.log(10000000, 197238, text);
        ModelAccess.setNumberOrDTMFSpeller(text);
        PhoneUtils.sendDTMFIfActiveCall(text);
        ModelAccess.getModels().callOptionsDialButton.fireEvent(0);
    }
    
    private void keyTypedCallOptionsDelete() {
        final int callStackID = CallRelatedListener.getInstance().getCallStackID();
        this.hmi.log(10000000, 197239, callStackID);
        if (callStackID == -1) {
            this.hmi.log(10000000, 197240, callStackID);
            return;
        }
        final int callStackType = CallListListener.getInstance().getCallStackType();
        if (callStackType == -1) {
            this.hmi.log(10000000, 197241, callStackType);
            return;
        }
        PhoneApplication.getInstance().deleteCallStackEntry(callStackType, callStackID);
        ModelAccess.getModels().callOptionsDeleteButton.fireEvent(0);
    }
    
    private void keyTypedSOSAbort() {
        this.hmi.log(10000000, 197242);
        final CallInformation singleCall = TelephoneListener.getInstance().getCSHandler().getSingleCall(4, 3);
        if (singleCall != null) {
            PhoneApplication.getInstance().hangup(singleCall.getTelCallID());
        }
    }
    
    private void keyTypedDial(final boolean b) {
        this.hmi.log(10000000, 197243, b);
        PhoneSDSProxy.getInstance().getSDSHandler().silentAbort();
        final PhoneModelBank models = ModelAccess.getModels();
        SpellerModelApp spellerModelApp = models.numberSpeller;
        final boolean hasActiveCall = TelephoneListener.getInstance().getCSHandler().hasActiveCall();
        if (hasActiveCall) {
            this.hmi.log(10000000, 197244);
            spellerModelApp = models.dtmfSpeller;
        }
        final String text = spellerModelApp.getText();
        if (text == null || text.equals("")) {
            this.hmi.log(10000000, 197245);
            ModelAccess.setMailboxPressedModel(0);
            ModelAccess.setCallStackShortcutModel(1);
            if (b) {
                this.hmi.log(10000000, 197246);
                models.dialButton.fireEvent(0);
            }
            else {
                this.hmi.log(10000000, 197247);
                spellerModelApp.fireEvent(0);
            }
            spellerModelApp.setStatus(1);
            return;
        }
        final DialingHandler dialingHandler = PhoneApplication.getInstance().getDialingHandler();
        dialingHandler.setupNumberDialing(text);
        if (!dialingHandler.isSuppServiceRequested() && hasActiveCall) {
            this.hmi.log(10000000, 197248);
            dialingHandler.handleDialing();
        }
        else {
            this.hmi.log(10000000, 197249);
            dialingHandler.handleDialing();
        }
    }
    
    void keyTypedDial() {
        this.keyTypedDial(false);
    }
    
    private void keyTypedDialOptions() {
        this.hmi.log(10000000, 197250);
        if (CallRelatedListener.getInstance().checkDialOptions()) {
            PhoneApplication.getInstance().getDialingHandler().dialSelectedNumber();
        }
        else {
            ModelAccess.getModels().dialOptionsButton.fireEvent(0);
            this.hmi.log(10000000, 197251);
        }
    }
    
    private void keyTypedAccept() {
        this.hmi.log(10000000, 197252);
        PhoneApplication.getInstance().accept(0);
    }
    
    private void keyTypedAnswer() {
        this.hmi.log(10000000, 197253);
        PhoneApplication.getInstance().accept(2);
    }
    
    private void keyTypedReplace() {
        this.hmi.log(10000000, 197254);
        PhoneApplication.getInstance().accept(1);
        TelephoneListener.getInstance().setReplacing(true);
    }
    
    private void keyTypedHangupActive() {
        this.hmi.log(10000000, 197255);
        final CallStateHandler csHandler = TelephoneListener.getInstance().getCSHandler();
        final CallInformation singleCall = csHandler.getSingleCall(4, 0);
        if (singleCall == null) {
            this.hmi.log(10000, 197256);
            return;
        }
        short telCallID = singleCall.getTelCallID();
        if (csHandler.hasActiveConferenceCall()) {
            this.hmi.log(10000000, 197257);
            telCallID = 254;
        }
        this.handleHangup(singleCall.getTelRemName(), singleCall.getTelRemNumber(), telCallID);
    }
    
    private void keyTypedHangup() {
        final String text = ModelAccess.getModels().selectedNumberLabel.getText();
        this.hmi.log(10000000, 197258, text);
        final CallInformation call = TelephoneListener.getInstance().getCSHandler().getCall(text);
        if (call == null) {
            this.hmi.log(10000, 197259);
            return;
        }
        this.handleHangup(call.getTelRemName(), call.getTelRemNumber(), call.getTelCallID());
    }
    
    private void keyTypedHangupConference() {
        this.hmi.log(10000000, 197260);
        if (TelephoneListener.getInstance().getCSHandler().hasActiveCall()) {
            this.hmi.log(10000000, "keyTypedHangupConference: Active call present, hanging up active call!");
            this.keyTypedHangupActive();
            return;
        }
        PhoneApplication.getInstance().hangup(254);
    }
    
    private void keyTypedHangupDialing() {
        this.hmi.log(10000000, 197261);
        final CallInformation singleCall = TelephoneListener.getInstance().getCSHandler().getSingleCall(2, 1, 0);
        if (singleCall == null) {
            this.hmi.log(10000, 197262);
            return;
        }
        this.handleHangup(singleCall.getTelRemName(), singleCall.getTelRemNumber(), singleCall.getTelCallID());
    }
    
    private void keyTypedHangupEmergency() {
        this.hmi.log(10000000, 197263);
        final CallInformation singleCall = TelephoneListener.getInstance().getCSHandler().getSingleCall(4, 3);
        if (singleCall == null) {
            this.hmi.log(10000, 197264);
            return;
        }
        this.handleHangup(singleCall.getTelRemName(), singleCall.getTelRemNumber(), singleCall.getTelCallID());
    }
    
    private void keyTypedHangupIncoming() {
        this.hmi.log(10000000, 197265);
        final CallInformation singleCall = TelephoneListener.getInstance().getCSHandler().getSingleCall(3, 0);
        if (singleCall == null) {
            this.hmi.log(10000, 197266);
            return;
        }
        this.handleHangup(singleCall.getTelRemName(), singleCall.getTelRemNumber(), singleCall.getTelCallID());
    }
    
    private void keyTypedHangupOnHold() {
        this.hmi.log(10000000, 197267);
        final CallInformation singleCall = TelephoneListener.getInstance().getCSHandler().getSingleCall(6, 0);
        if (singleCall == null) {
            this.hmi.log(10000, 197268);
            return;
        }
        this.handleHangup(singleCall.getTelRemName(), singleCall.getTelRemNumber(), singleCall.getTelCallID());
    }
    
    public void keyPressed(final int n) {
        this.hmi.log(10000000, 197269, n);
    }
    
    public void keyReleased(final int n) {
        this.hmi.log(10000000, 197270, n);
    }
    
    private void handleHangup(final String s, final String s2, final short n) {
        this.hmi.log(10000000, 197271, s, s2, new Integer(n));
        final String displayName = ADBPhoneUtils.getDisplayName(s, s2);
        final String displayNumber = PhoneUtils.getDisplayNumber(s, s2);
        ModelAccess.setDisconnectingNameModel(displayName);
        ModelAccess.setDisconnectingNumberModel(displayNumber);
        PhoneApplication.getInstance().hangup(n);
    }
}
