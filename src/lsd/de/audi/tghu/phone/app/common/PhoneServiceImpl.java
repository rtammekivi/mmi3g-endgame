/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app.common;

import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.interapp.CallListEntry;
import de.audi.atip.interapp.PhoneService;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.phone.app.CallListListener;
import de.audi.tghu.phone.app.CallStateHandler;
import de.audi.tghu.phone.app.DialingHandler;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.PhoneApplication;
import de.audi.tghu.phone.app.RingtoneHandler;
import de.audi.tghu.phone.app.TelephoneListener;
import de.audi.tghu.phone.app.sms.SMSUtils;

public class PhoneServiceImpl
implements PhoneService {
    private static PhoneServiceImpl instance = null;
    private LogChannel app;

    public static PhoneServiceImpl getInstance(LogChannel logChannel) {
        if (instance == null) {
            instance = new PhoneServiceImpl(logChannel);
        }
        return instance;
    }

    public static PhoneServiceImpl getInstance() {
        return instance;
    }

    private PhoneServiceImpl(LogChannel logChannel) {
        this.app = logChannel;
    }

    public void dialNumber(String string, String string2, boolean bl) {
        this.app.log(10000000, 198138, (Object)string, (Object)string2, (Object)new Boolean(bl));
        if (string2 == null || string2.equals("")) {
            this.app.log(10000, 198139);
            return;
        }
        ModelAccess.setNumberOrDTMFSpeller(string2);
        if (!bl) {
            this.app.log(10000000, 198140);
            return;
        }
        DialingHandler dialingHandler = PhoneApplication.getInstance().getDialingHandler();
        CallStateHandler callStateHandler = TelephoneListener.getInstance().getCSHandler();
        if (callStateHandler.hasActiveCall() && callStateHandler.hasOnHoldCall()) {
            this.app.log(10000000, 198141);
            dialingHandler.setupDTMFSending(string2);
        } else {
            ModelAccess.setAdrWaitForDialingModel(0, 0);
            this.app.log(10000000, 198142);
            dialingHandler.setupNumberDialing(string2);
        }
        dialingHandler.handleDialing();
    }

    public CallListEntry[] getCallListEntries(int n) {
        CallListListener callListListener = CallListListener.getInstance();
        switch (n) {
            case 3: {
                return this.getAllEntries();
            }
            case 0: {
                return callListListener.getLastDialedNumbers();
            }
            case 2: {
                return callListListener.getMissedNumbers();
            }
            case 1: {
                return callListListener.getReceivedNumbers();
            }
            case -1: {
                return this.getReceivedSMSFromModel();
            }
        }
        this.app.log(10000, 198143, (long)n);
        return null;
    }

    private CallListEntry[] getReceivedSMSFromModel() {
        ListModelApp listModelApp = ModelAccess.getModels().smsInboxList;
        int n = listModelApp.getLength();
        CallListEntry[] callListEntryArray = new CallListEntry[n];
        short s = 0;
        for (int i = 0; i < n; ++i) {
            callListEntryArray[i] = new CallListEntry(0L, SMSUtils.getNumber(listModelApp, i), SMSUtils.getName(listModelApp, i), 0, 0, s, s, s, s, s, s);
        }
        return callListEntryArray;
    }

    private CallListEntry[] getAllEntries() {
        CallListListener callListListener = CallListListener.getInstance();
        CallListEntry[] callListEntryArray = callListListener.getLastDialedNumbers();
        int n2 = callListEntryArray.length;
        CallListEntry[] callListEntryArray2 = callListListener.getMissedNumbers();
        int n3 = callListEntryArray2.length;
        CallListEntry[] callListEntryArray3 = callListListener.getReceivedNumbers();
        int n4 = callListEntryArray3.length;
        CallListEntry[] callListEntryArray4 = new CallListEntry[n2 + n3 + n4];
        int n;
        for (n = 0; n < n2; ++n) {
            callListEntryArray4[n] = callListEntryArray[n];
        }
        for (n = 0; n < n3; ++n) {
            callListEntryArray4[n2 + n] = callListEntryArray2[n];
        }
        for (n = 0; n < n4; ++n) {
            callListEntryArray4[n3 + n2 + n] = callListEntryArray3[n];
        }
        return callListEntryArray4;
    }

    public void updateReconnectState(boolean bl) {
        this.app.log(10000000, 198144, bl);
        TelephoneListener telephoneListener = TelephoneListener.getInstance();
        if (bl) {
            this.app.log(10000000, 198145);
            telephoneListener.setReconnecting(true);
        } else {
            this.app.log(10000000, 198146);
            telephoneListener.setReconnecting(false);
        }
        if (ModelAccess.getModels().sosActiveChoice.getValue() == 1) {
            this.app.log(10000000, 198147);
            return;
        }
        telephoneListener.updateActivationState();
    }

    public boolean isDefaultRingingActive() {
        return RingtoneHandler.getInstance().getDefaultRingtone();
    }
}

