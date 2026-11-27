/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.IconCell;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.SpellerListener;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DMLastDestinationsDeleteAll;
import de.audi.tghu.navi.app.command.DMLastDestinationsDeleteCommand;
import de.audi.tghu.navi.app.command.DMLastDestinationsGetCommand;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.LISetCurrentLDCommand;
import de.audi.tghu.navi.app.command.RGStopGuidanceCommand;
import de.audi.tghu.navi.app.command.RmMakeRoutePersistentCommand;
import de.audi.tghu.navi.app.command.sds.SDSLoadingDestinationCommand;
import de.audi.tghu.navi.app.command.storage.RmRouteAddCommand;
import de.audi.tghu.navi.app.command.storage.RmRouteDeleteAllCommand;
import de.audi.tghu.navi.app.command.storage.RmRouteDeleteCommand;
import de.audi.tghu.navi.app.command.storage.RmRouteGet;
import de.audi.tghu.navi.app.li.AddressInputManager;
import de.audi.tghu.navi.app.li.aih.AddressInputHandler;
import de.audi.tghu.navi.app.li.aih.SDSDestinationAIH;
import de.audi.tghu.navi.app.util.FunctionCounter;
import de.audi.tghu.navi.app.util.RouteUtil;
import de.audi.tghu.navi.app.util.Title;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.LDListElement;
import org.dsi.ifc.navigation.NavRmRouteListData;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteOptions;

