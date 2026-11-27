/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app;

import de.audi.atip.hmi.model.BufferedFolderListContentModel;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.IconCell;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.EnableRgDetailedStreetListCommand;
import de.audi.tghu.navi.app.command.EnableRgStreetListCommand;
import de.audi.tghu.navi.app.util.FunctionCounter;
import de.audi.tghu.navi.app.util.RouteUtil;
import de.audi.tghu.navi.app.util.Title;
import de.audi.tghu.navi.app.util.Util;
import java.util.ArrayList;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.NavRouteListData;
import de.audi.atip.hmi.modelaccess.HMIModelApp;
import de.audi.tghu.navi.app.command.Command;

public class StreetListListener
implements ButtonListener,
ListListener,
TimerListener {
    public static final int MAX_ROWS_STREET_LIST = 250;
    public static final int MAX_COLUMNS_STREET_LIST = 9;
    public static final int CONTENT_LIST_ID = 4711;
    public static final long DEBOUNCING_TIME = 30000L;
    private final LogChannel logChannel;
    private NaviModelBank modelBank;
    private ArrayList currentStreetList = new ArrayList();
    private static StreetListListener instance;
    private BufferedFolderListContentModel fullStreetList;
    private Timer debouncer;

    private StreetListListener() {
        this.logChannel = Navigation.getLogChannel();
        this.modelBank = Navigation.getModelBank();
        this.setListeners();
        this.debouncer = new Timer("StreetListComputationDebouncer", 30000L, false, this);
        this.signalStreetListNotAvailable();
    }

    public static StreetListListener getInstance() {
        if (instance == null) {
            instance = new StreetListListener();
        }
        return instance;
    }

    private final void setListeners() {
        this.modelBank.navRPMainRouteListButton.setButtonListener(this);
        this.fullStreetList = new BufferedFolderListContentModel(4711);
        this.fullStreetList.setMaxColumns(9);
        this.fullStreetList.setMaxRows(250);
        this.modelBank.navRpCalcListMainBufferedFolderList.setMaxColumns(9);
        this.modelBank.navRpCalcListMainBufferedFolderList.setMaxRows(250);
        this.modelBank.navRpCalcListMainBufferedFolderList.setContentModel(this.fullStreetList);
        this.modelBank.navRpCalcListMainBufferedFolderList.setListListener(this);
    }

    public void unitsChanged() {
        this.logChannel.log(10000000, 262304);
        this.refreshStreetList();
    }

    public void streetListVisible(boolean bl) {
        Navigation.getLogChannel().log(10000000, 262305, bl);
        if (bl) {
            Navigation.getLogChannel().log(10000000, 262306);
            if (this.debouncer.isRunning()) {
                this.debouncer.cancel();
            } else {
                CommandList commandList = new CommandList(1);
                commandList.add(new EnableRgStreetListCommand(true));
                commandList.add(new EnableRgDetailedStreetListCommand(true));
                commandList.execute("StreetListListener#streetListVisible");
            }
        } else {
            this.debouncer.restart();
        }
    }

    public void refreshStreetList() {
        if (DSIResponseContainer.getInstance().isRgActive()) {
            NavRouteListData[] navRouteListDataArray = DSIResponseContainer.getInstance().getRgDetailedStreetList();
            NavRouteListData[] navRouteListDataArray2 = DSIResponseContainer.getInstance().getRgStreetList();
            this.currentStreetList.clear();
            StreetSection.resetUniqueRowID();
            if (navRouteListDataArray != null && navRouteListDataArray.length > 0 && navRouteListDataArray2 != null && navRouteListDataArray2.length > 0) {
                int n = navRouteListDataArray.length + navRouteListDataArray2.length;
                this.adaptMaxRows(n);
                int n2 = 0;
                for (int i = 0; i < navRouteListDataArray2.length; ++i) {
                    StreetSection streetSection = this.createLevelOneSection(navRouteListDataArray2[i], false);
                    int n3 = streetSection.getFolderID();
                    for (int j = n2; j < navRouteListDataArray.length; ++j) {
                        if (navRouteListDataArray2[i].getEndDistance() > navRouteListDataArray[j].getEndDistance()) {
                            n2 = j;
                            break;
                        }
                        StreetSection streetSection2 = this.createLevelTwoSection(navRouteListDataArray[j], n3);
                        streetSection.addLevelTwoSection(streetSection2);
                    }
                    this.currentStreetList.add(streetSection);
                }
                StreetSection streetSection = this.createLevelOneSection(navRouteListDataArray2[navRouteListDataArray2.length - 1], true);
                this.currentStreetList.add(streetSection);
                this.updateFullStreetList();
                this.signalStreetListAvailable();
            } else {
                this.signalStreetListCalculating();
            }
        } else {
            this.signalStreetListNotAvailable();
        }
    }

    private void adaptMaxRows(int n) {
        int n2 = this.fullStreetList.getMaxRows();
        if (n > n2) {
            this.fullStreetList.setMaxRows(n);
        }
    }

    private void updateFullStreetList() {
        this.fullStreetList.beginTransaction();
        this.fullStreetList.clear();
        int n = this.currentStreetList.size();
        for (int i = 0; i < n; ++i) {
            StreetSection streetSection = (StreetSection)this.currentStreetList.get(i);
            streetSection.addToList(this.fullStreetList);
        }
        this.fullStreetList.addHint(4);
        this.fullStreetList.endTransaction();
    }

    public void updateRouteListDistance(long l) {
        int n = (int)l;
        boolean bl = false;
        int n2 = this.currentStreetList.size();
        for (int i = 0; i < n2; ++i) {
            StreetSection streetSection = (StreetSection)this.currentStreetList.get(i);
            if (streetSection.isMatchingSegmentOfDistance(n)) {
                if (streetSection.actualizeCurrentDistance(n)) {
                    bl = true;
                }
                break;
            }
            if (!(streetSection.passed || !streetSection.actualizeCurrentDistance(n))) {
                bl = true;
            }
        }
        if (bl) {
            this.updateFullStreetList();
        }
    }

    private StreetSection createLevelOneSection(NavRouteListData navRouteListData, boolean bl) {
        return new StreetSection(navRouteListData, bl);
    }

    private StreetSection createLevelTwoSection(NavRouteListData navRouteListData, int n) {
        return new StreetSection(navRouteListData, n);
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer();
        int n = this.currentStreetList.size();
        if (n > 0) {
            for (int i = 0; i < n; ++i) {
                StreetSection streetSection = (StreetSection)this.currentStreetList.get(i);
                stringBuffer.append(streetSection);
            }
        } else {
            stringBuffer.append("empty street list");
        }
        return stringBuffer.toString();
    }

    private void signalStreetListCalculating() {
        Navigation.getLogChannel().log(10000000, 262307);
        this.modelBank.navRpCalcListMainAvailableChoice.setValue(-1);
        Util.setModelStatus(this.modelBank.navRpCalcListMainAvailableChoice, 0);
    }

    private void signalStreetListAvailable() {
        Navigation.getLogChannel().log(10000000, "StreetListListener#signalStreetListAvailable()");
        this.modelBank.navRpCalcListMainAvailableChoice.setValue(1);
        Util.setModelStatus(this.modelBank.navRpCalcListMainAvailableChoice, 1);
    }

    private void signalStreetListNotAvailable() {
        Navigation.getLogChannel().log(10000000, "StreetListListener#signalStreetListNotAvailable()");
        this.modelBank.navRpCalcListMainAvailableChoice.setValue(-1);
        Util.setModelStatus(this.modelBank.navRpCalcListMainAvailableChoice, 1);
    }

    public synchronized void fireTimer(Timer timer) {
        if (timer == this.debouncer) {
            Navigation.getLogChannel().log(10000000, 262308);
            this.debouncer.cancel();
            CommandList commandList = new CommandList(1);
            commandList.add(new EnableRgStreetListCommand(false));
            commandList.add(new EnableRgDetailedStreetListCommand(false));
            commandList.execute("StreetListListener#fireTimer");
        }
    }

    public void cancelTimer(Timer timer) {
    }

    public void keyTyped(int n) {
        this.logChannel.log(10000000, 262309, (long)n);
        if (n == 40451) {
            FunctionCounter.getInstance().incCounter(21);
            Navigation.fireModelEvent(n);
        }
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void itemSelected(int n, int n2, int n3) {
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    private static class StreetSection {
        static final int FOLDER_ID_FINAL_DESTINATION = -1;
        static final int COLUMN_ROW_ID = 0;
        static final int COLUMN_FOLDER_ID = 1;
        static final int COLUMN_TYPE = 2;
        static final int COLUMN_LD_OPEN = 3;
        static final int COLUMN_LD_CLOSED = 4;
        static final int COLUMN_LLD = 5;
        static final int COLUMN_DISTANCE = 6;
        static final int COLUMN_STREET = 7;
        static final int COLUMN_ICON = 8;
        static final int TYPE_ITEM = 0;
        static final int TYPE_FOLDER = 1;
        static final int LLD_ITEM = 0;
        static final int LLD_FOLDER_CLOSED = 1;
        static final int LLD_FOLDER_OPEN = 2;
        static final int LLD_SUB_ITEM = 3;
        static final int LLD_FINAL_DEST_TEXT = 4;
        static final int LLD_FINAL_DEST_ICON_TEXT = 5;
        private static int uniqueRowID = 0;
        private NavRouteListData originalData;
        private boolean passed = false;
        private ListCell[] row;
        private ArrayList subitems = null;

        public StreetSection(NavRouteListData navRouteListData, boolean bl) {
            this.originalData = navRouteListData;
            String string = Util.formatDistance(navRouteListData.getStartDistance() - navRouteListData.getEndDistance(), 1);
            String string2 = navRouteListData.getStreetname();
            int n3 = -1;
            int n4 = StreetSection.computeUniqueRowID();
            int n2 = bl ? -1 : navRouteListData.endDistance;
            int n;
            if (bl) {
                Location location = RouteUtil.getCurrentDestination(RouteManager.getInstance().getRoute(0));
                if (location != null) {
                    Title title = new Title(location, false);
                    string2 = title.getDefaultTitle();
                    if (title.hasIcon()) {
                        n3 = Util.resolvePOIIconRessourceID(title.getIconIndex(), title.getSubIndex());
                    }
                } else {
                    Navigation.getLogChannel().log(100000, "StreetSection#StreetSection() - failed to determine current destination!");
                }
                n = n3 == -1 ? 4 : 5;
            } else {
                n = 0;
            }
            this.row = new ListCell[9];
            this.row[6] = new TextListCell(string);
            this.row[7] = new TextListCell(string2);
            this.row[8] = new IconCell(n3);
            this.row[5] = new IntegerListCell(n);
            this.row[0] = new IntegerListCell(n4);
            this.row[2] = new IntegerListCell(0);
            this.row[4] = new IntegerListCell(1);
            this.row[3] = new IntegerListCell(2);
            this.row[1] = new IntegerListCell(n2);
            this.subitems = new ArrayList();
        }

        public StreetSection(NavRouteListData navRouteListData, int n) {
            this.originalData = navRouteListData;
            int n2 = StreetSection.computeUniqueRowID();
            String string = Util.formatDistance(navRouteListData.getStartDistance() - navRouteListData.getEndDistance(), 1);
            String string2 = navRouteListData.getStreetname();
            this.row = new ListCell[9];
            this.row[6] = new TextListCell(string);
            this.row[7] = new TextListCell(string2);
            this.row[5] = new IntegerListCell(3);
            this.row[0] = new IntegerListCell(n2);
            this.row[2] = new IntegerListCell(0);
            this.row[1] = new IntegerListCell(n);
        }

        public boolean isTopLevel() {
            return this.subitems != null;
        }

        public int getFolderID() {
            return ((IntegerListCell)this.row[1]).getValue();
        }

        public int getRowID() {
            return ((IntegerListCell)this.row[0]).getValue();
        }

        public String getStreetName() {
            return ((TextListCell)this.row[7]).getText();
        }

        public String getDistance() {
            return ((TextListCell)this.row[6]).getText();
        }

        public boolean hasChildren() {
            return this.subitems != null && this.subitems.size() > 1;
        }

        public void addLevelTwoSection(StreetSection streetSection) {
            if (this.subitems == null) {
                this.subitems = new ArrayList();
            }
            this.subitems.add(streetSection);
            if (this.subitems.size() > 1) {
                ((IntegerListCell)this.row[2]).setValue(1);
                ((IntegerListCell)this.row[5]).setValue(1);
            } else {
                ((IntegerListCell)this.row[2]).setValue(0);
                ((IntegerListCell)this.row[5]).setValue(0);
            }
        }

        public void addToList(ListModelApp listModelApp) {
            if (!this.passed) {
                listModelApp.addRow(this.row);
                if (this.hasChildren()) {
                    int n = this.subitems.size();
                    for (int i = 0; i < n; ++i) {
                        StreetSection streetSection = (StreetSection)this.subitems.get(i);
                        streetSection.addToList(listModelApp);
                    }
                }
            }
        }

        public boolean actualizeCurrentDistance(int i) {
            boolean z = false;
            if (!this.passed && this.originalData.getEndDistance() >= i) {
                this.passed = true;
                return true;
            }
            if (this.originalData.getEndDistance() <= i && i <= this.originalData.getStartDistance()) {
                String distance = getDistance();
                String distance2 = Util.formatDistance(i - this.originalData.getEndDistance(), 1);
                if (!distance.equals(distance2)) {
                    ((TextListCell) this.row[6]).setText(distance2);
                    z = true;
                }
                if (hasChildren()) {
                    int size = this.subitems.size();
                    for (int i2 = 0; i2 < size; i2++) {
                        StreetSection streetSection = (StreetSection) this.subitems.get(i2);
                        if (streetSection.actualizeCurrentDistance(i)) {
                            z = true;
                        }
                    }
                }
            }
            return z;
        }

        public boolean isMatchingSegmentOfDistance(int n) {
            return this.originalData.getEndDistance() <= n && n <= this.originalData.getStartDistance();
        }

        public String toString() {
            StringBuffer stringBuffer = new StringBuffer();
            boolean bl = this.isTopLevel();
            if (!bl) {
                stringBuffer.append("\t- ");
            }
            stringBuffer.append(this.getDistance());
            stringBuffer.append(' ');
            stringBuffer.append(this.getStreetName());
            stringBuffer.append(' ');
            stringBuffer.append('[').append(this.getRowID()).append(' ').append(this.getFolderID()).append(']');
            if (this.passed) {
                stringBuffer.append(' ');
                stringBuffer.append('*');
            }
            stringBuffer.append('\n');
            if (bl) {
                int n = this.subitems.size();
                for (int i = 0; i < n; ++i) {
                    StreetSection streetSection = (StreetSection)this.subitems.get(i);
                    stringBuffer.append(streetSection);
                }
            }
            return stringBuffer.toString();
        }

        private static int computeUniqueRowID() {
            return uniqueRowID++;
        }

        public static void resetUniqueRowID() {
            uniqueRowID = 0;
        }
    }
}

