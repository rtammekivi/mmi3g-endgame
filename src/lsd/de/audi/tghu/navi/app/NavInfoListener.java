/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.metrics.DateMetric;
import de.audi.atip.metrics.GeoMetric;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.PhoneGateway;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.StreetListListener;
import de.audi.tghu.navi.app.TMCGateway;
import de.audi.tghu.navi.app.audio.AudioStateMachine;
import de.audi.tghu.navi.app.command.AfaAbortCommand;
import de.audi.tghu.navi.app.command.AfaRepeatCommand;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.guidance.ClusterService;
import de.audi.tghu.navi.app.map.MapInterface;
import de.audi.tghu.navi.app.poi.PhoneUtil;
import de.audi.tghu.navi.app.util.AdaptiveDateMetrics;
import de.audi.tghu.navi.app.util.FunctionCounter;
import de.audi.tghu.navi.app.util.LocationFormatter;
import de.audi.tghu.navi.app.util.NavInfoConstants;
import de.audi.tghu.navi.app.util.NavInfoTitle;
import de.audi.tghu.navi.app.util.Util;
import java.util.Date;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.NavRouteListData;
import org.dsi.ifc.navigation.PosPosition;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteDestination;
import de.audi.tghu.navi.app.command.Command;

public class NavInfoListener
implements NavInfoConstants,
ListListener,
TimerListener,
ButtonListener {
    private static final String INVALID_ETA = "--:--";
    private static final String INVALID_DISTANCE = "---";
    private static final int LAYOUT_RG_INACTIVE = 0;
    private static final int LAYOUT_RG_ACTIVE = 1;
    private static final int SELECTION_VICINITY = 0;
    private static final int SELECTION_NEXTDESTINATION = 6;
    private static NavInfoListener instance;
    private LogChannel logChannel;
    private Timer updateETATimer;
    private long etaToNextDestination;
    private boolean etaValid;
    private int layout;
    private ListModelApp navInfoList;
    private GeoMetric geoMetric = new GeoMetric(0, 0);
    private DateMetric etaDateMetric = new AdaptiveDateMetrics(new Date(), 1);
    private ListCell[] tmpNavInfoRow = new ListCell[6];

    private NavInfoListener() {
        this.logChannel = Navigation.getLogChannel();
        this.navInfoList = Navigation.getModelBank().navInfoList;
        this.updateETATimer = new Timer("Update ETA", 60000L, false, this);
        this.etaToNextDestination = 0L;
        this.etaValid = false;
        this.setListeners();
        this.switchLayoutTo(0, true);
    }

    public static NavInfoListener getInstance() {
        if (instance == null) {
            instance = new NavInfoListener();
        }
        return instance;
    }

    private void setListeners() {
        Navigation.getModelBank().navInfoIdleTimerButton.setButtonListener(this);
        this.navInfoList.setListListener(this);
        this.navInfoList.setMaxColumns(6);
        this.navInfoList.setMaxRows(72);
        Navigation.getModelBank().mflVolumeButton.setButtonListener(this);
    }

    public void navInfoEntered() {
        this.logChannel.log(10000000, 262259);
        FunctionCounter.getInstance().incCounter(20);
        this.repeatLastAnnouncement(0);
    }

    private void repeatLastAnnouncement(int n) {
        this.logChannel.log(10000000, 262260, (long)n);
        long l = AudioStateMachine.getInstance().getLastAnnouncementTimestamp();
        int n2 = TMCGateway.getInstance().repeatOrAbortTmcMessageReadOutSince(l);
        if (n2 == 1) {
            CommandList commandList = new CommandList(1);
            if (DSIResponseContainer.getInstance().isAfaSpeaking() || DSIResponseContainer.getInstance().isAfaRequestAudio()) {
                commandList.add(new AfaAbortCommand());
            }
            commandList.add(new AfaRepeatCommand(true, n));
            commandList.execute("NavInfoListener#repeatLastAnnouncement");
        }
    }

    public synchronized void unitsChanged() {
        this.logChannel.log(10000000, 262261);
        this.refreshVicinityData();
        this.refreshRouteData();
        ClusterService.getInstance().refreshDistanceToNextManeuver();
    }

    public synchronized void refreshLayout() {
        Navigation.getLogChannel().log(100000000, 262262);
        boolean bl = DSIResponseContainer.getInstance().isRgActive();
        if (bl) {
            this.switchLayoutTo(1, false);
            this.startETAUpdate();
        } else {
            this.switchLayoutTo(0, false);
            this.stopETAUpdate();
        }
    }

    public synchronized void refreshRouteDestinations() {
        Navigation.getLogChannel().log(100000000, 262263);
        if (this.layout == 1) {
            this.switchLayoutTo(1, true);
        }
    }

    public synchronized void refreshVicinityData() {
        Navigation.getLogChannel().log(100000000, 262264);
        this.refreshSatellites();
        this.refreshPositionDescription();
        this.refreshPosPosition();
        this.refreshHeight();
    }

    public synchronized void refreshETA() {
        Navigation.getLogChannel().log(10000000, 262265);
        this.resetETAUpdate();
        SysApp.getInstance();
        long l = SysApp.getCurrentTime();
        long l2 = DSIResponseContainer.getInstance().getRgTimeToNextDestination();
        this.etaValid = l2 != 0L;
        this.etaToNextDestination = l + 1000L * l2;
        this.refreshRouteData();
    }

    public synchronized void refreshRouteData() {
        if (this.layout == 0) {
            Navigation.getLogChannel().log(10000000, 262266);
            return;
        }
        int n = (int)DSIResponseContainer.getInstance().getRgDistanceToNextDestination();
        long l = DSIResponseContainer.getInstance().getRgTimeToNextDestination();
        Navigation.getLogChannel().log(10000000, 262267, this.etaToNextDestination, (long)n);
        StreetListListener.getInstance().updateRouteListDistance(n);
        Route route = RouteManager.getInstance().getRoute(0);
        if (route != null) {
            RouteDestination[] routeDestinationArray = route.getRoutelist();
            int n2 = (int)route.getIndexOfCurrentDestination();
            int n3 = routeDestinationArray.length;
            int n4 = n;
            long l2 = this.etaToNextDestination;
            NavRouteListData[] navRouteListDataArray = DSIResponseContainer.getInstance().getRgDestinationInfo();
            for (int i = n2; i < n3; ++i) {
                if (i == n2) {
                    this.refreshClusterData(this.etaValid, this.etaToNextDestination, n);
                    MapInterface.GetInstance().setTravelParameters(this.etaValid, l, this.etaToNextDestination, n);
                } else if (navRouteListDataArray != null && i < navRouteListDataArray.length) {
                    int n5 = navRouteListDataArray[i].getRemainingTravelTime();
                    l2 += (long)n5;
                    int n6 = navRouteListDataArray[i].getEndDistance();
                    int n7 = navRouteListDataArray[i].getStartDistance();
                    if (n7 >= 0 && n6 >= 0) {
                        n4 += n7 - n6;
                    } else {
                        break;
                    }
                } else {
                    this.logChannel.log(10000000, 262268);
                    break;
                }
                this.refreshRouteDestinationData(i - n2, l2, n4);
            }
        } else {
            Navigation.getLogChannel().log(100000, 262269);
        }
    }

    private synchronized void refreshRouteDestinationData(final int n, final long date, final int n2) {
        this.logChannel.log(10000000, 262270, n, date, n2);
        String format;
        if (this.etaValid && date >= 0L) {
            this.etaDateMetric.setDate(date);
            format = this.etaDateMetric.format();
        }
        else {
            format = "--:--";
        }
        String formatDistance;
        if (n2 <= 0) {
            formatDistance = "---";
        }
        else {
            formatDistance = Util.formatDistance(n2, 1);
        }
        final int n3 = (n + 1) * 6;
        this.updateLabelCell(n3 + 4, format);
        this.updateLabelCell(n3 + 5, formatDistance);
    }

    private synchronized void refreshClusterData(boolean bl, long l, int n) {
        this.logChannel.log(10000000, 262271, l, (long)n);
        ClusterService.getInstance().updateTravelParameters(bl, l, n);
    }

    private synchronized void switchLayoutTo(int n, boolean bl) {
        this.logChannel.log(10000000, 262272, (long)this.layout, (long)n);
        if (this.layout != n || bl) {
            this.layout = n;
            this.navInfoList.beginTransaction();
            this.navInfoList.clear();
            this.addVicinityData();
            this.addRouteData();
            this.refreshVicinityData();
            this.refreshRouteData();
            this.updateSelection();
            this.navInfoList.endTransaction();
        }
    }

    private synchronized void addVicinityData() {
        ListCell[] listCellArray = new ListCell[6];
        listCellArray[0] = new TextListCell("");
        listCellArray[1] = new IntegerListCell(1);
        listCellArray[2] = new IntegerListCell(2);
        listCellArray[3] = null;
        listCellArray[4] = new IntegerListCell(1);
        listCellArray[5] = new IntegerListCell(0);
        ListCell[] listCellArray2 = new ListCell[6];
        listCellArray2[0] = new TextListCell("");
        listCellArray2[1] = new IntegerListCell(1);
        listCellArray2[2] = new IntegerListCell(1);
        listCellArray2[3] = null;
        listCellArray2[4] = new IntegerListCell(1);
        listCellArray2[5] = new IntegerListCell(1);
        ListCell[] listCellArray3 = new ListCell[6];
        listCellArray3[0] = new TextListCell("");
        listCellArray3[1] = new IntegerListCell(1);
        listCellArray3[2] = null;
        listCellArray3[3] = null;
        listCellArray3[4] = null;
        listCellArray3[5] = new IntegerListCell(6);
        ListCell[] listCellArray4 = new ListCell[6];
        listCellArray4[0] = new TextListCell("");
        listCellArray4[1] = new IntegerListCell(1);
        listCellArray4[2] = null;
        listCellArray4[3] = null;
        listCellArray4[4] = new IntegerListCell(2);
        listCellArray4[5] = new IntegerListCell(2);
        ListCell[] listCellArray5 = new ListCell[6];
        listCellArray5[0] = new TextListCell("");
        listCellArray5[1] = new IntegerListCell(1);
        listCellArray5[2] = null;
        listCellArray5[3] = null;
        listCellArray5[4] = new IntegerListCell(4);
        listCellArray5[5] = new IntegerListCell(2);
        ListCell[] listCellArray6 = new ListCell[6];
        listCellArray6[0] = new TextListCell("");
        listCellArray6[1] = new IntegerListCell(1);
        listCellArray6[2] = null;
        listCellArray6[3] = null;
        listCellArray6[4] = new IntegerListCell(3);
        listCellArray6[5] = new IntegerListCell(2);
        this.navInfoList.addRow(listCellArray);
        this.navInfoList.addRow(listCellArray2);
        this.navInfoList.addRow(listCellArray3);
        this.navInfoList.addRow(listCellArray4);
        this.navInfoList.addRow(listCellArray5);
        this.navInfoList.addRow(listCellArray6);
    }

    private synchronized void addRouteData() {
        if (this.layout == 1) {
            Route route = RouteManager.getInstance().getRoute(0);
            if (route != null) {
                RouteDestination[] routeDestinationArray = route.getRoutelist();
                int n = (int)route.getIndexOfCurrentDestination();
                int n2 = routeDestinationArray.length;
                for (int i = n; i < n2; ++i) {
                    boolean bl = i != n2 - 1;
                    this.addDestination(bl, i, routeDestinationArray[i].getRouteLocation());
                }
            } else {
                Navigation.getLogChannel().log(100000, 262273);
            }
        } else {
            ListCell[] listCellArray = new ListCell[6];
            listCellArray[0] = null;
            listCellArray[1] = new IntegerListCell(1);
            listCellArray[2] = new IntegerListCell(0);
            listCellArray[3] = null;
            listCellArray[4] = new IntegerListCell(10);
            listCellArray[5] = new IntegerListCell(4);
            this.navInfoList.addRow(listCellArray);
        }
    }

    private void addDestination(boolean bl, int n, Location location) {
        ListCell[] listCellArray = new ListCell[6];
        if (bl) {
            listCellArray[0] = new TextListCell(Integer.toString(n + 1));
            listCellArray[1] = new IntegerListCell(1);
            listCellArray[2] = new IntegerListCell(0);
            listCellArray[3] = null;
            listCellArray[4] = new IntegerListCell(5);
            listCellArray[5] = new IntegerListCell(3);
        } else {
            listCellArray[0] = null;
            listCellArray[1] = new IntegerListCell(1);
            listCellArray[2] = new IntegerListCell(0);
            listCellArray[3] = null;
            listCellArray[4] = new IntegerListCell(6);
            listCellArray[5] = new IntegerListCell(4);
        }
        ListCell[][] listCellArray2 = NavInfoTitle.formatDestinationData(location);
        ListCell[] listCellArray3 = new ListCell[6];
        listCellArray3[0] = new TextListCell(INVALID_ETA);
        listCellArray3[1] = new IntegerListCell(1);
        listCellArray3[2] = null;
        listCellArray3[3] = null;
        listCellArray3[4] = new IntegerListCell(7);
        listCellArray3[5] = new IntegerListCell(5);
        ListCell[] listCellArray4 = new ListCell[6];
        listCellArray4[0] = new TextListCell("");
        listCellArray4[1] = new IntegerListCell(1);
        listCellArray4[2] = null;
        listCellArray4[3] = null;
        listCellArray4[4] = new IntegerListCell(8);
        listCellArray4[5] = new IntegerListCell(5);
        this.navInfoList.addRow(listCellArray);
        for (int i = 0; i < listCellArray2.length; ++i) {
            this.navInfoList.addRow(listCellArray2[i]);
        }
        this.navInfoList.addRow(listCellArray3);
        this.navInfoList.addRow(listCellArray4);
    }

    public synchronized void refreshSatellites() {
        this.logChannel.log(100000000, 262274);
        int n = DSIResponseContainer.getInstance().getSoSatellites();
        String string = Integer.toString(n);
        this.updateLabelCell(0, string);
        Navigation.getModelBank().navErrorSatellitesLabel.setText(string);
    }

    public synchronized void refreshPositionDescription() {
        this.logChannel.log(100000000, 262275);
        Location location = DSIResponseContainer.getInstance().getSoPosPositionDescription();
        if (Util.isHURegion(1)) {
            this.refreshPositionDescriptionNAR(location);
        } else {
            this.refreshPositionDescriptionECE(location);
        }
    }

    private void refreshPositionDescriptionECE(Location location) {
        StringBuffer stringBuffer = new StringBuffer();
        String string = DSIResponseContainer.getInstance().getSoPosPositionCountryAbbreviation();
        if (!Util.isEmpty(string)) {
            stringBuffer.append("(");
            stringBuffer.append(string);
            stringBuffer.append(") ");
        }
        String string2 = LocationFormatter.formatCity(location);
        String string3 = LocationFormatter.formatStreet(location);
        if (!Util.isEmpty(string2)) {
            stringBuffer.append(string2);
        }
        this.updateLabelCell(1, stringBuffer.toString());
        this.updateLabelCell(2, string3);
    }

    private void refreshPositionDescriptionNAR(Location location) {
        String string = LocationFormatter.formatCity(location);
        String string2 = LocationFormatter.formatStreet(location);
        this.updateLabelCell(1, string2);
        this.updateLabelCell(2, string);
    }

    public synchronized void refreshPosPosition() {
        this.logChannel.log(100000000, 262276);
        PosPosition posPosition = DSIResponseContainer.getInstance().getSoPosPosition();
        if (posPosition != null) {
            this.geoMetric.setGeoValues(posPosition.getLatitude(), posPosition.getLongitude());
            this.updateLabelCell(3, this.geoMetric.formatLatitude());
            this.updateLabelCell(4, this.geoMetric.formatLongitude());
        }
    }

    public synchronized void refreshHeight() {
        this.logChannel.log(100000000, 262277);
        int n = DSIResponseContainer.getInstance().getSoHeight();
        String string = Util.formatHeight(n);
        this.updateLabelCell(5, string);
    }

    private void updateLabelCell(int n, String string) {
        if (n < this.navInfoList.getLength()) {
            TextListCell textListCell = (TextListCell)this.navInfoList.getCell(n, 0);
            if (textListCell != null) {
                textListCell.setText(string);
                this.navInfoList.setCell(n, 0, textListCell);
            }
        } else {
            Navigation.getLogChannel().log(100000, 262278, (long)n, (long)this.navInfoList.getLength());
        }
    }

    private void updateSelection() {
        final int selected = (this.layout == 1) ? 6 : 0;
        if (selected < this.navInfoList.getLength()) {
            this.navInfoList.setSelected(selected);
        }
        else {
            Navigation.getLogChannel().log(100000, 262279, selected, this.navInfoList.getLength());
            this.navInfoList.setSelected(-1);
        }
    }

    private String getPhoneNumber(int n) {
        String string = null;
        if (this.navInfoList.getRow(n, this.tmpNavInfoRow)) {
            IntegerListCell integerListCell = (IntegerListCell)this.tmpNavInfoRow[5];
            if (integerListCell != null && integerListCell.getValue() == 8) {
                TextListCell textListCell = (TextListCell)this.tmpNavInfoRow[0];
                string = textListCell.getText();
            } else {
                Navigation.getLogChannel().log(10000000, 262280, (Object)integerListCell);
            }
        } else {
            Navigation.getLogChannel().log(100000, 262281, (long)n);
        }
        return string;
    }

    private String getEntryName(int n) {
        String string = null;
        int n2 = n - n % 6 + 1;
        if (n2 < 6) {
            Navigation.getLogChannel().log(100000, 262282, (long)n2);
        } else if (this.navInfoList.getRow(n2, this.tmpNavInfoRow)) {
            TextListCell textListCell = (TextListCell)this.tmpNavInfoRow[0];
            if (textListCell != null) {
                string = textListCell.getText();
            } else {
                Navigation.getLogChannel().log(100000, 262283, (Object)textListCell);
            }
        } else {
            Navigation.getLogChannel().log(100000, 262281, (long)n);
        }
        return string;
    }

    public void phoneLockStateChanged() {
        boolean bl = PhoneGateway.getInstance().phoneReady();
        this.logChannel.log(10000000, 262284, bl);
        int n = this.navInfoList.getLength();
        for (int i = 0; i < n; ++i) {
            IntegerListCell integerListCell;
            if (!(!this.navInfoList.getRow(i, this.tmpNavInfoRow) || (integerListCell = (IntegerListCell)this.tmpNavInfoRow[5]) == null || integerListCell.getValue() != 8)) {
                IntegerListCell integerListCell2 = (IntegerListCell)this.tmpNavInfoRow[1];
                integerListCell2.setValue(bl ? 1 : 0);
                this.navInfoList.setCell(i, 1, integerListCell2);
            }
        }
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    public void itemSelected(int n, int n2, int n3) {
        if (n == 40256) {
            String string = this.getPhoneNumber(n2);
            if (string != null && string.length() > 0 && PhoneGateway.getInstance().phoneReady()) {
                string = PhoneUtil.makePhonenumberDialable(string);
                String string2 = this.getEntryName(n2);
                this.logChannel.log(1000000, 262285, (Object)string2, (Object)string);
                PhoneGateway.getInstance().dialNumber(string2, string, false);
                Navigation.fireModelEvent(n);
            } else {
                this.logChannel.log(10000000, 262286, PhoneGateway.getInstance().phoneReady(), (Object)string);
            }
        }
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
        Navigation.getLogChannel().log(10000000, 262287, (long)n);
        if (n == 40257) {
            int n2 = 1 - Navigation.getModelBank().navInfoTimerChoice.getValue();
            Navigation.getModelBank().navInfoTimerChoice.setValue(n2);
        } else if (n == 40049) {
            int n3 = MapInterface.GetInstance().isInAltRoutesSelection() ? 3 : 1;
            this.repeatLastAnnouncement(n3);
        }
    }

    private void startETAUpdate() {
        Navigation.getLogChannel().log(10000000, 262288);
        if (!this.updateETATimer.isRunning()) {
            this.updateETATimer.start();
        }
    }

    private void resetETAUpdate() {
        Navigation.getLogChannel().log(10000000, 262289);
        if (this.updateETATimer.isRunning()) {
            this.updateETATimer.restart();
        }
    }

    private void stopETAUpdate() {
        Navigation.getLogChannel().log(10000000, 262290);
        if (this.updateETATimer.isRunning()) {
            this.updateETATimer.cancel();
        }
    }

    public void fireTimer(Timer timer) {
        if (timer == this.updateETATimer) {
            Navigation.getLogChannel().log(10000000, 262291);
            this.refreshETA();
        }
    }

    public void cancelTimer(Timer timer) {
    }
}

