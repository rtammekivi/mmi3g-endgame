/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app.sms;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.PhoneModelBank;
import de.audi.tghu.phone.app.sms.SMSHandler;
import de.audi.tghu.phone.app.sms.SMSUtils;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.sms.DSISMS;

public class SMSSender {
    private LogChannel logCh;
    private SMSHandler smApp;

    SMSSender(SMSHandler sMSHandler, LogChannel logChannel) {
        this.logCh = logChannel;
        this.smApp = sMSHandler;
    }

    void sendSM(String string, String string2) {
        this.logCh.log(10000000, 198284, (Object)string2, (Object)string);
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        phoneModelBank.smsSendStateChoice.setValue(0);
        phoneModelBank.smsSendStateChoice.setStatus(0);
        phoneModelBank.smsNumberSpeller.fireEvent(0);
        this.sendTextSM(string, string2);
    }

    private void sendTextSM(String string, String string2) {
        this.logCh.log(10000000, 198285, (Object)string2, (Object)string);
        String string3 = SMSUtils.normalizeNumber(string);
        this.logCh.log(10000000, 198286, (Object)string3);
        DSISMS dSISMS = this.smApp.getDSISMS();
        if (dSISMS == null) {
            this.logCh.log(10000, 198287);
            return;
        }
        try {
            dSISMS.sendTextSM(string3, string2, 0);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logCh.log(10000, 198288, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logCh.log(10000, 198288, (Throwable)dSINonFatalException);
        }
    }

    void setStoreSentSM(boolean bl) {
        this.logCh.log(10000000, 198289, bl);
        DSISMS dSISMS = this.smApp.getDSISMS();
        if (dSISMS == null) {
            this.logCh.log(10000, 198290);
            return;
        }
        try {
            if (bl) {
                dSISMS.setStoreSMOnSend(1);
            } else {
                dSISMS.setStoreSMOnSend(0);
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.logCh.log(10000, 198291, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logCh.log(10000, 198291, (Throwable)dSINonFatalException);
        }
    }

    public void sent(int n) {
        this.logCh.log(10000000, 198292, (long)n);
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        switch (n) {
            case 0: {
                this.logCh.log(10000000, 198293);
                phoneModelBank.smsSendStateChoice.setStatus(1);
                phoneModelBank.smsSendStateChoice.setValue(1);
                break;
            }
            case 6: {
                this.logCh.log(10000000, 198294);
                phoneModelBank.smsSendStateChoice.setStatus(2);
                phoneModelBank.smsSendStateChoice.setValue(0);
                break;
            }
            default: {
                this.logCh.log(10000000, 198295);
                phoneModelBank.smsSendStateChoice.setStatus(1);
                phoneModelBank.smsSendStateChoice.setValue(-1);
            }
        }
    }
}

