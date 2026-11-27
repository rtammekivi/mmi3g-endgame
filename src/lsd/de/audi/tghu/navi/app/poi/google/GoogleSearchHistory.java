/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.poi.google;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.modelaccess.SpellerModelApp;
import de.audi.atip.interapp.StorageNaviKeys;
import de.audi.atip.storage.StorageManager;
import de.audi.tghu.navi.app.Navigation;

public class GoogleSearchHistory {
    public static final int MAX_HISTORY_LENGTH = 20;
    private ListModelApp historyList;
    private SpellerModelApp searchSpeller;

    public GoogleSearchHistory(ListModelApp listModelApp, SpellerModelApp spellerModelApp) {
        this.historyList = listModelApp;
        this.searchSpeller = spellerModelApp;
        this.loadState();
        this.refreshHistoryAccess();
    }

    public void handleSearchText(String string) {
        Navigation.getLogChannel().log(10000000, 263663, (Object)string);
        int n = this.historyList.getLength();
        this.historyList.beginTransaction();
        for (int i = 0; i < n; ++i) {
            TextListCell textListCell = (TextListCell)this.historyList.getCell(i, 0);
            if (textListCell.getText().equalsIgnoreCase(string)) {
                this.historyList.removeRow(i);
                --n;
                break;
            }
        }
        if (n >= 20) {
            this.historyList.removeRow(n - 1);
        }
        this.historyList.insertRow(0, new TextListCell(string));
        this.historyList.endTransaction();
        this.refreshHistoryAccess();
        this.saveState();
    }

    private void refreshHistoryAccess() {
        int n = this.historyList.getLength();
        int n2 = this.searchSpeller.getMinLength();
        if (n == 0) {
            if (n2 != 1) {
                this.searchSpeller.setMinLength(1);
            }
        } else if (n2 != 0) {
            this.searchSpeller.setMinLength(0);
        }
    }

    public void resetHistory() {
        Navigation.getLogChannel().log(10000000, 263664);
        this.historyList.clear();
        this.refreshHistoryAccess();
        this.saveState();
    }

    private void loadState() {
        try {
            StorageManager storageManager = Framework.getStorageManager();
            String[] stringArray = storageManager.getStringArray(StorageNaviKeys.PATH_M_GSH);
            this.historyList.beginTransaction();
            this.historyList.clear();
            for (int i = 0; i < stringArray.length; ++i) {
                TextListCell textListCell = new TextListCell(stringArray[i]);
                this.historyList.addRow(textListCell);
            }
            this.historyList.endTransaction();
        }
        catch (Exception exception) {
            Navigation.getLogChannel().log(10000000, 263665, (Throwable)exception);
            this.historyList.clear();
        }
    }

    private void saveState() {
        try {
            StorageManager storageManager = Framework.getStorageManager();
            int n = this.historyList.getLength();
            String[] stringArray = new String[n];
            for (int i = 0; i < n; ++i) {
                TextListCell textListCell = (TextListCell)this.historyList.getCell(i, 0);
                stringArray[i] = textListCell.getText();
            }
            storageManager.setStringArray(StorageNaviKeys.PATH_M_GSH, stringArray);
        }
        catch (Exception exception) {
            Navigation.getLogChannel().log(10000000, 263666, (Throwable)exception);
        }
    }
}

