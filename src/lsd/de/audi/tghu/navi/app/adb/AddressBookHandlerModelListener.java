/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.adb;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.MatchSpellerListener;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.addressbook.app.common.AddressBookListRow;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.adb.AddressBookHandler;
import de.audi.tghu.navi.app.util.FunctionCounter;
import org.dsi.ifc.addressbook.ADBDataSet;

public class AddressBookHandlerModelListener
implements ButtonListener,
MatchSpellerListener,
ChoiceListener,
ListListener {
    private AddressBookHandler adbHandler;
    private NaviModelBank modelBank = Navigation.getModelBank();
    private LogChannel log;

    public AddressBookHandlerModelListener(LogChannel logChannel, AddressBookHandler addressBookHandler) {
        this.log = logChannel;
        this.adbHandler = addressBookHandler;
        this.modelBank.navMemMainLoadAdrButton.setButtonListener(this);
        this.modelBank.navMemMainSaveAdrButton.setButtonListener(this);
        this.modelBank.navMemMainSaveCurrentPositionAdrButton.setButtonListener(this);
        this.modelBank.navMemAdrSearchEntryButton.setButtonListener(this);
        this.modelBank.navMemAdrSearchMatchspeller.setMaxLength(64);
        this.modelBank.navMemAdrSearchMatchspeller.setSpellerListener(this);
        this.modelBank.navDestTopBusinessButton.setButtonListener(this);
        this.modelBank.navDestTopPrivateButton.setButtonListener(this);
        this.modelBank.navMemAdrStoreNewEntryButton.setButtonListener(this);
        this.modelBank.navMemAdrFormEditSpeller.setSpellerListener(this);
        this.modelBank.navMemAdrFormNameTextfield.setButtonListener(this);
        this.modelBank.navMemAdrFormForenameTextfield.setButtonListener(this);
        this.modelBank.navMemAdrFormCategorieChoice.setChoiceListener(this);
        this.modelBank.navMemAdrFormVIDChoice.setChoiceListener(this);
        this.modelBank.navMemAdrFormSaveEntryButton.setButtonListener(this);
        this.modelBank.navMemAdrFormAdrEditButton.setButtonListener(this);
        this.modelBank.navDestMainFormTopxList.setListListener(this);
        this.modelBank.adrEditNavDestFormCurrentPositionButton.setButtonListener(this);
        this.modelBank.navMapSelFollowupAdrButton.setButtonListener(this);
        this.modelBank.navSDSTopXList.setListListener(this);
    }

    public void keyPressed(int n) {
        switch (n) {
            case 40339: {
                FunctionCounter.getInstance().incCounter(13);
                this.adbHandler.setMode(1);
                this.adbHandler.triggerStartView(2);
                this.modelBank.navMemMainLoadAdrButton.fireEvent(0);
                break;
            }
            case 40340: {
                FunctionCounter.getInstance().incCounter(14);
                this.adbHandler.setAddressProvider(0);
                this.adbHandler.setMode(2);
                this.adbHandler.triggerStartView(0);
                this.modelBank.navMemMainSaveAdrButton.fireEvent(0);
                break;
            }
            case 40341: {
                FunctionCounter.getInstance().incCounter(14);
                this.adbHandler.setAddressProvider(2);
                this.adbHandler.setMode(2);
                this.adbHandler.triggerResolveCurrentPos();
                this.adbHandler.triggerStartView(0);
                this.modelBank.navMemMainSaveAdrButton.fireEvent(0);
                break;
            }
            case 40330: {
                int n2 = this.adbHandler.getMode() == 1 ? 2 : 0;
                this.adbHandler.triggerStartSpeller(n2);
                this.modelBank.navMemAdrFormAdrEditButton.setStatus(0);
                this.modelBank.navMemAdrSearchEntryButton.fireEvent(0);
                break;
            }
            case 40230: {
                this.adbHandler.setLocation(this.adbHandler.getCurrentEntry().navigationData[0].naviLocation, this.adbHandler.getCurrentEntry().getGeneralDescription());
                this.modelBank.navDestTopBusinessButton.fireEvent(0);
                break;
            }
            case 40232: {
                this.adbHandler.setLocation(this.adbHandler.getCurrentEntry().navigationData[1].naviLocation, this.adbHandler.getCurrentEntry().getGeneralDescription());
                this.modelBank.navDestTopPrivateButton.fireEvent(0);
                break;
            }
            case 40332: {
                this.adbHandler.createEntry();
                this.modelBank.navMemAdrFormAdrEditButton.setStatus(0);
                this.modelBank.navMemAdrStoreNewEntryButton.fireEvent(0);
                break;
            }
            case 40323: {
                this.modelBank.navMemAdrFormEditSubtitleChoice.setValue(0);
                this.modelBank.navMemAdrFormEditSpeller.setMaxLength(40);
                this.modelBank.navMemAdrFormEditSpeller.setText(this.adbHandler.getCurrentEntry().personalData.lastName);
                this.modelBank.navMemAdrFormNameTextfield.fireEvent(0);
                break;
            }
            case 40322: {
                this.modelBank.navMemAdrFormEditSubtitleChoice.setValue(1);
                this.modelBank.navMemAdrFormEditSpeller.setMaxLength(40);
                this.modelBank.navMemAdrFormEditSpeller.setText(this.adbHandler.getCurrentEntry().personalData.firstName);
                this.modelBank.navMemAdrFormForenameTextfield.fireEvent(0);
                break;
            }
            case 40324: {
                if (this.adbHandler.getCurrentEntry().entryType != 0L) {
                    this.adbHandler.getCurrentEntry().entryID = 0L;
                }
                this.adbHandler.setEntryData();
                this.adbHandler.triggerCreateOrUpdateEntry(this.adbHandler.getCurrentEntry(), true);
                this.adbHandler.setAddressProvider(0);
                this.modelBank.navMemAdrFormSaveEntryButton.fireEvent(0);
                break;
            }
            case 40318: {
                this.adbHandler.setEditInAddressBookAfterInsertOrUpdate();
                if (this.adbHandler.getCurrentEntry().entryType != 0L) {
                    this.adbHandler.getCurrentEntry().entryID = 0L;
                }
                this.adbHandler.setEntryData();
                this.adbHandler.triggerCreateOrUpdateEntry(this.adbHandler.getCurrentEntry(), true);
                this.modelBank.navMemAdrFormAdrEditButton.setStatus(1);
                break;
            }
            case 40007: {
                this.adbHandler.triggerSetCurrentPos();
                break;
            }
            case 40297: {
                this.adbHandler.setAddressProvider(3);
                this.adbHandler.setMode(2);
                this.adbHandler.triggerStartView(0);
                this.modelBank.navMapSelFollowupAdrButton.fireEvent(0);
                break;
            }
            default: {
                this.log.log(10000, 262420, (long)n);
            }
        }
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
        switch (n) {
            case 40328:
                long l = ((LongListCell)this.modelBank.navMemAdrSearchPreviewList.getCell(0, 2)).getValue();
                this.modelBank.getModel(n).setStatus(0);
                if (this.modelBank.navMemAdrSearchMatchspeller.getMatchCount() == 1) {
                    this.adbHandler.matchspellerWaitForDSIResponses(1);
                    this.adbHandler.triggerGetAddressEntry(l);
                }
                AddressBookListRow addressBookListRow = new AddressBookListRow(new ADBDataSet(l, 0, 0L, "", 0, 0, 0, 0));
                this.adbHandler.getADBListHandler().itemFocused(0, addressBookListRow, 0, 0);
                this.adbHandler.matchspellerWaitForDSIResponses(1);
                this.adbHandler.triggerViewWindow(l, 3);
                this.modelBank.navMemAdrSearchMatchspeller.fireEvent(0);
                break;
            case 40320:
                String string = this.modelBank.navMemAdrFormEditSpeller.getText();
                switch (this.modelBank.navMemAdrFormEditSubtitleChoice.getValue()) {
                    case 0: {
                        this.modelBank.navMemAdrFormNameTextfield.setText1(string);
                        this.modelBank.navMemAdrFormValidEntryChoice.setValue(string.length() > 0 ? 1 : 0);
                        break;
                    }
                    case 1: {
                        this.modelBank.navMemAdrFormForenameTextfield.setText1(string);
                        break;
                    }
                    default: {
                        this.log.log(10000000, 262421);
                    }
                }
                this.modelBank.navMemAdrFormEditSpeller.fireEvent(0);
                break;
            case 40007: 

            case 40230: 

            case 40232: 

            case 40318: 

            case 40322: 

            case 40323: 

            case 40324: 

            case 40330: 

            case 40332: 

            case 40339: 

            case 40340: 

            case 40341:
                break;
            default:
                this.log.log(10000, 262422, (long)n);
        }
    }

    public void textChanged(int n, String string, char c) {
        switch (n) {
            case 40328: {
                if ("".equals(string)) {
                    this.adbHandler.triggerStartSpeller(2);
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
                this.log.log(10000, 262423, (long)n);
            }
        }
    }

    public void itemSelected(int n, int n2, int n3) {
        switch (n) {
            case 40319:
                this.modelBank.navMemAdrFormCategorieChoice.setValue(n2);
                break;
            case 40325:
                this.modelBank.navMemAdrFormVIDChoice.setValue(n2);
                break;
            case 40108:
                long l = ((LongListCell)this.modelBank.navDestMainFormTopxList.getCell(n2, 1)).getValue();
                this.adbHandler.setSelectedNavDest(-1);
                this.adbHandler.setMode(3);
                this.adbHandler.triggerGetAddressEntry(l);
                this.modelBank.navDestMainFormTopxList.fireEvent(0);
                break;
            case 40598:
                if (!Navigation.getInstance().getSdsHandler().triggerEntrySelected()) {
                    Navigation.getInstance().getSdsHandler().setLoadingDestination(true);
                    long l2 = ((LongListCell)this.modelBank.navSDSTopXList.getCell(n2, 1)).getValue();
                    this.adbHandler.setSelectedNavDest(((IntegerListCell)this.modelBank.navSDSTopXList.getCell(n2, 2)).getValue());
                    this.adbHandler.setMode(3);
                    this.adbHandler.triggerGetAddressEntry(l2);
                    this.modelBank.navSDSTopXList.fireEvent(0);
                    break;
                }
                this.log.log(10000000, 262424);
                break;
            default:
                this.log.log(10000, 262425, (long)n);
        }
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    public void textChanged(int n, String string) {
    }

    public void commandPressed(int n, int n2) {
    }
}

