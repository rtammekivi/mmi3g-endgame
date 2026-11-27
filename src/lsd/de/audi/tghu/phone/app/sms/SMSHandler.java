/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app.sms;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.StorageAccess;
import de.audi.tghu.phone.app.sms.SMSHMIListener;
import de.audi.tghu.phone.app.sms.SMSSender;
import de.audi.tghu.phone.app.sms.SMSUtils;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.sms.DSISMS;
import org.dsi.ifc.sms.SMData;

public class SMSHandler {
    private LogChannel sms;
    private DSISMS dsiSMS;
    private int smsDeleteStatus = -1;
    private StorageAccess storageAccess;
    private SMSSender sender;
    private SMSHMIListener hmiListener;
    private SMData smData;
    private String smText;

    public SMSHandler(LogChannel logChannel, StorageAccess storageAccess, HMIService hMIService) {
        this.sms = logChannel;
        this.storageAccess = storageAccess;
        this.hmiListener = new SMSHMIListener(logChannel, this, hMIService);
        this.sender = new SMSSender(this, this.sms);
        this.sms.log(10000000, 198403);
    }

    StorageAccess getStorageAccess() {
        return this.storageAccess;
    }

    SMSSender getSMSSender() {
        return this.sender;
    }

    SMSHMIListener getHMIListener() {
        return this.hmiListener;
    }

    public void restoreFactorySettings() {
        this.sms.log(10000000, 198404);
        this.setSMSStatusReport(0);
        this.setSMSValidityPeriod(SMSUtils.getValidityPeriod(4));
        this.setSMSStoreSent(0);
    }

    public void languageChanged() {
        this.sms.log(10000000, 198405);
        this.hmiListener.fillStaticTemplateList();
    }

    void deleteAllSMS(int n, int n2) {
        this.sms.log(10000000, 198406, (long)n, (long)n2);
        try {
            this.dsiSMS.deleteAllSM(n, n2);
        }
        catch (DSIFatalException dSIFatalException) {
            this.sms.log(10000, 198407, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.sms.log(10000, 198408, (Throwable)dSINonFatalException);
        }
        catch (NullPointerException nullPointerException) {
            this.sms.log(10000, 198409);
        }
    }

    void deleteSMS(long l) {
        this.sms.log(10000000, 198410, l);
        try {
            this.dsiSMS.deleteSM(l);
        }
        catch (DSIFatalException dSIFatalException) {
            this.sms.log(10000, 198411, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.sms.log(10000, 198412, (Throwable)dSINonFatalException);
        }
        catch (NullPointerException nullPointerException) {
            this.sms.log(10000, 198413);
        }
    }

    void readSMSDetails(long l) {
        this.sms.log(10000000, 198414, l);
        try {
            this.dsiSMS.readSMDetails(l);
        }
        catch (DSIFatalException dSIFatalException) {
            this.sms.log(10000, 198415, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.sms.log(10000, 198416, (Throwable)dSINonFatalException);
        }
        catch (NullPointerException nullPointerException) {
            this.sms.log(10000, 198417);
        }
    }

    void readStatusReport(long l) {
        this.sms.log(10000000, 198418, l);
        try {
            this.dsiSMS.readStatusReportDetails(l);
        }
        catch (DSIFatalException dSIFatalException) {
            this.sms.log(10000, 198419, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.sms.log(10000, 198420, (Throwable)dSINonFatalException);
        }
        catch (NullPointerException nullPointerException) {
            this.sms.log(10000, 198421);
        }
    }

    void setSMSStatusRead(long l) {
        this.sms.log(10000000, 198422, l);
        try {
            this.dsiSMS.setSMStatusRead(l);
        }
        catch (DSIFatalException dSIFatalException) {
            this.sms.log(10000, 198423, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.sms.log(10000, 198424, (Throwable)dSINonFatalException);
        }
        catch (NullPointerException nullPointerException) {
            this.sms.log(10000, 198425);
        }
    }

    void setSMSValidityPeriod(short s) {
        this.sms.log(10000000, 198426, (long)s);
        try {
            this.dsiSMS.setValidityPeriod(s);
        }
        catch (DSIFatalException dSIFatalException) {
            this.sms.log(10000, 198427, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.sms.log(10000, 198428, (Throwable)dSINonFatalException);
        }
        catch (NullPointerException nullPointerException) {
            this.sms.log(10000, 198429);
        }
    }

    void setSMSStatusReport(int n) {
        this.sms.log(10000000, 198430, (long)n);
        try {
            this.dsiSMS.setDeliveryReport(n);
        }
        catch (DSIFatalException dSIFatalException) {
            this.sms.log(10000, 198431, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.sms.log(10000, 198432, (Throwable)dSINonFatalException);
        }
        catch (NullPointerException nullPointerException) {
            this.sms.log(10000, 198433);
        }
    }

    void setSMSStoreSent(int n) {
        this.sms.log(10000000, 198434, (long)n);
        try {
            this.dsiSMS.setStoreSMOnSend(n);
        }
        catch (DSIFatalException dSIFatalException) {
            this.sms.log(10000, 198435, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.sms.log(10000, 198436, (Throwable)dSINonFatalException);
        }
        catch (NullPointerException nullPointerException) {
            this.sms.log(10000, 198437);
        }
    }

    void setSMSCenterNumber(String string) {
        this.sms.log(10000000, 198438, (Object)string);
        ModelAccess.getModels().smsCenterNumberSpeller.setStatus(0);
        try {
            this.dsiSMS.setCenterNumber(string);
        }
        catch (DSIFatalException dSIFatalException) {
            this.sms.log(10000, 198439, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.sms.log(10000, 198440, (Throwable)dSINonFatalException);
        }
        catch (NullPointerException nullPointerException) {
            this.sms.log(10000, 198441);
        }
    }

    public void setDSISMS(DSISMS dSISMS) {
        if (dSISMS != null) {
            this.dsiSMS = dSISMS;
        }
    }

    DSISMS getDSISMS() {
        return this.dsiSMS;
    }

    public void unsetSMS() {
        this.dsiSMS = null;
    }

    int getSMSDeleteStatus() {
        return this.smsDeleteStatus;
    }

    void setSMSDeleteStatus(int n) {
        this.smsDeleteStatus = n;
    }

    public void setCurrentSMData(SMData sMData) {
        this.smData = sMData;
    }

    public void setCurrentSMText(String string) {
        this.smText = string;
    }

    public String getCurrentSMText() {
        return this.smText;
    }

    public SMData getCurrentSMData() {
        return this.smData;
    }
}

