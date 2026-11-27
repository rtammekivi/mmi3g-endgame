/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.sds;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ModelGroup;
import de.audi.atip.hmi.modelaccess.HMIModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.LISetCurrentLDCommand;
import de.audi.tghu.navi.app.poi.POIContextManager;
import de.audi.tghu.navi.app.sds.PLFEntry;
import de.audi.tghu.navi.app.sds.POIPLFEntry;
import de.audi.tghu.navi.app.sds.SDSPOINameRow;
import de.audi.tghu.navi.app.slidinglist.poi.DistanceDifferentiationRow;
import de.audi.tghu.navi.app.slidinglist.poi.DistanceUtil;
import de.audi.tghu.navi.app.util.RouteUtil;
import de.audi.tghu.navi.app.util.Util;
import java.util.HashMap;
import org.dsi.ifc.navigation.LIValuelistelement;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.Route;

public class NaviSDSPOIHandler {
    public static final int INPUT_LEVEL_UNKNOWN = -2;
    public static final int INPUT_LEVEL_POIAREA = 0;
    public static final int INPUT_LEVEL_LIST = 1;
    public static final int INPUT_TYPE_DEFAULT = 0;
    public static final int INPUT_TYPE_SHORTCUT = 1;
    private static final int SUBTITLE_TYPE_DEFAULT = 0;
    private static final int SUBTITLE_TYPE_SELECTION = 1;
    private static final int SUBTITLE_TYPE_SHORTCUT = 2;
    private static LogChannel logChannel = Navigation.getSDSLogChannel();
    private static SDSPOINameRow tmpSDSPOINameRow = new SDSPOINameRow();
    private int inputType;
    private NaviModelBank modelBank;
    private HashMap superIconIndexMap;
    private ModelGroup poiPicklistGroup;

    public NaviSDSPOIHandler() {
        this.superIconIndexMap = new HashMap();
        this.inputType = 0;
        this.modelBank = Navigation.getModelBank();
        this.modelBank.navSDSPOIInputlevelChoice.setValue((int)-2);
        this.poiPicklistGroup = new ModelGroup();
        this.poiPicklistGroup.add((HMIModelApp)this.modelBank.navSDSPOICategoryLabel);
        this.poiPicklistGroup.add((HMIModelApp)this.modelBank.navSDSDestPOICatNameSubtitleChoice);
        this.poiPicklistGroup.add((HMIModelApp)this.modelBank.navSDSPOINameList);
    }

    public void showPOIArea(HMIService hMIService) {
        logChannel.log((int)10000000, (int)263918);
        this.setInputLevel((int)0);
        this.modelBank.navSDSPOISyncChoice.setStatus((int)1);
        if (hMIService.getCurrentPopup() != 40004) {
            hMIService.showPopup((int)40004);
        } else {
            Framework.getHMIService().fireSMEvent((int)0, (int)40319);
        }
    }

    public void setInputLevel(int n) {
        logChannel.log((int)10000000, (int)263919, (long)((long)n));
        this.modelBank.navSDSPOIInputlevelChoice.setValue((int)n);
    }

    public int getInputLevel() {
        return this.modelBank.navSDSPOIInputlevelChoice.getValue();
    }

    public void setPOIInputType(int n) {
        this.inputType = n;
    }

    public void leavePOIInput() {
        logChannel.log((int)10000000, (int)263920);
        this.resetSuperIconIndexMap();
        POIContextManager.getInstance().closePOIInput();
        POIContextManager.getInstance().contextLeft((int)2);
        this.modelBank.navSDSPOIInputlevelChoice.setValue((int)-2);
        this.modelBank.navSDSPOISyncChoice.setStatus((int)1);
        Framework.getHMIService().removePopup((int)40004);
    }

    public void resetSuperIconIndexMap() {
        this.superIconIndexMap.clear();
    }

    public void storeSuperIconIndex(String string, int n) {
        logChannel.log((int)10000000, (int)263921, (Object)string, (long)((long)n));
        this.superIconIndexMap.put((Object)string, (Object)new Integer((int)n));
    }

    private int getSuperIconIndex(String string) {
        int n = 0;
        if (this.superIconIndexMap.containsKey((Object)string)) {
            n = ((Integer)this.superIconIndexMap.get((Object)string)).intValue();
        }
        return n;
    }

