/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app.vcardexchange;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.MatchSpellerListener;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.addressbook.app.AddressBookModelBank;
import de.audi.tghu.addressbook.app.vcardexchange.ExportListRow;
import de.audi.tghu.addressbook.app.vcardexchange.ImportListRow;
import de.audi.tghu.addressbook.app.vcardexchange.VCardExchanger;
import org.dsi.ifc.addressbook.ADBDataSet;

public class ViewListener
implements ButtonListener,
ChoiceListener,
MatchSpellerListener,
ListListener {
    private LogChannel log;
    private AddressBookModelBank modelBank;
    private VCardExchanger vCardExchanger;

    public ViewListener(VCardExchanger vCardExchanger) {
        this.vCardExchanger = vCardExchanger;
        this.log = vCardExchanger.getLog();
        this.modelBank = vCardExchanger.getModelBank();
        this.modelBank.adrMemMainExportEntriesButton.setButtonListener(this);
        this.modelBank.adrImportMainDeviceBluetoothButton.setButtonListener(this);
        this.modelBank.adrImportMainDeviceSDLeftButton.setButtonListener(this);
        this.modelBank.adrImportMainDeviceSDRightButton.setButtonListener(this);
        this.modelBank.adrImportMainDeviceUSBButton.setButtonListener(this);
        this.modelBank.adrImportListSearchButton.setButtonListener(this);
        this.modelBank.adrImportListImportButton.setButtonListener(this);
        this.modelBank.adrImportListAllEntriesChoice.setChoiceListener(this);
        this.modelBank.adrImportSpellerMatchspeller.setSpellerListener(this);
        this.modelBank.adrImportSpellerMatchspeller.setMaxLength(64);
        this.modelBank.adrImportSpellerPreviewList.setListListener(this);
        this.modelBank.adrExportListSearchEntryButton.setButtonListener(this);
        this.modelBank.adrExportListExportEntriesButton.setButtonListener(this);
        this.modelBank.adrExportListExportNPackEntriesButton.setButtonListener(this);
        this.modelBank.adrExportListAllEntriesChoice.setChoiceListener(this);
        this.modelBank.adrExportSpellerMatchspeller.setSpellerListener(this);
        this.modelBank.adrExportSpellerMatchspeller.setMaxLength(64);
        this.modelBank.adrExportSpellerPreviewList.setListListener(this);
        this.modelBank.adrExportDeviceBluetoothButton.setButtonListener(this);
        this.modelBank.adrExportDeviceSDLeftButton.setButtonListener(this);
        this.modelBank.adrExportDeviceSDRightButton.setButtonListener(this);
        this.modelBank.adrExportDeviceUSBButton.setButtonListener(this);
    }

    public void keyPressed(int n) {
        switch (n) {
            case 70134: {
                if (this.modelBank.adrExportFileWaitProgressLabel.getStatus() != 0) {
                    this.vCardExchanger.setImportMode(false);
                    this.vCardExchanger.getExportListHandler().reset();
                    this.modelBank.adrExportListAllEntriesChoice.setValue(0);
                    this.vCardExchanger.triggerStartView(0);
                }
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 70116: {
                this.vCardExchanger.setImportMode(true);
                this.vCardExchanger.setCurrentImportLocation(6);
                this.vCardExchanger.getImportListHandler().reset();
                this.modelBank.adrImportListAllEntriesChoice.setValue(0);
                this.vCardExchanger.triggerStartView(6);
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 70117: {
                this.vCardExchanger.setImportMode(true);
                this.vCardExchanger.setCurrentImportLocation(8);
                this.vCardExchanger.getImportListHandler().reset();
                this.modelBank.adrImportListAllEntriesChoice.setValue(0);
                this.vCardExchanger.triggerStartView(8);
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 70118: {
                this.vCardExchanger.setImportMode(true);
                this.vCardExchanger.setCurrentImportLocation(9);
                this.vCardExchanger.getImportListHandler().reset();
                this.modelBank.adrImportListAllEntriesChoice.setValue(0);
                this.vCardExchanger.triggerStartView(9);
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 70119: {
                this.vCardExchanger.setImportMode(true);
                this.vCardExchanger.setCurrentImportLocation(7);
                this.vCardExchanger.getImportListHandler().reset();
                this.modelBank.adrImportListAllEntriesChoice.setValue(0);
                this.vCardExchanger.triggerStartView(7);
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 70114: {
                this.vCardExchanger.triggerStartSpeller(this.vCardExchanger.getCurrentImportLocation());
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 70113: {
                this.vCardExchanger.triggerImportVCards();
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 70104: {
                this.vCardExchanger.triggerStartSpeller(0);
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 70102: {
                this.vCardExchanger.setExportFormat(0);
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 70103: {
                this.vCardExchanger.setExportFormat(1);
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 70092: {
                this.vCardExchanger.connectBTDevice();
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 70093: {
                this.vCardExchanger.triggerExportVCards(8, "");
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 70094: {
                this.vCardExchanger.triggerExportVCards(9, "");
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 70095: {
                this.vCardExchanger.triggerExportVCards(7, "");
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            default: {
                this.log.log(10000, 459046, (long)n);
            }
        }
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
        switch (n) {
            case 70125:
                long l = ((LongListCell)this.modelBank.adrImportSpellerPreviewList.getCell(0, 1)).getValue();
                ImportListRow importListRow = new ImportListRow(new ADBDataSet(l, 0, 0L, "", 0, 0, 0, 0), true);
                if (this.modelBank.adrImportSpellerMatchspeller.getMatchCount() == 1) {
                    this.vCardExchanger.getImportListHandler().itemSelected(70110, importListRow, 0);
                }
                this.vCardExchanger.getImportListHandler().itemFocused(0, importListRow, 0, 0);
                this.vCardExchanger.triggerViewWindow(l, 3);
                this.modelBank.getModel(n).fireEvent(0);
                break;
            case 70106:
                long l2 = ((LongListCell)this.modelBank.adrExportSpellerPreviewList.getCell(0, 2)).getValue();
                ExportListRow exportListRow = new ExportListRow(new ADBDataSet(l2, 0, 0L, "", 0, 0, 0, 0), true);
                if (this.modelBank.adrExportSpellerMatchspeller.getMatchCount() == 1) {
                    this.vCardExchanger.getExportListHandler().itemSelected(70100, exportListRow, 0);
                }
                this.vCardExchanger.getExportListHandler().itemFocused(0, exportListRow, 0, 0);
                this.vCardExchanger.triggerViewWindow(l2, 3);
                this.modelBank.getModel(n).fireEvent(0);
                break;
            case 70092: 
            case 70093: 
            case 70094: 
            case 70095: 
            case 70102: 
            case 70103: 
            case 70104: 
            case 70113: 
            case 70114: 
            case 70116: 
            case 70117: 
            case 70118: 
            case 70119: 
            case 70134: {
                break;
            }
            default: {
                this.log.log(10000, 459047, (long)n);
            }
        }
    }

    public void itemSelected(int n, int n2, int n3) {
        switch (n) {
            case 70107:
                long l = ((LongListCell)this.modelBank.adrExportSpellerPreviewList.getCell(n2, 2)).getValue();
                ExportListRow exportListRow = new ExportListRow(new ADBDataSet(l, 0, 0L, "", 0, 0, 0, 0), true);
                this.vCardExchanger.getExportListHandler().itemSelected(70100, exportListRow, 0);
                this.vCardExchanger.getExportListHandler().itemFocused(0, exportListRow, 0, 0);
                this.vCardExchanger.triggerViewWindow(l, 3);
                this.modelBank.adrExportSpellerMatchspeller.fireEvent(0);
                break;
            case 70126:
                long l2 = ((LongListCell)this.modelBank.adrImportSpellerPreviewList.getCell(n2, 1)).getValue();
                ImportListRow importListRow = new ImportListRow(new ADBDataSet(l2, 0, 0L, "", 0, 0, 0, 0), true);
                this.vCardExchanger.getImportListHandler().itemSelected(70110, importListRow, 0);
                this.vCardExchanger.getImportListHandler().itemFocused(0, importListRow, 0, 0);
                this.vCardExchanger.triggerViewWindow(l2, 3);
                this.modelBank.adrImportSpellerMatchspeller.fireEvent(0);
                break;
            case 70111: {
                this.vCardExchanger.getImportListHandler().toggleListMode();
                this.modelBank.adrImportListAllEntriesChoice.setValue(n2);
                break;
            }
            case 70101: {
                this.vCardExchanger.getExportListHandler().toggleListMode();
                this.modelBank.adrExportListAllEntriesChoice.setValue(n2);
                break;
            }
            default: {
                this.log.log(10000, 459048, (long)n);
            }
        }
    }

    public void textChanged(int i, String str, char c) {
        switch (i) {
            case 70125:
                if ("".equals(str)) {
                    this.vCardExchanger.triggerStartSpeller(this.vCardExchanger.getCurrentImportLocation());
                } else if (c == '\b') {
                    this.vCardExchanger.triggerSpellerRemoveChar();
                } else {
                    this.vCardExchanger.triggerSpellerAddChars(new String(new char[]{c}));
                }
                break;
            case 70106:
                if ("".equals(str)) {
                    this.vCardExchanger.triggerStartSpeller(this.vCardExchanger.getCurrentImportLocation());
                } else if (c == '\b') {
                    this.vCardExchanger.triggerSpellerRemoveChar();
                } else {
                    this.vCardExchanger.triggerSpellerAddChars(new String(new char[]{c}));
                }
                break;
            default:
                this.log.log(10000, 459049, i);
                break;
        }
    }

    public void textChanged(int n, String string) {
    }

    public void commandPressed(int n, int n2) {
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    public void itemReleased(int n, int n2, int n3) {
    }
}

