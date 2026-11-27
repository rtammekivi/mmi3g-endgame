/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.poi.google;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.GetDetailsForLDCommand;
import de.audi.tghu.navi.app.command.LIGetLocationDescriptionTransformCommand;
import de.audi.tghu.navi.app.li.AddressInputManager;
import de.audi.tghu.navi.app.li.aih.AddressInputHandler;
import de.audi.tghu.navi.app.li.sc.SpellerContext;
import de.audi.tghu.navi.app.li.sc.SpellerContextManager;
import de.audi.tghu.navi.app.poi.POIContext;
import de.audi.tghu.navi.app.poi.POIContextManager;
import de.audi.tghu.navi.app.poi.POIWorkflowManager;
import de.audi.tghu.navi.app.slidinglist.poi.GoogleListRow;
import de.audi.tghu.navi.app.util.LocationFormatter;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.google.DSIGoogle;
import org.dsi.ifc.google.DSIGoogleListener;
import org.dsi.ifc.google.GooglePOIValuelist;
import org.dsi.ifc.google.GooglePOIValuelistElement;
import org.dsi.ifc.navigation.Location;
import de.audi.atip.hmi.modelaccess.HMIModelApp;
import org.dsi.ifc.base.DSIListener;

public class GoogleSearchService
implements DSIGoogleListener {
    public static final int MAX_LIST_REQUEST = 10;
    public static final int DIRECTION_PREV = 0;
    public static final int DIRECTION_NEXT = 1;
    private NaviModelBank modelBank;
    private LogChannel logChannel;
    private DSIGoogle google;
    private int indexOfCurrentFirstItem;
    private int returnCode;
    private String urlAddress;

    public GoogleSearchService() {
        this.indexOfCurrentFirstItem = 0;
        this.returnCode = 0;
        this.urlAddress = null;
        this.modelBank = Navigation.getModelBank();
        this.logChannel = Framework.getLogChannel("App.Navi.Google");
    }

    public void setDSIGoogle(DSIGoogle dSIGoogle) {
        this.logChannel.log(10000000, 263647, (Object)dSIGoogle);
        this.google = dSIGoogle;
        if (dSIGoogle == null) {
            this.modelBank.navPOIGoogleAvailableChoice.setValue(0);
        } else {
            try {
                dSIGoogle.setNotification(this);
                this.modelBank.navPOIGoogleAvailableChoice.setValue(1);
            }
            catch (Exception exception) {
                this.logChannel.log(10000, 263648, (Throwable)exception);
            }
        }
    }

    public CommandList prepareSearch() {
        this.modelBank.navPOIGoogleSearchSpeller.clear();
        final Location location = POIWorkflowManager.getInstance().getVehicleLocation();
        AddressInputHandler addressInputHandler = RouteManager.getInstance().createAddressInputHandler(true);
        SpellerContext spellerContext = SpellerContextManager.getSpellerContext(4);
        CommandList commandList = AddressInputManager.getInstance().startAddressInput(addressInputHandler, spellerContext);
        commandList.add(new Command("prepareSearch"){

            public void execute() {
                Command.logChannel.log(10000000, "prepareSearch#execute() - initialize context");
                POIContext pOIContext = POIContextManager.getInstance().getCurrentContext();
                pOIContext.setPOIInputType(12, DSIResponseContainer.getInstance().getSoPosPositionCountryAbbreviation());
                pOIContext.setPOIContext(location);
                this.getCommandList().commandFinished();
            }
        });
        return commandList;
    }

    public void startSearch(String string) {
        this.logChannel.log(10000000, 263649, (Object)string);
        this.modelBank.navPOIGoogleResultsList.setStatus(0);
        POIContext pOIContext = POIContextManager.getInstance().getCurrentContext();
        Location location = pOIContext.getPOIContext();
        int n = location.getLongitude();
        int n2 = location.getLatitude();
        try {
            this.google.poiStartSelection(string, n, n2, 10);
        }
        catch (Exception exception) {
            this.logChannel.log(10000, 263650, (Throwable)exception);
        }
    }

    public void requestValueList(int n) {
        int n2;
        Navigation.getLogChannel().log(10000000, 263651, (long)n);
        this.modelBank.navPOIGoogleResultsList.setStatus(0);
        if (n == 0) {
            n2 = this.indexOfCurrentFirstItem - 10;
        } else {
            int n3 = this.modelBank.navPOIGoogleResultsList.getLength();
            n2 = this.indexOfCurrentFirstItem + n3;
        }
        try {
            this.google.poiRequestValueList(n2, 10);
        }
        catch (Exception exception) {
            this.logChannel.log(10000, 263652, (Throwable)exception);
        }
    }

    public void abortSearch() {
        this.logChannel.log(10000000, 263653);
        try {
            this.google.poiStopSelection();
        }
        catch (Exception exception) {
            this.logChannel.log(10000, 263653, (Throwable)exception);
        }
    }

    public CommandList resolveEntry(final GooglePOIValuelistElement element) {
        this.logChannel.log(10000000, 263654, (Object)element);
        Location location = new Location(element.longitude, element.latitude);
        CommandList commandList = new CommandList();
        commandList.add(new LIGetLocationDescriptionTransformCommand(location));
        commandList.add(new GetDetailsForLDCommand(null){

            public void execute() {
                this.setLocation(DSIResponseContainer.getInstance().getTransformedLocation());
                super.execute();
            }
        });
        commandList.add(new Command("GoogleSearchService#resolveEntry"){

            public void execute() {
                Location location = DSIResponseContainer.getInstance().getDetailedLocation();
                GoogleSearchService.this.updateSelectedGoogleDetails(element, location);
                this.getCommandList().commandFinished();
            }
        });
        return commandList;
    }

    public CommandList setResolvedDestination() {
        Location location = POIContextManager.getInstance().getCurrentContext().getSelectedPOILocation();
        return POIWorkflowManager.getInstance().setLocationAsCurrentLD(location);
    }

    private void updateResultList(GooglePOIValuelist googlePOIValuelist, int n, int n2) {
        Navigation.getLogChannel().log(10000000, 263655, (long)n, (long)n2);
        this.indexOfCurrentFirstItem = n;
        GooglePOIValuelistElement[] googlePOIValuelistElementArray = googlePOIValuelist.getList();
        int n4 = googlePOIValuelistElementArray.length;
        this.modelBank.navPOIGoogleResultsList.beginTransaction();
        this.modelBank.navPOIGoogleResultsList.clear();
        for (int i = 0; i < n4; ++i) {
            GooglePOIValuelistElement googlePOIValuelistElement = googlePOIValuelistElementArray[i];
            GoogleListRow googleListRow = new GoogleListRow(googlePOIValuelistElement);
            this.modelBank.navPOIGoogleResultsList.addRow(googleListRow.getCells());
        }
        this.modelBank.navPOIGoogleResultsList.endTransaction();
        int n3 = n + 1;
        int n5 = n + n4;
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append(n3);
        stringBuffer.append('-');
        stringBuffer.append(n5);
        this.modelBank.navPOIGoogleResultsCurrentRangeLabel.setText(stringBuffer.toString());
        this.modelBank.navPOIGoogleResultsCountLabel.setText(Integer.toString(n2));
        int n6 = n > 0 ? 1 : 0;
        Util.setModelStatus(this.modelBank.navPOIGoogleResultsPreviouspageButton, n6);
        int n7 = n5 < n2 ? 1 : 0;
        Util.setModelStatus(this.modelBank.navPOIGoogleResultsNextpageButton, n7);
        this.modelBank.navPOIGoogleResultsList.setStatus(1);
    }

    public ListCell[][] getPOINameListCells() {
        int n = this.modelBank.navPOIGoogleResultsList.getLength();
        ListCell[][] listCellArray = new ListCell[n][GoogleListRow.getMaxColumns()];
        for (int i = 0; i < n; ++i) {
            this.modelBank.navPOIGoogleResultsList.getRow(i, listCellArray[i]);
        }
        return listCellArray;
    }

    public boolean fillGoogleListRowAt(int n, GoogleListRow googleListRow) {
        boolean bl;
        if (googleListRow == null) {
            Navigation.getLogChannel().log(100000, 263656);
            return false;
        }
        int n2 = this.modelBank.navPOIGoogleResultsList.getLength();
        if (0 <= n && n < n2) {
            ListCell[] listCellArray = googleListRow.getCells();
            if (listCellArray == null || listCellArray.length < GoogleListRow.getMaxColumns()) {
                listCellArray = new ListCell[GoogleListRow.getMaxColumns()];
            }
            bl = this.modelBank.navPOIGoogleResultsList.getRow(n, listCellArray);
            googleListRow.setCells(listCellArray);
        } else {
            bl = false;
            Navigation.getLogChannel().log(100000, 263657, (long)n);
        }
        return bl;
    }

    public void updateGoogleList(ListCell[][] listCellArray) {
        this.logChannel.log(1000000, 263658, (long)listCellArray.length);
        this.modelBank.navPOIGoogleResultsList.beginTransaction();
        int n = this.modelBank.navPOIGoogleResultsList.getLength();
        int n2 = Math.min(n, listCellArray.length);
        for (int i = 0; i < n2; ++i) {
            this.modelBank.navPOIGoogleResultsList.setRow(i, listCellArray[i]);
        }
        this.modelBank.navPOIGoogleResultsList.addHint(8);
        this.modelBank.navPOIGoogleResultsList.endTransaction();
    }

    private void updateSelectedGoogleDetails(final GooglePOIValuelistElement googlePOIValuelistElement, final Location selectedPOILocation) {
        this.logChannel.log(10000000, 263659, googlePOIValuelistElement, LocationFormatter.formatLocation(selectedPOILocation, ""));
        POIContextManager.getInstance().getCurrentContext().setSelectedPOILocation(selectedPOILocation);
        final String formatCityZipTextfield = LocationFormatter.formatCityZipTextfield(selectedPOILocation);
        this.modelBank.navPOIGoogleDetailsDataList.beginTransaction();
        this.modelBank.navPOIGoogleDetailsDataList.clear();
        if (!Util.isEmpty(formatCityZipTextfield)) {
            final String formatStreet = LocationFormatter.formatStreet(selectedPOILocation);
            final String formatHousenumber = LocationFormatter.formatHousenumber(selectedPOILocation);
            final StringBuffer sb = new StringBuffer();
            sb.append(formatStreet);
            sb.append(' ');
            sb.append(formatHousenumber);
            final String string = sb.toString();
            this.modelBank.navPOIGoogleDetailsDataList.addRow(new TextListCell(formatCityZipTextfield));
            this.modelBank.navPOIGoogleDetailsDataList.addRow(new TextListCell(string));
        }
        else {
            final String formatLongitude = LocationFormatter.formatLongitude(selectedPOILocation);
            final String formatLatitude = LocationFormatter.formatLatitude(selectedPOILocation);
            this.modelBank.navPOIGoogleDetailsDataList.addRow(new TextListCell(formatLongitude));
            this.modelBank.navPOIGoogleDetailsDataList.addRow(new TextListCell(formatLatitude));
        }
        this.modelBank.navPOIGoogleDetailsDataList.endTransaction();
        this.modelBank.navPOIGoogleDetailsNameLabel.setText(googlePOIValuelistElement.name);
        String phone = googlePOIValuelistElement.phone;
        if (phone == null) {
            phone = "";
        }
        if (Util.isEmpty(googlePOIValuelistElement.url)) {
            this.urlAddress = null;
            Util.setModelStatus(this.modelBank.navPOIGoogleInformationButton, 0);
        }
        else {
            this.urlAddress = googlePOIValuelistElement.url;
            Util.setModelStatus(this.modelBank.navPOIGoogleInformationButton, 1);
        }
        this.modelBank.navPOIGoogleDetailsTelnumberLabel.setText(phone);
    }

    public String getURLAddress() {
        return this.urlAddress;
    }

    public void asyncException(int n, String string, int n2) {
        this.logChannel.log(10000000, 263660, (Object)string, (long)n, (long)n2);
    }

    public void poiResult(int n) {
        this.logChannel.log(10000000, 263661, (long)n);
        this.returnCode = n;
        if (n != 0) {
            this.modelBank.navPOIGoogleErrorcodeLabel.setText(Integer.toString(n));
            this.modelBank.navPOIGoogleResultsList.clear();
            this.modelBank.navPOIGoogleResultsList.setStatus(2);
        }
    }

    public void poiValueList(GooglePOIValuelist googlePOIValuelist, int n, int n2) {
        this.logChannel.log(10000000, 263662, (long)n, (long)n2);
        if (this.returnCode == 0) {
            this.updateResultList(googlePOIValuelist, n, n2);
        }
    }
}

