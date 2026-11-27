/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app.sds;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.modelaccess.SpellerModelApp;
import de.audi.atip.interapp.CallListEntry;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sds.GCFConst;
import de.audi.atip.sds.GCFContainer;
import de.audi.atip.sds.SDSCall;
import de.audi.atip.sds.SDSCallContainer;
import de.audi.atip.sds.SDSService;
import de.audi.tghu.addressbook.app.common.ADBPhoneUtils;
import de.audi.tghu.phone.app.CallListListener;
import de.audi.tghu.phone.app.CallRelatedListener;
import de.audi.tghu.phone.app.DialingHandler;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.PhoneApplication;
import de.audi.tghu.phone.app.PhoneModelBank;
import de.audi.tghu.phone.app.TelephoneListener;
import de.audi.tghu.phone.app.common.PhoneUtils;
import de.audi.tghu.phone.app.sds.PhoneSDSHandler;
import de.audi.tghu.phone.app.sds.PhoneSequenceElement;
import de.audi.tghu.phone.app.sds.PhoneSequenceHandler;

class PhoneSDSHandlerImpl
implements PhoneSDSHandler {
    private static int[] commands = new int[]{SDSCallContainer.PHONE_LISTNUMBERGET.id, SDSCallContainer.PHONE_NUMBERADD.id, SDSCallContainer.PHONE_NUMBERDELETE.id, SDSCallContainer.PHONE_NUMBERDIAL.id, SDSCallContainer.PHONE_NUMBERGET.id, SDSCallContainer.PHONE_REDIALNUMBER.id, SDSCallContainer.PHONE_STATE.id, SDSCallContainer.SYSTEM_VIDEOSET.id};
    private LogChannel sds;
    private SDSService sdsService;
    private int sdsCallID;
    private String sdsCallNumber;
    private HMIService hmi;
    private PhoneSequenceHandler sequenceHandler;

    PhoneSDSHandlerImpl(LogChannel logChannel, HMIService hMIService) {
        this.sdsCallID = SDSCallContainer.NOT_FOUND.id;
        this.sdsCallNumber = "";
        this.sds = logChannel;
        this.hmi = hMIService;
        this.sequenceHandler = new PhoneSequenceHandler(logChannel);
    }

    public int[] getCommands() {
        return commands;
    }

    public boolean isPTTBlocked() {
        int n = ModelAccess.getModels().callStateChoice.getValue();
        this.sds.log(10000000, 198168, (long)n);
        return n != 0;
    }

    public String getStatus(int n) {
        this.sds.log(10000000, 198169, (long)n);
        return null;
    }

    public void processCommand(int n, String string, String string2) {
        this.sds.log(10000000, 198170, (Object)string2, (long)n);
        this.sdsCallID = n;
        this.sdsCallNumber = string;
        if (n == SDSCallContainer.PHONE_LISTNUMBERGET.id) {
            this.sds.log(10000000, 198171);
            this.processListNumberGet(string2);
        } else if (n == SDSCallContainer.PHONE_NUMBERADD.id) {
            this.sds.log(10000000, 198172);
            this.processNumberAdd(string2);
        } else if (n == SDSCallContainer.PHONE_NUMBERDELETE.id) {
            this.sds.log(10000000, 198173);
            this.processNumberDelete(string2);
        } else if (n == SDSCallContainer.PHONE_NUMBERDIAL.id) {
            this.sds.log(10000000, 198174);
            this.processNumberDial(string2);
        } else if (n == SDSCallContainer.PHONE_NUMBERGET.id) {
            this.sds.log(10000000, 198175);
            this.processNumberGet(string2);
        } else if (n == SDSCallContainer.PHONE_REDIALNUMBER.id) {
            this.sds.log(10000000, 198176);
            this.processRedialNumber();
        } else if (n == SDSCallContainer.PHONE_STATE.id) {
            this.sds.log(10000000, 198177);
            this.processPhoneState();
        } else if (n == SDSCallContainer.SYSTEM_VIDEOSET.id) {
            this.sds.log(10000000, 198178);
            this.processVideoSet(string2);
        } else {
            this.sds.log(10000, 198179, (long)n);
        }
    }

    public void sessionEnded() {
        this.sds.log(10000000, 198180);
    }

    public void pttTyped() {
        this.sds.log(10000000, 198181);
    }

    private void sendResult(String string) {
        if (this.sdsCallID == SDSCallContainer.NOT_FOUND.id) {
            this.sds.log(10000, 198182);
            return;
        }
        this.sds.log(10000000, 198183, (Object)SDSCall.getCall(this.sdsCallID), (Object)string);
        try {
            this.sdsService.sendResult(this.sdsCallID, this.sdsCallNumber, string);
        }
        catch (NullPointerException nullPointerException) {
            this.sds.log(10000, 198184);
        }
        this.sdsCallID = SDSCallContainer.NOT_FOUND.id;
    }

    private void processListNumberGet(String string) {
        int n = GCFContainer.PHONE_LIST_LINE_NUMBER.getInteger(string);
        CallListEntry[] callListEntryArray = CallListListener.getInstance().getCallList();
        if (callListEntryArray == null) {
            this.sds.log(10000000, 198185);
            this.sdsListNumberGetResult(GCFContainer.PHONE_RESULT_INVALID, "");
            return;
        }
        int n2 = callListEntryArray.length;
        if (n <= 0 || n > n2) {
            this.sds.log(100000, 198186, (long)n, (long)n2);
            this.sdsListNumberGetResult(GCFContainer.PHONE_RESULT_INVALID, "");
            return;
        }
        if (n > 5) {
            this.sds.log(100000, "processListNumberGet: relLine %1 of %2 requested!", (long)n, 5L);
            this.sdsListNumberGetResult(GCFContainer.PHONE_RESULT_INVALID, "");
            return;
        }
        int n3 = this.getAbsLine(n);
        this.sds.log(10000000, 198187, (long)n3);
        if (n3 >= n2) {
            this.sds.log(100000, "processListNumberGet: absLine %1 of %2 requested!", (long)n3, (long)n2);
            this.sdsListNumberGetResult(GCFContainer.PHONE_RESULT_INVALID, "");
            return;
        }
        this.sdsListNumberGetResult(GCFContainer.PHONE_RESULT_OK, ADBPhoneUtils.encode(callListEntryArray[n3].getNumber()));
    }

    private int getAbsLine(int n) {
        this.sds.log(10000000, 198188, (long)n);
        int n2 = CallRelatedListener.getInstance().getCallStackIndex();
        int n3 = (n2 + 1) / 5;
        this.sds.log(10000000, 198189, (long)n2, (long)n3);
        return n3 * 5 + n - 1;
    }

    private void processNumberAdd(String string) {
        String string2 = GCFContainer.PHONE_NUMBER_SEQUENCE.getString(string);
        if (string2 == null) {
            this.sds.log(10000, 198190, (Object)string);
            this.sdsNumberAddResult(GCFContainer.PHONE_RESULT_ERROR);
            return;
        }
        GCFConst gCFConst = this.retrievePhoneState();
        int n = GCFContainer.PHONE_NUMBER_TYPE.getValue((String)string).id;
        this.sds.log(10000000, 198191, (Object)GCFConst.getGCFConst(n));
        if (n == GCFContainer.PHONE_NUMBER.id) {
            if (gCFConst != GCFContainer.PHONE_RESULT_OK) {
                this.sds.log(10000, 198192, (Object)gCFConst);
                this.sdsNumberAddResult(gCFConst);
                return;
            }
            gCFConst = this.addPhoneNumber(string2, true);
        } else if (n == GCFContainer.PIN_NUMBER.id) {
            if (gCFConst != GCFContainer.PHONE_RESULT_NO_PIN) {
                this.sds.log(10000, 198193, (Object)gCFConst);
                this.sdsNumberAddResult(GCFContainer.PHONE_RESULT_ERROR);
                return;
            }
            gCFConst = this.addPINCode(string2, false);
        } else {
            gCFConst = GCFContainer.PHONE_RESULT_ERROR;
            this.sds.log(10000, 198194, (long)n);
        }
        this.sdsNumberAddResult(gCFConst);
    }

    private GCFConst addPhoneNumber(String string, boolean bl) {
        this.sds.log(10000000, 198195, bl, (Object)string);
        SpellerModelApp spellerModelApp = ModelAccess.getModels().numberSpeller;
        String string2 = PhoneUtils.remove(spellerModelApp.getText(), ' ');
        int n = string2.length() + string.length();
        int n2 = 40;
        if (40 < n) {
            this.sds.log(100000, 198196, 40L, (long)n);
            return GCFContainer.PHONE_RESULT_TOO_LONG;
        }
        this.sequenceHandler.addToSequence(new PhoneSequenceElement(string, false), 0);
        String string3 = string2 + (bl && !string2.equals("") ? " " : "") + string;
        this.sds.log(10000000, 198197, (Object)string3);
        ModelAccess.setNumberSpellerModel(string3, false, false);
        spellerModelApp.addHint(8);
        return GCFContainer.PHONE_RESULT_OK;
    }

    private GCFConst addPINCode(String string, boolean bl) {
        this.sds.log(10000000, 198198, bl, (Object)string);
        SpellerModelApp spellerModelApp = ModelAccess.getModels().codeSpeller;
        String string2 = PhoneUtils.remove(spellerModelApp.getText(), ' ');
        int n = string2.length() + string.length();
        int n2 = 8;
        if (8 < n) {
            this.sds.log(100000, 198199, 8L, (long)n);
            return GCFContainer.PHONE_RESULT_TOO_LONG;
        }
        this.sequenceHandler.addToSequence(new PhoneSequenceElement(string, false), 1);
        String string3 = string2 + (bl && !string2.equals("") ? " " : "") + string;
        this.sds.log(10000000, 198200, (Object)string3);
        ModelAccess.setCodeSpellerModel(string3, true);
        spellerModelApp.addHint(8);
        return GCFContainer.PHONE_RESULT_OK;
    }

    private void processNumberGet(String string) {
        GCFConst gCFConst = this.retrievePhoneState();
        int n = GCFContainer.PHONE_NUMBER_TYPE.getValue((String)string).id;
        this.sds.log(10000000, 198201, (Object)GCFConst.getGCFConst(n));
        String string2 = "{ }";
        if (n == GCFContainer.PHONE_NUMBER.id) {
            if (gCFConst != GCFContainer.PHONE_RESULT_OK) {
                this.sds.log(10000, 198202, (Object)gCFConst);
                this.sdsNumberGetResult(gCFConst, string2);
                return;
            }
            string2 = this.sequenceHandler.phoneSequenceToGCFListStr(0);
        } else if (n == GCFContainer.PIN_NUMBER.id) {
            if (gCFConst != GCFContainer.PHONE_RESULT_NO_PIN) {
                this.sds.log(10000, 198203, (Object)gCFConst);
                this.sdsNumberGetResult(GCFContainer.PHONE_RESULT_ERROR, string2);
                return;
            }
            string2 = this.sequenceHandler.phoneSequenceToGCFListStr(1);
        } else {
            gCFConst = GCFContainer.PHONE_RESULT_ERROR;
            this.sds.log(10000, 198204, (long)n);
        }
        this.sds.log(10000000, 198205, (Object)string2);
        this.sdsNumberGetResult(gCFConst, string2);
    }

    private void processRedialNumber() {
        GCFConst gCFConst = this.retrievePhoneState();
        if (gCFConst != GCFContainer.PHONE_RESULT_OK) {
            this.sds.log(10000, 198206, (Object)gCFConst);
            this.sdsRedialNumberResult(gCFConst, false);
            return;
        }
        String string = this.retrieveRedialNumber();
        if (string == null) {
            this.sdsRedialNumberResult(GCFContainer.PHONE_RESULT_INVALID, false);
            return;
        }
        ModelAccess.setAdrWaitForDialingModel(0, 0);
        this.sds.log(10000000, 198207);
        this.hmi.fireSMEvent(0, 30308);
        DialingHandler dialingHandler = PhoneApplication.getInstance().getDialingHandler();
        dialingHandler.setupNumberDialing(string);
        dialingHandler.handleDialing();
        this.sdsRedialNumberResult(GCFContainer.PHONE_RESULT_OK, true);
    }

    private void processNumberDelete(String string) {
        GCFConst gCFConst = this.retrievePhoneState();
        int n = GCFContainer.PHONE_NUMBER_TYPE.getValue((String)string).id;
        int n2 = GCFContainer.PHONE_DELETE_CMD.getValue((String)string).id;
        this.sds.log(10000000, 198208, (Object)GCFConst.getGCFConst(n));
        if (n == GCFContainer.PHONE_NUMBER.id) {
            if (gCFConst != GCFContainer.PHONE_RESULT_OK) {
                this.sds.log(10000, 198209, (Object)gCFConst);
                this.sdsNumberDeleteResult(gCFConst);
                return;
            }
            gCFConst = this.deletePhoneNumber(n2);
        } else if (n == GCFContainer.PIN_NUMBER.id) {
            if (gCFConst != GCFContainer.PHONE_RESULT_NO_PIN) {
                this.sds.log(10000, 198210, (Object)gCFConst);
                this.sdsNumberDeleteResult(GCFContainer.PHONE_RESULT_ERROR);
                return;
            }
            gCFConst = this.deletePINCode(n2);
        } else {
            gCFConst = GCFContainer.PHONE_RESULT_ERROR;
            this.sds.log(10000, 198211, (long)n2);
        }
        this.sdsNumberDeleteResult(gCFConst);
    }

    private void processVideoSet(String string) {
        GCFConst gCFConst = GCFContainer.SYSTEM_RESULT_OK;
        CallListListener callListListener = CallListListener.getInstance();
        int n = GCFContainer.SYSTEM_VIDEO_APPLICATION.getValue((String)string).id;
        if (n == GCFContainer.SYSTEM_VIDEO_PHONE_ANSWERED_CALLS.id) {
            ModelAccess.setCallStackShortcutModel(3);
            this.hmi.fireSMEvent(0, 1010);
            this.sds.log(10000000, 198212);
            if (callListListener.getReceivedNumbers().length == 0) {
                this.sds.log(100000, 198213);
                gCFConst = GCFContainer.SYSTEM_RESULT_DISABLED;
            }
        } else if (n == GCFContainer.SYSTEM_VIDEO_PHONE_LAST_CALLS.id) {
            ModelAccess.setCallStackShortcutModel(2);
            this.hmi.fireSMEvent(0, 1009);
            this.sds.log(10000000, 198214);
            if (callListListener.getLastDialedNumbers().length == 0) {
                this.sds.log(100000, 198213);
                gCFConst = GCFContainer.SYSTEM_RESULT_DISABLED;
            }
        } else if (n == GCFContainer.SYSTEM_VIDEO_PHONE_MISSED_CALLS.id) {
            ModelAccess.setCallStackShortcutModel(4);
            this.hmi.fireSMEvent(0, 1011);
            this.sds.log(10000000, 198215);
            if (callListListener.getMissedNumbers().length == 0) {
                this.sds.log(100000, 198216);
                gCFConst = GCFContainer.SYSTEM_RESULT_DISABLED;
            }
        } else if (n == GCFContainer.SYSTEM_VIDEO_PHONE_NUMBER_SPELLER.id) {
            this.sds.log(10000000, 198217);
            ModelAccess.setPINSaveDialogModel(0);
            this.hmi.fireSMEvent(0, 1006);
        } else if (n == GCFContainer.SYSTEM_VIDEO_PHONE_PIN_SPELLER.id) {
            this.hmi.fireSMEvent(0, 1007);
        } else {
            gCFConst = GCFContainer.SYSTEM_RESULT_ERROR;
            this.sds.log(10000, 198218, (long)n);
        }
        this.sdsVideoSetResult(gCFConst);
    }

    private void processPhoneState() {
        GCFConst gCFConst = this.retrievePhoneState();
        this.sdsPhoneStateResult(gCFConst);
    }

    private void processNumberDial(String string) {
        PhoneApplication phoneApplication = PhoneApplication.getInstance();
        int n = GCFContainer.PHONE_NUMBER_TYPE.getValue((String)string).id;
        String string2 = GCFContainer.PHONE_NUMBER_STRING.getString(string);
        this.sds.log(10000000, 198219, (Object)GCFConst.getGCFConst(n), (Object)string2);
        if (string2 == null || string2.equals("")) {
            this.sds.log(100000, 198220);
            this.sdsNumberDialResult(GCFContainer.PHONE_RESULT_INVALID, false);
            return;
        }
        if (n == GCFContainer.PHONE_NUMBER.id) {
            ModelAccess.setAdrWaitForDialingModel(0, 0);
            this.sds.log(10000000, 198221);
            this.hmi.fireSMEvent(0, 30308);
            DialingHandler dialingHandler = PhoneApplication.getInstance().getDialingHandler();
            dialingHandler.setupNumberDialing(string2);
            dialingHandler.handleDialing();
        } else if (n == GCFContainer.PIN_NUMBER.id) {
            TelephoneListener.getInstance().setEnteringManualPIN(true);
            phoneApplication.enable(0, string2, "");
            this.sdsNumberDialResult(GCFContainer.PHONE_RESULT_OK, false);
        } else {
            this.sds.log(10000, 198222, (long)n);
            this.sdsNumberDialResult(GCFContainer.PHONE_RESULT_ERROR, false);
        }
    }

    private String retrieveRedialNumber() {
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        if (phoneModelBank.privateModeChoice.getValue() == 0) {
            this.sds.log(100000, 198223);
            return null;
        }
        String string = null;
        if (phoneModelBank.callsLastDialedList.getLength() > 0) {
            string = ADBPhoneUtils.getNumber(phoneModelBank.callsLastDialedList, 0);
        }
        if (string == null || string.equals("")) {
            this.sds.log(100000, 198224);
            return null;
        }
        this.sds.log(10000000, 198225, (Object)string);
        return string;
    }

    private GCFConst deletePhoneNumber(int n) {
        this.sds.log(10000000, 198226, (long)n);
        SpellerModelApp spellerModelApp = ModelAccess.getModels().numberSpeller;
        if (n == GCFContainer.PHONE_DELETE_ALL.id) {
            this.sds.log(10000000, 198227);
            ModelAccess.initNumberSpeller();
            spellerModelApp.addHint(8);
            return GCFContainer.PHONE_RESULT_OK;
        }
        if (n == GCFContainer.PHONE_DELETE_SEQUENCE.id && this.sequenceHandler.hasSequenceElements(0)) {
            String string = this.sequenceHandler.removeLastFromSequence(0);
            String string2 = this.sequenceHandler.sequenceToString(0, " ");
            this.sds.log(10000000, 198228, (Object)string, (Object)string2);
            ModelAccess.setNumberSpellerModel(string2, false, false);
            spellerModelApp.addHint(8);
            return GCFContainer.PHONE_RESULT_OK;
        }
        this.sds.log(10000, 198229, (long)n);
        return GCFContainer.PHONE_RESULT_ERROR;
    }

    private GCFConst deletePINCode(int n) {
        this.sds.log(10000000, 198230, (long)n);
        SpellerModelApp spellerModelApp = ModelAccess.getModels().codeSpeller;
        if (n == GCFContainer.PHONE_DELETE_ALL.id) {
            this.sds.log(10000000, 198231);
            ModelAccess.initCodeSpeller();
            spellerModelApp.addHint(8);
            return GCFContainer.PHONE_RESULT_OK;
        }
        if (n == GCFContainer.PHONE_DELETE_SEQUENCE.id && this.sequenceHandler.hasSequenceElements(1)) {
            String string = this.sequenceHandler.removeLastFromSequence(1);
            String string2 = this.sequenceHandler.sequenceToString(1);
            this.sds.log(10000000, 198232, (Object)string, (Object)string2);
            ModelAccess.setCodeSpellerModel(string2, true);
            spellerModelApp.addHint(8);
            return GCFContainer.PHONE_RESULT_OK;
        }
        this.sds.log(10000, 198233, (long)n);
        return GCFContainer.PHONE_RESULT_ERROR;
    }

    private GCFConst retrievePhoneState() {
        GCFConst gCFConst = GCFContainer.PHONE_RESULT_ERROR;
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        int n = phoneModelBank.powerStateChoice.getValue();
        this.sds.log(10000000, 198234, (long)n);
        switch (n) {
            case 1: 
            case 2: 
            case 3: 
            case 4: 
            case 6: 
            case 7: 
            case 8: 
            case 10: 
            case 11: 
            case 12: 
            case 13: {
                gCFConst = GCFContainer.PHONE_RESULT_NO_PHONE;
                break;
            }
            case 5: {
                gCFConst = GCFContainer.PHONE_RESULT_NO_SIM;
                break;
            }
            case 9: {
                gCFConst = GCFContainer.PHONE_RESULT_OK;
                break;
            }
            case -1: 
            case 0: 
            default: {
                this.sds.log(100000, 198235, (long)n);
            }
        }
        int n2 = TelephoneListener.getInstance().getLockState();
        this.sds.log(10000000, 198236, (long)n2);
        switch (n2) {
            case 5: 
            case 6: {
                gCFConst = GCFContainer.PHONE_RESULT_NO_PUK;
                break;
            }
            case 3: 
            case 4: 
            case 9: {
                gCFConst = GCFContainer.PHONE_RESULT_NO_PIN;
                break;
            }
            case 7: 
            case 8: 
            case 10: 
            case 11: {
                gCFConst = GCFContainer.PHONE_RESULT_NO_SIM;
                break;
            }
            case 1: {
                gCFConst = GCFContainer.PHONE_RESULT_PIN_WAIT;
                break;
            }
            case 2: {
                gCFConst = GCFContainer.PHONE_RESULT_OK;
                break;
            }
            case 0: 
            default: {
                this.sds.log(100000, 198237, (long)n2);
            }
        }
        if (gCFConst == GCFContainer.PHONE_RESULT_OK && !TelephoneListener.getInstance().hasNetwork()) {
            this.sds.log(100000, 198238);
            gCFConst = GCFContainer.PHONE_RESULT_NO_NET;
        }
        return gCFConst;
    }

    public void handleNumberDialResult(int n, boolean bl) {
        if (this.sdsCallID != SDSCallContainer.PHONE_NUMBERDIAL.id) {
            this.sds.log(10000000, 198239);
            return;
        }
        GCFConst gCFConst = GCFContainer.PHONE_RESULT_ERROR;
        switch (n) {
            case 0: {
                gCFConst = GCFContainer.PHONE_RESULT_OK;
                break;
            }
            case 12: 
            case 13: {
                gCFConst = GCFContainer.PHONE_RESULT_NO_NET;
                break;
            }
            case 5: {
                gCFConst = GCFContainer.PHONE_RESULT_NO_PIN;
                break;
            }
            case 10: {
                gCFConst = GCFContainer.PHONE_RESULT_NO_PUK;
                break;
            }
            case 8: {
                gCFConst = GCFContainer.PHONE_RESULT_NO_SIM;
                break;
            }
            case 11: {
                gCFConst = GCFContainer.PHONE_RESULT_TOO_LONG;
                break;
            }
            default: {
                this.sds.log(10000000, 198240, (long)n);
            }
        }
        this.sdsNumberDialResult(gCFConst, bl);
    }

    private void sdsListNumberGetResult(GCFConst gCFConst, String string) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.PHONE_LIST_NUMBER_GET_RESULT.appendObject(stringBuffer, gCFConst);
        GCFContainer.PHONE_NUMBER_STRING.appendObject(stringBuffer, "'" + string + "'");
        this.sendResult(stringBuffer.toString());
    }

    private void sdsNumberAddResult(GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.PHONE_NUMBER_ADD_RESULT.appendObject(stringBuffer, gCFConst);
        this.sendResult(stringBuffer.toString());
    }

    private void sdsNumberDialResult(GCFConst gCFConst, boolean bl) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.PHONE_NUMBER_DIAL_RESULT.appendObject(stringBuffer, gCFConst);
        if (bl) {
            stringBuffer.append("@@@KeepEntertainmentOff@@@");
        }
        this.sendResult(stringBuffer.toString());
    }

    private void sdsNumberDeleteResult(GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.PHONE_NUMBER_DELETE_RESULT.appendObject(stringBuffer, gCFConst);
        this.sendResult(stringBuffer.toString());
    }

    private void sdsNumberGetResult(GCFConst gCFConst, String string) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.PHONE_NUMBER_GET_RESULT.appendObject(stringBuffer, gCFConst);
        GCFContainer.PHONE_NUMBER_STRING_LIST.appendObject(stringBuffer, string);
        this.sendResult(stringBuffer.toString());
    }

    private void sdsPhoneStateResult(GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.PHONE_STATE_RESULT.appendObject(stringBuffer, gCFConst);
        this.sendResult(stringBuffer.toString());
    }

    private void sdsRedialNumberResult(GCFConst gCFConst, boolean bl) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.PHONE_REDIAL_NUMBER_RESULT.appendObject(stringBuffer, gCFConst);
        if (bl) {
            stringBuffer.append("@@@KeepEntertainmentOff@@@");
        }
        this.sendResult(stringBuffer.toString());
    }

    private void sdsVideoSetResult(GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.SYSTEM_VIDEO_SET_RESULT.appendObject(stringBuffer, gCFConst);
        this.sendResult(stringBuffer.toString());
    }

    GCFConst getGCFErrorResult(int n) {
        switch (n) {
            case 2: {
                return GCFContainer.PHONE_RESULT_NO_NET;
            }
            case 1: {
                return GCFContainer.PHONE_RESULT_NO_PHONE;
            }
        }
        this.sds.log(10000, 198241, (long)n);
        return null;
    }

    GCFConst getGCFLockResult(int n) {
        switch (n) {
            case 1: {
                return GCFContainer.PHONE_RESULT_NO_PIN;
            }
            case 4: {
                return GCFContainer.PHONE_RESULT_NO_PUK;
            }
            case 51: 
            case 53: {
                return GCFContainer.PHONE_RESULT_NO_SIM;
            }
        }
        this.sds.log(10000, 198242, (long)n);
        return null;
    }

    public void clearNumberSequence() {
        this.sequenceHandler.clearNumberSequence();
    }

    public void clearPINSequence() {
        this.sequenceHandler.clearPINSequence();
    }

    public void matchTextWithPINSequence(String string) {
        this.sequenceHandler.matchTextWithSequence(string, 1);
    }

    public void matchTextWithNumberSequence(String string) {
        this.sequenceHandler.matchTextWithSequence(string, 0);
    }

    public void resetVideoContext() {
        this.sds.log(10000000, 198243);
        this.sdsService.removeVideoContext(36);
    }

    public void setSDSService(SDSService sDSService) {
        if (sDSService != null) {
            this.sdsService = sDSService;
        }
    }

    public void unsetSDSService() {
        this.sdsService = null;
    }

    public void adbChanged() {
        this.sds.log(10000000, 198244);
        try {
            this.sdsService.sendSDSEvent(GCFContainer.ADB_CHANGED.id);
        }
        catch (NullPointerException nullPointerException) {
            this.sds.log(10000, 198245);
        }
    }

    public void silentAbort() {
        this.sds.log(10000000, 198246);
        try {
            this.sdsService.abortSDSSession(true);
        }
        catch (NullPointerException nullPointerException) {
            this.sds.log(10000, 198247);
        }
    }

    public void pauseSDS() {
        this.sds.log(10000000, 198248);
        try {
            this.sdsService.sendSDSEvent(GCFContainer.PAUSE.id, GCFContainer.SYSTEM_VIDEO_PHONE.id);
        }
        catch (NullPointerException nullPointerException) {
            this.sds.log(10000, 198249);
        }
    }

    public void resumeSDS(boolean bl) {
        this.sds.log(10000000, "resumeSDS: triggeredByUser=%1", bl);
        try {
            this.sdsService.sendSDSResumeEvent(GCFContainer.SYSTEM_VIDEO_PHONE.id, bl);
        }
        catch (NullPointerException nullPointerException) {
            this.sds.log(10000, 198251);
        }
    }
}

