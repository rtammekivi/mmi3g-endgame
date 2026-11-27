/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.poi.google;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.SpellerListener;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.NavigationBrowser;
import de.audi.tghu.navi.app.PhoneGateway;
import de.audi.tghu.navi.app.adb.AddressBookHandler;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.poi.POIContextManager;
import de.audi.tghu.navi.app.poi.PhoneUtil;
import de.audi.tghu.navi.app.poi.google.GoogleSearchHistory;
import de.audi.tghu.navi.app.poi.google.GoogleSearchService;
import de.audi.tghu.navi.app.slidinglist.poi.GoogleListRow;
import org.dsi.ifc.navigation.Location;

public class GoogleSearchListener
implements ButtonListener,
SpellerListener,
ListListener {
    private static final int GOTO_SEARCH = 0;
    private static final int GOTO_HISTORY = 1;
    private static GoogleSearchListener googleSearchListener;
    private NaviModelBank modelBank = Navigation.getModelBank();
    private LogChannel logChannel = Framework.getLogChannel("App.Navi.Google");
    private GoogleSearchService googleSearchService = new GoogleSearchService();
    private GoogleSearchHistory searchHistory;
    private static GoogleListRow tmpGoogleListRow;
    private static ListCell[] tmpSelectionRow;

    private GoogleSearchListener() {
        tmpGoogleListRow = new GoogleListRow();
        tmpSelectionRow = new ListCell[GoogleListRow.getMaxColumns()];
        this.setListeners();
        this.searchHistory = new GoogleSearchHistory(this.modelBank.navPOIGoogleHistoryList, this.modelBank.navPOIGoogleSearchSpeller);
        this.logChannel.log(1000000, 263667);
    }

    public static GoogleSearchListener getInstance() {
        if (googleSearchListener == null) {
            googleSearchListener = new GoogleSearchListener();
        }
        return googleSearchListener;
    }

    public GoogleSearchService getGoogleSearchService() {
        return this.googleSearchService;
    }

    private final void setListeners() {
        this.modelBank.navDestPOIAreaGoogleButton.setButtonListener(this);
        this.modelBank.navPOIGoogleSearchSpeller.setSpellerListener(this);
        this.modelBank.navPOIGoogleSearchSpeller.setMaxLength(128);
        this.modelBank.navPOIGoogleHistoryList.setListListener(this);
        this.modelBank.navPOIGoogleHistoryList.setMaxColumns(1);
        this.modelBank.navPOIGoogleResultsList.setListListener(this);
        this.modelBank.navPOIGoogleResultsList.setMaxColumns(GoogleListRow.getMaxColumns());
        this.modelBank.navPOIGoogleResultsPreviouspageButton.setButtonListener(this);
        this.modelBank.navPOIGoogleResultsNextpageButton.setButtonListener(this);
        this.modelBank.navPOIGoogleWaitAbortButton.setButtonListener(this);
        this.modelBank.navPOIGoogleDetailsDataList.setMaxColumns(1);
        this.modelBank.navPOIGoogleDetailsDataList.setMaxRows(5);
        this.modelBank.navPOIGoogleResultAsDestinationButton.setButtonListener(this);
        this.modelBank.navPOIGoogleDetailsCallButton.setButtonListener(this);
        this.modelBank.navPOIGoogleDetailsSaveInAdrButton.setButtonListener(this);
        this.modelBank.navPOIGoogleInformationButton.setButtonListener(this);
    }

    public void resetMemory() {
        this.searchHistory.resetHistory();
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
        this.logChannel.log(10000000, 263668, (long)n);
        switch (n) {
            case 40116:
                CommandList commandList = this.googleSearchService.prepareSearch();
                commandList.execute("GoogleSearchListener#keyTyped(POI_AREA_GOOGLE)");
                Navigation.fireModelEvent(n);
                break;
            case 40441:
                String string = this.modelBank.navPOIGoogleSearchSpeller.getText();
                if (string != null && string.length() > 0) {
                    this.searchHistory.handleSearchText(string);
                    this.modelBank.navPOIGoogleSpellerChoice.setValue(0);
                    this.googleSearchService.startSearch(string);
                    Navigation.fireModelEvent(n);
                    break;
                }
                if (this.modelBank.navPOIGoogleHistoryList.getLength() > 0) {
                    this.modelBank.navPOIGoogleSpellerChoice.setValue(1);
                    Navigation.fireModelEvent(n);
                    break;
                }
                Navigation.getLogChannel().log(100000, 263669);
                break;
            case 40442: {
                this.googleSearchService.abortSearch();
                Navigation.fireModelEvent(n);
                break;
            }
            case 40596: {
                this.googleSearchService.requestValueList(0);
                break;
            }
            case 40595: {
                this.googleSearchService.requestValueList(1);
                break;
            }
            case 40439:
                commandList = this.googleSearchService.setResolvedDestination();
                commandList.execute("GoogleSearchListener#keyTyped(GOOGLE_AS_DEST)");
                Navigation.fireModelEvent(n);
                break;
            case 40586:
                String string3 = this.modelBank.navPOIGoogleDetailsNameLabel.getText();
                String string2 = this.modelBank.navPOIGoogleDetailsTelnumberLabel.getText();
                if (string2 != null && string2.length() > 0 && PhoneGateway.getInstance().phoneReady()) {
                    string2 = PhoneUtil.makePhonenumberDialable(string2);
                    this.logChannel.log(1000000, 263670, (Object)string3, (Object)string2);
                    PhoneGateway.getInstance().dialNumber(string3, string2, false);
                    Navigation.fireModelEvent(n);
                    break;
                }
                this.logChannel.log(1000000, 263671, PhoneGateway.getInstance().phoneReady(), (Object)string2);
                break;
            case 40587:
                AddressBookHandler addressBookHandler = AddressBookHandler.getInstance();
                addressBookHandler.setSelectedPOILocation((Location)POIContextManager.getInstance().getCurrentContext().getSelectedPOILocation().clone());
                addressBookHandler.setAddressProvider(1);
                addressBookHandler.setMode(2);
                addressBookHandler.triggerStartView(0);
                Navigation.fireModelEvent(n);
                break;
            case 40612:
                String string4 = this.googleSearchService.getURLAddress();
                boolean bl = NavigationBrowser.getInstance().loadURL(string4);
                if (bl) {
                    Navigation.fireModelEvent(n);
                    break;
                }
                Navigation.getLogChannel().log(10000, 263672, (Object)string4);
                break;
            default: {
                this.logChannel.log(100000, 263673, (long)n);
            }
        }
    }

    public void commandPressed(int n, int n2) {
    }

    public void textChanged(int n, String string) {
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    public void itemSelected(int n, int n2, int n3) {
        this.logChannel.log(10000000, 263674, (long)n, (long)n2);
        if (n == 40440) {
            boolean bl = Navigation.getModelBank().navPOIGoogleResultsList.getRow(n2, tmpSelectionRow);
            if (bl) {
                tmpGoogleListRow.setCells(tmpSelectionRow);
                CommandList commandList = this.googleSearchService.resolveEntry(tmpGoogleListRow.getEntry());
                commandList.execute("GoogleSearchListener#NAV_P_O_I_GOOGLE_RESULTS_LIST");
                Navigation.fireModelEvent(n);
            } else {
                Navigation.getLogChannel().log(10000000, 263675, (long)n2);
            }
        } else if (n == 40590) {
            TextListCell textListCell = (TextListCell)this.modelBank.navPOIGoogleHistoryList.getCell(n2, 0);
            String string = textListCell.getText();
            this.searchHistory.handleSearchText(string);
            this.modelBank.navPOIGoogleSpellerChoice.setValue(0);
            this.googleSearchService.startSearch(string);
            Navigation.fireModelEvent(n);
        } else {
            Navigation.getLogChannel().log(10000000, 263676, (long)n);
        }
    }
}

