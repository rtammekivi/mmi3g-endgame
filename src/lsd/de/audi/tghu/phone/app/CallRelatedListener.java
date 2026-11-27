/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app;

import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.SpellerListener;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.modelaccess.SpellerModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.addressbook.app.common.ADBPhoneUtils;
import de.audi.tghu.phone.app.CallListListener;
import de.audi.tghu.phone.app.CallRelatedButtonListener;
import de.audi.tghu.phone.app.DialingHandler;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.PhoneApplication;
import de.audi.tghu.phone.app.PhoneModelBank;
import de.audi.tghu.phone.app.SetupListener;
import de.audi.tghu.phone.app.TelFeatureHandler;
import de.audi.tghu.phone.app.TelephoneListener;
import de.audi.tghu.phone.app.common.PhoneUtils;
import de.audi.tghu.phone.app.sds.PhoneSDSProxy;

public class CallRelatedListener
implements ChoiceListener,
ListListener,
SpellerListener {
    private static CallRelatedListener instance = null;
    private CallRelatedButtonListener buttonListener;
    private LogChannel hmi;
    private int callStackID;
    private int callStackIndex;
    private String callStackNumber = "";
    private String dtmfSequence = "";
    private int[] focusedCSID = new int[3];
    private String[] focusedCSName = new String[3];
    private String[] focusedCSNumber = new String[3];
    private int[] focusedCSType = new int[3];
    private int[] focusedCSIndex = new int[3];

    static CallRelatedListener getInstance(final LogChannel logChannel) {
        if (CallRelatedListener.instance == null) {
            CallRelatedListener.instance = new CallRelatedListener(logChannel);
        }
        return CallRelatedListener.instance;
    }

    public static CallRelatedListener getInstance() {
        return instance;
    }

    private CallRelatedListener(LogChannel logChannel) {
        this.hmi = logChannel;
        this.buttonListener = new CallRelatedButtonListener(logChannel);
        this.callStackIndex = -1;
        this.callStackID = -1;
        for (int i = 0; i < 3; ++i) {
            this.focusedCSID[i] = -1;
            this.focusedCSName[i] = "";
            this.focusedCSNumber[i] = "";
            this.focusedCSType[i] = -1;
            this.focusedCSIndex[i] = 0;
        }
        this.registerListeners();
        this.hmi.log(10000000, 197354);
    }

    void registerListeners() {
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        phoneModelBank.transferCallChoice.setChoiceListener((ChoiceListener)this);
        phoneModelBank.muteMicrophoneChoice.setChoiceListener((ChoiceListener)this);
        phoneModelBank.sosActiveChoice.setChoiceListener((ChoiceListener)this);
        phoneModelBank.callsLastDialedList.setListListener((ListListener)this);
        phoneModelBank.callsMissedList.setListListener((ListListener)this);
        phoneModelBank.callsReceivedList.setListListener((ListListener)this);
        phoneModelBank.conferenceMembersList.setListListener((ListListener)this);
        phoneModelBank.mailboxNumberList.setListListener((ListListener)this);
        phoneModelBank.telCombiDialedList.setListListener((ListListener)this);
        phoneModelBank.telCombiMissedList.setListListener((ListListener)this);
        phoneModelBank.telCombiReceivedList.setListListener((ListListener)this);
        phoneModelBank.dtmfSpeller.setSpellerListener((SpellerListener)this);
        phoneModelBank.numberSpeller.setSpellerListener((SpellerListener)this);
        phoneModelBank.btHeadsetList.setListListener((ListListener)this);
    }

    void stop() {
        this.buttonListener = null;
        instance = null;
    }

    public void keyTyped(final int n) {
        this.hmi.log(10000000, 197355, n);
        switch (n) {
            case 30190: {
                this.buttonListener.keyTypedDial();
                break;
            }
            case 30156: {
                this.keyTypedSendDTMF();
                break;
            }
            case 30182: {
                PhoneApplication.getInstance().switchMuteState(ModelAccess.getModels().muteMicrophoneChoice.getValue());
                ModelAccess.getModels().muteMicrophoneChoice.fireEvent(0);
                break;
            }
            case 30343: {
                this.keyTypedTransferCallChoice();
                break;
            }
            default: {
                this.hmi.log(10000, 197356, n);
                break;
            }
        }
    }

    private void keyTypedTransferCallChoice() {
        this.hmi.log(10000000, 197357);
        final ChoiceModelApp transferCallChoice = ModelAccess.getModels().transferCallChoice;
        final int value = transferCallChoice.getValue();
        switch (value) {
            case 0: {
                this.hmi.log(10000000, 197358);
                transferCallChoice.fireEvent(0);
                break;
            }
            case 1: {
                this.hmi.log(10000000, 197359);
                PhoneApplication.getInstance().setHandsFreeMode(0);
                break;
            }
            default: {
                this.hmi.log(10000, 197360, value);
                break;
            }
        }
    }

    private void keyTypedSendDTMF() {
        this.hmi.log((int)10000000, (int)197361);
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        String string = phoneModelBank.dtmfSpeller.getText();
        if (string == null || string.equals((Object)"")) {
            this.hmi.log((int)100000, (int)197362);
            ModelAccess.setMailboxPressedModel((int)0);
            ModelAccess.setCallStackShortcutModel((int)1);
            phoneModelBank.dtmfSpeller.fireEvent((int)0);
            return;
        }
        DialingHandler dialingHandler = PhoneApplication.getInstance().getDialingHandler();
        dialingHandler.setupNumberDialing((String)string);
        if (!dialingHandler.isSuppServiceRequested() && TelephoneListener.getInstance().getCSHandler().hasActiveCall()) {
            this.hmi.log((int)10000000, (int)197363);
            dialingHandler.handleDialing();
        } else {
            this.hmi.log((int)10000000, (int)197364);
            dialingHandler.handleDialing();
        }
        ModelAccess.getModels().dtmfSpeller.setStatus((int)1);
        ModelAccess.initDTMFSpeller();
    }

    public void keyPressed(int n) {
        this.hmi.log((int)10000000, (int)197365, (long)((long)n));
    }

    public void keyReleased(int n) {
        this.hmi.log((int)10000000, (int)197366, (long)((long)n));
    }

    public void itemFocused(int n, int n2, int n3) {
        this.hmi.log((int)10000000, (int)197367, (long)((long)n), (long)((long)n2), (long)((long)n3));
        int n4 = 1;
        switch (n) {
            case 30103: 
            case 30106: 
            case 30109: {
                n4 = this.itemFocusedCallStackList((int)n2);
                break;
            }
            case 30136: {
                this.hmi.log((int)10000000, (int)197368);
                break;
            }
            case 30180: {
                this.hmi.log((int)10000000, (int)197369);
                break;
            }
            case 30302: {
                this.hmi.log((int)10000000, (int)197370);
                break;
            }
            case 30303: {
                this.hmi.log((int)10000000, (int)197371);
                break;
            }
            case 30304: {
                this.hmi.log((int)10000000, (int)197372);
                break;
            }
            default: {
                this.hmi.log((int)10000, (int)197373, (long)((long)n));
            }
        }
        ModelAccess.setTelMemoryTypeModel((int)n4);
    }

    private int itemFocusedCallStackList(int n) {
        this.hmi.log((int)10000000, (int)197374, (long)((long)n));
        CallListListener callListListener = CallListListener.getInstance();
        ListModelApp listModelApp = callListListener.getCallStackListModel();
        this.callStackIndex = n;
        this.callStackID = ADBPhoneUtils.getID((ListModelApp)listModelApp, (int)n);
        int n2 = callListListener.getCallStackScreenType();
        this.focusedCSID[n2] = this.callStackID;
        this.focusedCSName[n2] = ADBPhoneUtils.getName((ListModelApp)listModelApp, (int)n);
        this.focusedCSNumber[n2] = ADBPhoneUtils.getNumber((ListModelApp)listModelApp, (int)n);
        this.focusedCSType[n2] = ADBPhoneUtils.getNumberType((ListModelApp)listModelApp, (int)n);
        this.focusedCSIndex[n2] = n;
        String string = ADBPhoneUtils.getNumber((ListModelApp)listModelApp, (int)n);
        this.hmi.log((int)10000000, (int)197375, (Object)string, (long)((long)this.callStackID));
        ModelAccess.setSelectedNumberModel((String)string);
        this.setCallStackNumber((String)string);
        return ADBPhoneUtils.getStorageType((ListModelApp)listModelApp, (int)n);
    }

    public void itemSelected(final int n, final int n2, final int n3) {
        this.hmi.log(10000000, 197376, n, n2, n3);
        switch (n) {
            case 30047: {
                this.itemSelectedBTHeadsetList(n2);
                break;
            }
            case 30103:
            case 30106:
            case 30109: {
                this.itemSelectedCallStackList(n2);
                break;
            }
            case 30136: {
                this.itemSelectedConferenceMembersList(n2);
                break;
            }
            case 30180: {
                this.itemSelectedMailboxNumberList();
                break;
            }
            case 30302: {
                this.itemSelectedCombiCallStackList(0, n2);
                break;
            }
            case 30303: {
                this.itemSelectedCombiCallStackList(1, n2);
                break;
            }
            case 30304: {
                this.itemSelectedCombiCallStackList(2, n2);
                break;
            }
            default: {
                this.hmi.log(10000, 197377, n);
                break;
            }
        }
    }

    private void itemSelectedCombiCallStackList(int n, int n2) {
        this.hmi.log((int)10000000, (int)197378, (long)((long)n), (long)((long)n2));
        ListModelApp listModelApp = CallListListener.getCombiListModel((int)n);
        this.hmi.log((int)10000000, (String)"[CallRelatedListener#itemSelectedCombiCallStackList] Set cursor position to index: %1", (long)((long)n2));
        listModelApp.setSelected((int)n2);
        String string = ADBPhoneUtils.getCombiNumber((ListModelApp)listModelApp, (int)n2);
        this.hmi.log((int)10000000, (int)197379, (Object)string);
        PhoneApplication.getInstance().getDialingHandler().handleSelectedCombiNumber((String)string);
        listModelApp.fireEvent((int)1);
    }

    private void itemSelectedCallStackList(int n) {
        this.hmi.log((int)10000000, (int)197380, (long)((long)n));
        PhoneSDSProxy.getInstance().getSDSHandler().silentAbort();
        ListModelApp listModelApp = CallListListener.getInstance().getCallStackListModel();
        listModelApp.setSelected((int)n);
        String string = ADBPhoneUtils.getName((ListModelApp)listModelApp, (int)n);
        String string2 = ADBPhoneUtils.getNumber((ListModelApp)listModelApp, (int)n);
        int n2 = ADBPhoneUtils.getNumberType((ListModelApp)listModelApp, (int)n);
        this.hmi.log((int)10000000, (int)197381, (Object)string, (Object)string2, (long)((long)n2));
        ModelAccess.setSelectedNameModel((String)string);
        ModelAccess.setSelectedNumberModel((String)string2);
        ModelAccess.setNumberTypeModel((int)n2);
        listModelApp.fireEvent((int)0);
    }

    private void itemSelectedMailboxNumberList() {
        String string = ModelAccess.getModels().mailboxNumberTextfield.getText1();
        ModelAccess.setNumberOrDTMFSpeller((String)string);
        ModelAccess.getModels().mailboxNumberList.fireEvent((int)0);
    }

    private void itemSelectedConferenceMembersList(int n) {
        this.hmi.log((int)10000000, (int)197382, (long)((long)n));
        String string = PhoneUtils.getCCName((int)n);
        ModelAccess.setConferenceMemberModel((String)string);
        String string2 = PhoneUtils.getCCNumber((int)n);
        ModelAccess.setSelectedNumberModel((String)string2);
        ModelAccess.getModels().conferenceMembersList.fireEvent((int)0);
    }

    private void itemSelectedBTHeadsetList(final int n) {
        this.hmi.log(10000000, 197383, n);
        final PhoneApplication instance = PhoneApplication.getInstance();
        final ListModelApp btHeadsetList = ModelAccess.getModels().btHeadsetList;
        switch (n) {
            case 0: {
                instance.setHandsFreeMode(2);
                btHeadsetList.fireEvent(0);
                break;
            }
            case 1: {
                instance.setHandsFreeMode(1);
                btHeadsetList.fireEvent(0);
                break;
            }
            case 2: {
                instance.setHandsFreeMode(3);
                btHeadsetList.fireEvent(0);
                break;
            }
            default: {
                this.hmi.log(10000, 197384, n);
                break;
            }
        }
    }

    public void itemReleased(int n, int n2, int n3) {
        this.hmi.log((int)10000000, (int)197190, (long)((long)n), (long)((long)n2), (long)((long)n3));
    }

    public void textChanged(final int n, final String s) {
        this.hmi.log(10000000, 197385, s, n);
        switch (n) {
            case 30156: {
                this.textChangedDTMFSpeller(s);
                break;
            }
            case 30190: {
                this.textChangedNumberSpeller(s);
                break;
            }
            default: {
                this.hmi.log(10000, 197386, n);
                break;
            }
        }
    }

    public void commandPressed(int n, int n2) {
        this.hmi.log(10000000, 197387, (long)n, (long)n2);
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        block0 : switch (n) {
            case 30156: {
                switch (n2) {
                    case 0: {
                        this.dialMailboxNumber(phoneModelBank.dtmfSpeller);
                        break block0;
                    }
                }
                this.hmi.log(100000, 197388, (long)n2);
                break;
            }
            case 30190: {
                switch (n2) {
                    case 0: {
                        this.dialMailboxNumber(phoneModelBank.numberSpeller);
                        break block0;
                    }
                }
                this.hmi.log(100000, 197389, (long)n2);
                break;
            }
            default: {
                this.hmi.log(100000, 197390, (long)n);
            }
        }
    }

    void dialMailboxNumber(SpellerModelApp spellerModelApp) {
        String string = SetupListener.getInstance().retrieveMailboxNumber();
        this.hmi.log((int)10000000, (String)"dialMailboxNumber: dialMailboxNumber=%1, aborting SDS session!", (Object)string);
        PhoneSDSProxy.getInstance().getSDSHandler().silentAbort();
        if (string == null || string.equals((Object)"")) {
            this.hmi.log((int)100000, (int)197392);
            ModelAccess.setMailboxPressedModel((int)1);
            ModelAccess.setCallStackShortcutModel((int)0);
            spellerModelApp.fireEvent((int)0);
            return;
        }
        DialingHandler dialingHandler = PhoneApplication.getInstance().getDialingHandler();
        dialingHandler.setupNumberDialing((String)string);
        if (!dialingHandler.isSuppServiceRequested() && TelephoneListener.getInstance().getCSHandler().hasActiveCall()) {
            this.hmi.log((int)10000000, (String)"dialMailboxNumber: NOT putting active call on hold, just dialing!");
            dialingHandler.handleDialing();
        } else {
            this.hmi.log((int)10000000, (int)197394);
            dialingHandler.handleDialing();
        }
        ModelAccess.getModels().dtmfSpeller.setStatus((int)1);
        ModelAccess.initDTMFSpeller();
    }

    private void textChangedDTMFSpeller(final String dtmfSequence) {
        this.hmi.log(10000000, 197395, dtmfSequence, this.dtmfSequence);
        ModelAccess.getModels().codeSpeller.resetHints();
        if (dtmfSequence == null) {
            this.hmi.log(100000, 197396);
            return;
        }
        this.hmi.log(10000000, 197397, dtmfSequence.length());
        final TelephoneListener instance = TelephoneListener.getInstance();
        instance.updateNumberSpellerSymbols();
        final TelFeatureHandler featureHandler = instance.getFeatureHandler();
        if (instance.getTelMode() != 3 || (featureHandler.supports3Way() && featureHandler.supportsEnhancedCallStateInfo())) {
            ModelAccess.setNumberSpellerContentModel(dtmfSequence);
        }
        final int length = dtmfSequence.length();
        if (length < this.dtmfSequence.length()) {
            this.hmi.log(10000000, 197398);
            this.dtmfSequence = dtmfSequence;
            return;
        }
        if (this.dtmfSequence.equals(dtmfSequence) && length < 40) {
            this.hmi.log(10000000, 197399);
            return;
        }
        if (length >= 40) {
            final int n = length - 40 + 1;
            this.hmi.log(10000000, 197400, n);
            this.dtmfSequence = dtmfSequence.substring(n);
            ModelAccess.getModels().dtmfSpeller.setText(this.dtmfSequence);
            this.hmi.log(10000000, 197401, this.dtmfSequence, this.dtmfSequence.length());
        }
        this.dtmfSequence = dtmfSequence;
        final char char1 = dtmfSequence.charAt(length - 1);
        if (!DialingHandler.isValidDMTFCharacter(char1)) {
            this.hmi.log(100000, 197402, char1);
            return;
        }
        this.hmi.log(10000000, 197403, char1);
        final DialingHandler dialingHandler = PhoneApplication.getInstance().getDialingHandler();
        dialingHandler.setupDTMFSending(String.valueOf(char1));
        dialingHandler.handleDialing();
    }

    private void textChangedNumberSpeller(String string) {
        SpellerModelApp spellerModelApp = ModelAccess.getModels().numberSpeller;
        this.hmi.log((int)10000000, (int)197404, (Object)string, (Object)spellerModelApp.getText());
        spellerModelApp.resetHints();
        String string2 = string;
        if (string == null) {
            this.hmi.log((int)100000, (int)197405);
            string2 = "";
        }
        TelephoneListener.getInstance().updateNumberSpellerSymbols();
        ModelAccess.setNumberSpellerModel((String)string2, (boolean)true, (boolean)false);
    }

    public boolean checkDialOptions() {
        int n = ModelAccess.getModels().callActiveChoice.getValue();
        switch (n) {
            case 0: {
                return true;
            }
            case 1: {
                return false;
            }
        }
        this.hmi.log((int)10000, (int)197406, (long)((long)n));
        return false;
    }

    int getFocusedCSID(int n) {
        this.hmi.log((int)10000000, (int)197407, (long)((long)n));
        return this.focusedCSID[n];
    }

    String getFocusedCSName(int n) {
        this.hmi.log((int)10000000, (int)197408, (long)((long)n));
        return this.focusedCSName[n];
    }

    String getFocusedCSNumber(int n) {
        this.hmi.log((int)10000000, (int)197409, (long)((long)n));
        return this.focusedCSNumber[n];
    }

    int getFocusedCSType(int n) {
        this.hmi.log((int)10000000, (int)197410, (long)((long)n));
        return this.focusedCSType[n];
    }

    int getFocusedCSIndex(int n) {
        this.hmi.log((int)10000000, (int)197411, (long)((long)n));
        return this.focusedCSIndex[n];
    }

    public int getCallStackIndex() {
        return this.callStackIndex;
    }

    public int getCallStackID() {
        return this.callStackID;
    }

    public void setDTMFSequence(String string) {
        this.hmi.log((int)10000000, (int)197412, (Object)string, (Object)this.dtmfSequence);
        this.dtmfSequence = string;
    }

    String getCallStackNumber() {
        return this.callStackNumber;
    }

    void setCallStackNumber(String string) {
        this.hmi.log((int)10000000, (int)197413, (Object)string);
        this.callStackNumber = string;
    }
}

