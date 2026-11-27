/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app.adb;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.MatchSpellerListener;
import de.audi.atip.hmi.model.SpellerListenerAsia;
import de.audi.atip.hmi.modelaccess.SpellerModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.addressbook.app.common.ADBPhoneUtils;
import de.audi.tghu.addressbook.app.common.ADBUtils;
import de.audi.tghu.addressbook.app.common.AddressBookListRow;
import de.audi.tghu.phone.app.CallListListener;
import de.audi.tghu.phone.app.CallRelatedListener;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.PhoneModelBank;
import de.audi.tghu.phone.app.adb.AddressBookHandler;
import de.audi.tghu.phone.app.common.PhoneServiceImpl;
import de.audi.tghu.phone.app.common.PhoneUtils;
import org.dsi.ifc.addressbook.ADBDataSet;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.addressbook.ADBPhoneData;

class AddressBookHandlerModelListener
implements ButtonListener,
MatchSpellerListener,
ChoiceListener,
ListListener,
SpellerListenerAsia {
    private AddressBookHandler adbHandler;
    private PhoneModelBank modelBank = ModelAccess.getModels();
    private LogChannel log;
    private String numberToBeStored = "";

    public AddressBookHandlerModelListener(LogChannel logChannel, AddressBookHandler addressBookHandler) {
        this.log = logChannel;
        this.adbHandler = addressBookHandler;
        this.modelBank.showAddressbookButton.setButtonListener(this);
        this.modelBank.storeIntoAddressbookButton.setButtonListener(this);
        this.modelBank.telMemAdrListSearchEntryButton.setButtonListener(this);
        this.modelBank.telMemAdrListDialOptionsButton.setButtonListener(this);
        this.modelBank.telMemAdrSearchMatchspeller.setMaxLength(64);
        this.modelBank.telMemAdrSearchMatchspeller.setSpellerListener(this);
        this.modelBank.telMemAdrNumTelNumberList.setMaxColumns(2);
        this.modelBank.telMemAdrNumTelNumberList.setListListener(this);
        this.modelBank.adrDialButton.setButtonListener(this);
        this.modelBank.adrEditNumberButton.setButtonListener(this);
        this.modelBank.adrDeleteNumberButton.setButtonListener(this);
        this.modelBank.adrAddNumberButton.setButtonListener(this);
        this.modelBank.adrDeleteNumberConfirmationButton.setButtonListener(this);
        this.modelBank.adrNumberTextfield.setButtonListener(this);
        this.modelBank.adrNumberTypeChoice.setChoiceListener(this);
        this.modelBank.adrCategoryChoice.setChoiceListener(this);
        this.modelBank.adrStdNumberChoice.setChoiceListener(this);
        this.modelBank.adrSaveNumberButton.setButtonListener(this);
        this.modelBank.adrNumberEditSpeller.setMaxLength(40);
        this.modelBank.adrNumberEditSpeller.setSpellerListener(this);
        this.modelBank.telMemAdrImportSelectionList.setMaxColumns(2);
        this.modelBank.telMemAdrImportSelectionList.setListListener(this);
        this.modelBank.telMemAdrImportSelectionList.addRow(new ListCell[]{new IntegerListCell(0), new IntegerListCell(1)});
        this.modelBank.telMemAdrImportSelectionList.addRow(new ListCell[]{new IntegerListCell(1), new IntegerListCell(1)});
        this.modelBank.telMemAdrImportSelectionList.addRow(new ListCell[]{new IntegerListCell(2), new IntegerListCell(1)});
        if (SysConst.getSysConst(28) == 1) {
            this.modelBank.telMemAdrImportSelectionList.addRow(new ListCell[]{new IntegerListCell(3), new IntegerListCell(1)});
        }
        this.modelBank.adrImportList.setListListener(this);
        this.modelBank.telMemSaveAdrListNewEntryButton.setButtonListener(this);
        this.modelBank.telMemSaveAdrFormNameTextfield.setButtonListener(this);
        this.modelBank.telMemSaveAdrFormFirstNameTextfield.setButtonListener(this);
        this.modelBank.telMemSaveAdrFormTypeChoice.setChoiceListener(this);
        this.modelBank.telMemSaveAdrFormCategoryChoice.setChoiceListener(this);
        this.modelBank.telMemSaveAdrFormDefaultNumberChoice.setChoiceListener(this);
        this.modelBank.telMemSaveAdrFormSaveEntryButton.setButtonListener(this);
        this.modelBank.adrEditAbookButton.setButtonListener(this);
        this.modelBank.telMemSaveAdrEditSpeller.setSpellerListener(this);
        this.modelBank.telMemAdrSaveEditSpellerModelAsia.setSpellerListener(this);
        this.modelBank.callOptionsStoreButton.setButtonListener(this);
    }

    public void keyPressed(int n) {
        switch (n) {
            case 30230: {
                this.adbHandler.setMode(1);
                this.adbHandler.triggerStartView(1);
                this.modelBank.showAddressbookButton.fireEvent(0);
                break;
            }
            case 30292: {
                this.adbHandler.setMode(2);
                this.numberToBeStored = this.modelBank.numberSpellerContentLabel.getText();
                this.adbHandler.triggerStartView(0);
                this.modelBank.storeIntoAddressbookButton.fireEvent(0);
                break;
            }
            case 30317: {
                this.adbHandler.triggerStartSpeller(this.adbHandler.getMode() == 2 ? 0 : 1);
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 30315: {
                if (!CallRelatedListener.getInstance().checkDialOptions()) {
                    this.modelBank.telMemAdrListDialOptionsButton.fireEvent(0);
                    break;
                } else {
                    long l = this.adbHandler.getLastEntryFocused();
                    if (l == 0L) {
                        this.log.log(10000, 198075);
                    } else {
                        this.adbHandler.dialOnGetEntryResult();
                        this.adbHandler.triggerGetAddressEntry(l);
                    }
                }
                break;
            }
            case 30021:
                String string = this.adbHandler.getCurrentEntry().phoneData[this.adbHandler.getCurrentPhoneNumberIndex()].number;
                if (!ADBUtils.isEmpty(string)) {
                    ModelAccess.setNumberOrDTMFSpeller(string);
                    PhoneUtils.sendDTMFIfActiveCall(string);
                }
                this.modelBank.getModel(n).fireEvent(0);
                break;
            case 30023: {
                this.adbHandler.getModelUpdater().updateNumEditModels(this.adbHandler.getCurrentEntry().phoneData[this.adbHandler.getCurrentPhoneNumberIndex()], this.adbHandler.getCurrentEntry().preferedNumber == this.adbHandler.getCurrentPhoneNumberIndex());
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 30019: {
                this.modelBank.adrNumberLabel.setText(this.adbHandler.getCurrentEntry().phoneData[this.adbHandler.getCurrentPhoneNumberIndex()].number);
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 30016: {
                this.adbHandler.setCurrentPhoneNumberIndex(this.adbHandler.getFirstFreeNumberIndex());
                this.adbHandler.getModelUpdater().updateNumEditModels(this.adbHandler.getCurrentEntry().phoneData[this.adbHandler.getCurrentPhoneNumberIndex()], this.adbHandler.getCurrentEntry().preferedNumber == this.adbHandler.getCurrentPhoneNumberIndex());
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 30020:
                ADBPhoneData aDBPhoneData = this.adbHandler.getCurrentEntry().phoneData[this.adbHandler.getCurrentPhoneNumberIndex()];
                aDBPhoneData.number = "";
                aDBPhoneData.type = 0L;
                if (this.adbHandler.getCurrentEntry().preferedNumber == this.adbHandler.getCurrentPhoneNumberIndex()) {
                    this.adbHandler.getCurrentEntry().preferedNumber = -1;
                }
                this.adbHandler.triggerCreateOrUpdateEntry(this.adbHandler.getCurrentEntry(), false);
                this.modelBank.getModel(n).fireEvent(0);
                break;
            case 30030: {
                this.modelBank.adrNumberEditSpeller.setText(this.adbHandler.getCurrentEntry().phoneData[this.adbHandler.getCurrentPhoneNumberIndex()].number);
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 30033:
                ADBEntry aDBEntry = this.adbHandler.getCurrentEntry();
                ADBPhoneData aDBPhoneData2 = aDBEntry.phoneData[this.adbHandler.getCurrentPhoneNumberIndex()];
                aDBPhoneData2.number = this.modelBank.adrNumberTextfield.getText1();
                aDBPhoneData2.type = ADBUtils.setPhoneTypeFromModelType(0L, this.modelBank.adrNumberTypeChoice.getValue(), this.log);
                aDBPhoneData2.type = ADBUtils.setPhoneTypeFromModelCategory(aDBPhoneData2.type, this.modelBank.adrCategoryChoice.getValue(), this.log);
                if (this.modelBank.adrStdNumberChoice.getValue() == 1) {
                    aDBEntry.preferedNumber = this.adbHandler.getCurrentPhoneNumberIndex();
                    this.adbHandler.setCurrentPhoneNumberIndex(0);
                } else {
                    aDBEntry.preferedNumber = -1;
                }
                if (this.adbHandler.getCurrentEntry().entryType != 0L) {
                    this.adbHandler.getCurrentEntry().entryID = 0L;
                }
                this.adbHandler.triggerCreateOrUpdateEntry(this.adbHandler.getCurrentEntry(), false);
                this.modelBank.getModel(n).fireEvent(0);
                break;
            case 30335: {
                this.adbHandler.createEntry();
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 30331: {
                this.modelBank.telMemSaveAdrEditSubtitleChoice.setValue(0);
                this.getEditNameSpellerModel().setMaxLength(40);
                this.getEditNameSpellerModel().setText(this.adbHandler.getCurrentEntry().getPersonalData().getLastName());
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 30330: {
                this.modelBank.telMemSaveAdrEditSubtitleChoice.setValue(1);
                this.getEditNameSpellerModel().setMaxLength(40);
                this.getEditNameSpellerModel().setText(this.adbHandler.getCurrentEntry().getPersonalData().getFirstName());
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 30333: {
                if (this.adbHandler.getCurrentEntry().entryType != 0L) {
                    this.adbHandler.getCurrentEntry().entryID = 0L;
                }
                this.adbHandler.getCurrentEntry().phoneData[this.adbHandler.getCurrentPhoneNumberIndex()].number = this.numberToBeStored;
                this.adbHandler.triggerCreateOrUpdateEntry(this.adbHandler.getCurrentEntry(), true);
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 30022: {
                if (this.adbHandler.getCurrentEntry().entryType != 0L) {
                    this.adbHandler.getCurrentEntry().entryID = 0L;
                }
                this.adbHandler.getCurrentEntry().phoneData[this.adbHandler.getCurrentPhoneNumberIndex()].number = this.numberToBeStored;
                this.adbHandler.setEditInAddressBookAfterInsertOrUpdate();
                this.adbHandler.triggerCreateOrUpdateEntry(this.adbHandler.getCurrentEntry(), true);
                break;
            }
            case 30093: {
                this.adbHandler.setMode(2);
                this.numberToBeStored = ADBPhoneUtils.getNumber(CallListListener.getInstance().getCallStackListModel(), CallRelatedListener.getInstance().getCallStackIndex());
                this.adbHandler.triggerStartView(0);
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            default: {
                this.log.log(100000, 198076, (long)n);
            }
        }
    }

    public void keyReleased(int n) {
        this.log.log(10000000, 198077, (long)n);
    }

    public void keyTyped(int n) {
        switch (n) {
            case 30321:
                long l = ((LongListCell)this.modelBank.telMemAdrSearchPreviewList.getCell(0, 2)).getValue();
                this.modelBank.getModel(n).setStatus(0);
                if (this.modelBank.telMemAdrSearchMatchspeller.getMatchCount() == 1) {
                    this.adbHandler.matchspellerWaitForDSIResponses(1);
                    this.adbHandler.triggerGetAddressEntry(l);
                }
                AddressBookListRow addressBookListRow = new AddressBookListRow(new ADBDataSet(l, 0, 0L, "", 0, 0, 0, 0));
                this.adbHandler.getADBListHandler().itemFocused(0, addressBookListRow, 0, 0);
                this.adbHandler.matchspellerWaitForDSIResponses(1);
                this.adbHandler.triggerViewWindow(l, 3);
                this.modelBank.getModel(n).fireEvent(0);
                break;
            case 30031:
                String string = this.modelBank.adrNumberEditSpeller.getText();
                if ("".equals(string)) {
                    this.modelBank.adrImportSpellerModeChoice.setValue(1);
                } else {
                    this.modelBank.adrImportSpellerModeChoice.setValue(0);
                    this.modelBank.adrNumberTextfield.setText1(this.modelBank.adrNumberEditSpeller.getText());
                }
                this.modelBank.getModel(n).fireEvent(0);
                break;
            case 30326: 
            case 30366: {
                switch (this.modelBank.telMemSaveAdrEditSubtitleChoice.getValue()) {
                    case 0: {
                        this.adbHandler.getCurrentEntry().getPersonalData().lastName = this.getEditNameSpellerModel().getText();
                        this.modelBank.telMemSaveAdrFormNameTextfield.setText1(this.getEditNameSpellerModel().getText());
                        this.modelBank.telMemSaveAdrFormNameEmptyChoice.setValue(ADBUtils.isEmpty(this.getEditNameSpellerModel().getText()) ? 1 : 0);
                        break;
                    }
                    case 1: {
                        this.adbHandler.getCurrentEntry().getPersonalData().firstName = this.getEditNameSpellerModel().getText();
                        this.modelBank.telMemSaveAdrFormFirstNameTextfield.setText1(this.getEditNameSpellerModel().getText());
                    }
                }
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 30016: 
            case 30019: 
            case 30020: 
            case 30021: 
            case 30022: 
            case 30023: 
            case 30030: 
            case 30033: 
            case 30230: 
            case 30292: 
            case 30317: 
            case 30330: 
            case 30331: 
            case 30333: 
            case 30335: {
                break;
            }
            default: {
                this.log.log(100000, 198078, (long)n);
            }
        }
    }

    public void textChanged(int n, String string, char c) {
        switch (n) {
            case 30321: {
                if ("".equals(string)) {
                    this.adbHandler.triggerStartSpeller(1);
                    break;
                }
                if (c == '\b') {
                    this.adbHandler.triggerSpellerRemoveChar();
                    break;
                }
                this.adbHandler.triggerSpellerAddChars(new String(new char[]{c}));
                break;
            }
            default: {
                this.log.log(10000000, 198079, (long)n);
            }
        }
    }

    public void itemSelected(int n, int n2, int n3) {
        switch (n) {
            case 30032: {
                this.modelBank.adrNumberTypeChoice.setValue(n2);
                break;
            }
            case 30018: {
                this.modelBank.adrCategoryChoice.setValue(n2);
                break;
            }
            case 30034: {
                this.modelBank.adrStdNumberChoice.setValue(n2);
                break;
            }
            case 30312: {
                if (((IntegerListCell)this.modelBank.telMemAdrImportSelectionList.getCell(n2, 1)).getValue() == 1) {
                    switch (n2) {
                        case 0: {
                            ADBPhoneUtils.fillCallStackList(this.modelBank.adrImportList, PhoneServiceImpl.getInstance().getCallListEntries(0), true);
                            this.modelBank.adrImportSubtitleChoice.setValue(0);
                            break;
                        }
                        case 1: {
                            ADBPhoneUtils.fillCallStackList(this.modelBank.adrImportList, PhoneServiceImpl.getInstance().getCallListEntries(2), true);
                            this.modelBank.adrImportSubtitleChoice.setValue(1);
                            break;
                        }
                        case 2: {
                            ADBPhoneUtils.fillCallStackList(this.modelBank.adrImportList, PhoneServiceImpl.getInstance().getCallListEntries(1), true);
                            this.modelBank.adrImportSubtitleChoice.setValue(2);
                            break;
                        }
                        case 3: {
                            ADBPhoneUtils.fillCallStackList(this.modelBank.adrImportList, PhoneServiceImpl.getInstance().getCallListEntries(-1), true);
                            this.modelBank.adrImportSubtitleChoice.setValue(3);
                            break;
                        }
                        default: {
                            this.log.log(10000, 198080, (long)n2, (long)n);
                        }
                    }
                    this.modelBank.getModel(n).fireEvent(0);
                }
                break;
            }
            case 30024: {
                this.modelBank.adrNumberTextfield.setText1(ADBPhoneUtils.getNumber(this.modelBank.adrImportList, n2));
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 30334: {
                this.adbHandler.getCurrentEntry().getPhoneData()[this.adbHandler.getCurrentPhoneNumberIndex()].type = ADBUtils.setPhoneTypeFromModelType(this.adbHandler.getCurrentEntry().getPhoneData()[this.adbHandler.getCurrentPhoneNumberIndex()].type, n2, this.log);
                this.modelBank.telMemSaveAdrFormTypeChoice.setValue(n2);
                break;
            }
            case 30328: {
                this.adbHandler.getCurrentEntry().getPhoneData()[this.adbHandler.getCurrentPhoneNumberIndex()].type = ADBUtils.setPhoneTypeFromModelCategory(this.adbHandler.getCurrentEntry().getPhoneData()[this.adbHandler.getCurrentPhoneNumberIndex()].type, n2, this.log);
                this.modelBank.telMemSaveAdrFormCategoryChoice.setValue(n2);
                break;
            }
            case 30329: {
                if (n2 == 1) {
                    this.adbHandler.getCurrentEntry().preferedNumber = this.adbHandler.getCurrentPhoneNumberIndex();
                } else {
                    this.adbHandler.getCurrentEntry().preferedNumber = -1;
                }
                this.modelBank.telMemSaveAdrFormDefaultNumberChoice.setValue(n2);
                break;
            }
            case 30320: {
                this.adbHandler.setCurrentPhoneNumberIndex(n2);
                if (this.adbHandler.getMode() == 1) {
                    String string = this.adbHandler.getCurrentEntry().phoneData[n2].number;
                    ModelAccess.setNumberOrDTMFSpeller(string);
                    PhoneUtils.sendDTMFIfActiveCall(string);
                } else if (this.adbHandler.getMode() == 3) {
                    ModelAccess.getModels().mailboxNumberSpeller.setText(this.adbHandler.getCurrentEntry().phoneData[n2].number);
                } else if (this.adbHandler.getMode() == 4) {
                    ModelAccess.getModels().smsNumberSpeller.setText(this.adbHandler.getCurrentEntry().phoneData[n2].number);
                } else if (this.adbHandler.getMode() == 5) {
                    ModelAccess.getModels().smsServiceCenterSpeller.setText(this.adbHandler.getCurrentEntry().phoneData[n2].number);
                }
                this.modelBank.telMemAdrNumTelNumberList.fireEvent(0);
                break;
            }
            default: {
                this.log.log(10000000, 198081, (long)n);
            }
        }
    }

    public void itemReleased(int n, int n2, int n3) {
        this.log.log(10000000, 198082, (long)n, (long)n2);
    }

    public void itemFocused(int n, int n2, int n3) {
        switch (n) {
            case 30320: {
                if (!(n2 == -1)) {
                    String string = ADBUtils.getTelNumberFromTelNumberList(this.modelBank.telMemAdrNumTelNumberList, n2);
                    ModelAccess.setSelectedNumberModel(string);
                }
                break;
            }
            default: {
                this.log.log(100000, 198083, (long)n);
            }
        }
    }

    public void textChanged(int n, String string) {
        this.log.log(10000000, 198084, (Object)string, (long)n);
    }

    public void textChanged(int n, String string, String string2) {
    }

    public void textChanged(int n, String string, String string2, char c) {
    }

    public void commandPressed(int n, int n2) {
    }

    private SpellerModelApp getEditNameSpellerModel() {
        return SysConst.getSysConst(29) == 2 || SysConst.getSysConst(29) == 3 ? this.modelBank.telMemAdrSaveEditSpellerModelAsia : this.modelBank.telMemSaveAdrEditSpeller;
    }
}

