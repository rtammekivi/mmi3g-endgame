/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.intercommunication.MapLayoutModelColumnConstants;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.JoystickListener;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.ModelGroup;
import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.modelaccess.RangeModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.metrics.DateMetric;
import de.audi.atip.metrics.Distance;
import de.audi.atip.sysapp.SysApp;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.map.Map;
import de.audi.tghu.navi.app.map.NaviInterface;
import de.audi.tghu.navi.app.util.AdaptiveDateMetrics;
import de.audi.tghu.navi.app.util.LocationFormatter;
import de.audi.tghu.navi.app.util.Util;
import java.util.Date;
import org.dsi.ifc.mapviewer.CPRect;
import org.dsi.ifc.navigation.CalculatedRouteListElement;
import org.dsi.ifc.navigation.Location;
import de.audi.atip.hmi.modelaccess.HMIModelApp;
import de.audi.atip.metrics.Metrics;

class GUIInterface
implements JoystickListener,
RangeListener,
ChoiceListener,
ButtonListener,
ListListener,
MapLayoutModelColumnConstants {
    private static GUIInterface sInstance = null;
    static final int c3DCrosshairOffsetY = 135;
    private final ListModelApp mScreenLayout;
    private final ListModelApp mPopup;
    private final Distance mDistance;
    private final DateMetric mEta;
    private final Distance mMagnificationMetric;
    private final Distance mHeight;
    private final Distance mBlockInRouteDistance;
    private final ChoiceModelApp mMixedListControllerChoice;
    private final ModelGroup mModelGroup;
    private final ModelGroup mTopBarModelGroup;
    private LogChannel mGUILogChannel = Framework.getLogChannel("App.Map.GUI");

    public static synchronized GUIInterface GetInstance() {
        if (sInstance == null) {
            sInstance = new GUIInterface();
        }
        return sInstance;
    }

    private GUIInterface() {
        NaviModelBank naviModelBank = NaviInterface.GetInstance().getNaviModelBank();
        this.mScreenLayout = SysApp.getInstance().getModelBank().naviMapLayoutList;
        naviModelBank.navMapFullscreenChoice.setChoiceListener(this);
        naviModelBank.navMapFullscreenChoice.forceUpdate(true);
        naviModelBank.navMapFullscreenSBRSList.setListListener(this);
        naviModelBank.navMapOrientationChoice.setChoiceListener(this);
        naviModelBank.navMapMagnificationRange.setRangeListener(this);
        this.mMagnificationMetric = new Distance(0.0f, 1);
        naviModelBank.navMapMagnificationMetrics.setMetric(this.mMagnificationMetric);
        naviModelBank.navMapPOIRange.setRangeListener(this);
        naviModelBank.navMapScrollRange.setRangeListener(this);
        naviModelBank.navMapOptMenuButton.setButtonListener(this);
        naviModelBank.navRPBlockReturnButton.setButtonListener(this);
        naviModelBank.navRpBlockStartEndRange.setRangeListener(this);
        naviModelBank.navRpBlockStartEndRange.setLimits(0, 8, 1);
        naviModelBank.navRpBlockStartEndRange.setValue(4);
        naviModelBank.navRpBlockStartEndRange.setPressed(true);
        naviModelBank.navMapRCCIEnterButton.setButtonListener(this);
        naviModelBank.navMapFullscreenReturnButton.setButtonListener(this);
        naviModelBank.infoTrafficFlowReturnButton.setButtonListener(this);
        naviModelBank.navMapSelFollowupAsDestinationButton.setButtonListener(this);
        naviModelBank.navMapSelFollowupPosSingleButton.setButtonListener(this);
        naviModelBank.navMapSelFollowupPosMultiButton.setButtonListener(this);
        naviModelBank.navMapSelFollowupCallButton.setButtonListener(this);
        naviModelBank.navMapSelFollowupInformationButton.setButtonListener(this);
        naviModelBank.navMapSelFollowupPOIDataList.setMaxColumns(1);
        naviModelBank.navMapSelFollowupPOIDataList.setMaxRows(2);
        naviModelBank.navSetupMapColorChoice.setChoiceListener(this);
        naviModelBank.navSetupMapOrientationChoice.setChoiceListener(this);
        naviModelBank.navSetupZoomChoice.setChoiceListener(this);
        naviModelBank.navSetupMapTypeChoice.setChoiceListener(this);
        naviModelBank.navSetupMapTypeBasicChoice.setChoiceListener(this);
        naviModelBank.navSetupMainAddInfosChoice.setChoiceListener(this);
        naviModelBank.navSetupMainMapContentButton.setButtonListener(this);
        naviModelBank.navSetupMapSidebarRange.setRangeListener(this);
        naviModelBank.navSetupMapSidebarRange.setPressed(true);
        naviModelBank.navSetupMapSidemenuChoice.setChoiceListener(this);
        naviModelBank.navSetupPosMenuPlaceInMapButton.setButtonListener(this);
        naviModelBank.navMapMixedListControllerChoice.setChoiceListener(this);
        SysApp.getInstance().getModelBank().navMapDisplayControllerChoice.setChoiceListener(this);
        this.mPopup = naviModelBank.navMapInfoTextList;
        this.mPopup.setMaxColumns(9);
        this.mPopup.setMaxRows(1);
        this.mPopup.addRow(new ListCell[]{new TextListCell(""), new IntegerListCell(0), new IntegerListCell(0), new IntegerListCell(0), new IntegerListCell(0), new IntegerListCell(0), new IntegerListCell(0), new IntegerListCell(0), new IntegerListCell(0)});
        this.mDistance = new Distance(0.0f, 1);
        this.mEta = new AdaptiveDateMetrics(new Date(), 1);
        this.mHeight = new Distance(0.0f, 1);
        this.mBlockInRouteDistance = new Distance(0.0f, 1);
        this.mMixedListControllerChoice = naviModelBank.navMapMixedListControllerChoice;
        this.mMixedListControllerChoice.forceUpdate(true);
        this.mMixedListControllerChoice.setValue(2);
        this.mMixedListControllerChoice.setStatus(0);
        naviModelBank.navMapSidebarDistanceMetrics.setMetric(this.mDistance);
        naviModelBank.navMapSidebarDistanceClockMetrics.setMetric(this.mEta);
        naviModelBank.navMapSidebarHeightMetrics.setMetric(this.mHeight);
        naviModelBank.navRpBlockDistanceMetrics.setMetric(this.mBlockInRouteDistance);
        this.mModelGroup = new ModelGroup();
        this.mModelGroup.add(naviModelBank.navMapSidebarDistanceMetrics);
        this.mModelGroup.add(naviModelBank.navMapSidebarDistanceClockMetrics);
        this.mModelGroup.add(this.mMixedListControllerChoice);
        this.mTopBarModelGroup = new ModelGroup();
        this.mTopBarModelGroup.add(naviModelBank.navMapFullscreenTopbarLatitudeLabel);
        this.mTopBarModelGroup.add(naviModelBank.navMapFullscreenTopbarLongitudeLabel);
        naviModelBank.navMapFullscreenSBRSList.beginTransaction();
        naviModelBank.navMapFullscreenSBRSList.clear();
        naviModelBank.navMapFullscreenSBRSList.setMaxColumns(10);
        for (int i = 0; i < 3; ++i) {
            ListCell[] listCellArray = new ListCell[10];
            listCellArray[0] = new IntegerListCell(0);
            listCellArray[1] = new LongListCell(0L);
            listCellArray[2] = new IntegerListCell(0);
            listCellArray[3] = new IntegerListCell(0);
            listCellArray[4] = new IntegerListCell(0);
            listCellArray[5] = new IntegerListCell(0);
            listCellArray[6] = new IntegerListCell(0);
            listCellArray[7] = new IntegerListCell(0);
            listCellArray[8] = new IntegerListCell(0);
            listCellArray[9] = new IntegerListCell(0);
            naviModelBank.navMapFullscreenSBRSList.addRow(listCellArray);
        }
        naviModelBank.navMapFullscreenSBRSList.endTransaction();
    }

    void fireModelEvent(int n) {
        HMIModel hMIModel = NaviInterface.GetInstance().getNaviModelBank().getModel(n);
        if (hMIModel != null) {
            hMIModel.fireEvent(0);
        } else {
            this.mGUILogChannel.log(10000, 263345, (long)n);
        }
    }

    void controlMixedListNoUpdate(int n) {
        this.mMixedListControllerChoice.setValue(n);
    }

    void controlMixedList(int n) {
        this.controlMixedListNoUpdate(n);
        this.mModelGroup.flush();
    }

    void openSidebar() {
        NaviInterface.GetInstance().getNaviModelBank().navMapFullscreenChoice.setValue(1);
    }

    void closeSidebar() {
        NaviInterface.GetInstance().getNaviModelBank().navMapFullscreenChoice.setValue(0);
    }

    void setPressed(int n, boolean bl) {
        RangeModelApp rangeModelApp = (RangeModelApp)((Object)NaviInterface.GetInstance().getNaviModelBank().getModel(n));
        if (rangeModelApp != null) {
            rangeModelApp.setPressed(bl);
        } else {
            this.mGUILogChannel.log(10000, 263346, (long)n);
        }
    }

    void setCursorForPOIMap(int n) {
        NaviInterface.GetInstance().getNaviModelBank().navMapFullscreenSidebarCursorPosChoice.setValue(n);
    }

    void switchToLeftSidebar() {
        this.mGUILogChannel.log(1000000, 263347);
        NaviInterface.GetInstance().getNaviModelBank().navMapRouteSelectionRange.setStatus(1);
    }

    void switchToRightSidebar() {
        this.mGUILogChannel.log(1000000, 263348);
        NaviInterface.GetInstance().getNaviModelBank().navMapRouteSelectionRange.setStatus(0);
    }

    void showPopup(String string, int n, int n2, int n3, CPRect cPRect) {
        TextListCell textListCell = (TextListCell)this.mPopup.getCell(0, 0);
        textListCell.setText(string);
        IntegerListCell integerListCell = (IntegerListCell)this.mPopup.getCell(0, 1);
        integerListCell.setValue((cPRect != null ? cPRect.getKordX() : n2) - 50);
        integerListCell = (IntegerListCell)this.mPopup.getCell(0, 2);
        integerListCell.setValue((cPRect != null ? cPRect.getKordY() : n3) - 50);
        integerListCell = (IntegerListCell)this.mPopup.getCell(0, 4);
        integerListCell.setValue(n);
        integerListCell = (IntegerListCell)this.mPopup.getCell(0, 5);
        integerListCell.setValue(cPRect != null ? cPRect.getKordX() : n2);
        integerListCell = (IntegerListCell)this.mPopup.getCell(0, 6);
        integerListCell.setValue(cPRect != null ? cPRect.getKordY() : n3);
        integerListCell = (IntegerListCell)this.mPopup.getCell(0, 7);
        integerListCell.setValue(cPRect != null ? cPRect.getDiffX() : 0);
        integerListCell = (IntegerListCell)this.mPopup.getCell(0, 8);
        integerListCell.setValue(cPRect != null ? cPRect.getDiffY() : 0);
        integerListCell = (IntegerListCell)this.mPopup.getCell(0, 3);
        integerListCell.setValue(1);
        this.mPopup.setCell(0, 3, integerListCell);
    }

    void hidePopup() {
        IntegerListCell integerListCell = (IntegerListCell)this.mPopup.getCell(0, 3);
        integerListCell.setValue(0);
        this.mPopup.setCell(0, 3, integerListCell);
    }

    private void updateCell(IntegerListCell integerListCell, int n) {
        int n2 = integerListCell.getValue();
        if (n2 != n) {
            integerListCell.setValue(n);
        }
    }

    void setAltRouteParameters(CalculatedRouteListElement[] calculatedRouteListElementArray) {
        NaviModelBank naviModelBank = NaviInterface.GetInstance().getNaviModelBank();
        ListModelApp listModelApp = naviModelBank.navMapFullscreenSBRSList;
        listModelApp.beginTransaction();
        this.mGUILogChannel.log(1000000, 263349);
        int n = 0;
        if (calculatedRouteListElementArray != null) {
            n = calculatedRouteListElementArray.length;
        }
        for (int i = 0; i < 3; ++i) {
            ListCell[] listCellArray;
            LongListCell longListCell;
            listCellArray = new ListCell[10];
            listModelApp.getRow(i, listCellArray);
            if (i < n && (calculatedRouteListElementArray[i].getCalculationState() == 2 || calculatedRouteListElementArray[i].getCalculationState() == 3)) {
                this.updateCell((IntegerListCell)listCellArray[0], (int)calculatedRouteListElementArray[i].getDistance());
                this.mGUILogChannel.log(1000000, 263350, calculatedRouteListElementArray[i].getDistance() / 1000L, (long)i);
                longListCell = (LongListCell)listCellArray[1];
                SysApp.getInstance();
                long l = SysApp.getCurrentTime() + calculatedRouteListElementArray[i].getEta();
                if (longListCell.getValue() != l) {
                    longListCell.setValue(l);
                }
                this.mGUILogChannel.log(1000000, 263351, calculatedRouteListElementArray[i].getEta() / 60000L, (long)i);
                this.updateCell((IntegerListCell)listCellArray[2], calculatedRouteListElementArray[i].getTollLength() > 0L ? 1 : 0);
                this.updateCell((IntegerListCell)listCellArray[3], calculatedRouteListElementArray[i].hasTunnel ? 1 : 0);
                this.updateCell((IntegerListCell)listCellArray[4], calculatedRouteListElementArray[i].hasFerry ? 1 : 0);
                this.updateCell((IntegerListCell)listCellArray[5], calculatedRouteListElementArray[i].hasCarTrain ? 1 : 0);
                this.updateCell((IntegerListCell)listCellArray[6], calculatedRouteListElementArray[i].isTimeRestricted ? 1 : 0);
                this.updateCell((IntegerListCell)listCellArray[7], calculatedRouteListElementArray[i].isSeasonalRestricted ? 1 : 0);
                this.updateCell((IntegerListCell)listCellArray[8], calculatedRouteListElementArray[i].getMotorwayLength() > 0L ? 1 : 0);
                this.updateCell((IntegerListCell)listCellArray[9], calculatedRouteListElementArray[i].isNeedsVignette() ? 1 : 0);
            } else {
                this.updateCell((IntegerListCell)listCellArray[0], -1);
                longListCell = (LongListCell)listCellArray[1];
                longListCell.setValue(0L);
                this.updateCell((IntegerListCell)listCellArray[2], 0);
                this.updateCell((IntegerListCell)listCellArray[3], 0);
                this.updateCell((IntegerListCell)listCellArray[4], 0);
                this.updateCell((IntegerListCell)listCellArray[5], 0);
                this.updateCell((IntegerListCell)listCellArray[6], 0);
                this.updateCell((IntegerListCell)listCellArray[7], 0);
                this.updateCell((IntegerListCell)listCellArray[8], 0);
                this.updateCell((IntegerListCell)listCellArray[9], 0);
            }
            listModelApp.setRow(i, listCellArray);
        }
        listModelApp.endTransaction();
    }

    void updateChoiceValue(int n, int n2) {
        ((ChoiceModelApp)((Object)NaviInterface.GetInstance().getNaviModelBank().getModel(n))).setValue(n2);
    }

    void enablePOIInfo(boolean bl) {
        NaviInterface.GetInstance().getNaviModelBank().navMapPOIRange.setStatus(bl ? 1 : 0);
    }

    void enableScrollInfo(boolean bl) {
        NaviInterface.GetInstance().getNaviModelBank().navMapScrollRange.setStatus(bl ? 1 : 0);
    }

    void setMagnificationLimits(int n, int n2) {
        this.mGUILogChannel.log(10000000, 263352, (long)n, (long)n2);
        NaviInterface.GetInstance().getNaviModelBank().navMapMagnificationRange.setLimits(n, n2, 1);
    }

    void setMagnification(int n) {
        this.mGUILogChannel.log(10000000, 263353, (long)n);
        if (n < 0) {
            return;
        }
        NaviInterface.GetInstance().getNaviModelBank().navMapMagnificationRange.setValue(n);
        float f = Map.GetInstance().getActiveContext().getZoomList()[n] / 100000.0f;
        this.mMagnificationMetric.setValue(f);
        NaviInterface.GetInstance().getNaviModelBank().navMapMagnificationMetrics.setMetric(this.mMagnificationMetric);
    }

    void setRotation(int n) {
        NaviInterface.GetInstance().getNaviModelBank().navMapOrientationChoice.setValue(n & 0xFFFE);
    }

    void enableOrientation(boolean bl) {
        NaviInterface.GetInstance().getNaviModelBank().navMapOrientationChoice.setStatus(bl ? 1 : 0);
    }

    void setDestDistanceNoUpdate(final boolean b, final long n) {
        final int n2 = b ? 1 : 3;
        if (n2 != NaviInterface.GetInstance().getNaviModelBank().navMapSidebarDistanceMetrics.getStatus()) {
            NaviInterface.GetInstance().getNaviModelBank().navMapSidebarDistanceMetrics.setStatus(n2);
            NaviInterface.GetInstance().getNaviModelBank().navMapSidebarDistanceClockMetrics.setStatus(n2);
        }
        this.mDistance.setValue(n / 1000.0f);
        NaviInterface.GetInstance().getNaviModelBank().navMapSidebarDistanceMetrics.setMetric(this.mDistance);
    }

    void clearDestDistance() {
        this.setDestDistanceNoUpdate(false, 0L);
        this.mModelGroup.flush();
    }

    void setETA(long l) {
        this.mEta.setDate(l);
        NaviInterface.GetInstance().getNaviModelBank().navMapSidebarDistanceClockMetrics.setMetric(this.mEta);
        this.mModelGroup.flush();
    }

    void setHeight(int n) {
        this.mHeight.setValue((float)n / 1000.0f);
        NaviInterface.GetInstance().getNaviModelBank().navMapSidebarHeightMetrics.setMetric(this.mHeight);
    }

    void showMapLocationFollowup(Location location) {
        NaviModelBank naviModelBank = NaviInterface.GetInstance().getNaviModelBank();
        int n = location.getType();
        boolean bl = Util.isHURegion(1);
        if (n == 32768) {
            String string = LocationFormatter.formatPOIName(location);
            String string2 = LocationFormatter.formatCityZipTextfield(location);
            String string3 = LocationFormatter.formatStreetHousenumber(location);
            String string4 = LocationFormatter.formatPhonenumber(location);
            int n2 = LocationFormatter.getIconRessourceID(location);
            String string5 = location.getURLAddress();
            int n3 = !Util.isEmpty(string5) ? 1 : 0;
            naviModelBank.navMapSelFollowupPOIIconChoice.setValue(n2);
            naviModelBank.navMapSelFollowupPOINameLabel.setText(string);
            naviModelBank.navMapSelFollowupPOIDataList.beginTransaction();
            naviModelBank.navMapSelFollowupPOIDataList.clear();
            if (bl) {
                if (!Util.isEmpty(string3)) {
                    naviModelBank.navMapSelFollowupPOIDataList.addRow(new TextListCell(string3));
                }
                naviModelBank.navMapSelFollowupPOIDataList.addRow(new TextListCell(string2));
            } else {
                naviModelBank.navMapSelFollowupPOIDataList.addRow(new TextListCell(string2));
                naviModelBank.navMapSelFollowupPOIDataList.addRow(new TextListCell(string3));
            }
            naviModelBank.navMapSelFollowupPOIDataList.endTransaction();
            naviModelBank.navMapSelFollowupPOITelLabel.setText(string4);
            naviModelBank.navMapSelFollowupPOITravelguideAvailableChoice.setValue(n3);
            naviModelBank.navMapFollowupTypeChoice.setValue(1);
        } else {
            String string = location.getCountryAbbreviation();
            String string6 = LocationFormatter.formatCity(location);
            String string7 = LocationFormatter.formatStreet(location);
            String string8 = LocationFormatter.formatLongitude(location);
            String string9 = LocationFormatter.formatLatitude(location);
            StringBuffer stringBuffer = new StringBuffer();
            if (bl) {
                if (!Util.isEmpty(string7)) {
                    stringBuffer.append(string7).append(", ");
                }
                if (!Util.isEmpty(string6)) {
                    stringBuffer.append(string6);
                }
            } else {
                if (!Util.isEmpty(string)) {
                    stringBuffer.append("(");
                    stringBuffer.append(string);
                    stringBuffer.append(") ");
                }
                if (!Util.isEmpty(string6)) {
                    stringBuffer.append(string6);
                }
                if (!Util.isEmpty(string7)) {
                    stringBuffer.append(", ").append(string7);
                }
            }
            naviModelBank.navMapSelFollowupNameLabel.setText(stringBuffer.toString());
            naviModelBank.navMapSelFollowupLongLabel.setText(string8);
            naviModelBank.navMapSelFollowupLatLabel.setText(string9);
            naviModelBank.navMapFollowupTypeChoice.setValue(0);
        }
    }

    void setBlockInRouteData(String string, long l) {
        NaviModelBank naviModelBank = NaviInterface.GetInstance().getNaviModelBank();
        naviModelBank.navRpBlockTopbarLabel.setText(string);
        this.mBlockInRouteDistance.setValue((float)l / 1000.0f);
        naviModelBank.navRpBlockDistanceMetrics.setMetric(this.mBlockInRouteDistance);
    }

    void leaveBlockInRouteScreen(boolean bl) {
        NaviModelBank naviModelBank = NaviInterface.GetInstance().getNaviModelBank();
        if (bl) {
            naviModelBank.navRpBlockStartEndRange.fireEvent(0);
        } else {
            naviModelBank.navRPBlockReturnButton.fireEvent(0);
        }
    }

    void setMapFollowUpRouteNavigable(boolean bl) {
        NaviModelBank naviModelBank = NaviInterface.GetInstance().getNaviModelBank();
        naviModelBank.navMapFollowupValidDestinationChoice.setValue(bl ? 1 : 0);
    }

    void setSidebarBlockChoice(int n) {
        NaviModelBank naviModelBank = NaviInterface.GetInstance().getNaviModelBank();
        naviModelBank.navRPBlockSidebarChoice.setValue(n);
    }

    void setTopBarVisible(boolean bl) {
        NaviModelBank naviModelBank = NaviInterface.GetInstance().getNaviModelBank();
        naviModelBank.navMapFullscreenTopbarVisibleChoice.setValue(bl ? 1 : 0);
    }

    void setCrosshairCoordinates(String string, String string2) {
        NaviModelBank naviModelBank = NaviInterface.GetInstance().getNaviModelBank();
        naviModelBank.navMapFullscreenTopbarLatitudeLabel.setText(string);
        naviModelBank.navMapFullscreenTopbarLongitudeLabel.setText(string2);
        this.mTopBarModelGroup.flush();
    }

    protected int getScreenWidth() {
        return ((IntegerListCell)this.mScreenLayout.getCell(0, 0)).getValue();
    }

    protected int getScreenHeight() {
        return ((IntegerListCell)this.mScreenLayout.getCell(0, 1)).getValue();
    }

    int getStatusBarHeight() {
        return ((IntegerListCell)this.mScreenLayout.getCell(0, 2)).getValue();
    }

    int getSideBarWidth() {
        return ((IntegerListCell)this.mScreenLayout.getCell(0, 3)).getValue();
    }

    int getSideBarWidthAR() {
        return ((IntegerListCell)this.mScreenLayout.getCell(0, 5)).getValue();
    }

    int getMixedListOffset() {
        return ((IntegerListCell)this.mScreenLayout.getCell(0, 6)).getValue();
    }

    public void stickN(int n) {
        this.mGUILogChannel.log(10000000, 263354, (long)n);
        Map.GetInstance().getActiveContext().joystick(n, 0);
    }

    public void stickNW(int n) {
        this.mGUILogChannel.log(10000000, 263355, (long)n);
        Map.GetInstance().getActiveContext().joystick(n, 315);
    }

    public void stickW(int n) {
        this.mGUILogChannel.log(10000000, 263356, (long)n);
        Map.GetInstance().getActiveContext().joystick(n, 270);
    }

    public void stickSW(int n) {
        this.mGUILogChannel.log(10000000, 263357, (long)n);
        Map.GetInstance().getActiveContext().joystick(n, 225);
    }

    public void stickS(int n) {
        this.mGUILogChannel.log(10000000, 263358, (long)n);
        Map.GetInstance().getActiveContext().joystick(n, 180);
    }

    public void stickSE(int n) {
        this.mGUILogChannel.log(10000000, 263359, (long)n);
        Map.GetInstance().getActiveContext().joystick(n, 135);
    }

    public void stickE(int n) {
        this.mGUILogChannel.log(10000000, 263360, (long)n);
        Map.GetInstance().getActiveContext().joystick(n, 90);
    }

    public void stickNE(int n) {
        this.mGUILogChannel.log(10000000, 263361, (long)n);
        Map.GetInstance().getActiveContext().joystick(n, 45);
    }

    public void stickIdle(int n) {
        this.mGUILogChannel.log(10000000, 263362, (long)n);
        Map.GetInstance().getActiveContext().joystick(n, -1);
    }

    public void itemReleased(int n, int n2, int n3) {
        this.mGUILogChannel.log(10000000, 263363, (long)n, (long)n2);
        Map.GetInstance().getActiveContext().itemReleased(n, n2);
    }

    public void itemFocused(int n, int n2, int n3) {
        this.mGUILogChannel.log(10000000, 263364, (long)n, (long)n2);
        Map.GetInstance().getActiveContext().itemFocused(n, n2);
    }

    public void itemSelected(int n, int n2, int n3) {
        this.mGUILogChannel.log(10000000, 263365, (long)n, (long)n2);
        Map.GetInstance().getActiveContext().itemSelected(n, n2);
    }

    public void keyPressed(int n) {
        this.mGUILogChannel.log(10000000, 263366, (long)n);
        Map.GetInstance().getActiveContext().keyPressed(n);
    }

    public void keyReleased(int n) {
        this.mGUILogChannel.log(10000000, 263367, (long)n);
        Map.GetInstance().getActiveContext().keyReleased(n);
    }

    public void keyTyped(int n) {
        this.mGUILogChannel.log(10000000, 263368, (long)n);
        Map.GetInstance().getActiveContext().keyTyped(n);
    }

    public void decrement(int n, int n2) {
        this.mGUILogChannel.log(10000000, 263369, (long)n, (long)n2);
        Map.GetInstance().getActiveContext().increment(n, -n2);
    }

    public void increment(int n, int n2) {
        this.mGUILogChannel.log(10000000, 263370, (long)n, (long)n2);
        Map.GetInstance().getActiveContext().increment(n, n2);
    }
}

