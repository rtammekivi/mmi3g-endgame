/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app.sms;

import de.audi.atip.log.LogChannel;
import de.audi.atip.sds.GCFList;
import de.audi.tghu.addressbook.app.common.ADBPhoneUtils;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.PhoneHMIApplication;
import de.audi.tghu.phone.app.PhoneModelBank;
import de.audi.tghu.phone.app.adb.AddressBookHandler;
import de.audi.tghu.phone.app.sms.SMSHandler;
import de.audi.tghu.phone.app.sms.SMSUtils;
import java.util.ArrayList;
import java.util.HashMap;
import org.dsi.ifc.sms.DSISMSListener;
import org.dsi.ifc.sms.SMData;
import org.dsi.ifc.sms.SMDateTime;
import org.dsi.ifc.sms.SMListEntry;
import org.dsi.ifc.sms.SMSSettings;
import org.dsi.ifc.sms.SMStatusReportData;
import org.dsi.ifc.sms.SMStorage;

public class SMSListener
implements DSISMSListener {
    private static SMSListener instance = null;
    private int maxNumOfSMS = -1;
    private LogChannel sms;
    private SMSHandler smsHandler;
    private ArrayList incomingSMS;
    private ArrayList outgoingSMS;
    private HashMap refMapIncoming;
    private HashMap refMapOutgoing;
    private ArrayList idsToRead = new ArrayList();
    private ArrayList idsToDelete = new ArrayList();
    private StringBuffer smsText = new StringBuffer();
    private boolean updateSettingsCalled;

    public static SMSListener getInstance(LogChannel logChannel, SMSHandler sMSHandler) {
        if (instance == null) {
            instance = new SMSListener(logChannel, sMSHandler);
        }
        return instance;
    }

    public static SMSListener getInstance() {
        return instance;
    }

    private SMSListener(LogChannel logChannel, SMSHandler sMSHandler) {
        this.sms = logChannel;
        this.smsHandler = sMSHandler;
        ModelAccess.setSMSTemplateQuantityModel(new Integer(10).toString());
        this.sms.log(10000000, 198296);
    }

    public void stop() {
        instance = null;
    }

    public void updateSMIndication(int n, int n2) {
        this.sms.log(10000000, 198297, (long)n);
        if (n2 != 1) {
            this.sms.log(10000000, 198298, (long)n2);
            return;
        }
        this.setSMSStatusBarAfterIndicationUpdate(n);
    }

    public void updateSMCenterNumber(String string, int n) {
        this.sms.log(10000000, 198299, (Object)string);
        if (n != 1) {
            this.sms.log(10000000, 198300, (long)n);
            return;
        }
        String string2 = ADBPhoneUtils.encode(string);
        ModelAccess.setSMSServiceCenterTextModel(string2);
    }

    public void updateSMSSettings(final SMSSettings smsSettings, final int n) {
        this.sms.log(10000000, 198301, smsSettings);
        if (n != 1) {
            this.sms.log(10000000, 198302, n);
            return;
        }
        if (smsSettings == null) {
            this.sms.log(10000000, 198303);
            return;
        }
        if (!this.updateSettingsCalled) {
            this.sms.log(10000000, 198304);
            this.smsHandler.setSMSStatusReport(SMSUtils.getStatusReportFlag(this.smsHandler.getStorageAccess().loadStatusReportActive()));
            this.smsHandler.setSMSValidityPeriod((short)this.smsHandler.getStorageAccess().loadValidityPeriod());
            this.smsHandler.setSMSStoreSent(SMSUtils.getStoreSentFlag(this.smsHandler.getStorageAccess().loadStoreSentSMS()));
            this.updateSettingsCalled = true;
        }
        else {
            this.sms.log(10000000, 198305);
            final int statusReportModelValue = SMSUtils.getStatusReportModelValue(smsSettings.getDeliveryReport());
            ModelAccess.setSMSStatusReportModel(statusReportModelValue);
            this.smsHandler.getStorageAccess().storeStatusReportActive(statusReportModelValue);
            final int storeSentModelValue = SMSUtils.getStoreSentModelValue(smsSettings.getStoreSMOnSend());
            ModelAccess.setSMSStoreSentModel(storeSentModelValue);
            this.smsHandler.getStorageAccess().storeStoreSentSMS(storeSentModelValue);
            final short validityModelValue = SMSUtils.getValidityModelValue(smsSettings.getValidity());
            ModelAccess.setSMSValidityPeriodModel(validityModelValue);
            this.smsHandler.getStorageAccess().storeValidityPeriod(smsSettings.getValidity());
        }
    }

    public void updateSMStorages(final SMStorage[] array, final int n) {
        this.sms.log(10000000, 198306, GCFList.arrayToString(array, true));
        if (n != 1) {
            this.sms.log(10000000, 198307, n);
            return;
        }
        if (array == null || array.length == 0) {
            this.sms.log(10000, 198308);
            ModelAccess.setSMSRemainingQuantityModel("0");
            ModelAccess.setSMSSIMQuantityModel("0");
            return;
        }
        for (int length = array.length, i = 0; i < length; ++i) {
            this.handleSMStorage(array[i]);
        }
    }

    private void handleSMStorage(SMStorage sMStorage) {
        if (sMStorage == null) {
            this.sms.log(10000, 198309);
            return;
        }
        int n = sMStorage.getLocation();
        int n2 = sMStorage.getNumStoredSM();
        int n3 = sMStorage.getMaxNumSM();
        this.sms.log(10000, 198310, (long)n, (long)n2, (long)n3);
        switch (n) {
            case 1: 
            case 2: {
                this.maxNumOfSMS = n3;
                ModelAccess.setSMSSIMQuantityModel(new Integer(n2).toString());
                ModelAccess.setSMSRemainingQuantityModel(new Integer(n3 - n2).toString());
                this.setSMSStatusBarAfterStorageUpdate(n2 >= n3);
                break;
            }
            case 4:
            default: {
                this.sms.log(100000, 198311, (long)n);
            }
        }
    }

    public void updateSMOverflowIndication(boolean bl, int n) {
        this.sms.log(10000000, 198312, bl);
        if (n != 1) {
            this.sms.log(10000000, 198313, (long)n);
            return;
        }
        this.setSMSStatusBarAfterStorageUpdate(bl);
    }

    public void updateSMList(SMListEntry[] sMListEntryArray, int n) {
        this.sms.log(10000000, 198314, (Object)GCFList.arrayToString(sMListEntryArray, true));
        if (n != 1) {
            this.sms.log(10000000, 198315, (long)n);
            return;
        }
        if (sMListEntryArray == null) {
            this.sms.log(10000000, 198316);
            return;
        }
        int n2 = sMListEntryArray.length;
        this.sms.log(10000000, 198317, (long)n2);
        for (int i = 0; i < n2; ++i) {
            this.sms.log(10000000, 198318, (Object)sMListEntryArray[i], (long)i);
        }
        this.incomingSMS = new ArrayList();
        this.outgoingSMS = new ArrayList();
        long l = -1L;
        for (int i = 0; i < n2; ++i) {
            SMListEntry sMListEntry = sMListEntryArray[i];
            if (SMSUtils.isOutgoing(sMListEntry)) {
                this.outgoingSMS.add(sMListEntry);
                continue;
            }
            if (SMSUtils.isNew(sMListEntry)) {
                l = sMListEntry.getIdentifier();
            }
            this.incomingSMS.add(sMListEntry);
        }
        this.setSMSStatusBarAfterListUpdate(l, sMListEntryArray.length);
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        this.refMapIncoming = SMSUtils.fillSMSList(this.incomingSMS, phoneModelBank.smsInboxList);
        this.sms.log(10000000, 198319, (Object)this.refMapIncoming);
        ModelAccess.setSMSInboxEmptyModel(this.incomingSMS.isEmpty() ? 1 : 0);
        this.refMapOutgoing = SMSUtils.fillSMSList(this.outgoingSMS, phoneModelBank.smsOutboxList);
        this.sms.log(10000000, 198320, (Object)this.refMapOutgoing);
        ModelAccess.setSMSOutboxEmptyModel(this.outgoingSMS.isEmpty() ? 1 : 0);
        AddressBookHandler.getInstance().updateCallListStatus();
    }

    private void setSMSStatusBarAfterIndicationUpdate(int n) {
        this.sms.log(10000000, 198321);
        switch (n) {
            case 1: 
            case 2: {
                this.sms.log(10000000, 198322);
                ModelAccess.setSMSReceivedValue(1);
                break;
            }
            case 0: {
                if (ModelAccess.getModels().smsMemoryFullChoice.getValue() == 2) {
                    this.sms.log(10000000, 198323);
                    ModelAccess.setSMSReceivedValue(2);
                    break;
                }
                this.sms.log(10000000, 198324);
                ModelAccess.setSMSReceivedValue(0);
                break;
            }
            default: {
                this.sms.log(10000000, 198325, (long)n);
            }
        }
    }

    private void setSMSStatusBarAfterStorageUpdate(boolean bl) {
        if (bl) {
            ModelAccess.setSMSMemoryFullModel(2);
            this.sms.log(10000000, 198326);
            if (ModelAccess.getSMSReceivedValue() == 1) {
                this.sms.log(10000000, 198327);
            } else {
                this.sms.log(10000000, 198328);
                ModelAccess.setSMSReceivedValue(2);
            }
        } else {
            ModelAccess.setSMSMemoryFullModel(0);
            this.sms.log(10000000, 198329);
            if (ModelAccess.getSMSReceivedValue() == 2) {
                this.sms.log(10000000, 198330);
                ModelAccess.setSMSReceivedValue(0);
            }
        }
    }

    private void setSMSStatusBarAfterListUpdate(long l, int n) {
        this.sms.log(10000000, 198331, l, (long)n);
        if (this.maxNumOfSMS != -1 && n >= this.maxNumOfSMS) {
            this.sms.log(10000000, 198332, (long)this.maxNumOfSMS, (long)n);
            ModelAccess.setSMSMemoryFullModel(2);
        } else {
            this.sms.log(10000000, 198333, (long)this.maxNumOfSMS, (long)n);
            ModelAccess.setSMSMemoryFullModel(0);
        }
        if (l == -1L) {
            if (ModelAccess.getModels().smsMemoryFullChoice.getValue() == 2) {
                this.sms.log(10000000, 198334, (long)this.maxNumOfSMS, (long)n);
                ModelAccess.setSMSReceivedValue(2);
            } else {
                this.sms.log(10000000, 198335);
                ModelAccess.setSMSReceivedValue(0);
            }
        } else {
            this.sms.log(10000000, 198336, l);
            ModelAccess.setSMSReceivedValue(1);
        }
    }

    public void readSMDetails(int n, SMData sMData) {
        this.sms.log(10000000, 198337, (Object)new Integer(n), (Object)sMData);
        this.handleResult(n);
        if (sMData == null) {
            this.sms.log(10000, 198338);
            return;
        }
        String string = sMData.getText();
        if (!this.idsToRead.isEmpty()) {
            this.sms.log(10000000, 198339, (Object)this.idsToRead);
            this.smsText.append(string);
            long l = ((SMListEntry)this.idsToRead.remove(0)).getIdentifier();
            this.smsHandler.readSMSDetails(l);
            this.smsHandler.setSMSStatusRead(l);
            return;
        }
        string = this.smsText.append(string).toString();
        this.sms.log(10000000, 198340, (Object)string);
        this.smsText.setLength(0);
        this.sms.log(10000000, 198341);
        SMSUtils.fillSMSNumberList(sMData, string);
        this.sms.log(10000000, 198342);
        SMDateTime sMDateTime = sMData.getDateTime();
        String string2 = SMSUtils.hasValidTimeStamp(sMDateTime) ? SMSUtils.getTimeStamp(sMDateTime) + "\n" : "";
        ModelAccess.setSMSDetailModel(string2 + string);
        this.sms.log(10000000, 198343);
        ModelAccess.getModels().smsInboxList.fireEvent(0);
        ModelAccess.getModels().smsOutboxList.fireEvent(0);
        this.sms.log(10000000, 198344);
        this.smsHandler.setSMSStatusRead(this.smsHandler.getHMIListener().getCurrentSMSId());
        this.smsHandler.setCurrentSMData(sMData);
        this.smsHandler.setCurrentSMText(string);
    }

    public void setSMStatusRead(int n) {
        this.sms.log(10000000, 198345, (long)n);
        this.handleResult(n);
    }

    public void sendTextSM(int n) {
        this.sms.log(10000000, 198346, (long)n);
        this.handleResult(n);
        this.smsHandler.getSMSSender().sent(n);
    }

    public void storeTextSM(int n) {
        this.sms.log(10000000, 198347, (long)n);
        this.handleResult(n);
    }

    public void deleteSM(int n) {
        this.sms.log(10000000, 198348, (long)n);
        this.handleResult(n);
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        if (!this.idsToDelete.isEmpty()) {
            this.sms.log(10000000, 198349, (Object)this.idsToDelete);
            this.smsHandler.deleteSMS(((SMListEntry)this.idsToDelete.remove(0)).getIdentifier());
            return;
        }
        if (n == 0) {
            phoneModelBank.smsDeleteStateChoice.setValue(0);
            phoneModelBank.smsDeleteStateChoice.setStatus(1);
            ModelAccess.setSMSDeleteNaChoiceModelAvailable();
            this.sms.log(10000000, 198350);
        } else {
            phoneModelBank.smsDeleteStateChoice.setValue(1);
            phoneModelBank.smsDeleteStateChoice.setStatus(1);
            ModelAccess.setSMSDeleteNaChoiceModelUnavailable();
            this.sms.log(10000000, 198351);
        }
        this.sms.log(10000000, 198352);
    }

    public void deleteAllSM(int n) {
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        this.sms.log(10000000, 198353, (long)n);
        this.handleResult(n);
        int n2 = this.smsHandler.getSMSDeleteStatus();
        if (n2 != -1) {
            this.smsHandler.deleteAllSMS(4, n2);
            this.smsHandler.setSMSDeleteStatus(-1);
            return;
        }
        if (n == 0) {
            this.sms.log(10000000, 198354);
            ModelAccess.setSMSDeleteAllChoiceModelAvailable();
            ModelAccess.setSMSDeleteInboxChoiceModelAvailable();
            ModelAccess.setSMSDeleteOutboxChoiceModelAvailable();
            phoneModelBank.smsDeleteStateChoice.setStatus(1);
        } else {
            ModelAccess.setSMSDeleteAllChoiceModelUnavailable();
            ModelAccess.setSMSDeleteInboxChoiceModelUnavailable();
            ModelAccess.setSMSDeleteOutboxChoiceModelUnavailable();
            this.sms.log(10000000, 198355);
        }
    }

    public void setValidityPeriod(int n) {
        this.sms.log(10000000, 198356, (long)n);
        this.handleResult(n);
    }

    public void setCenterNumber(int n) {
        this.sms.log(10000000, 198357, (long)n);
        this.handleResult(n);
        ModelAccess.initSpellerModel(30238, 0, 40);
    }

    public void setDeliveryReport(int n) {
        this.sms.log(10000000, 198358, (long)n);
        this.handleResult(n);
    }

    public void setStoreSMOnSend(int n) {
        this.sms.log(10000000, 198359, (long)n);
        this.handleResult(n);
    }

    public void asyncException(int n, String string, int n2) {
        this.sms.log(10000, 198360, (Object)string, (long)n, (long)n2);
    }

    private void handleResult(int n) {
        switch (n) {
            case 0: {
                this.sms.log(100000, 198361);
                return;
            }
            case 1: {
                this.sms.log(100000, 198362);
                break;
            }
            case 4: {
                this.sms.log(100000, 198363);
                return;
            }
            case 5: {
                this.sms.log(100000, 198364);
                break;
            }
            case 6: {
                this.sms.log(100000, 198365);
                break;
            }
            case 2: {
                this.sms.log(100000, 198366);
                return;
            }
            case 3: {
                this.sms.log(100000, 198367);
                break;
            }
            default: {
                this.sms.log(10000, 198368, (long)n);
            }
        }
    }

    ArrayList getIncomingSMS() {
        return this.incomingSMS;
    }

    ArrayList getOutgoingSMS() {
        return this.outgoingSMS;
    }

    HashMap getRefMapIncoming() {
        return this.refMapIncoming;
    }

    HashMap getRefMapOutgoing() {
        return this.refMapOutgoing;
    }

    ArrayList getIDsToRead() {
        return this.idsToRead;
    }

    void setIDsToRead(ArrayList arrayList) {
        this.idsToRead = arrayList;
    }

    ArrayList getIDsToDelete() {
        return this.idsToDelete;
    }

    void setIDsToDelete(ArrayList arrayList) {
        this.idsToDelete = arrayList;
    }

    public void readStatusReportDetails(int n, SMStatusReportData sMStatusReportData) {
        this.sms.log(10000000, 198369, (Object)new Integer(n), (Object)sMStatusReportData);
        this.handleResult(n);
        if (sMStatusReportData == null) {
            this.sms.log(10000, 198370);
            return;
        }
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        StringBuffer stringBuffer = new StringBuffer(70);
        String string2 = sMStatusReportData.getMatchedName();
        if (string2 != null && !string2.equals("")) {
            this.sms.log(10000, 198371);
            stringBuffer.append(string2);
        }
        String string;
        if ((string = sMStatusReportData.getDestinationNumber()) != null && !string.equals("")) {
            this.sms.log(10000, 198372);
            if (string2 != null && !string2.equals("")) {
                stringBuffer.append(", ");
            }
            stringBuffer.append(string);
        }
        phoneModelBank.smsNameNumberLabel.setText(stringBuffer.toString());
        SMDateTime sMDateTime = sMStatusReportData.getSendDateTime();
        String string3 = SMSUtils.hasValidTimeStamp(sMDateTime) ? SMSUtils.getTimeStamp(sMDateTime) : "";
        phoneModelBank.smsStatusReportSendingDateTimeLabel.setText(string3);
        sMDateTime = sMStatusReportData.getDeliverDateTime();
        string3 = SMSUtils.hasValidTimeStamp(sMDateTime) ? SMSUtils.getTimeStamp(sMDateTime) : "";
        phoneModelBank.smsStatusReportDateTimeLabelLabel.setText(string3);
        int n2 = sMStatusReportData.getDeliveryStatus();
        switch (n2) {
            case 0: {
                phoneModelBank.smsDetailLabel.setText(PhoneHMIApplication.getInstance().getText(37023));
                break;
            }
            case 1: 
            case 2: 
            case 3: 
            case 4: {
                phoneModelBank.smsDetailLabel.setText(PhoneHMIApplication.getInstance().getText(37010));
                break;
            }
            case 5: 
            case 6: 
            case 7: 
            case 8: {
                phoneModelBank.smsDetailLabel.setText(PhoneHMIApplication.getInstance().getText(37022));
                break;
            }
            default:
        }
        ModelAccess.getModels().smsInboxList.fireEvent(0);
        ModelAccess.getModels().smsOutboxList.fireEvent(0);
        this.sms.log(10000000, 198373);
        this.smsHandler.setSMSStatusRead(this.smsHandler.getHMIListener().getCurrentSMSId());
    }

    public void updateSMSConnected(boolean bl, int n) {
        if (n != 1) {
            this.sms.log(10000000, 198374, (long)n);
            return;
        }
        this.sms.log(10000000, 198375, bl);
        if (bl) {
            ModelAccess.setSMSReady(1);
        } else {
            ModelAccess.setSMSReady(0);
        }
    }
}

