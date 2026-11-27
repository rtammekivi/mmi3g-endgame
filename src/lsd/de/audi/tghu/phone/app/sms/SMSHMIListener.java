/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app.sms;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.SpellerListener;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.modelaccess.SpellerModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.phone.app.DialingHandler;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.PhoneModelBank;
import de.audi.tghu.phone.app.adb.AddressBookHandler;
import de.audi.tghu.phone.app.common.PhoneUtils;
import de.audi.tghu.phone.app.sms.SMSHandler;
import de.audi.tghu.phone.app.sms.SMSListener;
import de.audi.tghu.phone.app.sms.SMSTemplateRow;
import de.audi.tghu.phone.app.sms.SMSUtils;
import java.util.ArrayList;
import java.util.HashMap;
import org.dsi.ifc.sms.SMListEntry;

class SMSHMIListener
implements ButtonListener,
ListListener,
SpellerListener,
ChoiceListener {
    private LogChannel sms;
    private SMSHandler smsHandler;
    private long smsID;
    private HMIService hmiService;
    private int indexOfSelectedSMS = -1;
    private ListModelApp smsListModel = null;

    SMSHMIListener(LogChannel logChannel, SMSHandler sMSHandler, HMIService hMIService) {
        this.sms = logChannel;
        this.hmiService = hMIService;
        this.smsHandler = sMSHandler;
        this.registerListeners();
        this.sms.log(10000000, 198252);
        this.fillStaticTemplateList();
    }

    private void registerListeners() {
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        phoneModelBank.smsInputButton.setButtonListener(this);
        phoneModelBank.smsOutputButton.setButtonListener(this);
        phoneModelBank.smsDeleteSelectedButton.setButtonListener(this);
        phoneModelBank.smsDialSelectedButton.setButtonListener(this);
        phoneModelBank.smsTemplateSendButton.setButtonListener(this);
        phoneModelBank.smsOptionsAnswerButton.setButtonListener(this);
        phoneModelBank.smsTemplatesButton.setButtonListener(this);
        phoneModelBank.smsOptionsExtractNumbersButton.setButtonListener(this);
        phoneModelBank.smsInboxList.setListListener(this);
        phoneModelBank.smsOutboxList.setListListener(this);
        phoneModelBank.smsNumberList.setListListener(this);
        phoneModelBank.smsTemplateList.setListListener(this);
        phoneModelBank.smsTemplateList.setMaxColumns(3);
        phoneModelBank.smsDeleteAllButton.setButtonListener(this);
        phoneModelBank.smsDeleteIncomingButton.setButtonListener(this);
        phoneModelBank.smsDeleteOutgoingButton.setButtonListener(this);
        phoneModelBank.smsNumberSpeller.setSpellerListener(this);
        phoneModelBank.smsNumberSpeller.setMaxLength(64);
        phoneModelBank.smsServiceCenterSpeller.setSpellerListener(this);
        ModelAccess.initSpellerModel(30267, 0, 40);
        phoneModelBank.smsValidityPeriodChoice.setChoiceListener(this);
        phoneModelBank.smsStatusReportChoice.setChoiceListener(this);
        phoneModelBank.smsStoreSentChoice.setChoiceListener(this);
        phoneModelBank.smsServiceCenterTextfield.setButtonListener(this);
        phoneModelBank.smsDeleteNaMessageButton.setButtonListener(this);
        ModelAccess.setSMSDeleteAllChoiceModelWaiting();
    }

    void fillStaticTemplateList() {
        ListModelApp listModelApp = ModelAccess.getModels().smsTemplateList;
        listModelApp.clear();
        String string = this.hmiService.getText(37012);
        listModelApp.addRow(new SMSTemplateRow(string, string, true).getCells());
        string = this.hmiService.getText(37014);
        listModelApp.addRow(new SMSTemplateRow(string, string, true).getCells());
        string = this.hmiService.getText(37015);
        listModelApp.addRow(new SMSTemplateRow(string, string, true).getCells());
        string = this.hmiService.getText(37016);
        listModelApp.addRow(new SMSTemplateRow(string, string, true).getCells());
        string = this.hmiService.getText(37017);
        listModelApp.addRow(new SMSTemplateRow(string, string, true).getCells());
        string = this.hmiService.getText(37018);
        listModelApp.addRow(new SMSTemplateRow(string, string, true).getCells());
        string = this.hmiService.getText(37019);
        listModelApp.addRow(new SMSTemplateRow(string, string, true).getCells());
        string = this.hmiService.getText(37020);
        listModelApp.addRow(new SMSTemplateRow(string, string, true).getCells());
        string = this.hmiService.getText(37021);
        listModelApp.addRow(new SMSTemplateRow(string, string, true).getCells());
        string = this.hmiService.getText(37013);
        listModelApp.addRow(new SMSTemplateRow(string, string, true).getCells());
    }

    long getCurrentSMSId() {
        return this.smsID;
    }

    public void keyPressed(int n) {
        this.sms.log(10000000, 198253, (long)n);
    }

    public void keyReleased(int n) {
        this.sms.log(10000000, 198254, (long)n);
    }

    public void keyTyped(int n) {
        this.sms.log(10000000, 198255, (long)n);
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        switch (n) {
            case 30250: {
                this.keyTypedSMSInputButton();
                break;
            }
            case 30260: {
                this.keyTypedSMSOutputButton();
                break;
            }
            case 30243: {
                phoneModelBank.smsDeleteStateChoice.setStatus(0);
                this.smsHandler.deleteSMS(this.smsID);
                phoneModelBank.smsDeleteSelectedButton.fireEvent(0);
                break;
            }
            case 30247: {
                this.sms.log(10000000, 198256, (Object)ModelAccess.getModels().selectedNumberLabel.getText());
                ModelAccess.setNumberOrDTMFSpeller(ModelAccess.getModels().selectedNumberLabel.getText());
                PhoneUtils.sendDTMFIfActiveCall(ModelAccess.getModels().selectedNumberLabel.getText());
                phoneModelBank.smsDialSelectedButton.fireEvent(0);
                break;
            }
            case 30281: {
                this.sms.log(10000000, 198257);
                phoneModelBank.smsNumberSpeller.clear();
                phoneModelBank.smsTemplatesButton.fireEvent(0);
                break;
            }
            case 30255: {
                this.sms.log(10000000, 198258);
                this.keyTypedSMSSpeller();
                break;
            }
            case 30240: {
                ModelAccess.setSMSDeleteAllChoiceModelWaiting();
                this.smsHandler.deleteAllSMS(4, 0);
                phoneModelBank.smsDeleteAllButton.fireEvent(0);
                break;
            }
            case 30241: {
                ModelAccess.setSMSDeleteInboxChoiceModelWaiting();
                this.smsHandler.deleteAllSMS(4, 1);
                this.smsHandler.setSMSDeleteStatus(2);
                phoneModelBank.smsDeleteIncomingButton.fireEvent(0);
                break;
            }
            case 30242: {
                ModelAccess.setSMSDeleteOutboxChoiceModelWaiting();
                this.smsHandler.deleteAllSMS(4, 4);
                this.smsHandler.setSMSDeleteStatus(3);
                phoneModelBank.smsDeleteOutgoingButton.fireEvent(0);
                break;
            }
            case 30256: {
                phoneModelBank.smsNumberSpeller.setText(ModelAccess.getModels().selectedNumberLabel.getText());
                phoneModelBank.smsOptionsAnswerButton.fireEvent(0);
                break;
            }
            case 30257: {
                SMSUtils.fillSMSNumberList(this.smsHandler.getCurrentSMData(), this.smsHandler.getCurrentSMText());
                phoneModelBank.smsOptionsExtractNumbersButton.fireEvent(0);
                break;
            }
            case 30360: {
                this.sms.log(10000000, 198259);
                ModelAccess.setSMSDeleteNaChoiceModelWaiting();
                this.smsHandler.deleteSMS(this.smsID);
                phoneModelBank.smsDeleteNaMessageButton.fireEvent(0);
                break;
            }
            case 30266: {
                String string = ModelAccess.getModels().smsServiceCenterTextfield.getText1();
                ModelAccess.setSMSServiceCenterSpellerModel(string);
                phoneModelBank.smsServiceCenterTextfield.fireEvent(0);
                break;
            }
            case 30280: {
                phoneModelBank.smsTemplateSendButton.fireEvent(0);
                phoneModelBank.smsNumberSpeller.clear();
                break;
            }
            case 30267: {
                this.keyTypedSMSServiceCenterSpeller();
                break;
            }
            default: {
                this.sms.log(10000, 198260, (long)n);
            }
        }
    }

    public void keyTypedSMSServiceCenterSpeller() {
        this.sms.log(10000000, 198261);
        SpellerModelApp spellerModelApp = ModelAccess.getModels().smsServiceCenterSpeller;
        String string = spellerModelApp.getText();
        ChoiceModelApp choiceModelApp = ModelAccess.getModels().smsServiceNumberEmptyChoice;
        if ("".equals(string)) {
            choiceModelApp.setValue(1);
            AddressBookHandler.getInstance().setMode(5);
            AddressBookHandler.getInstance().triggerStartView(1);
        } else {
            choiceModelApp.setValue(0);
            ModelAccess.setSMSServiceCenterTextModel(string);
            this.smsHandler.setSMSCenterNumber(string);
        }
        spellerModelApp.fireEvent(0);
    }

    private void keyTypedSMSSpeller() {
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        if (phoneModelBank.smsNumberSpeller.getText().equals("")) {
            this.sms.log(10000000, 198262);
            phoneModelBank.smsSendNumberEmptyChoice.setValue(0);
            AddressBookHandler.getInstance().setMode(4);
            AddressBookHandler.getInstance().triggerStartView(1);
            phoneModelBank.smsNumberSpeller.fireEvent(0);
        } else {
            this.sms.log(10000000, 198263);
            phoneModelBank.smsSendNumberEmptyChoice.setValue(1);
            String string = DialingHandler.convertVanityNumber(phoneModelBank.smsNumberSpeller.getText());
            ModelAccess.setSMSNameNumberModel(string);
            this.smsHandler.getSMSSender().sendSM(string, phoneModelBank.smsTemplateContentLabel.getText());
        }
    }

    private void keyTypedSMSInputButton() {
        this.sms.log(10000000, 198264);
        ModelAccess.setSMSSubtitleModel(0);
        ModelAccess.getModels().smsInputButton.fireEvent(0);
    }

    private void keyTypedSMSOutputButton() {
        this.sms.log(10000000, 198265);
        ModelAccess.setSMSSubtitleModel(1);
        ModelAccess.getModels().smsOutputButton.fireEvent(0);
    }

    public void itemSelected(int n, int n2, int n3) {
        this.sms.log(10000000, 198266, (long)n, (long)n2);
        switch (n) {
            case 30248: {
                this.itemSelectedSMSList(n2, true);
                break;
            }
            case 30258: {
                this.itemSelectedSMSList(n2, false);
                break;
            }
            case 30254: {
                this.itemSelectedSMSNumberList(n2);
                break;
            }
            case 30275: {
                this.itemSelectedInTemplateList(n2);
                break;
            }
            case 30284: {
                this.smsHandler.setSMSValidityPeriod(SMSUtils.getValidityPeriod(n2));
                ModelAccess.setSMSValidityPeriodModel(n2);
                break;
            }
            case 30270: {
                this.smsHandler.setSMSStatusReport(SMSUtils.getStatusReportFlag(n2));
                ModelAccess.setSMSStatusReportModel(n2);
                break;
            }
            case 30273: {
                this.smsHandler.setSMSStoreSent(SMSUtils.getStoreSentFlag(n2));
                ModelAccess.setSMSStoreSentModel(n2);
                break;
            }
            default: {
                this.sms.log(10000, 198267, (long)n);
            }
        }
    }

    private void itemSelectedSMSList(int n, boolean bl) {
        this.sms.log(10000000, 198268, bl, (long)n);
        this.indexOfSelectedSMS = n;
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        this.smsListModel = phoneModelBank.smsOutboxList;
        if (bl) {
            this.smsListModel = phoneModelBank.smsInboxList;
        }
        ModelAccess.setSMSTitleModel(SMSUtils.getName(this.smsListModel, n));
        ModelAccess.setSelectedNumberModel(SMSUtils.getNumber(this.smsListModel, n));
        this.smsID = SMSUtils.getIdentifier(this.smsListModel, n);
        int n2 = SMSUtils.getType(this.smsListModel, n);
        if (!SMSUtils.isReadable(n2)) {
            this.sms.log(10000000, 198269);
            this.smsHandler.setSMSStatusRead(this.smsID);
            ModelAccess.setSMSReadableModel(0);
            this.smsListModel.fireEvent(0);
            return;
        }
        ModelAccess.setSMSReadableModel(1);
        String string = SMSUtils.getCombinedReference(this.smsListModel, n);
        ArrayList arrayList = new ArrayList();
        ArrayList arrayList2 = new ArrayList();
        SMSListener sMSListener = SMSListener.getInstance();
        HashMap hashMap = sMSListener.getRefMapOutgoing();
        if (bl) {
            hashMap = sMSListener.getRefMapIncoming();
        }
        if (hashMap.containsKey(string)) {
            arrayList.addAll((ArrayList)hashMap.get(string));
            arrayList2.addAll((ArrayList)hashMap.get(string));
            this.smsID = ((SMListEntry)arrayList.remove(0)).getIdentifier();
            arrayList2.remove(0);
            this.sms.log(10000000, 198270, (long)n, this.smsID);
        }
        sMSListener.setIDsToRead(arrayList);
        sMSListener.setIDsToDelete(arrayList2);
        this.sms.log(10000000, 198271, (Object)arrayList);
        this.sms.log(10000000, 198272, (Object)arrayList2);
        if (SMSUtils.isReport(n2)) {
            this.sms.log(10000000, 198273);
            ModelAccess.setSMSReportModel(1);
            this.smsHandler.readStatusReport(this.smsID);
        } else {
            this.sms.log(10000000, 198274);
            ModelAccess.setSMSReportModel(0);
            this.smsHandler.readSMSDetails(this.smsID);
        }
    }

    private void itemSelectedInTemplateList(int n) {
        this.sms.log(10000000, 198275);
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        SMSTemplateRow sMSTemplateRow = new SMSTemplateRow();
        phoneModelBank.smsTemplateList.getRow(n, sMSTemplateRow.getCells());
        phoneModelBank.smsTemplateNameLabel.setText(sMSTemplateRow.getTemplate());
        phoneModelBank.smsTemplateContentLabel.setText(sMSTemplateRow.getTemplate());
        if (sMSTemplateRow.isStatic()) {
            this.sms.log(10000000, 198276);
            phoneModelBank.smsTemplateIsStaticChoice.setValue(1);
        }
        phoneModelBank.smsTemplateList.fireEvent(0);
    }

    private void itemSelectedSMSNumberList(int n) {
        this.sms.log(10000000, 198277, (long)n);
        ListModelApp listModelApp = ModelAccess.getModels().smsNumberList;
        ModelAccess.setSMSTitleModel(SMSUtils.getName(listModelApp, n));
        String string = SMSUtils.getNumber(listModelApp, n);
        this.sms.log(10000000, 198278, (Object)string);
        ModelAccess.setNumberOrDTMFSpeller(string);
        PhoneUtils.sendDTMFIfActiveCall(string);
        listModelApp.fireEvent(0);
    }

    public void itemReleased(int n, int n2, int n3) {
        this.sms.log(10000000, 198279, (long)n, (long)n2);
    }

    public void itemFocused(int n, int n2, int n3) {
        this.sms.log(10000000, 198280, (long)n, (long)n2);
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        switch (n) {
            case 30248: {
                ModelAccess.setSelectedNumberModel(SMSUtils.getNumber(phoneModelBank.smsInboxList, n2));
                break;
            }
            case 30258: {
                ModelAccess.setSelectedNumberModel(SMSUtils.getNumber(phoneModelBank.smsOutboxList, n2));
                break;
            }
            case 30254: {
                ModelAccess.setSelectedNumberModel(SMSUtils.getNumber(phoneModelBank.smsNumberList, n2));
                break;
            }
            case 30275: {
                this.sms.log(10000000, 198281, (long)n2);
                break;
            }
            default: {
                this.sms.log(10000, 198282, (long)n);
            }
        }
    }

    public void textChanged(int n, String string) {
        this.sms.log(10000000, 198283, (Object)string, (long)n);
    }

    public void commandPressed(int n, int n2) {
    }
}