    public void updateShortcutCategory(int n) {
        logChannel.log((int)10000000, (int)263922, (long)((long)n));
        int n2 = 0;
        switch (n) {
            case 0: {
                n2 = 7;
                break;
            }
            case 1: {
                n2 = 5;
                break;
            }
            case 2: {
                n2 = 1;
                break;
            }
            case 3: {
                n2 = 0;
                break;
            }
            case 4: {
                n2 = 8;
                break;
            }
            case 5: {
                n2 = 4;
                break;
            }
            case 6: {
                n2 = 3;
                break;
            }
            case 7: {
                n2 = 2;
                break;
            }
            case 8: {
                n2 = 6;
                break;
            }
            case 9: {
                n2 = 13;
                break;
            }
            case 10: {
                n2 = 17;
                break;
            }
            case 11: {
                n2 = 15;
                break;
            }
            case 12: {
                n2 = 18;
                break;
            }
            case 13: {
                n2 = 14;
                break;
            }
            case 14: {
                n2 = 11;
                break;
            }
            case 15: {
                n2 = 10;
                break;
            }
            case 16: {
                n2 = 9;
                break;
            }
            case 17: {
                n2 = 16;
                break;
            }
            case 18: {
                n2 = 12;
                break;
            }
            default: {
                logChannel.log((int)10000000, (int)263923, (long)((long)n));
            }
        }
        this.modelBank.navSDSPOIShortcutChoice.setValue((int)n2);
    }

    public CommandList preparePOIModeSet(int n) {
        logChannel.log((int)10000000, (int)263924, (long)((long)n));
        CommandList commandList = null;
        if (n == 7 || n == 3) {
            Route route = RouteManager.getInstance().getCurrentRoute();
            int n2 = RouteUtil.getRouteLength((Route)route);
            if (n2 > 0) {
                Location location = route.getDestinationAtPosition((int)(n2 - 1)).getRouteLocation();
                commandList = new CommandList((int)1);
                commandList.add((Command)new LISetCurrentLDCommand((Location)location));
            } else {
                logChannel.log((int)100000, (int)263925);
            }
        }
        return commandList;
    }

    public void prepareScreenTransition(String string) {
        logChannel.log((int)10000000, (int)263926, (Object)string, (long)((long)this.inputType));
        this.modelBank.navSDSPOISyncChoice.setStatus((int)0);
        Framework.getHMIService().fireSMEvent((int)0, (int)40319);
    }

    public boolean updatePOIPickList(final String s, final PLFEntry[] array, final String s2, final String text) {
        NaviSDSPOIHandler.logChannel.log(10000000, 263927, s, s2, text);
        if (array == null) {
            NaviSDSPOIHandler.logChannel.log(100000, 263928);
            return false;
        }
        int value;
        if (this.inputType == 1) {
            value = 2;
        }
        else if (Util.isEmpty(text)) {
            value = 0;
        }
        else {
            value = 1;
        }
        NaviSDSPOIHandler.logChannel.log(10000000, 263929, text, value);
        this.modelBank.navSDSPOICategoryLabel.setText(text);
        this.modelBank.navSDSDestPOICatNameSubtitleChoice.setValue(value);
        final int superIconIndex = this.getSuperIconIndex(s);
        NaviSDSPOIHandler.logChannel.log(10000000, 263930, superIconIndex);
        final ListModelApp navSDSPOINameList = this.modelBank.navSDSPOINameList;
        navSDSPOINameList.beginTransaction();
        navSDSPOINameList.clear();
        navSDSPOINameList.removeHint(8);
        final int length = array.length;
        if (navSDSPOINameList.getMaxRows() < length) {
            navSDSPOINameList.setMaxRows(length);
        }
        for (int i = 0; i < length; ++i) {
            POIPLFEntry pOIPLFEntry = (POIPLFEntry)array[i];
            this.addRow(navSDSPOINameList, pOIPLFEntry, superIconIndex);
        }
        navSDSPOINameList.endTransaction();
        this.poiPicklistGroup.flush();
        return true;
    }

    public void showPOIPickList() {
        this.setInputLevel((int)1);
        if (this.inputType == 1) {
            logChannel.log((int)10000000, (int)263931);
            Framework.getHMIService().showPopup((int)40004);
        } else {
            int n = this.modelBank.navSDSPOISyncChoice.getStatus();
            if (n == 0) {
                this.modelBank.navSDSPOISyncChoice.setStatus((int)1);
            } else {
                Framework.getHMIService().fireSMEvent((int)0, (int)40319);
            }
        }
    }

