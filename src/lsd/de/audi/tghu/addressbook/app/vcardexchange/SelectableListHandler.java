/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app.vcardexchange;

import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.ListRowComparator;
import de.audi.atip.hmi.modelaccess.SlidingListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.addressbook.app.AddressBookModelBank;
import de.audi.tghu.addressbook.app.common.ADBListDSIGateway;
import de.audi.tghu.addressbook.app.common.ADBListHandler;
import de.audi.tghu.addressbook.app.vcardexchange.SelectableListRow;
import java.util.ArrayList;
import java.util.List;

public abstract class SelectableListHandler
extends ADBListHandler {
    protected boolean listModePositive = true;
    {
        this.viewSize = 0;
    }
    protected List selectedEntries = new ArrayList();
    private AddressBookModelBank modelBank;
    private int viewSize;

    public SelectableListHandler(SlidingListModelApp slidingListModelApp, ADBListDSIGateway aDBListDSIGateway, LogChannel logChannel, AddressBookModelBank addressBookModelBank) {
        super((SlidingListModelApp)slidingListModelApp, (ADBListDSIGateway)aDBListDSIGateway, (LogChannel)logChannel);
        this.modelBank = addressBookModelBank;
    }

    public void toggleListMode() {
        this.listModePositive = !this.listModePositive;
        this.selectedEntries = new ArrayList();
        ListRow[] listRowArray = this.listModel.getRows((ListRowComparator)new ListRowComparator(){

            public boolean equals(ListRow listRow) {
                return true;
            }
        });
        for (int i = 0; i < listRowArray.length; ++i) {
            ((SelectableListRow)((Object)listRowArray[i])).setChecked(!this.listModePositive);
        }
        this.listModel.updateRows(listRowArray);
        this.updateSelectionEmptyModel();
    }

    public int getListMode() {
        return this.listModePositive ? 1 : 2;
    }

    public long[] getSelectedEntries() {
        long[] lArray = new long[this.selectedEntries.size()];
        for (int i = 0; i < lArray.length; ++i) {
            lArray[i] = ((Long)this.selectedEntries.get((int)i)).longValue();
        }
        return lArray;
    }

    public void clearSelection() {
        this.selectedEntries = new ArrayList();
        this.updateSelectionEmptyModel();
    }

    public void reset() {
        this.listModePositive = true;
        this.clearSelection();
    }

    private void updateSelectionEmptyModel() {
        if (this.listModePositive && this.selectedEntries.size() == 0) {
            this.modelBank.adrImportListImportButton.setStatus((int)0);
            this.modelBank.adrExportListExportEntriesButton.setStatus((int)0);
            this.modelBank.adrExportListExportNPackEntriesButton.setStatus((int)0);
        } else if (!this.listModePositive && this.selectedEntries.size() == this.viewSize) {
            this.modelBank.adrImportListImportButton.setStatus((int)0);
            this.modelBank.adrExportListExportEntriesButton.setStatus((int)0);
            this.modelBank.adrExportListExportNPackEntriesButton.setStatus((int)0);
        } else {
            this.modelBank.adrImportListImportButton.setStatus((int)1);
            this.modelBank.adrExportListExportEntriesButton.setStatus((int)1);
            this.modelBank.adrExportListExportNPackEntriesButton.setStatus((int)1);
        }
    }

    public void setViewSize(int n) {
        this.viewSize = n;
    }

    public void itemSelected(int n, ListRow listRow, int n2) {
        Long l = new Long((long)((SelectableListRow)((Object)listRow)).getAdbEntryUID());
        if (this.selectedEntries.contains((Object)l)) {
            this.selectedEntries.remove((Object)l);
        } else {
            this.selectedEntries.add((Object)l);
        }
        ((SelectableListRow)((Object)listRow)).toggleChecked();
        this.listModel.updateRows(new ListRow[]{listRow});
        this.updateSelectionEmptyModel();
    }
}

