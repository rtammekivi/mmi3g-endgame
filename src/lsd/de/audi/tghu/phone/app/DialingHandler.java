/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app;

import de.audi.atip.hmi.modelaccess.SpellerModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sds.GCFList;
import de.audi.tghu.addressbook.app.common.ADBPhoneUtils;
import de.audi.tghu.phone.app.CallStateHandler;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.PhoneApplication;
import de.audi.tghu.phone.app.TelephoneListener;
import de.audi.tghu.phone.app.common.PhoneUtils;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.telephone.DSITelephone;

public class DialingHandler {
    static final String SOS_NUMBER = "112";
    static final String SOS_NUMBER_INTERNATIONAL = "911";
    private LogChannel app;
    private LogChannel phone;
    private DSITelephone telephone;
    private String number = null;
    private String appendedDTMFSequence = null;
    private boolean dtmfRequested = false;
    private String[] emergencyNumbers = new String[]{"112", "911"};
    private boolean callInitiated = false;

    DialingHandler(LogChannel logChannel, LogChannel logChannel2) {
        this.app = logChannel;
        this.phone = logChannel2;
    }

    private boolean isEmergencyNumber(final String s) {
        this.app.log(10000000, 197536, s);
        if (s == null) {
            return false;
        }
        if (this.emergencyNumbers == null) {
            this.app.log(100000, 197537);
            return false;
        }
        for (int length = this.emergencyNumbers.length, i = 0; i < length; ++i) {
            if (s.equals(this.emergencyNumbers[i])) {
                return true;
            }
        }
        return false;
    }

    public void dialSelectedNumber() {
        String string = ModelAccess.getModels().selectedNumberLabel.getText();
        if (string == null || string.equals("")) {
            this.app.log(10000, 197538);
            return;
        }
        this.setupNumberDialing(string);
        this.handleDialing();
    }