public class StoredListener
implements ListListener,
ButtonListener,
SpellerListener {
    private static LogChannel logChannel;

    StoredListener() {
        logChannel = Navigation.getLogChannel();
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.memLastDestList.setMaxRows(20);
        naviModelBank.memLastDestDeleteList.setMaxRows(20);
        naviModelBank.navMemRouteLoadList.setMaxRows(20);
        naviModelBank.navMemRouteDelList.setMaxRows(20);
    }

    public void updateDmLastDestinationsList(LDListElement[] lDListElementArray) {
        NaviModelBank naviModelBank = Navigation.getModelBank();
        int n = lDListElementArray != null && lDListElementArray.length > 0 ? 1 : 0;
        Navigation.getModelBank().navMemoryLastDestinationListEnabledChoice.setValue(n);
        int n2 = lDListElementArray.length > 20 ? 20 : lDListElementArray.length;
        logChannel.log(10000000, 262410, (long)n2);
        naviModelBank.memLastDestList.beginTransaction();
        naviModelBank.memLastDestDeleteList.beginTransaction();
        naviModelBank.memLastDestList.clear();
        naviModelBank.memLastDestDeleteList.clear();
        for (int i = 0; i < n2; ++i) {
            String string = lDListElementArray[i].getTitle();
            if (!Util.isEmpty(string)) {
                Title title = new Title(string);
                logChannel.log(10000000, 262411, (Object)title, (long)i);
                IconCell iconCell = null;
                TextListCell textListCell = new TextListCell(title.getDefaultTitle());
                IntegerListCell integerListCell = null;
                LongListCell longListCell = new LongListCell(lDListElementArray[i].getId());
                if (title.hasIcon()) {
                    int n3 = Util.resolvePOIIconRessourceID(title.getIconIndex(), title.getSubIndex());
                    if (n3 != -1) {
                        iconCell = new IconCell(n3);
                    } else {
                        logChannel.log(100000, "StoredListener#updateDmLastDestinationsList() - failed to resolve icon for %1", (Object)title);
                    }
                }
                integerListCell = new IntegerListCell(iconCell != null ? 1 : 0);
                ListCell[] listCellArray = new ListCell[]{iconCell, textListCell, integerListCell, longListCell};
                naviModelBank.memLastDestList.addRow(listCellArray);
                naviModelBank.memLastDestDeleteList.addRow(listCellArray);
                continue;
            }
            logChannel.log(10000000, 262412, (Object)string, (long)i);
        }
        naviModelBank.memLastDestDeleteList.endTransaction();
        naviModelBank.memLastDestList.endTransaction();
    }

    public void updateRmRoutesTourplan(NavRmRouteListData[] navRmRouteListDataArray) {
        NaviModelBank naviModelBank = Navigation.getModelBank();
        int n = navRmRouteListDataArray != null && navRmRouteListDataArray.length > 0 ? 1 : 0;
        naviModelBank.navMemoryRouteListEnabledChoice.setValue(n);
        naviModelBank.navMemRouteLoadList.setStatus(0);
        naviModelBank.navMemRouteDelList.setStatus(0);
        int n2 = navRmRouteListDataArray.length > 20 ? 20 : navRmRouteListDataArray.length;
        logChannel.log(10000000, 262413, (long)n2);
        naviModelBank.navMemRouteLoadList.beginTransaction();
        naviModelBank.navMemRouteDelList.beginTransaction();
        naviModelBank.navMemRouteLoadList.clear();
        naviModelBank.navMemRouteDelList.clear();
        for (int i = 0; i < n2; ++i) {
            String string = navRmRouteListDataArray[i].getName();
            long l = navRmRouteListDataArray[i].getRouteId();
            logChannel.log(10000000, 262414, (Object)string, l, (long)i);
            naviModelBank.navMemRouteLoadList.addRow(new ListCell[]{new TextListCell(string), new LongListCell(l)});
            naviModelBank.navMemRouteDelList.addRow(new ListCell[]{new TextListCell(string), new LongListCell(l)});
        }
        naviModelBank.navMemRouteLoadList.endTransaction();
        naviModelBank.navMemRouteDelList.endTransaction();
        naviModelBank.navMemRouteLoadList.setStatus(1);
        naviModelBank.navMemRouteDelList.setStatus(1);
    }

    public void itemSelected(final int n, final int n2, final int n3) {
        StoredListener.logChannel.log(10000000, 262415, n, n2);
        CommandList list = null;
        long value;
        ListModelApp memLastDestList;
        switch (n) {
            case 40048: {
                FunctionCounter.getInstance().incCounter(12);
                memLastDestList = Navigation.getModelBank().memLastDestList;
                value = ((LongListCell)memLastDestList.getCell(n2, 3)).getValue();
                list = new CommandList(1);
                list.add(new DMLastDestinationsDeleteCommand(value));
                list.execute("StoredListener#itemSelected.MEM_LAST_DEST_DELETE_LIST");
                if (memLastDestList.getLength() <= 1) {
                    Navigation.fireModelEvent(n);
                    break;
                }
                break;
            }
            case 40047: {
                if (!Navigation.getInstance().getSdsHandler().triggerEntrySelected()) {
                    value = ((LongListCell)Navigation.getModelBank().memLastDestList.getCell(n2, 3)).getValue();
                    FunctionCounter.getInstance().incCounter(11);
                    Navigation.getInstance().getSdsHandler().setLoadingDestination(true);
                    list = new CommandList(0);
                    list.add(AddressInputManager.getInstance().abortAddressInput(false));
                    list.add(new DMLastDestinationsGetCommand(value));
                    list.add(new LISetCurrentLDCommand() {
                        public void execute() {
                            this.setLocation(DSIResponseContainer.getInstance().getDmLastDestination());
                            super.execute();
                        }
                    });
                    AddressInputHandler addressInputHandler = null;
                    if (Navigation.getInstance().getSdsHandler().isSDSActive()) {
                        addressInputHandler = new SDSDestinationAIH(false);
                    }
                    else {
                        addressInputHandler = RouteManager.getInstance().createAddressInputHandler(true);
                    }
                    list.add(AddressInputManager.getInstance().acceptCurrentInput(addressInputHandler));
                    list.add(new SDSLoadingDestinationCommand(false));
                    list.execute("StoredListener#itemSelected.MEM_LAST_DEST_LIST");
                    Navigation.getModelBank().memLastDestList.fireEvent(0);
                    break;
                }
                StoredListener.logChannel.log(10000000, 262416);
                break;
            }
            case 40364: {
                FunctionCounter.getInstance().incCounter(15);
                list = new CommandList(0);
                list.add(new RmRouteGet(1, DSIResponseContainer.getInstance().getRmRoutesTourplan()[n2].getRouteId()));
                if (DSIResponseContainer.getInstance().isRgActive()) {
                    list.add(new RGStopGuidanceCommand());
                }
                list.add(new Command("StoredListener#itemSelected(MEM_ROUTE_LOAD)") {
                    public void execute() {
                        final CommandList list = new CommandList();
                        final Route rmRouteGet = DSIResponseContainer.getInstance().getRmRouteGet();
                        final int routeLength = RouteUtil.getRouteLength(rmRouteGet);
                        final RouteOptions configuredRouteOptions = HMIListenerManager.getInstance().getRouteListener().getConfiguredRouteOptions();
                        for (int i = 0; i < routeLength; ++i) {
                            rmRouteGet.getDestinationAtPosition(i).setRouteOptions(configuredRouteOptions);
                        }
                        Navigation.getModelBank().navDestFormStartEnabledChoice.setValue((routeLength > 0) ? 1 : 0);
                        list.add(new RmMakeRoutePersistentCommand(rmRouteGet));
                        if (routeLength > 0) {
                            list.add(new LISetCurrentLDCommand(rmRouteGet.getDestinationAtPosition(0).getRouteLocation()));
                        }
                        this.getCommandList().commandFinishedWithPostSequence(list);
                    }
                });
                list.execute("StoredListener.itemSelected.NAV_MEM_ROUTE_LOAD_LIST");
                Navigation.getModelBank().navMemRouteLoadList.fireEvent(0);
                break;
            }
            case 40363: {
                FunctionCounter.getInstance().incCounter(17);
                list = new CommandList(0);
                list.add(new RmRouteDeleteCommand(1, DSIResponseContainer.getInstance().getRmRoutesTourplan()[n2].getRouteId()));
                list.execute("StoredListener#itemSelected.NAV_MEM_ROUTE_DEL_LIST");
                Navigation.getModelBank().navMemRouteDelList.fireEvent(0);
                break;
            }
            default: {
                StoredListener.logChannel.log(100000, 262417, n);
                break;
            }
        }
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
        switch (n) {
            case 40365: {
                String string;
                FunctionCounter.getInstance().incCounter(16);
                string = Navigation.getModelBank().navMemRouteSaveSpeller.getText();
                RouteManager.getInstance().getCurrentRoute().routename = string;
                if (!this.routeExistWithTitle(string)) {
                    RouteManager.getInstance().getCurrentRoute().routeID = -1L;
                }
                CommandList commandList = new CommandList(0);
                commandList.add(new RmRouteAddCommand(1, RouteManager.getInstance().getCurrentRoute(), string));
                commandList.execute("StoredListener#keyTyped.NAV_MEM_ROUTE_SAVE_SPELLER");
                Navigation.getModelBank().navMemRouteSaveSpeller.clear();
                Navigation.fireModelEvent(40365);
                break;
            }
            case 40369: {
                Navigation.fireModelEvent(40369);
                break;
            }
            default: {
                logChannel.log(10000, 262419, (long)n);
            }
        }
    }

    public void textChanged(int n, String string) {
    }

    public void commandPressed(int n, int n2) {
    }

    private boolean routeExistWithTitle(String string) {
        NavRmRouteListData[] navRmRouteListDataArray = DSIResponseContainer.getInstance().getRmRoutesTourplan();
        if (navRmRouteListDataArray != null) {
            for (int i = 0; i < navRmRouteListDataArray.length; ++i) {
                if (navRmRouteListDataArray[i].getName().equals(string)) {
                    return true;
                }
            }
        }
        return false;
    }

    public void deleteLastDestinations() {
        CommandList commandList = new CommandList();
        commandList.add(new DMLastDestinationsDeleteAll());
        commandList.execute("StoredListener#deleteLastDestinations");
    }

    public void deleteRouteplan() {
        CommandList commandList = new CommandList();
        commandList.add(new RmRouteDeleteAllCommand(1));
        commandList.execute("StoredListener#deleteRouteplan");
    }

    public void resetMemory() {
        this.deleteLastDestinations();
        this.deleteRouteplan();
    }
}