    private void addRow(ListModelApp listModelApp, POIPLFEntry pOIPLFEntry, int n) {
        SDSPOINameRow sDSPOINameRow = new SDSPOINameRow((POIPLFEntry)pOIPLFEntry, (int)n);
        listModelApp.addRow(sDSPOINameRow.getCells());
    }

    public boolean hasGeoPositions(int n) {
        ListModelApp listModelApp = this.modelBank.navSDSPOINameList;
        int n2 = Math.min((int)n, (int)listModelApp.getLength());
        boolean bl = true;
        ListCell[] listCellArray = new ListCell[SDSPOINameRow.getMaxColumns()];
        for (int i = 0; bl && i < n2; bl &= tmpSDSPOINameRow.hasValidCoordinates(), ++i) {
            listModelApp.getRow((int)i, listCellArray);
            tmpSDSPOINameRow.setCells(listCellArray);
        }
        return bl;
    }

    public LIValuelistelement[] getGeoPositions(int n) {
        logChannel.log((int)10000000, (int)263932, (long)((long)n));
        ListModelApp listModelApp = this.modelBank.navSDSPOINameList;
        int n2 = Math.min((int)n, (int)listModelApp.getLength());
        LIValuelistelement[] lIValuelistelementArray = new LIValuelistelement[n2];
        ListCell[] listCellArray = new ListCell[SDSPOINameRow.getMaxColumns()];
        for (int i = 0; i < n2; ++i) {
            listModelApp.getRow((int)i, listCellArray);
            tmpSDSPOINameRow.setCells(listCellArray);
            lIValuelistelementArray[i] = new LIValuelistelement();
            lIValuelistelementArray[i].longitude = tmpSDSPOINameRow.getLongitude();
            lIValuelistelementArray[i].latitude = tmpSDSPOINameRow.getLatitude();
        }
        return lIValuelistelementArray;
    }

    public void updateRRDDistances(int[] nArray) {
        logChannel.log((int)1000000, (int)263933, (long)((long)nArray.length));
        ListModelApp listModelApp = this.modelBank.navSDSPOINameList;
        ListCell[] listCellArray = new ListCell[SDSPOINameRow.getMaxColumns()];
        listModelApp.beginTransaction();
        for (int i = 0; i < nArray.length; ++i) {
            listModelApp.getRow((int)i, listCellArray);
            tmpSDSPOINameRow.setCells(listCellArray);
            DistanceUtil.updateRRDfor((DistanceDifferentiationRow)tmpSDSPOINameRow, (int)nArray[i]);
        }
        listModelApp.addHint((int)8);
        listModelApp.endTransaction();
        this.poiPicklistGroup.flush();
    }

    public ListCell[][] getPOINameListCells() {
        int n = this.modelBank.navSDSPOINameList.getLength();
        ListCell[][] listCellArray = new ListCell[n][SDSPOINameRow.getMaxColumns()];
        for (int i = 0; i < n; ++i) {
            this.modelBank.navSDSPOINameList.getRow((int)i, listCellArray[i]);
        }
        return listCellArray;
    }

    public void updatePOINameList(ListCell[][] listCellArray) {
        logChannel.log((int)1000000, (int)263934, (long)((long)listCellArray.length));
        this.modelBank.navSDSPOINameList.beginTransaction();
        int n = this.modelBank.navSDSPOINameList.getLength();
        int n2 = Math.min((int)n, (int)listCellArray.length);
        for (int i = 0; i < n2; ++i) {
            this.modelBank.navSDSPOINameList.setRow((int)i, listCellArray[i]);
        }
        this.modelBank.navSDSPOINameList.addHint((int)8);
        this.modelBank.navSDSPOINameList.endTransaction();
        this.poiPicklistGroup.flush();
    }

    public static int poiModeToPOIInputType(int n) {
        logChannel.log((int)1000000, (int)263935, (long)((long)n));
        switch (n) {
            case 0: {
                return 6;
            }
            case 1: {
                return 7;
            }
            case 2: {
                return 5;
            }
            case 3: {
                return 3;
            }
            case 4: {
                return 0;
            }
            case 5: {
                return 9;
            }
            case 6: {
                return 4;
            }
            case 7: {
                return 4;
            }
        }
        return -1;
    }
}