    private void initiateEmergencyCall(String string) {
        this.app.log(10000000, "initiateEmergencyCall: sosNumber=%1", (Object)string);
        try {
            this.telephone.dialNumber(string, 3);
        }
        catch (DSIFatalException dSIFatalException) {
            this.phone.log(10000, 197540, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.phone.log(10000, 197541, (Throwable)dSINonFatalException);
        }
        catch (NullPointerException nullPointerException) {
            this.phone.log(10000, 197542);
        }
    }

    void initiateEmergencyCall() {
        this.app.log(10000000, 197539);
        this.initiateEmergencyCall(SOS_NUMBER);
    }

    private void dialNumber(String string, boolean bl) {
        this.app.log(10000000, 197543, bl, (Object)string);
        if (this.callInitiated) {
            this.app.log(10000000, 197544);
            return;
        }
        int n = ModelAccess.getModels().callStateChoice.getValue();
        if (n != 0) {
            this.app.log(10000000, 197545, (long)n);
            PhoneApplication.getInstance().setHandsFreeMode(0);
        }
        SpellerModelApp spellerModelApp = ModelAccess.getModels().numberSpeller;
        spellerModelApp.setStatus(1);
        String string2 = ADBPhoneUtils.encode(string);
        if (this.isEmergencyNumber(string2)) {
            this.app.log(10000000, 197546);
            ModelAccess.setSOSNumberModel(string2);
            if (bl) {
                this.app.log(10000000, 197547);
                this.initiateEmergencyCall(string2);
            } else {
                this.app.log(10000000, 197548);
                ModelAccess.setSOSActiveModel(1);
            }
            return;
        }
        spellerModelApp.setStatus(0);
        this.setCallInitiated(true);
        TelephoneListener.getInstance().getCSHandler().setDialingForAutoRedial(true);
        try {
            this.telephone.dialNumber(string2, 0);
        }
        catch (DSIFatalException dSIFatalException) {
            this.phone.log(10000, 197549, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.phone.log(10000, 197550, (Throwable)dSINonFatalException);
        }
        catch (NullPointerException nullPointerException) {
            this.phone.log(10000, 197551);
        }
    }

    private void dialNumber(String string) {
        this.dialNumber(string, false);
    }

    private void sendDTMF(String string) {
        this.app.log(10000000, 197552, (Object)string);
        if (string == null || string.equals("")) {
            this.app.log(100000, 197553);
            ModelAccess.getModels().dtmfSpeller.setStatus(1);
            return;
        }
        try {
            this.telephone.sendDTMF(string);
        }
        catch (DSIFatalException dSIFatalException) {
            this.phone.log(10000, 197554, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.phone.log(10000, 197555, (Throwable)dSINonFatalException);
        }
        catch (NullPointerException nullPointerException) {
            this.phone.log(10000, 197556);
        }
    }

    private void handleDialing(boolean bl) {
        this.app.log(10000000, 197557, bl);
        if (this.dtmfRequested) {
            String string = DialingHandler.filterDTMFSequence(this.number);
            this.app.log(10000000, 197558, (Object)string);
            this.sendDTMF(string);
            this.number = null;
            this.dtmfRequested = false;
            return;
        }
        if (DialingHandler.checkForSuppService(this.number)) {
            this.app.log(10000000, 197559, (Object)this.number);
            this.dialNumber(this.number);
            this.number = null;
            return;
        }
        if (PhoneUtils.isInvalidNumber(this.number)) {
            this.app.log(100000, 197560, (Object)this.number);
            ModelAccess.handleInvalidNumber(this.number);
            return;
        }
        if (this.number != null) {
            this.app.log(10000000, 197561, (Object)this.number);
            this.dialNumber(this.number, bl);
            this.number = null;
            return;
        }
        this.app.log(100000, 197562);
    }

    public void handleDialing() {
        this.handleDialing(true);
    }

    static String filterDTMFSequence(final String s) {
        if (s == null) {
            return "";
        }
        final StringBuffer sb = new StringBuffer();
        for (int length = s.length(), i = 0; i < length; ++i) {
            final char char1 = s.charAt(i);
            if (isValidDMTFCharacter(char1)) {
                sb.append(char1);
            }
        }
        return sb.toString();
    }

    static boolean isValidDMTFCharacter(char c) {
        return c >= '0' && c <= '9' || c >= 'A' && c <= 'D' || c == '*' || c == '#';
    }

    private void setupDialing(String string, boolean bl) {
        this.dtmfRequested = bl;
        String string2 = PhoneUtils.remove(string, ' ');
        if (bl) {
            this.number = string2;
            this.app.log(10000000, 197563, (Object)this.number);
            return;
        }
        if (DialingHandler.checkForSuppService(string2)) {
            this.number = string2;
            this.app.log(10000000, 197564, (Object)this.number);
            return;
        }
        int n = DialingHandler.checkForAppendedDTMF(string2);
        if (n > -1) {
            String string3 = string2.substring(0, n);
            String string4 = string2.substring(n, n + 1);
            this.appendedDTMFSequence = string2.substring(n + 1);
            this.number = DialingHandler.convertVanityNumber(string3) + string4 + this.appendedDTMFSequence;
            this.app.log(10000000, 197565, (Object)this.number, (Object)string3, (Object)this.appendedDTMFSequence);
            return;
        }
        this.number = DialingHandler.convertVanityNumber(string2);
        this.appendedDTMFSequence = null;
        this.app.log(10000000, 197566, (Object)this.number, (Object)string2);
    }

    public void setupNumberDialing(String string) {
        this.setupDialing(string, false);
    }

    public void setupDTMFSending(String string) {
        this.setupDialing(string, true);
    }

    public void handleSelectedCombiNumber(String string) {
        this.app.log(10000000, 197567, (Object)string);
        CallStateHandler callStateHandler = TelephoneListener.getInstance().getCSHandler();
        if (callStateHandler.hasActiveCall()) {
            if (callStateHandler.hasOnHoldCall()) {
                this.app.log(10000000, 197568);
                this.setupDTMFSending(string);
                this.handleDialing();
            } else {
                this.app.log(10000000, "handleSelectedCombiNumber: NOT putting active call on hold, just dialing!");
                this.setupNumberDialing(string);
                this.handleDialing();
            }
        } else {
            this.app.log(10000000, 197570);
            this.setupNumberDialing(string);
            this.handleDialing(true);
        }
    }

    private static int checkForAppendedDTMF(String string) {
        if (string == null) {
            return -1;
        }
        int n = string.lastIndexOf("+");
        if (n > 0) {
            return n;
        }
        n = string.lastIndexOf("p");
        if (n > 0) {
            return n;
        }
        n = string.lastIndexOf("w");
        if (n > 0) {
            return n;
        }
        return -1;
    }

    private static boolean checkForSuppService(String string) {
        return string != null && (string.startsWith("*") || string.startsWith("#")) && string.endsWith("");
    }

    public boolean isSuppServiceRequested() {
        return DialingHandler.checkForSuppService(this.number);
    }

    public static String convertVanityNumber(String string) {
        int n;
        try {
            n = string.length();
        }
        catch (NullPointerException nullPointerException) {
            return null;
        }
        StringBuffer stringBuffer = new StringBuffer("");
        for (int i = 0; i < n; ++i) {
            stringBuffer.append(DialingHandler.convertVanityChar(string.charAt(i)));
        }
        return stringBuffer.toString();
    }

    static char convertVanityChar(char c) {
        switch (c) {
            case 'A': 
            case 'B': 
            case 'C': {
                return '2';
            }
            case 'D': 
            case 'E': 
            case 'F': {
                return '3';
            }
            case 'G': 
            case 'H': 
            case 'I': {
                return '4';
            }
            case 'J': 
            case 'K': 
            case 'L': {
                return '5';
            }
            case 'M': 
            case 'N': 
            case 'O': {
                return '6';
            }
            case 'P': 
            case 'Q': 
            case 'R': 
            case 'S': {
                return '7';
            }
            case 'T': 
            case 'U': 
            case 'V': {
                return '8';
            }
            case 'W': 
            case 'X': 
            case 'Y': 
            case 'Z': {
                return '9';
            }
            case 35: 
            case 36: 
            case 37: 
            case 38: 
            case 39: 
            case 40: 
            case 41: 
            case 42: 
            case 43: 
            case 44: 
            case 45: 
            case 46: 
            case 47: 
            case 48: 
            case 49: 
            case 50: 
            case 51: 
            case 52: 
            case 53: 
            case 54: 
            case 55: 
            case 56: 
            case 57: 
            case 58: 
            case 59: 
            case 60: 
            case 61: 
            case 62: 
            case 63: 
            case 64: 
        }
        return c;
    }

    void setTelephone(DSITelephone dSITelephone) {
        if (dSITelephone != null) {
            this.telephone = dSITelephone;
        }
    }

    void unsetTelephone() {
        this.telephone = null;
    }

    void setEmergencyNumbers(String[] stringArray) {
        this.app.log(100000, 197571, (Object)GCFList.strArrayToGCFListStr(stringArray));
        this.emergencyNumbers = stringArray;
    }

    boolean isCallInitiated() {
        return this.callInitiated;
    }

    void setCallInitiated(boolean bl) {
        this.app.log(10000000, 197572, (Object)(bl ? "started" : "stopped"));
        this.callInitiated = bl;
    }

    String getAppendedDTMFSequence() {
        return this.appendedDTMFSequence;
    }
}

