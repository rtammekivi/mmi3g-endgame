/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.hmi.evolution;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.BufferedListModel;
import de.audi.atip.hmi.model.ButtonModel;
import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.model.LabelModel;
import de.audi.atip.hmi.model.RangeModel;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.HMIView;
import de.audi.atip.hmi.view.Screen;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.fwhmi.HMITerminalRegistry;
import de.audi.tghu.hmi.view.ATIPFont;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ActionWidget;
import de.audi.tghu.hmi.view.CheckBoxWidget;
import de.audi.tghu.hmi.view.ChoiceImageCellWidget;
import de.audi.tghu.hmi.view.ChoiceLabelCellWidget;
import de.audi.tghu.hmi.view.ChoiceLabelWidget;
import de.audi.tghu.hmi.view.ClockCellWidget;
import de.audi.tghu.hmi.view.ComboBoxWidget;
import de.audi.tghu.hmi.view.ContainerCellWidget;
import de.audi.tghu.hmi.view.FontLoader;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.ImageCellWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.LabelWidget;
import de.audi.tghu.hmi.view.MenuWidgetInfiniteSDS;
import de.audi.tghu.hmi.view.MenuWidgetSDS;
import de.audi.tghu.hmi.view.MultilineLabelWidget;
import de.audi.tghu.hmi.view.RotaryActionWidget;
import de.audi.tghu.hmi.view.ScreenWidget;
import de.audi.tghu.hmi.view.SideBarRangeActionWidget;
import de.audi.tghu.hmi.view.SubmenuCheckBoxWidget;
import de.audi.tghu.hmi.view.SubmenuWidget;
import de.audi.tghu.hmi.view.TemperatureCellWidget;
import de.audi.tghu.hmi.view.evolution.CommonWidgetTemplatesEvolution;
import de.audi.tghu.hmi.view.evolution.RotaryWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.SideBarMagnificationWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.SideBarMenuWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.SideBarOrientationWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.SoftKeyWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.StatusBarWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.TextfieldWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.TopBarWidgetEvolution;
import de.audi.tghu.navi.hmi.evolution.FontFactory;
import de.audi.tghu.navi.hmi.evolution.NaviScreenBag1;
import de.audi.tghu.navi.hmi.evolution.NaviScreenBag2;
import de.audi.tghu.navi.hmi.evolution.NaviScreenBag3;
import de.audi.tghu.navi.hmi.evolution.NaviScreenBag4;
import de.audi.tghu.navi.hmi.evolution.NaviScreenBag5;
import de.audi.tghu.navi.hmi.evolution.NaviScreenBag6;
import de.audi.tghu.navi.hmi.evolution.NaviScreenBag7;
import fi.hybrid.a2dg.SolidPaint;
import java.util.NoSuchElementException;

public class NaviScreenFactory
extends AbstractScreenFactory {
    static SolidPaint[] paints = new SolidPaint[12];
    static SolidPaint[][] paintArrays = new SolidPaint[19][];
    private static HMIService hmiService;
    private static final int SIZE = 198;
    public static AbstractWidget[] refWidgets;
    private static final int MODULE_ID = 4;
    private static NaviScreenFactory screenFactory;

    private static SolidPaint getPaint(int n) {
        if (paints[n] != null) {
            return paints[n];
        }
        switch (n) {
            case 0: {
                NaviScreenFactory.paints[0] = new SolidPaint(-16777216);
                break;
            }
            case 1: {
                NaviScreenFactory.paints[1] = new SolidPaint(-13657089);
                break;
            }
            case 2: {
                NaviScreenFactory.paints[2] = new SolidPaint(-8355712);
                break;
            }
            case 3: {
                NaviScreenFactory.paints[3] = new SolidPaint(-1);
                break;
            }
            case 4: {
                NaviScreenFactory.paints[4] = new SolidPaint(-15532544);
                break;
            }
            case 5: {
                NaviScreenFactory.paints[5] = new SolidPaint(-9004872);
                break;
            }
            case 6: {
                NaviScreenFactory.paints[6] = new SolidPaint(-11513776);
                break;
            }
            case 7: {
                NaviScreenFactory.paints[7] = new SolidPaint(-9006489);
                break;
            }
            case 8: {
                NaviScreenFactory.paints[8] = new SolidPaint(-16711936);
                break;
            }
            case 9: {
                NaviScreenFactory.paints[9] = new SolidPaint(-65536);
                break;
            }
            case 10: {
                NaviScreenFactory.paints[10] = new SolidPaint(-771751936);
                break;
            }
            case 11: {
                NaviScreenFactory.paints[11] = new SolidPaint(-1291845632);
                break;
            }
            default: {
                Framework.getLogChannel("ScreenFactory").log(10000, "Invalid paint id " + n + ".");
            }
        }
        return paints[n];
    }

    static SolidPaint[] getPaintArray(int n) {
        if (paintArrays[n] != null) {
            return paintArrays[n];
        }
        switch (n) {
            case 0: {
                NaviScreenFactory.paintArrays[0] = new SolidPaint[]{NaviScreenFactory.getPaint(0), NaviScreenFactory.getPaint(1), NaviScreenFactory.getPaint(2), NaviScreenFactory.getPaint(3), NaviScreenFactory.getPaint(0), NaviScreenFactory.getPaint(4), NaviScreenFactory.getPaint(2), NaviScreenFactory.getPaint(3)};
                break;
            }
            case 1: {
                NaviScreenFactory.paintArrays[1] = new SolidPaint[]{NaviScreenFactory.getPaint(0), NaviScreenFactory.getPaint(5), NaviScreenFactory.getPaint(6), NaviScreenFactory.getPaint(1), NaviScreenFactory.getPaint(0), NaviScreenFactory.getPaint(7), NaviScreenFactory.getPaint(6), NaviScreenFactory.getPaint(8)};
                break;
            }
            case 2: {
                NaviScreenFactory.paintArrays[2] = new SolidPaint[]{NaviScreenFactory.getPaint(0), NaviScreenFactory.getPaint(5), NaviScreenFactory.getPaint(2), NaviScreenFactory.getPaint(3), NaviScreenFactory.getPaint(0), NaviScreenFactory.getPaint(7), NaviScreenFactory.getPaint(6), NaviScreenFactory.getPaint(3)};
                break;
            }
            case 3: {
                NaviScreenFactory.paintArrays[3] = new SolidPaint[]{NaviScreenFactory.getPaint(0), NaviScreenFactory.getPaint(0), NaviScreenFactory.getPaint(2), NaviScreenFactory.getPaint(3)};
                break;
            }
            case 4: {
                NaviScreenFactory.paintArrays[4] = new SolidPaint[]{NaviScreenFactory.getPaint(0), NaviScreenFactory.getPaint(1), NaviScreenFactory.getPaint(2), NaviScreenFactory.getPaint(3)};
                break;
            }
            case 5: {
                NaviScreenFactory.paintArrays[5] = new SolidPaint[]{NaviScreenFactory.getPaint(0), NaviScreenFactory.getPaint(2), NaviScreenFactory.getPaint(2), NaviScreenFactory.getPaint(3)};
                break;
            }
            case 6: {
                NaviScreenFactory.paintArrays[6] = new SolidPaint[]{NaviScreenFactory.getPaint(0), NaviScreenFactory.getPaint(5), NaviScreenFactory.getPaint(6), NaviScreenFactory.getPaint(1)};
                break;
            }
            case 7: {
                NaviScreenFactory.paintArrays[7] = new SolidPaint[]{NaviScreenFactory.getPaint(0), NaviScreenFactory.getPaint(5), NaviScreenFactory.getPaint(2), NaviScreenFactory.getPaint(3)};
                break;
            }
            case 8: {
                NaviScreenFactory.paintArrays[8] = new SolidPaint[]{NaviScreenFactory.getPaint(0), NaviScreenFactory.getPaint(1), NaviScreenFactory.getPaint(2), NaviScreenFactory.getPaint(1)};
                break;
            }
            case 9: {
                NaviScreenFactory.paintArrays[9] = new SolidPaint[]{NaviScreenFactory.getPaint(0), NaviScreenFactory.getPaint(9), NaviScreenFactory.getPaint(2), NaviScreenFactory.getPaint(3)};
                break;
            }
            case 10: {
                NaviScreenFactory.paintArrays[10] = new SolidPaint[]{NaviScreenFactory.getPaint(0), NaviScreenFactory.getPaint(1), NaviScreenFactory.getPaint(2), NaviScreenFactory.getPaint(1), NaviScreenFactory.getPaint(0), NaviScreenFactory.getPaint(8), NaviScreenFactory.getPaint(6), NaviScreenFactory.getPaint(8)};
                break;
            }
            case 11: {
                NaviScreenFactory.paintArrays[11] = new SolidPaint[]{NaviScreenFactory.getPaint(0), NaviScreenFactory.getPaint(3), NaviScreenFactory.getPaint(2), NaviScreenFactory.getPaint(3)};
                break;
            }
            case 12: {
                NaviScreenFactory.paintArrays[12] = new SolidPaint[]{NaviScreenFactory.getPaint(10), NaviScreenFactory.getPaint(1), NaviScreenFactory.getPaint(2), NaviScreenFactory.getPaint(3)};
                break;
            }
            case 13: {
                NaviScreenFactory.paintArrays[13] = new SolidPaint[]{NaviScreenFactory.getPaint(10), NaviScreenFactory.getPaint(3), NaviScreenFactory.getPaint(2), NaviScreenFactory.getPaint(3)};
                break;
            }
            case 14: {
                NaviScreenFactory.paintArrays[14] = new SolidPaint[]{NaviScreenFactory.getPaint(3), NaviScreenFactory.getPaint(3), NaviScreenFactory.getPaint(3), NaviScreenFactory.getPaint(3)};
                break;
            }
            case 15: {
                NaviScreenFactory.paintArrays[15] = new SolidPaint[]{NaviScreenFactory.getPaint(3), NaviScreenFactory.getPaint(3), NaviScreenFactory.getPaint(2), NaviScreenFactory.getPaint(3)};
                break;
            }
            case 16: {
                NaviScreenFactory.paintArrays[16] = new SolidPaint[]{NaviScreenFactory.getPaint(0), NaviScreenFactory.getPaint(1), NaviScreenFactory.getPaint(6), NaviScreenFactory.getPaint(3)};
                break;
            }
            case 17: {
                NaviScreenFactory.paintArrays[17] = new SolidPaint[]{NaviScreenFactory.getPaint(11), NaviScreenFactory.getPaint(1), NaviScreenFactory.getPaint(2), NaviScreenFactory.getPaint(3)};
                break;
            }
            case 18: {
                NaviScreenFactory.paintArrays[18] = new SolidPaint[]{NaviScreenFactory.getPaint(0), NaviScreenFactory.getPaint(5), NaviScreenFactory.getPaint(5), NaviScreenFactory.getPaint(5)};
                break;
            }
            default: {
                Framework.getLogChannel("ScreenFactory").log(10000, "Invalid paint array id " + n + ".");
            }
        }
        return paintArrays[n];
    }

    private NaviScreenFactory() {
        super(4, 198);
    }

    public static NaviScreenFactory getInstance() {
        if (screenFactory == null) {
            screenFactory = new NaviScreenFactory();
            hmiService = Framework.getHMIService();
        }
        return screenFactory;
    }

    protected Screen createDefaultScreen(int n) {
        ScreenWidget screenWidget = new ScreenWidget(0);
        screenWidget.setFonts(new ATIPFont[]{((HMITerminalImpl)HMITerminalRegistry.getTerminal(0)).getFontLoader().getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 28)});
        screenWidget.setPaints(new SolidPaint[]{new SolidPaint(-16777216), new SolidPaint(-7829368)});
        LabelWidget labelWidget = new LabelWidget(0, 150, 800, 30);
        labelWidget.setAlignment(2, 5);
        labelWidget.setText("There's no screen with id: " + n);
        screenWidget.add(labelWidget);
        return screenWidget;
    }

    public String getName() {
        return "HMINaviEvolution";
    }

    public static HMIModel getModel(int n) throws NoSuchElementException {
        HMIModel hMIModel = hmiService.getModel(n);
        if (hMIModel == null) {
            throw new NoSuchElementException("Model with id " + n + " not available.");
        }
        return hMIModel;
    }

    protected Screen createScreen(int n) {
        switch (n) {
            case 40001: {
                return NaviScreenBag1.navDestMainForm(this);
            }
            case 40002: {
                return NaviScreenBag1.navAddDestForm(this);
            }
            case 40003: {
                return NaviScreenBag1.navRouteplanDestForm(this);
            }
            case 40004: {
                return NaviScreenBag1.navSelectCountry(this);
            }
            case 40005: {
                return NaviScreenBag1.navSelectCity(this);
            }
            case 40006: {
                return NaviScreenBag1.navSelectAmbCity(this);
            }
            case 40007: {
                return NaviScreenBag1.navSelectHn(this);
            }
            case 40008: {
                return NaviScreenBag1.navCityFollowup(this);
            }
            case 40009: {
                return NaviScreenBag1.navStreetFollowup(this);
            }
            case 40010: {
                return NaviScreenBag1.navEditCityname(this);
            }
            case 40011: {
                return NaviScreenBag1.navDestCityFollowUpPartsList(this);
            }
            case 40012: {
                return NaviScreenBag1.navDestEditStreetAfterCity(this);
            }
            case 40013: {
                return NaviScreenBag1.navDestSelStreetAfterCity(this);
            }
            case 40014: {
                return NaviScreenBag1.navDestSelAmbStreetAfterCity(this);
            }
            case 40015: {
                return NaviScreenBag1.navEditStreetSelCity(this);
            }
            case 40016: {
                return NaviScreenBag1.navEditHn(this);
            }
            case 40017: {
                return NaviScreenBag1.navDestEditCross(this);
            }
            case 40018: {
                return NaviScreenBag1.navDestSelCross(this);
            }
            case 40019: {
                return NaviScreenBag1.navMemoryMain(this);
            }
            case 40020: {
                return NaviScreenBag1.navMemoryLast(this);
            }
            case 40021: {
                return NaviScreenBag1.navInfo(this);
            }
            case 40022: {
                return NaviScreenBag1.navRgConfirm(this);
            }
            case 40023: {
                return NaviScreenBag2.navRgCalcWait(this);
            }
            case 40024: {
                return NaviScreenBag2.navRgFailSingle(this);
            }
            case 40025: {
                return NaviScreenBag2.navRgFailRoute(this);
            }
            case 40026: {
                return NaviScreenBag2.zZZPlaceholder(this);
            }
            case 40027: {
                return NaviScreenBag2.navSetupMain(this);
            }
            case 40028: {
                return NaviScreenBag2.navSetupMapContent(this);
            }
            case 40029: {
                return NaviScreenBag2.navSetupPMode(this);
            }
            case 40030: {
                return NaviScreenBag2.navSetupPosMenu(this);
            }
            case 40031: {
                return NaviScreenBag2.navMemLastDeleteMain(this);
            }
            case 40032: {
                return NaviScreenBag2.navMemLastDeleteSingle(this);
            }
            case 40033: {
                return NaviScreenBag2.navMemLastDeleteAll(this);
            }
            case 40034: {
                return NaviScreenBag2.navRouteplanDestPos(this);
            }
            case 40035: {
                return NaviScreenBag2.navRouteplanDestDeleteAll(this);
            }
            case 40036: {
                return NaviScreenBag2.navRpMain(this);
            }
            case 40037: {
                return NaviScreenBag2.navRpRouteOpt(this);
            }
            case 40038: {
                return NaviScreenBag2.navRpCalcListMain(this);
            }
            case 40039: {
                return NaviScreenBag2.navRpCalcListEmpty(this);
            }
            case 40040: {
                return NaviScreenBag2.navRPStageForm(this);
            }
            case 40041: {
                return NaviScreenBag2.navRPStageMain(this);
            }
            case 40042: {
                return NaviScreenBag2.navRPStageDelete(this);
            }
            case 40043: {
                return NaviScreenBag2.navRPStageMove(this);
            }
            case 40044: {
                return NaviScreenBag2.navMapAlignment(this);
            }
            case 40046: {
                return NaviScreenBag3.navMapStageDest(this);
            }
            case 40047: {
                return NaviScreenBag3.navMapStoreSuccess(this);
            }
            case 40048: {
                return NaviScreenBag3.navMapFollowUpOLDREF(this);
            }
            case 40050: {
                return NaviScreenBag3.navDestTop(this);
            }
            case 40051: {
                return NaviScreenBag3.navDestPOIArea(this);
            }
            case 40052: {
                return NaviScreenBag3.navDestPOINoCategory(this);
            }
            case 40053: {
                return NaviScreenBag3.navDestPOIAreaDef(this);
            }
            case 40054: {
                return NaviScreenBag3.navDestPOIFilter1(this);
            }
            case 40055: {
                return NaviScreenBag3.navDestPOIParentChild(this);
            }
            case 40056: {
                return NaviScreenBag3.navDestPOIDetails(this);
            }
            case 40057: {
                return NaviScreenBag3.navDestEditPOITel(this);
            }
            case 40058: {
                return NaviScreenBag3.navDestPOITelUnique(this);
            }
            case 40059: {
                return NaviScreenBag3.navDestPOIParentChildFoundAlpha(this);
            }
            case 40060: {
                return NaviScreenBag3.navDestSelStreetAmbCityList(this);
            }
            case 40061: {
                return NaviScreenBag3.navDestSelStreetAmbCityChoice(this);
            }
            case 40062: {
                return NaviScreenBag3.navSDSPopup(this);
            }
            case 40063: {
                return NaviScreenBag3.navMemRouteSave(this);
            }
            case 40064: {
                return NaviScreenBag3.navMemRouteLoad(this);
            }
            case 40065: {
                return NaviScreenBag3.navMemRouteDel(this);
            }
            case 40066: {
                return NaviScreenBag3.navMemRouteSaveSuccess(this);
            }
            case 40067: {
                return NaviScreenBag3.navMemRouteDelSuccess(this);
            }
            case 40068: {
                return NaviScreenBag3.navDestPOIClass(this);
            }
            case 40069: {
                return NaviScreenBag4.navDestPOIClassCat(this);
            }
            case 40070: {
                return NaviScreenBag4.navDestPOIClassCatList(this);
            }
            case 40071: {
                return NaviScreenBag4.navDestPOIClassCatListUniq(this);
            }
            case 40072: {
                return NaviScreenBag4.navDestPOIClassNameinputSpeller(this);
            }
            case 40073: {
                return NaviScreenBag4.navDestPOIClassNameinputList(this);
            }
            case 40074: {
                return NaviScreenBag4.navDestPOIClassNameinputListUniq(this);
            }
            case 40075: {
                return NaviScreenBag4.navDestPOISelCity(this);
            }
            case 40076: {
                return NaviScreenBag4.navDestPOISelCitySpeller(this);
            }
            case 40077: {
                return NaviScreenBag4.navDestPOISelCityList(this);
            }
            case 40078: {
                return NaviScreenBag4.navDestPOISelAmbCity(this);
            }
            case 40079: {
                return NaviScreenBag4.navDestPOITelList(this);
            }
            case 40080: {
                return NaviScreenBag4.navMapFullScreen(this);
            }
            case 40081: {
                return NaviScreenBag4.navMemDestTop(this);
            }
            case 40082: {
                return NaviScreenBag4.navMemAdrSearch(this);
            }
            case 40083: {
                return NaviScreenBag4.navMemAdrLoadMain(this);
            }
            case 40084: {
                return NaviScreenBag4.navMemAdrStoreMain(this);
            }
            case 40085: {
                return NaviScreenBag4.navMemAdrForm(this);
            }
            case 40086: {
                return NaviScreenBag4.navMemAdrStoreSuccess(this);
            }
            case 40087: {
                return NaviScreenBag4.navMemAdrFormEdit(this);
            }
            case 40088: {
                return NaviScreenBag4.navRouteplanDestPosFull(this);
            }
            case 40089: {
                return NaviScreenBag4.navRouteplanDestPosFullDelete(this);
            }
            case 40090: {
                return NaviScreenBag4.navDestSelAmbZip(this);
            }
            case 40091: {
                return NaviScreenBag5.navMemTopPOISel(this);
            }
            case 40092: {
                return NaviScreenBag5.navMemPoiNotFound(this);
            }
            case 40093: {
                return NaviScreenBag5.navMemPoiDetails(this);
            }
            case 40094: {
                return NaviScreenBag5.navMemPoiFound(this);
            }
            case 40095: {
                return NaviScreenBag5.navRpCalcListNotAvailable(this);
            }
            case 40096: {
                return NaviScreenBag5.navMemTopXList(this);
            }
            case 40097: {
                return NaviScreenBag5.naviNotAuthorized(this);
            }
            case 40098: {
                return NaviScreenBag5.fuelFeatureWarning(this);
            }
            case 40099: {
                return NaviScreenBag5.navMemPetrolStationDetails(this);
            }
            case 40100: {
                return NaviScreenBag5.navMemPetrolStationFound(this);
            }
            case 40101: {
                return NaviScreenBag5.navRPDelete(this);
            }
            case 40102: {
                return NaviScreenBag5.navSDSPOIPopup(this);
            }
            case 40103: {
                return NaviScreenBag5.navMapFullScreenBasic(this);
            }
            case 40129: {
                return NaviScreenBag5.adrEditNavDestForm(this);
            }
            case 40130: {
                return NaviScreenBag5.navDestEditGeopos(this);
            }
            case 40135: {
                return NaviScreenBag5.navDestPOIDetailsParentChild(this);
            }
            case 40138: {
                return NaviScreenBag5.navMapSelFollowupPOI(this);
            }
            case 40139: {
                return NaviScreenBag5.navMapSelFollowupNoPOI(this);
            }
            case 40140: {
                return NaviScreenBag5.navMapSelFollowupPOIPos(this);
            }
            case 40141: {
                return NaviScreenBag5.navMapSelFollowupNoPOIPos(this);
            }
            case 40144: {
                return NaviScreenBag5.navDebugPopup(this);
            }
            case 40145: {
                return NaviScreenBag5.navMapAdrStore(this);
            }
            case 40146: {
                return NaviScreenBag6.navMapAdrSearch(this);
            }
            case 40147: {
                return NaviScreenBag6.navMapAdrForm(this);
            }
            case 40148: {
                return NaviScreenBag6.navMapAdrFormEdit(this);
            }
            case 40149: {
                return NaviScreenBag6.navMapAdrStoreSuccess(this);
            }
            case 40152: {
                return NaviScreenBag6.navDestPOIDetailsTravelGuide(this);
            }
            case 40153: {
                return NaviScreenBag6.navDestPOIDetailsParentChildTravelGuide(this);
            }
            case 40154: {
                return NaviScreenBag6.navDestPOIDetailsBrowser(this);
            }
            case 40157: {
                return NaviScreenBag6.infoMapRCCI(this);
            }
            case 40158: {
                return NaviScreenBag6.navRpBlock(this);
            }
            case 40159: {
                return NaviScreenBag6.navSDSDestPOIAreaPopup(this);
            }
            case 40161: {
                return NaviScreenBag6.infoMapRCCIBasic(this);
            }
            case 40164: {
                return NaviScreenBag6.navSDSDestPOIClassCatName(this);
            }
            case 40165: {
                return NaviScreenBag6.navSetupVolNavTMC(this);
            }
            case 40166: {
                return NaviScreenBag6.navSetupVolNavDec(this);
            }
            case 40168: {
                return NaviScreenBag6.navMapSelFollowupPOITravelGuide(this);
            }
            case 40169: {
                return NaviScreenBag6.navSetupPosConfirm(this);
            }
            case 40170: {
                return NaviScreenBag6.navSetupMap(this);
            }
            case 40171: {
                return NaviScreenBag6.navMemPetrolStationDetailsTravelGuide(this);
            }
            case 40172: {
                return NaviScreenBag6.navDestPOIGoogleSpeller(this);
            }
            case 40173: {
                return NaviScreenBag6.navDestPOIGoogleWait(this);
            }
            case 40174: {
                return NaviScreenBag6.navDestPOIGoogleListOLD(this);
            }
            case 40175: {
                return NaviScreenBag6.navDestPOIGoogleDetails(this);
            }
            case 40176: {
                return NaviScreenBag7.navDestSelStreetAmbCItySpeller(this);
            }
            case 40177: {
                return NaviScreenBag7.navDataTransferStart(this);
            }
            case 40178: {
                return NaviScreenBag7.navDataTransferActive(this);
            }
            case 40179: {
                return NaviScreenBag7.navDataSelectSlot(this);
            }
            case 40180: {
                return NaviScreenBag7.navDataExistingData(this);
            }
            case 40181: {
                return NaviScreenBag7.navDataNospace(this);
            }
            case 40182: {
                return NaviScreenBag7.navDataTransferActiveOk(this);
            }
            case 40183: {
                return NaviScreenBag7.navDataTransferCancel(this);
            }
            case 40184: {
                return NaviScreenBag7.navDataError(this);
            }
            case 40185: {
                return NaviScreenBag7.navDestCityFollowUpPartsSpeller(this);
            }
            case 40186: {
                return NaviScreenBag7.navDestPOIGoogleList(this);
            }
            case 40187: {
                return NaviScreenBag7.navDestPOIGoogleHistory(this);
            }
            case 40188: {
                return NaviScreenBag7.navDestPOIGoogleError(this);
            }
            case 40190: {
                return NaviScreenBag7.navDestPOIGoogleEmpty(this);
            }
            case 40191: {
                return NaviScreenBag7.navRpBlockBasic(this);
            }
            case 40192: {
                return NaviScreenBag7.naviNotCalibrated(this);
            }
            case 40193: {
                return NaviScreenBag7.naviErrorEvolution(this);
            }
            case 40194: {
                return NaviScreenBag7.naviErrorBasic(this);
            }
            case 40195: {
                return NaviScreenBag7.navDestPOIClassCatListNone(this);
            }
            case 40197: {
                return NaviScreenBag7.naviNewDbFound(this);
            }
        }
        return this.createDefaultScreen(n);
    }

    public static AbstractWidget getRefWidget(int n) {
        if (refWidgets[n] != null) {
            return refWidgets[n];
        }
        AbstractWidget abstractWidget = null;
        switch (n) {
            case 0: {
                ChoiceLabelWidget choiceLabelWidget = new ChoiceLabelWidget(11, 4, 208, 50);
                choiceLabelWidget.setContent(new int[]{47032, 47033, 47032});
                choiceLabelWidget.setAlignment(0, 5);
                choiceLabelWidget.setPaints(NaviScreenFactory.getPaintArray(1));
                choiceLabelWidget.setModelID(40097);
                choiceLabelWidget.setChainedAction(9, 1025);
                choiceLabelWidget.setDepth(0);
                NaviScreenFactory.refWidgets[1] = choiceLabelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = new SoftKeyWidgetEvolution(0, 45, 158, 195);
                softKeyWidgetEvolution.setMulticolorBitmaps(new int[][]{{-1, 8311, 8312, -1, 8313, -1, 8314, 8017, -1, 8315}, {-1, 8013, 8014, -1, 8015, -1, 8016, 8017, -1, 8018}});
                softKeyWidgetEvolution.setListenEvent(9);
                softKeyWidgetEvolution.setEvent(131);
                softKeyWidgetEvolution.add(choiceLabelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 2: {
                ChoiceLabelWidget choiceLabelWidget = new ChoiceLabelWidget(11, 419, 208, 50);
                choiceLabelWidget.setContent(new int[]{47034, 47035, 47036});
                choiceLabelWidget.setAlignment(1, 5);
                choiceLabelWidget.setPaints(NaviScreenFactory.getPaintArray(1));
                choiceLabelWidget.setModelID(40097);
                choiceLabelWidget.setChainedAction(9, 1025);
                choiceLabelWidget.setDepth(0);
                NaviScreenFactory.refWidgets[3] = choiceLabelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = new SoftKeyWidgetEvolution(0, 240, 157, 204);
                softKeyWidgetEvolution.setMulticolorBitmaps(new int[][]{{-1, 8316, 8317, -1, 8318, -1, 8319, 8023, -1, 8320}, {-1, 8019, 8020, -1, 8021, -1, 8022, 8023, -1, 8024}});
                softKeyWidgetEvolution.setListenEvent(10);
                softKeyWidgetEvolution.setEvent(133);
                softKeyWidgetEvolution.add(choiceLabelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 4: {
                ChoiceLabelWidget choiceLabelWidget = new ChoiceLabelWidget(581, 419, 208, 50);
                choiceLabelWidget.setContent(new int[]{47037, 47038, 47039});
                choiceLabelWidget.setAlignment(3, 5);
                choiceLabelWidget.setPaints(NaviScreenFactory.getPaintArray(1));
                choiceLabelWidget.setModelID(40097);
                choiceLabelWidget.setChainedAction(9, 1025);
                choiceLabelWidget.setDepth(0);
                NaviScreenFactory.refWidgets[5] = choiceLabelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = new SoftKeyWidgetEvolution(643, 240, 157, 204);
                softKeyWidgetEvolution.setMulticolorBitmaps(new int[][]{{-1, 8321, 8322, -1, 8323, -1, 8324, 8029, -1, 8325}, {-1, 8025, 8026, -1, 8027, -1, 8028, 8029, -1, 8030}});
                softKeyWidgetEvolution.setListenEvent(12);
                softKeyWidgetEvolution.setEvent(134);
                softKeyWidgetEvolution.add(choiceLabelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 6: {
                ChoiceLabelWidget choiceLabelWidget = new ChoiceLabelWidget(581, 4, 208, 50);
                choiceLabelWidget.setContent(new int[]{47040, 47041, 47042});
                choiceLabelWidget.setAlignment(3, 5);
                choiceLabelWidget.setPaints(NaviScreenFactory.getPaintArray(1));
                choiceLabelWidget.setModelID(40097);
                choiceLabelWidget.setChainedAction(9, 1025);
                choiceLabelWidget.setDepth(0);
                NaviScreenFactory.refWidgets[7] = choiceLabelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = new SoftKeyWidgetEvolution(642, 45, 158, 195);
                softKeyWidgetEvolution.setMulticolorBitmaps(new int[][]{{-1, 8326, 8327, -1, 8328, -1, 8329, 8035, -1, 8330}, {-1, 8031, 8032, -1, 8033, -1, 8034, 8035, -1, 8036}});
                softKeyWidgetEvolution.setListenEvent(11);
                softKeyWidgetEvolution.setEvent(132);
                softKeyWidgetEvolution.add(choiceLabelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 8: {
                ClockCellWidget clockCellWidget = new ClockCellWidget();
                clockCellWidget.setBitmaps(new int[]{8243, 8244});
                clockCellWidget.setAlignment(2, 0, 0, -1);
                clockCellWidget.setModelID(10);
                NaviScreenFactory.refWidgets[9] = clockCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget = new ChoiceImageCellWidget();
                choiceImageCellWidget.setMulticolorBitmaps(new int[][]{{8041, 8332, 8333, 8334, 8335, 8336, 8337}, {8041, 8042, 8043, 8044, 8045, 8046, 8047}});
                choiceImageCellWidget.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget.setModelID(30235);
                NaviScreenFactory.refWidgets[10] = choiceImageCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget2 = new ChoiceImageCellWidget();
                choiceImageCellWidget2.setMulticolorBitmaps(new int[][]{{8041, 8338, 8339, 8340, 8341, 8342, 8343}, {8041, 8048, 8049, 8050, 8051, 8052, 8053}});
                choiceImageCellWidget2.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget2.setModelID(110072);
                NaviScreenFactory.refWidgets[11] = choiceImageCellWidget2;
                ChoiceImageCellWidget choiceImageCellWidget3 = new ChoiceImageCellWidget();
                choiceImageCellWidget3.setMulticolorBitmaps(new int[][]{{8041, 8344, 8345}, {8041, 8054, 8055}});
                choiceImageCellWidget3.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget3.setModelID(30262);
                NaviScreenFactory.refWidgets[12] = choiceImageCellWidget3;
                ChoiceImageCellWidget choiceImageCellWidget4 = new ChoiceImageCellWidget();
                choiceImageCellWidget4.setMulticolorBitmaps(new int[][]{{8041, 8346}, {8041, 8056}});
                choiceImageCellWidget4.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget4.setModelID(30181);
                NaviScreenFactory.refWidgets[13] = choiceImageCellWidget4;
                ChoiceImageCellWidget choiceImageCellWidget5 = new ChoiceImageCellWidget();
                choiceImageCellWidget5.setMulticolorBitmaps(new int[][]{{8041, 8347, 8348, 8349, 8350}, {8041, 8057, 8058, 8059, 8060}});
                choiceImageCellWidget5.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget5.setModelID(30208);
                NaviScreenFactory.refWidgets[14] = choiceImageCellWidget5;
                ChoiceImageCellWidget choiceImageCellWidget6 = new ChoiceImageCellWidget();
                choiceImageCellWidget6.setMulticolorBitmaps(new int[][]{{8041, 8351, 8352}, {8041, 8062, 8063}});
                choiceImageCellWidget6.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget6.setModelID(30291);
                NaviScreenFactory.refWidgets[15] = choiceImageCellWidget6;
                ChoiceImageCellWidget choiceImageCellWidget7 = new ChoiceImageCellWidget();
                choiceImageCellWidget7.setMulticolorBitmaps(new int[][]{{8041, 8353}, {8041, 8061}});
                choiceImageCellWidget7.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget7.setModelID(100017);
                NaviScreenFactory.refWidgets[16] = choiceImageCellWidget7;
                LabelCellWidget labelCellWidget = new LabelCellWidget();
                labelCellWidget.setFonts(FontFactory.getFonts(3));
                labelCellWidget.setModelID(73);
                NaviScreenFactory.refWidgets[17] = labelCellWidget;
                ChoiceLabelCellWidget choiceLabelCellWidget = new ChoiceLabelCellWidget();
                choiceLabelCellWidget.setContent(new int[]{47045, 47046, 47047});
                choiceLabelCellWidget.setPaints(NaviScreenFactory.getPaintArray(3));
                choiceLabelCellWidget.setFonts(FontFactory.getFonts(3));
                choiceLabelCellWidget.setModelID(69);
                choiceLabelCellWidget.setReplacementIDs(new int[]{68});
                NaviScreenFactory.refWidgets[18] = choiceLabelCellWidget;
                ImageCellWidget imageCellWidget = new ImageCellWidget();
                imageCellWidget.setAlignment(2, 0, 0, -1);
                imageCellWidget.setBitmaps(new int[]{8066, 8567});
                LabelCellWidget labelCellWidget2 = new LabelCellWidget();
                labelCellWidget2.setTextId(47048);
                labelCellWidget2.setAlignment(2, 0, 0, -1);
                labelCellWidget2.setPaints(NaviScreenFactory.getPaintArray(3));
                labelCellWidget2.setFonts(FontFactory.getFonts(3));
                ChoiceImageCellWidget choiceImageCellWidget8 = new ChoiceImageCellWidget();
                choiceImageCellWidget8.setBitmaps(new int[]{8064, 8064, 8064, 8064, 8065, 8065, 8065, 8065});
                choiceImageCellWidget8.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget8.setModelID(48);
                NaviScreenFactory.refWidgets[19] = choiceImageCellWidget8;
                ChoiceLabelCellWidget choiceLabelCellWidget2 = new ChoiceLabelCellWidget();
                choiceLabelCellWidget2.setContent(new int[]{47045, 47049, 47045, 47050, 47045, 47045, 47045});
                choiceLabelCellWidget2.setAlignment(2, 0, 0, -1);
                choiceLabelCellWidget2.setPaints(NaviScreenFactory.getPaintArray(3));
                choiceLabelCellWidget2.setFonts(FontFactory.getFonts(2));
                choiceLabelCellWidget2.setModelID(48);
                NaviScreenFactory.refWidgets[20] = choiceLabelCellWidget2;
                TemperatureCellWidget temperatureCellWidget = new TemperatureCellWidget();
                temperatureCellWidget.setAlignment(2, 0, 0, -1);
                temperatureCellWidget.setModelID(85);
                NaviScreenFactory.refWidgets[21] = temperatureCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget9 = new ChoiceImageCellWidget();
                choiceImageCellWidget9.setBitmaps(new int[]{8041, 8557, 8558});
                choiceImageCellWidget9.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget9.setModelID(80794);
                NaviScreenFactory.refWidgets[22] = choiceImageCellWidget9;
                StatusBarWidgetEvolution statusBarWidgetEvolution = new StatusBarWidgetEvolution(209, 422, 382, 33);
                statusBarWidgetEvolution.setMulticolorBitmaps(new int[][]{{8037, 8331}, {8037, 8038}});
                statusBarWidgetEvolution.setSDSHelpTextIDs(new int[]{47043, 47044});
                statusBarWidgetEvolution.setPaints(NaviScreenFactory.getPaintArray(2));
                statusBarWidgetEvolution.setFonts(FontFactory.getFonts(2));
                statusBarWidgetEvolution.add(clockCellWidget, 1);
                statusBarWidgetEvolution.add(choiceImageCellWidget, 2);
                statusBarWidgetEvolution.add(choiceImageCellWidget2, 3);
                statusBarWidgetEvolution.add(choiceImageCellWidget3, 4);
                statusBarWidgetEvolution.add(choiceImageCellWidget4, 9);
                statusBarWidgetEvolution.add(choiceImageCellWidget5, 10);
                statusBarWidgetEvolution.add(choiceImageCellWidget6, 6);
                statusBarWidgetEvolution.add(choiceImageCellWidget7, 5);
                statusBarWidgetEvolution.add(labelCellWidget, 30);
                statusBarWidgetEvolution.add(choiceLabelCellWidget, 16);
                statusBarWidgetEvolution.add(imageCellWidget, 15);
                statusBarWidgetEvolution.add(labelCellWidget2, 17);
                statusBarWidgetEvolution.add(choiceImageCellWidget8, 11);
                statusBarWidgetEvolution.add(choiceLabelCellWidget2, 12);
                statusBarWidgetEvolution.add(temperatureCellWidget, 14);
                statusBarWidgetEvolution.add(choiceImageCellWidget9, 19);
                abstractWidget = statusBarWidgetEvolution;
                break;
            }
            case 23: {
                LabelCellWidget labelCellWidget = new LabelCellWidget();
                labelCellWidget.setTextId(47051);
                labelCellWidget.setAlignment(2, 0, 0, -1);
                ChoiceImageCellWidget choiceImageCellWidget = new ChoiceImageCellWidget();
                choiceImageCellWidget.setBitmaps(new int[]{8041, 48116, 48117});
                choiceImageCellWidget.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget.setModelID(71);
                NaviScreenFactory.refWidgets[24] = choiceImageCellWidget;
                ContainerCellWidget containerCellWidget = new ContainerCellWidget(203, 4, 390, 50);
                containerCellWidget.setAlignment(2, 0, 0, 0);
                containerCellWidget.setFonts(FontFactory.getFonts(4));
                containerCellWidget.add(labelCellWidget);
                containerCellWidget.add(choiceImageCellWidget);
                abstractWidget = containerCellWidget;
                break;
            }
            case 25: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(47032, NaviScreenFactory.getPaintArray(6));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8311, 8312, -1, 8313, -1, 8314, 8017, -1, 8315});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 26: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(47067, NaviScreenFactory.getPaintArray(6));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8316, 8317, -1, 8318, -1, 8319, 8023, -1, 8320});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 27: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(47037, NaviScreenFactory.getPaintArray(6));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8321, 8322, -1, 8323, -1, 8324, 8029, -1, 8325});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 28: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNELabel(47068, NaviScreenFactory.getPaintArray(6));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8326, 8327, -1, 8328, -1, 8329, 8035, -1, 8330});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 29: {
                ClockCellWidget clockCellWidget = new ClockCellWidget();
                clockCellWidget.setBitmaps(new int[]{8243, 8244});
                clockCellWidget.setAlignment(2, 0, 0, -1);
                clockCellWidget.setModelID(10);
                NaviScreenFactory.refWidgets[30] = clockCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget = new ChoiceImageCellWidget();
                choiceImageCellWidget.setBitmaps(new int[]{8041, 8332, 8333, 8334, 8335, 8336, 8337});
                choiceImageCellWidget.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget.setModelID(30235);
                NaviScreenFactory.refWidgets[31] = choiceImageCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget10 = new ChoiceImageCellWidget();
                choiceImageCellWidget10.setBitmaps(new int[]{8041, 8338, 8339, 8340, 8341, 8342, 8343});
                choiceImageCellWidget10.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget10.setModelID(110072);
                NaviScreenFactory.refWidgets[32] = choiceImageCellWidget10;
                ChoiceImageCellWidget choiceImageCellWidget11 = new ChoiceImageCellWidget();
                choiceImageCellWidget11.setBitmaps(new int[]{8041, 8344, 8345});
                choiceImageCellWidget11.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget11.setModelID(30262);
                NaviScreenFactory.refWidgets[33] = choiceImageCellWidget11;
                ChoiceImageCellWidget choiceImageCellWidget12 = new ChoiceImageCellWidget();
                choiceImageCellWidget12.setBitmaps(new int[]{8041, 8346});
                choiceImageCellWidget12.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget12.setModelID(30181);
                NaviScreenFactory.refWidgets[34] = choiceImageCellWidget12;
                ChoiceImageCellWidget choiceImageCellWidget13 = new ChoiceImageCellWidget();
                choiceImageCellWidget13.setBitmaps(new int[]{8041, 8347, 8348, 8349, 8350});
                choiceImageCellWidget13.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget13.setModelID(30208);
                NaviScreenFactory.refWidgets[35] = choiceImageCellWidget13;
                ChoiceImageCellWidget choiceImageCellWidget14 = new ChoiceImageCellWidget();
                choiceImageCellWidget14.setBitmaps(new int[]{8041, 8351, 8352});
                choiceImageCellWidget14.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget14.setModelID(30291);
                NaviScreenFactory.refWidgets[36] = choiceImageCellWidget14;
                ChoiceImageCellWidget choiceImageCellWidget15 = new ChoiceImageCellWidget();
                choiceImageCellWidget15.setBitmaps(new int[]{8041, 8353});
                choiceImageCellWidget15.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget15.setModelID(100017);
                NaviScreenFactory.refWidgets[37] = choiceImageCellWidget15;
                LabelCellWidget labelCellWidget = new LabelCellWidget();
                labelCellWidget.setFonts(FontFactory.getFonts(3));
                labelCellWidget.setModelID(73);
                NaviScreenFactory.refWidgets[38] = labelCellWidget;
                LabelCellWidget labelCellWidget3 = new LabelCellWidget();
                labelCellWidget3.setTextId(47048);
                labelCellWidget3.setAlignment(2, 0, 0, -1);
                labelCellWidget3.setPaints(NaviScreenFactory.getPaintArray(3));
                labelCellWidget3.setFonts(FontFactory.getFonts(3));
                ChoiceLabelCellWidget choiceLabelCellWidget = new ChoiceLabelCellWidget();
                choiceLabelCellWidget.setContent(new int[]{47045, 47046, 47047});
                choiceLabelCellWidget.setPaints(NaviScreenFactory.getPaintArray(3));
                choiceLabelCellWidget.setFonts(FontFactory.getFonts(3));
                choiceLabelCellWidget.setModelID(69);
                choiceLabelCellWidget.setReplacementIDs(new int[]{68});
                NaviScreenFactory.refWidgets[39] = choiceLabelCellWidget;
                ImageCellWidget imageCellWidget = new ImageCellWidget();
                imageCellWidget.setAlignment(2, 0, 0, -1);
                imageCellWidget.setBitmaps(new int[]{8066, 8567});
                ChoiceImageCellWidget choiceImageCellWidget16 = new ChoiceImageCellWidget();
                choiceImageCellWidget16.setBitmaps(new int[]{8064, 8064, 8064, 8064, 8065, 8065, 8065, 8065});
                choiceImageCellWidget16.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget16.setModelID(48);
                NaviScreenFactory.refWidgets[40] = choiceImageCellWidget16;
                ChoiceLabelCellWidget choiceLabelCellWidget3 = new ChoiceLabelCellWidget();
                choiceLabelCellWidget3.setContent(new int[]{47045, 47049, 47045, 47050, 47045, 47045, 47045});
                choiceLabelCellWidget3.setAlignment(2, 0, 0, -1);
                choiceLabelCellWidget3.setPaints(NaviScreenFactory.getPaintArray(3));
                choiceLabelCellWidget3.setFonts(FontFactory.getFonts(2));
                choiceLabelCellWidget3.setModelID(48);
                NaviScreenFactory.refWidgets[41] = choiceLabelCellWidget3;
                TemperatureCellWidget temperatureCellWidget = new TemperatureCellWidget();
                temperatureCellWidget.setAlignment(2, 0, 0, -1);
                temperatureCellWidget.setModelID(85);
                NaviScreenFactory.refWidgets[42] = temperatureCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget17 = new ChoiceImageCellWidget();
                choiceImageCellWidget17.setBitmaps(new int[]{8041, 8557, 8558});
                choiceImageCellWidget17.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget17.setModelID(80794);
                NaviScreenFactory.refWidgets[43] = choiceImageCellWidget17;
                StatusBarWidgetEvolution statusBarWidgetEvolution = new StatusBarWidgetEvolution(209, 422, 382, 33);
                statusBarWidgetEvolution.setMulticolorBitmaps(new int[][]{{8037, 8331}, {8037, 8038}});
                statusBarWidgetEvolution.setSDSHelpTextIDs(new int[]{47043, 47044});
                statusBarWidgetEvolution.setPaints(NaviScreenFactory.getPaintArray(7));
                statusBarWidgetEvolution.setFonts(FontFactory.getFonts(2));
                statusBarWidgetEvolution.add(clockCellWidget, 1);
                statusBarWidgetEvolution.add(choiceImageCellWidget, 2);
                statusBarWidgetEvolution.add(choiceImageCellWidget10, 3);
                statusBarWidgetEvolution.add(choiceImageCellWidget11, 4);
                statusBarWidgetEvolution.add(choiceImageCellWidget12, 9);
                statusBarWidgetEvolution.add(choiceImageCellWidget13, 10);
                statusBarWidgetEvolution.add(choiceImageCellWidget14, 6);
                statusBarWidgetEvolution.add(choiceImageCellWidget15, 5);
                statusBarWidgetEvolution.add(labelCellWidget, 30);
                statusBarWidgetEvolution.add(labelCellWidget3, 17);
                statusBarWidgetEvolution.add(choiceLabelCellWidget, 16);
                statusBarWidgetEvolution.add(imageCellWidget, 15);
                statusBarWidgetEvolution.add(choiceImageCellWidget16, 11);
                statusBarWidgetEvolution.add(choiceLabelCellWidget3, 12);
                statusBarWidgetEvolution.add(temperatureCellWidget, 14);
                statusBarWidgetEvolution.add(choiceImageCellWidget17, 19);
                abstractWidget = statusBarWidgetEvolution;
                break;
            }
            case 44: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.getEvolutionTitleLabel(47069);
                labelWidget.setFonts(FontFactory.getFonts(4));
                labelWidget.setVisible(false);
                abstractWidget = labelWidget;
                break;
            }
            case 45: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.getEvolutionTitleLabel(47070);
                labelWidget.setFonts(FontFactory.getFonts(4));
                labelWidget.setVisible(false);
                abstractWidget = labelWidget;
                break;
            }
            case 46: {
                LabelCellWidget labelCellWidget = new LabelCellWidget();
                labelCellWidget.setTextId(47051);
                labelCellWidget.setAlignment(2, 0, 0, -1);
                ChoiceImageCellWidget choiceImageCellWidget = new ChoiceImageCellWidget();
                choiceImageCellWidget.setBitmaps(new int[]{8041, 48116, 48117});
                choiceImageCellWidget.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget.setModelID(71);
                NaviScreenFactory.refWidgets[47] = choiceImageCellWidget;
                ContainerCellWidget containerCellWidget = new ContainerCellWidget(203, 4, 390, 50);
                containerCellWidget.setAlignment(2, 0, 0, 0);
                containerCellWidget.setFonts(FontFactory.getFonts(4));
                containerCellWidget.add(labelCellWidget);
                containerCellWidget.add(choiceImageCellWidget);
                abstractWidget = containerCellWidget;
                break;
            }
            case 48: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(47032, NaviScreenFactory.getPaintArray(6));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8311, 8312, -1, 8313, -1, 8314, 8017, -1, 8315});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 49: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(47032, NaviScreenFactory.getPaintArray(6));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8311, 8312, -1, 8313, -1, 8314, 8017, -1, 8315});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 50: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(47067, NaviScreenFactory.getPaintArray(6));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8316, 8317, -1, 8318, -1, 8319, 8023, -1, 8320});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 51: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(47037, NaviScreenFactory.getPaintArray(6));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8321, 8322, -1, 8323, -1, 8324, 8029, -1, 8325});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 52: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNELabel(47068, NaviScreenFactory.getPaintArray(6));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8326, 8327, -1, 8328, -1, 8329, 8035, -1, 8330});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 53: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(47033, NaviScreenFactory.getPaintArray(6));
                NaviScreenFactory.refWidgets[54] = labelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8311, 8312, -1, 8313, -1, 8314, 8017, -1, 8315});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 55: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(47035, NaviScreenFactory.getPaintArray(6));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8316, 8317, -1, 8318, -1, 8319, 8023, -1, 8320});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 56: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(47038, NaviScreenFactory.getPaintArray(6));
                labelWidget.setEnabled(false);
                NaviScreenFactory.refWidgets[57] = labelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8321, 8322, -1, 8323, -1, 8324, 8029, -1, 8325});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 58: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNELabel(47041, NaviScreenFactory.getPaintArray(6));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8326, 8327, -1, 8328, -1, 8329, 8035, -1, 8330});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 59: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(47032, NaviScreenFactory.getPaintArray(6));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8311, 8312, -1, 8313, -1, 8314, 8017, -1, 8315});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 60: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(47067, NaviScreenFactory.getPaintArray(6));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8316, 8317, -1, 8318, -1, 8319, 8023, -1, 8320});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 61: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(47037, NaviScreenFactory.getPaintArray(6));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8321, 8322, -1, 8323, -1, 8324, 8029, -1, 8325});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 62: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNELabel(47068, NaviScreenFactory.getPaintArray(6));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8326, 8327, -1, 8328, -1, 8329, 8035, -1, 8330});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 63: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNELabel(47068, NaviScreenFactory.getPaintArray(6));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8326, 8327, -1, 8328, -1, 8329, 8035, -1, 8330});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 64: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(47225, NaviScreenFactory.getPaintArray(6));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8321, 8322, -1, 8323, -1, 8324, 8029, -1, 8325});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 65: {
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8311, 8312, -1, 8313, -1, 8314, 8017, -1, 8315});
                softKeyWidgetEvolution.setEnabled(false);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 66: {
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8316, 8317, -1, 8318, -1, 8319, 8023, -1, 8320});
                softKeyWidgetEvolution.setEnabled(false);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 67: {
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8321, 8322, -1, 8323, -1, 8324, 8029, -1, 8325});
                softKeyWidgetEvolution.setEnabled(false);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 68: {
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8326, 8327, -1, 8328, -1, 8329, 8035, -1, 8330});
                softKeyWidgetEvolution.setEnabled(false);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 69: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(47032, NaviScreenFactory.getPaintArray(16));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8311, 8312, -1, 8313, -1, 8314, 8017, -1, 8315});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 70: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(47067, NaviScreenFactory.getPaintArray(16));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8316, 8317, -1, 8318, -1, 8319, 8023, -1, 8320});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 71: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(47037, NaviScreenFactory.getPaintArray(16));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8321, 8322, -1, 8323, -1, 8324, 8029, -1, 8325});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 72: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNELabel(47068, NaviScreenFactory.getPaintArray(16));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8326, 8327, -1, 8328, -1, 8329, 8035, -1, 8330});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 73: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(47032, NaviScreenFactory.getPaintArray(16));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8311, 8312, -1, 8313, -1, 8314, 8017, -1, 8315});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 74: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(47067, NaviScreenFactory.getPaintArray(16));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8316, 8317, -1, 8318, -1, 8319, 8023, -1, 8320});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 75: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(47037, NaviScreenFactory.getPaintArray(16));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8321, 8322, -1, 8323, -1, 8324, 8029, -1, 8325});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 76: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNELabel(47068, NaviScreenFactory.getPaintArray(16));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8326, 8327, -1, 8328, -1, 8329, 8035, -1, 8330});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            default: {
                Framework.getLogChannel("ScreenFactory").log(10000, "Invalid reference widget id " + n + ".");
            }
        }
        NaviScreenFactory.refWidgets[n] = abstractWidget;
        return abstractWidget;
    }

    private static boolean evaluateAdrEditNavDestFormScreenStreetStreetdisabled7Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40015)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAdrEditNavDestFormScreenCityCitydisabled6Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40016)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAdrEditNavDestFormScreenPoiChoiceDestformpoi9Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40017)).getValue() == 5;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAdrEditNavDestFormScreenEmptystreetDestformstreet6Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40017)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAdrEditNavDestFormScreenEmptycitycenterDestformcitycenter6Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40017)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAdrEditNavDestFormScreenCrossingDestformcrossing6Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40017)).getValue() == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAdrEditNavDestFormScreenGeoposNavDestFormGeopos4Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40017)).getValue() == 6;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAdrEditNavDestFormScreenHouseNumberDestformhousenumber6Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40017)).getValue() == 4;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAdrEditNavDestFormScreenPoiDestformpoi8Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40017)).getValue() == 5;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAdrEditNavDestFormScreenLastDestinationsDisableEntryCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40368)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMapRCCIScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMapRCCIScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMapRCCIScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMapRCCIScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavAddDestFormScreenCountryCountrydisabled3Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40054)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavAddDestFormScreenCrossingDestformcrossing3Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40071)).getValue() == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavAddDestFormScreenCrossingCrossingdisabled3Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40056)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavAddDestFormScreenEmptystreetDestformstreet3Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40071)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavAddDestFormScreenEmptystreetEmptystreetdisabled3Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40058)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavAddDestFormScreenHouseNumberDestformhousenumber3Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40071)).getValue() == 4;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavAddDestFormScreenHouseNumberHousenumberdisabled3Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40062)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavAddDestFormScreenAddDestOffroadDisabled222Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40065)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavAddDestFormScreenAddDestOffroadVisible16Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40396)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavAddDestFormScreenAddDestDisabled2Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40065)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavAddDestFormScreenAddDestVisible9Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40396)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavAddDestFormScreenStreetStreetdisabled4Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40067)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavAddDestFormScreenCityCitydisabled3Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40069)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavAddDestFormScreenEmptycitycenterDestformcitycenter4Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40071)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavAddDestFormScreenEmptycitycenterEmptycitycenterdisabled3Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40070)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavAddDestFormScreenPoiChoiceDestformpoi5Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40071)).getValue() == 5;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavAddDestFormScreenGeoposNavDestFormGeopos2Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40071)).getValue() == 6;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavAddDestFormScreenPoiDestformpoi4Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40071)).getValue() == 5;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavAddDestFormScreenNoTopxAvailableTopxLengthIsNull2Condition() {
        try {
            return ((BufferedListModel)NaviScreenFactory.getModel(40108)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavCityFollowupScreenInputMapInvisbleCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() > 0 || SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavCityFollowupScreenInputMapDisableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40630)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavCityFollowupScreenCityPartsCityPartsInvisibleCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40580)).getValue() == 0 || SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavCityFollowupScreenPOIInvisibleForSetupCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavCityFollowupScreenPOIGreyout6Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 2 && ((ChoiceModel)NaviScreenFactory.getModel(40018)).getValue() == 0 || ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() != 2 && ((ChoiceModel)NaviScreenFactory.getModel(40434)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavCityFollowupScreenStreetStreetdisabled2Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 2 && ((ChoiceModel)NaviScreenFactory.getModel(40019)).getValue() == 0 || ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() != 2 && ((ChoiceModel)NaviScreenFactory.getModel(40080)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavCityFollowupScreenCenterSubSubcentersAvailableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40082)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavCityFollowupScreenCenterNoSubcenterCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40082)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavCityFollowupScreenCenterInvalidDestinationCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40630)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDataTransferStartScreenStartCopyEnabledCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(292)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition() {
        try {
            return SysConst.getSysConst(24) == 0 && ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 2 || ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 1 && SysConst.getSysConst(43) != 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 2 || ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 1 && (SysConst.getSysConst(43) != 1 || ((ChoiceModel)NaviScreenFactory.getModel(61)).getValue() != 1);
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 2 && SysConst.getSysConst(23) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenSkSWLabelDisabledCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40396)).getValue() == 1 || ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 1 && ((ChoiceModel)NaviScreenFactory.getModel(61)).getValue() != 1 || ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 2 || ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 1 && ((ChoiceModel)NaviScreenFactory.getModel(61)).getValue() != 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenSkNWDisableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40396)).getValue() == 1 || ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 1 && (((ChoiceModel)NaviScreenFactory.getModel(79)).getStatus() == 0 || ((ChoiceModel)NaviScreenFactory.getModel(61)).getValue() != 1);
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(71)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 1 && ((ChoiceModel)NaviScreenFactory.getModel(79)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenCountryCountrydisabledCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40090)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenEmptystreetDestformstreetCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40103)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenEmptystreetEmptystreetdisabledCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40093)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenHouseNumberDestformhousenumberCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40103)).getValue() == 4;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenHouseNumberHousenumberdisabledCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40095)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenAddDestEnable2Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40099)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenStartGuidanceNaviRouteGuidanceActiveCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40569)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenStartGuidanceStartGuidancedisabledCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40099)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenStreetStreetdisabledCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40100)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenCityCitydisabledCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40101)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenPoiChoiceDestformpoi2Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40103)).getValue() == 5;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenEmptycitycenterDestformcitycenterCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40103)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenCrossingDestformcrossingCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40103)).getValue() == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenGeoposNavDestFormGeoposCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40103)).getValue() == 6;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenPoiDestformpoiCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40103)).getValue() == 5;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenNoTopxAvailableTopxLengthIsNullCondition() {
        try {
            return ((BufferedListModel)NaviScreenFactory.getModel(40108)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenOffroadNavigationDevModeCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40234)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestMainFormScreenStopGuidanceRouteGuidanceStateActiveCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40569)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIAreaScreenSearchDisableEntryCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40611)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIAreaScreenSearchInvisibleInNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIAreaScreenGoogleSearchGoogleAvailableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40437)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIAreaScreenRouteNaviRouteGuidanceActiveCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40569)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIAreaScreenDestinationZzShowWidgetCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40609)).getValue() < 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIAreaScreenDestinationShowWidgetCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40609)).getValue() < 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIAreaScreenDestinationDisableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40609)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIAreaScreenTelephoneNumberDisableEntryCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40611)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIAreaScreenNationalDisableEntryCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40611)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIAreaScreenCitiesDisableEntryCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40611)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIClassScreenSearchHide2newsearchCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40216)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIClassCatScreenAllEntriesAllEntriesVisibleCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40128)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIClassCatScreenSearchSearchDisabledCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40215)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIClassCatListScreenSearchHide41Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40447)).getValue() < 6 || ((ChoiceModel)NaviScreenFactory.getModel(40214)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIClassCatListNoneScreenInfoTextMilesHideifKmCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40618)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIClassCatListNoneScreenInfoTextHideifMilesCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40618)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsScreenTelNumberTelNumberAvailable2Condition() {
        try {
            return ((LabelModel)NaviScreenFactory.getModel(40166)).getLength() > 0 && ((ChoiceModel)NaviScreenFactory.getModel(60)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsScreenCallNumberPhonenumberavailableandphoneavailableCondition() {
        try {
            return ((LabelModel)NaviScreenFactory.getModel(40166)).getLength() > 0 && ((ChoiceModel)NaviScreenFactory.getModel(60)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsScreenCallNumberEnabled2Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(30176)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsScreenSaveInAdrNaviADBnotavailableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40001)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsScreenSaveInAdrInvisibleInAdrCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsScreenParentChildParentChildAvailableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40168)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsBrowserScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsBrowserScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsBrowserScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsBrowserScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsParentChildScreenTelNumberTelNumberAvailable222Condition() {
        try {
            return ((LabelModel)NaviScreenFactory.getModel(40166)).getLength() > 0 && ((ChoiceModel)NaviScreenFactory.getModel(60)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsParentChildScreenCallNumberPhonenumberavailableandphoneavailable22Condition() {
        try {
            return ((LabelModel)NaviScreenFactory.getModel(40166)).getLength() > 0 && ((ChoiceModel)NaviScreenFactory.getModel(60)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsParentChildScreenCallNumberEnabled222Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(30176)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsParentChildScreenSaveInAdrNaviADBnotavailableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40001)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsParentChildScreenSaveInAdrInvisibleInAdrCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsParentChildTravelGuideScreenTelNumberTelNumberAvailable22222Condition() {
        try {
            return ((LabelModel)NaviScreenFactory.getModel(40166)).getLength() > 0 && ((ChoiceModel)NaviScreenFactory.getModel(60)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsParentChildTravelGuideScreenCallNumberPhonenumberavailableandphoneavailable2222Condition() {
        try {
            return ((LabelModel)NaviScreenFactory.getModel(40166)).getLength() > 0 && ((ChoiceModel)NaviScreenFactory.getModel(60)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsParentChildTravelGuideScreenCallNumberEnabled22222Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(30176)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsParentChildTravelGuideScreenSaveInAdrNaviADBnotavailableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40001)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsParentChildTravelGuideScreenSaveInAdrInvisibleInAdrCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsTravelGuideScreenTelNumberTelNumberAvailable232Condition() {
        try {
            return ((LabelModel)NaviScreenFactory.getModel(40166)).getLength() > 0 && ((ChoiceModel)NaviScreenFactory.getModel(60)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsTravelGuideScreenCallNumberPhonenumberavailableandphoneavailable32Condition() {
        try {
            return ((LabelModel)NaviScreenFactory.getModel(40166)).getLength() > 0 && ((ChoiceModel)NaviScreenFactory.getModel(60)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsTravelGuideScreenCallNumberEnabled232Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(30176)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsTravelGuideScreenSaveInAdrNaviADBnotavailableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40001)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsTravelGuideScreenSaveInAdrInvisiInAdrCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIDetailsTravelGuideScreenParentChildParentChildAvailable32Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40168)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIGoogleDetailsScreenTelNumberTelNumberAvailableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(60)).getValue() == 0 && ((LabelModel)NaviScreenFactory.getModel(40588)).getLength() > 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIGoogleDetailsScreenCallNumberPhonenumberavailableandphoneavailableCondition() {
        try {
            return ((LabelModel)NaviScreenFactory.getModel(40588)).getLength() > 0 && ((ChoiceModel)NaviScreenFactory.getModel(60)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIGoogleDetailsScreenCallNumberEnabledCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(30176)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIGoogleDetailsScreenSaveInAdrNaviADBnotavailableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40001)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIGoogleDetailsScreenSaveInAdrDisableInadrCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIGoogleDetailsScreenInformationDisableEntryCondition() {
        try {
            return ((ButtonModel)NaviScreenFactory.getModel(40612)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIGoogleListScreenNextPageHideNextPageButtonCondition() {
        try {
            return ((ButtonModel)NaviScreenFactory.getModel(40595)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIGoogleListScreenPreviousPageNoPreviousPageVisibileCondition() {
        try {
            return ((ButtonModel)NaviScreenFactory.getModel(40596)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavDestPOIParentChildFoundAlphaScreenSearchNameHide199Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40199)).getValue() < 6;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapAdrFormScreenAdrSaveEntryNavMemoryAdrFormValidEntryCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40326)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapAdrFormScreenAdrEditNavMemoryAdrFormValidEntryCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40326)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapAdrFormScreenAdrTopDisabledCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40326)).getValue() == 0 || ((ChoiceModel)NaviScreenFactory.getModel(40371)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapAdrFormScreenAdrCategoryNavMemoryAdrFormValidEntryCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40326)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapAdrFormScreenAdrForeNameNavMemoryAdrFormValidEntryCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40326)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapAdrStoreScreenSearchEntryDisableSearchEntry22Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40329)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapAdrStoreScreenNewEntryDisableNewEntry2222Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40333)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapFullScreenScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapFullScreenScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapFullScreenScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapFullScreenScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapFullScreenScreenSideBarMenuDisableRouteSelectionCondition() {
        try {
            return ((RangeModel)NaviScreenFactory.getModel(40295)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapFullScreenScreenSideBarMenuCursorPos5Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40278)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapFullScreenScreenSideBarMenuCursorPosElseCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40278)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapFullScreenScreenTopBarLatLongTopbarVisibleCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40281)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapFullScreenScreenSideBarMagnificationMapMagificationDisabled32Condition() {
        try {
            return ((RangeModel)NaviScreenFactory.getModel(40284)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapFullScreenScreenSideBarOrientationMapOrientationDisabled32Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40289)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapFullScreenScreenSideBarMenuRouteSelectionRouteSelectionNotVisibleCondition() {
        try {
            return ((RangeModel)NaviScreenFactory.getModel(40295)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapFullScreenScreenSideBarScrollDisable2332Condition() {
        try {
            return ((RangeModel)NaviScreenFactory.getModel(40296)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapFullScreenBasicScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapFullScreenBasicScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapFullScreenBasicScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapFullScreenBasicScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapFullScreenBasicScreenSideBarOrientationDisabledCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40289)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapSelFollowupNoPOIScreenSaveInAdrNaviADBnotavailableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40001)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapSelFollowupPOIScreenTelNumberTelNumberAvailable4Condition() {
        try {
            return ((LabelModel)NaviScreenFactory.getModel(40308)).getLength() > 0 && ((ChoiceModel)NaviScreenFactory.getModel(60)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapSelFollowupPOIScreenCallNumberNaviTelUnlockedCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(30176)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapSelFollowupPOIScreenCallNumberTelNumberAvailable3Condition() {
        try {
            return ((LabelModel)NaviScreenFactory.getModel(40308)).getLength() > 0 && ((ChoiceModel)NaviScreenFactory.getModel(60)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapSelFollowupPOIScreenSaveInAdrNaviADBnotavailableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40001)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapSelFollowupPOITravelGuideScreenTelNumberTelNumberAvailable4Condition() {
        try {
            return ((LabelModel)NaviScreenFactory.getModel(40308)).getLength() > 0 && ((ChoiceModel)NaviScreenFactory.getModel(60)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapSelFollowupPOITravelGuideScreenCallNumberNaviTelUnlockedCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(30176)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapSelFollowupPOITravelGuideScreenCallNumberTelNumberAvailable3Condition() {
        try {
            return ((LabelModel)NaviScreenFactory.getModel(40308)).getLength() > 0 && ((ChoiceModel)NaviScreenFactory.getModel(60)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMapSelFollowupPOITravelGuideScreenSaveInAdrNaviADBnotavailableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40001)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemAdrFormScreenAdrSaveEntryDisabledCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40326)).getValue() == 0 || ((ChoiceModel)NaviScreenFactory.getModel(40333)).getValue() == 0 && ((ChoiceModel)NaviScreenFactory.getModel(40610)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemAdrFormScreenAdrEditDisableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40326)).getValue() == 0 || ((ChoiceModel)NaviScreenFactory.getModel(40333)).getValue() == 0 && ((ChoiceModel)NaviScreenFactory.getModel(40610)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemAdrFormScreenAdrTopDisabled29Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40326)).getValue() == 0 || ((ChoiceModel)NaviScreenFactory.getModel(40371)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemAdrFormScreenAdrCategoryNavMemoryAdrFormValidEntryCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40326)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemAdrFormScreenAdrForeNameNavMemoryAdrFormValidEntryCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40326)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemAdrLoadMainScreenMenuInfiniteSDSListImagesshownCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(48)).getValue() == 2 || ((ChoiceModel)NaviScreenFactory.getModel(48)).getValue() == 4 || ((ChoiceModel)NaviScreenFactory.getModel(48)).getValue() == 6 || ((ChoiceModel)NaviScreenFactory.getModel(48)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemAdrLoadMainScreenSearchEntryDisabled5Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40329)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemAdrStoreMainScreenSearchEntryDisableSearchEntryCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40329)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemAdrStoreMainScreenNewEntryDisableNewEntry22Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40333)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemPetrolStationDetailsScreenTelNumberTelNumberAvailableCondition() {
        try {
            return ((LabelModel)NaviScreenFactory.getModel(40357)).getLength() > 0 && ((ChoiceModel)NaviScreenFactory.getModel(60)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemPetrolStationDetailsScreenCallNumberNaviTelUnlockedCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(30176)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemPetrolStationDetailsScreenCallNumberTelNumberAvailableCondition() {
        try {
            return ((LabelModel)NaviScreenFactory.getModel(40357)).getLength() > 0 && ((ChoiceModel)NaviScreenFactory.getModel(60)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemPetrolStationDetailsScreenSaveInAdrNaviADBnotavailableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40001)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemPetrolStationDetailsTravelGuideScreenTelNumberTelNumberAvailable5Condition() {
        try {
            return ((LabelModel)NaviScreenFactory.getModel(40357)).getLength() > 0 && ((ChoiceModel)NaviScreenFactory.getModel(60)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemPetrolStationDetailsTravelGuideScreenCallNumberNaviTelUnlockedCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(30176)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemPetrolStationDetailsTravelGuideScreenCallNumberTelNumberAvailable4Condition() {
        try {
            return ((LabelModel)NaviScreenFactory.getModel(40357)).getLength() > 0 && ((ChoiceModel)NaviScreenFactory.getModel(60)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemPetrolStationDetailsTravelGuideScreenSaveInAdrNaviADBnotavailableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40001)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemTopXListScreenMenuSDSListImagesshownCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(48)).getValue() == 2 || ((ChoiceModel)NaviScreenFactory.getModel(48)).getValue() == 4 || ((ChoiceModel)NaviScreenFactory.getModel(48)).getValue() == 6 || ((ChoiceModel)NaviScreenFactory.getModel(48)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemoryLastScreenMenuSDSListImagesshownCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(48)).getValue() == 2 || ((ChoiceModel)NaviScreenFactory.getModel(48)).getValue() == 4 || ((ChoiceModel)NaviScreenFactory.getModel(48)).getValue() == 6 || ((ChoiceModel)NaviScreenFactory.getModel(48)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemoryMainScreenSaveCLToAddressbookNaviADBnotavailableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40001)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemoryMainScreenSaveAddressbookShowONlyIfValidDestinationCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40099)).getValue() > 0 && ((ChoiceModel)NaviScreenFactory.getModel(40001)).getValue() > 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemoryMainScreenLoadAddressbookNoAddressesAvailableornoadbavailableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40338)).getValue() == 0 || ((ChoiceModel)NaviScreenFactory.getModel(40001)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemoryMainScreenSaveRouteRouteAvailableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40362)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemoryMainScreenDeleteLastDestinationsLDListDisabled2Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40368)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemoryMainScreenLastDestinationLDdisabledCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40368)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemoryMainScreenDeleteRouteRouteListdisabled2Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40370)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavMemoryMainScreenLoadRouteRouteListdisabledCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40370)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageFormScreenCountryCountrydisabled4Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40054)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageFormScreenCrossingDestformcrossing4Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40071)).getValue() == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageFormScreenCrossingCrossingdisabled4Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40056)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageFormScreenEmptystreetDestformstreet4Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40071)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageFormScreenEmptystreetEmptystreetdisabled4Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40058)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageFormScreenHouseNumberDestformhousenumber4Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40071)).getValue() == 4;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageFormScreenHouseNumberHousenumberdisabled4Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40062)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageFormScreenStreetStreetdisabled5Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40067)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageFormScreenCityCitydisabled4Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40069)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageFormScreenEmptycitycenterDestformcitycenter5Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40071)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageFormScreenEmptycitycenterEmptycitycenterdisabled4Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40070)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageFormScreenPoiChoiceDestformpoi7Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40071)).getValue() == 5;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageFormScreenGeoposNavDestFormGeopos3Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40071)).getValue() == 6;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageFormScreenPoiDestformpoi6Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40071)).getValue() == 5;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageFormScreenNoTopxAvailableTopxLengthIsNull3Condition() {
        try {
            return ((BufferedListModel)NaviScreenFactory.getModel(40108)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageFormScreenSubTitleOffroadNavigationOffroadActiveCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40396)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageFormScreenSubTitleNavigationOffroadActiveCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40396)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageMainScreenDeleteDestNaviRPCurrentDestinationnoteditableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40453)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageMainScreenMoveDestNaviRPCurrentDestinationnoteditableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40453)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageMainScreenMoveDestNotMoveableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40582)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageMainScreenChangeDestNaviRPCurrentDestinationnoteditableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40453)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageMainScreenChangeDestDestinationNotChangeableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40573)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageMoveScreenSpace4LinesNavRouteplanSpace4LinesCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40494)).getValue() == 3 || ((ChoiceModel)NaviScreenFactory.getModel(40494)).getValue() == 8;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageMoveScreenSpace3LinesNavRouteplanSpace3LinesCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40494)).getValue() == 4 || ((ChoiceModel)NaviScreenFactory.getModel(40494)).getValue() == 9;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageMoveScreenSpace2LinesNavRouteplanSpace2LinesCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40494)).getValue() == 5 || ((ChoiceModel)NaviScreenFactory.getModel(40494)).getValue() == 10;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageMoveScreenSpace1LineSpace1LineCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40494)).getValue() == 6 || ((ChoiceModel)NaviScreenFactory.getModel(40494)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageMoveScreenStopRGRouteGuidanceStateActiveCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40569)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRPStageMoveScreenStartRGRouteGuidanceStateActiveCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40569)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRgCalcWaitScreenTunnelOptionTunnelEnabledCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40474)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRgCalcWaitScreenTunnelOptionInvisibleInNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRgCalcWaitScreenFerryOptionFerryCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40470)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRgCalcWaitScreenHighwayOptionHighwayCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40471)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRgCalcWaitScreenTollOptionTollCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40472)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRgConfirmScreenDemoModeEnableInDemoModeCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40041)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRouteplanDestFormScreenStartRGRouteGuidanceStateActive5Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40569)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRouteplanDestFormScreenStartRGDisableCondition() {
        try {
            return ((BufferedListModel)NaviScreenFactory.getModel(40482)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRouteplanDestFormScreenSpace4LinesNavRouteplanSpace4LinesCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40494)).getValue() == 3 || ((ChoiceModel)NaviScreenFactory.getModel(40494)).getValue() == 8;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRouteplanDestFormScreenSpace3LinesNavRouteplanSpace3LinesCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40494)).getValue() == 4 || ((ChoiceModel)NaviScreenFactory.getModel(40494)).getValue() == 9;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRouteplanDestFormScreenSpace2LinesNavRouteplanSpace2LinesCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40494)).getValue() == 5 || ((ChoiceModel)NaviScreenFactory.getModel(40494)).getValue() == 10;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRouteplanDestFormScreenSpace1LineNavRouteplanSpace1LineCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40494)).getValue() == 6;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRouteplanDestFormScreenStopRGRouteGuidanceStateActive42Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40569)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRouteplanDestPosScreenSpace4LinesNavRouteplanSpace4LinesCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40494)).getValue() == 3 || ((ChoiceModel)NaviScreenFactory.getModel(40494)).getValue() == 8;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRouteplanDestPosScreenSpace3LinesNavRouteplanSpace3LinesCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40494)).getValue() == 4 || ((ChoiceModel)NaviScreenFactory.getModel(40494)).getValue() == 9;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRouteplanDestPosScreenSpace2LinesNavRouteplanSpace2LinesCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40494)).getValue() == 5 || ((ChoiceModel)NaviScreenFactory.getModel(40494)).getValue() == 10;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRouteplanDestPosScreenSpace1LineSpace1LineCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40494)).getValue() == 6 || ((ChoiceModel)NaviScreenFactory.getModel(40494)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRpBlockScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRpBlockScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRpBlockScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRpBlockScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRpMainScreenRouteBlockNaviRouteGuidanceActiveCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40569)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRpMainScreenRouteListNaviRouteGuidanceActiveCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40569)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRpRouteOptScreenOptionTrainHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRpRouteOptScreenOptionTunnelHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRpRouteOptScreenOptionVignetteInvisibleInNarCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavRpRouteOptScreenAltRoutesHUTypeBasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSDSDestPOIAreaPopupScreenDestinationZzNavinavRouteLoadedfalseCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40467)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSDSDestPOIAreaPopupScreenDestinationNavinavRouteLoadedfalseCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40467)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSDSDestPOIAreaPopupScreenDestinationDisableCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40632)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSDSDestPOIAreaPopupScreenRouteNaviRouteGuidanceActiveCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40569)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSDSDestPOIClassCatNameScreenSubTitlePOIPoiSubtitleCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40503)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSDSDestPOIClassCatNameScreenSubTitleShortcutSubtitleShortcutCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40503)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSDSDestPOIClassCatNameScreenSubTitleDefaultCatSubtitleCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40503)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(71)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupMainScreenSkSELabelEOLBluetoothpresentCondition() {
        try {
            return SysConst.getSysConst(43) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition() {
        try {
            return SysConst.getSysConst(43) == 1 && ((ChoiceModel)NaviScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupMainScreenDataTransferShowOnlyIfBasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupMainScreenDataTransferEnabledCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(292)).getValue() == 1 && ((ChoiceModel)NaviScreenFactory.getModel(67)).getValue() != 2 && ((ChoiceModel)NaviScreenFactory.getModel(40631)).getValue() == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupMainScreenSpeechNotesBasicHUTypeBasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupMainScreenSpeechNotesHUTypeBasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupMainScreenAddInfosHUTypeBasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupMainScreenMapTypeBasicHUTypeBasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupMainScreenMapTypeHUTypeBasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupMainScreenSkNEAppSettingsInitializedCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupMainScreenSkSWAppSettingsInitializedCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(79)).getStatus() == 0 || ((ChoiceModel)NaviScreenFactory.getModel(61)).getValue() != 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupMainScreenSkNWLabelTimeSettingsSoftleyhideCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(79)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupMainScreenMapOrientationDisabled27Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40534)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupMainScreenEntertainmentVolumeDisabledCondition() {
        try {
            return ((RangeModel)NaviScreenFactory.getModel(100022)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupMainScreenEntertainmentVolumeInvisibleCondition() {
        try {
            return ((RangeModel)NaviScreenFactory.getModel(100022)).getStatus() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupMainScreenNaviAnnVolumeDisableCondition() {
        try {
            return ((RangeModel)NaviScreenFactory.getModel(100023)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupMapScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupMapScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupMapScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupMapScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupPModeScreenDemoModeEnableOnlyIfCarIsNotMovingAtAllCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40041)).getStatus() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupPosMenuScreenAsDestinationBasicHUTypeBasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupPosMenuScreenAsDestinationBasicDisableIfDestNotReadyCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40549)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupPosMenuScreenPlaceInMapDisabled4Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40549)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupPosMenuScreenPlaceInMapHUTypeBasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupPosMenuScreenGapHUTypeBasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupPosMenuScreenCrossingHUTypeBasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupPosMenuScreenCrossingEnableCrossingCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40583)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupPosMenuScreenCityCitydisabled5Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40543)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupPosMenuScreenStreetStreetdisabled6Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40551)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupVolNavDecScreenRotaryDisableCondition() {
        try {
            return ((RangeModel)NaviScreenFactory.getModel(100022)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupVolNavDecScreenRotaryInvisibleCondition() {
        try {
            return ((RangeModel)NaviScreenFactory.getModel(100022)).getStatus() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavSetupVolNavTMCScreenRotaryTAMessageActiveCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(69)).getValue() == 1 || ((RangeModel)NaviScreenFactory.getModel(100023)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavStreetFollowupScreenInputMapInvisible11Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() > 0 || SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavStreetFollowupScreenInputMapDisabledIfNoValidDestCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40622)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavStreetFollowupScreenHousenumberHndisabledCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40011)).getValue() == 0 && ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 2 || ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() != 2 && ((ChoiceModel)NaviScreenFactory.getModel(40564)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavStreetFollowupScreenHousenumberInvisibleForSetupScreensCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavStreetFollowupScreenCrossingEnabledCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40562)).getValue() == 0 && ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() != 2 || ((ChoiceModel)NaviScreenFactory.getModel(40020)).getValue() == 0 && ((ChoiceModel)NaviScreenFactory.getModel(40097)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNaviErrorBasicScreenInstallDBOnlyVisibleForErrorCode7Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40251)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNaviErrorBasicScreenInstallDBEnabledCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(292)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNaviErrorBasicScreenNoMediumSatNoMediumSatCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40251)).getValue() == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNaviErrorBasicScreenCheckingMediumErrorcode8Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40251)).getValue() == 8;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNaviErrorBasicScreenUnknownErrorcode0Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40251)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNaviErrorBasicScreenNotIdenticalMediumErrorcode7Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40251)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNaviErrorBasicScreenNotCompatibleErrorcode6Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40251)).getValue() == 6;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNaviErrorBasicScreenDiskrequestNotActivatedErrorcode1Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40251)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNaviErrorBasicScreenDiskrequestDiskerrorErrorcode4Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40251)).getValue() == 4;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNaviErrorBasicScreenDiskrequestDamagedErrorcode2Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40251)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNaviErrorBasicScreenDiskrequestEjectDiskrequestEjectCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40251)).getValue() == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNaviErrorEvolutionScreenNoMediumSatNoMediumSatCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40251)).getValue() == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNaviErrorEvolutionScreenUnknownErrorcode0Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40251)).getValue() == 0 || ((ChoiceModel)NaviScreenFactory.getModel(40251)).getValue() == 7 || ((ChoiceModel)NaviScreenFactory.getModel(40251)).getValue() == 8;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNaviErrorEvolutionScreenNotCompatibleErrorcode6Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40251)).getValue() == 6;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNaviErrorEvolutionScreenDiskrequestNotActivatedErrorcode1Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40251)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNaviErrorEvolutionScreenDiskrequestDiskerrorErrorcode4Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40251)).getValue() == 4;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNaviErrorEvolutionScreenDiskrequestDamagedErrorcode2Condition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40251)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNaviErrorEvolutionScreenDiskrequestEjectDiskrequestEjectCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(40251)).getValue() == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNaviNewDbFoundScreenInstallDbEnabledCondition() {
        try {
            return ((ChoiceModel)NaviScreenFactory.getModel(67)).getValue() != 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    public void executeCondition(int n, int n2, HMIView[] hMIViewArray) {
        switch (n2) {
            case 40129: {
                this.executeConditionadrEditNavDestFormScreen(n, hMIViewArray);
                break;
            }
            case 40098: {
                this.executeConditionfuelFeatureWarningScreen(n, hMIViewArray);
                break;
            }
            case 40157: {
                this.executeConditioninfoMapRCCIScreen(n, hMIViewArray);
                break;
            }
            case 40161: {
                this.executeConditioninfoMapRCCIBasicScreen(n, hMIViewArray);
                break;
            }
            case 40002: {
                this.executeConditionnavAddDestFormScreen(n, hMIViewArray);
                break;
            }
            case 40008: {
                this.executeConditionnavCityFollowupScreen(n, hMIViewArray);
                break;
            }
            case 40184: {
                this.executeConditionnavDataErrorScreen(n, hMIViewArray);
                break;
            }
            case 40180: {
                this.executeConditionnavDataExistingDataScreen(n, hMIViewArray);
                break;
            }
            case 40181: {
                this.executeConditionnavDataNospaceScreen(n, hMIViewArray);
                break;
            }
            case 40179: {
                this.executeConditionnavDataSelectSlotScreen(n, hMIViewArray);
                break;
            }
            case 40178: {
                this.executeConditionnavDataTransferActiveScreen(n, hMIViewArray);
                break;
            }
            case 40182: {
                this.executeConditionnavDataTransferActiveOkScreen(n, hMIViewArray);
                break;
            }
            case 40183: {
                this.executeConditionnavDataTransferCancelScreen(n, hMIViewArray);
                break;
            }
            case 40177: {
                this.executeConditionnavDataTransferStartScreen(n, hMIViewArray);
                break;
            }
            case 40144: {
                this.executeConditionnavDebugPopupScreen(n, hMIViewArray);
                break;
            }
            case 40011: {
                this.executeConditionnavDestCityFollowUpPartsListScreen(n, hMIViewArray);
                break;
            }
            case 40185: {
                this.executeConditionnavDestCityFollowUpPartsSpellerScreen(n, hMIViewArray);
                break;
            }
            case 40017: {
                this.executeConditionnavDestEditCrossScreen(n, hMIViewArray);
                break;
            }
            case 40130: {
                this.executeConditionnavDestEditGeoposScreen(n, hMIViewArray);
                break;
            }
            case 40057: {
                this.executeConditionnavDestEditPOITelScreen(n, hMIViewArray);
                break;
            }
            case 40012: {
                this.executeConditionnavDestEditStreetAfterCityScreen(n, hMIViewArray);
                break;
            }
            case 40001: {
                this.executeConditionnavDestMainFormScreen(n, hMIViewArray);
                break;
            }
            case 40051: {
                this.executeConditionnavDestPOIAreaScreen(n, hMIViewArray);
                break;
            }
            case 40053: {
                this.executeConditionnavDestPOIAreaDefScreen(n, hMIViewArray);
                break;
            }
            case 40068: {
                this.executeConditionnavDestPOIClassScreen(n, hMIViewArray);
                break;
            }
            case 40069: {
                this.executeConditionnavDestPOIClassCatScreen(n, hMIViewArray);
                break;
            }
            case 40070: {
                this.executeConditionnavDestPOIClassCatListScreen(n, hMIViewArray);
                break;
            }
            case 40195: {
                this.executeConditionnavDestPOIClassCatListNoneScreen(n, hMIViewArray);
                break;
            }
            case 40071: {
                this.executeConditionnavDestPOIClassCatListUniqScreen(n, hMIViewArray);
                break;
            }
            case 40073: {
                this.executeConditionnavDestPOIClassNameinputListScreen(n, hMIViewArray);
                break;
            }
            case 40074: {
                this.executeConditionnavDestPOIClassNameinputListUniqScreen(n, hMIViewArray);
                break;
            }
            case 40072: {
                this.executeConditionnavDestPOIClassNameinputSpellerScreen(n, hMIViewArray);
                break;
            }
            case 40056: {
                this.executeConditionnavDestPOIDetailsScreen(n, hMIViewArray);
                break;
            }
            case 40154: {
                this.executeConditionnavDestPOIDetailsBrowserScreen(n, hMIViewArray);
                break;
            }
            case 40135: {
                this.executeConditionnavDestPOIDetailsParentChildScreen(n, hMIViewArray);
                break;
            }
            case 40153: {
                this.executeConditionnavDestPOIDetailsParentChildTravelGuideScreen(n, hMIViewArray);
                break;
            }
            case 40152: {
                this.executeConditionnavDestPOIDetailsTravelGuideScreen(n, hMIViewArray);
                break;
            }
            case 40054: {
                this.executeConditionnavDestPOIFilter1Screen(n, hMIViewArray);
                break;
            }
            case 40175: {
                this.executeConditionnavDestPOIGoogleDetailsScreen(n, hMIViewArray);
                break;
            }
            case 40190: {
                this.executeConditionnavDestPOIGoogleEmptyScreen(n, hMIViewArray);
                break;
            }
            case 40188: {
                this.executeConditionnavDestPOIGoogleErrorScreen(n, hMIViewArray);
                break;
            }
            case 40187: {
                this.executeConditionnavDestPOIGoogleHistoryScreen(n, hMIViewArray);
                break;
            }
            case 40186: {
                this.executeConditionnavDestPOIGoogleListScreen(n, hMIViewArray);
                break;
            }
            case 40174: {
                this.executeConditionnavDestPOIGoogleListOLDScreen(n, hMIViewArray);
                break;
            }
            case 40172: {
                this.executeConditionnavDestPOIGoogleSpellerScreen(n, hMIViewArray);
                break;
            }
            case 40173: {
                this.executeConditionnavDestPOIGoogleWaitScreen(n, hMIViewArray);
                break;
            }
            case 40052: {
                this.executeConditionnavDestPOINoCategoryScreen(n, hMIViewArray);
                break;
            }
            case 40055: {
                this.executeConditionnavDestPOIParentChildScreen(n, hMIViewArray);
                break;
            }
            case 40059: {
                this.executeConditionnavDestPOIParentChildFoundAlphaScreen(n, hMIViewArray);
                break;
            }
            case 40078: {
                this.executeConditionnavDestPOISelAmbCityScreen(n, hMIViewArray);
                break;
            }
            case 40075: {
                this.executeConditionnavDestPOISelCityScreen(n, hMIViewArray);
                break;
            }
            case 40077: {
                this.executeConditionnavDestPOISelCityListScreen(n, hMIViewArray);
                break;
            }
            case 40076: {
                this.executeConditionnavDestPOISelCitySpellerScreen(n, hMIViewArray);
                break;
            }
            case 40079: {
                this.executeConditionnavDestPOITelListScreen(n, hMIViewArray);
                break;
            }
            case 40058: {
                this.executeConditionnavDestPOITelUniqueScreen(n, hMIViewArray);
                break;
            }
            case 40014: {
                this.executeConditionnavDestSelAmbStreetAfterCityScreen(n, hMIViewArray);
                break;
            }
            case 40090: {
                this.executeConditionnavDestSelAmbZipScreen(n, hMIViewArray);
                break;
            }
            case 40018: {
                this.executeConditionnavDestSelCrossScreen(n, hMIViewArray);
                break;
            }
            case 40013: {
                this.executeConditionnavDestSelStreetAfterCityScreen(n, hMIViewArray);
                break;
            }
            case 40176: {
                this.executeConditionnavDestSelStreetAmbCItySpellerScreen(n, hMIViewArray);
                break;
            }
            case 40061: {
                this.executeConditionnavDestSelStreetAmbCityChoiceScreen(n, hMIViewArray);
                break;
            }
            case 40060: {
                this.executeConditionnavDestSelStreetAmbCityListScreen(n, hMIViewArray);
                break;
            }
            case 40050: {
                this.executeConditionnavDestTopScreen(n, hMIViewArray);
                break;
            }
            case 40010: {
                this.executeConditionnavEditCitynameScreen(n, hMIViewArray);
                break;
            }
            case 40016: {
                this.executeConditionnavEditHnScreen(n, hMIViewArray);
                break;
            }
            case 40015: {
                this.executeConditionnavEditStreetSelCityScreen(n, hMIViewArray);
                break;
            }
            case 40021: {
                this.executeConditionnavInfoScreen(n, hMIViewArray);
                break;
            }
            case 40147: {
                this.executeConditionnavMapAdrFormScreen(n, hMIViewArray);
                break;
            }
            case 40148: {
                this.executeConditionnavMapAdrFormEditScreen(n, hMIViewArray);
                break;
            }
            case 40146: {
                this.executeConditionnavMapAdrSearchScreen(n, hMIViewArray);
                break;
            }
            case 40145: {
                this.executeConditionnavMapAdrStoreScreen(n, hMIViewArray);
                break;
            }
            case 40149: {
                this.executeConditionnavMapAdrStoreSuccessScreen(n, hMIViewArray);
                break;
            }
            case 40048: {
                this.executeConditionnavMapFollowUpOLDREFScreen(n, hMIViewArray);
                break;
            }
            case 40080: {
                this.executeConditionnavMapFullScreenScreen(n, hMIViewArray);
                break;
            }
            case 40103: {
                this.executeConditionnavMapFullScreenBasicScreen(n, hMIViewArray);
                break;
            }
            case 40139: {
                this.executeConditionnavMapSelFollowupNoPOIScreen(n, hMIViewArray);
                break;
            }
            case 40141: {
                this.executeConditionnavMapSelFollowupNoPOIPosScreen(n, hMIViewArray);
                break;
            }
            case 40138: {
                this.executeConditionnavMapSelFollowupPOIScreen(n, hMIViewArray);
                break;
            }
            case 40140: {
                this.executeConditionnavMapSelFollowupPOIPosScreen(n, hMIViewArray);
                break;
            }
            case 40168: {
                this.executeConditionnavMapSelFollowupPOITravelGuideScreen(n, hMIViewArray);
                break;
            }
            case 40046: {
                this.executeConditionnavMapStageDestScreen(n, hMIViewArray);
                break;
            }
            case 40047: {
                this.executeConditionnavMapStoreSuccessScreen(n, hMIViewArray);
                break;
            }
            case 40085: {
                this.executeConditionnavMemAdrFormScreen(n, hMIViewArray);
                break;
            }
            case 40087: {
                this.executeConditionnavMemAdrFormEditScreen(n, hMIViewArray);
                break;
            }
            case 40083: {
                this.executeConditionnavMemAdrLoadMainScreen(n, hMIViewArray);
                break;
            }
            case 40082: {
                this.executeConditionnavMemAdrSearchScreen(n, hMIViewArray);
                break;
            }
            case 40084: {
                this.executeConditionnavMemAdrStoreMainScreen(n, hMIViewArray);
                break;
            }
            case 40086: {
                this.executeConditionnavMemAdrStoreSuccessScreen(n, hMIViewArray);
                break;
            }
            case 40081: {
                this.executeConditionnavMemDestTopScreen(n, hMIViewArray);
                break;
            }
            case 40033: {
                this.executeConditionnavMemLastDeleteAllScreen(n, hMIViewArray);
                break;
            }
            case 40031: {
                this.executeConditionnavMemLastDeleteMainScreen(n, hMIViewArray);
                break;
            }
            case 40032: {
                this.executeConditionnavMemLastDeleteSingleScreen(n, hMIViewArray);
                break;
            }
            case 40099: {
                this.executeConditionnavMemPetrolStationDetailsScreen(n, hMIViewArray);
                break;
            }
            case 40171: {
                this.executeConditionnavMemPetrolStationDetailsTravelGuideScreen(n, hMIViewArray);
                break;
            }
            case 40100: {
                this.executeConditionnavMemPetrolStationFoundScreen(n, hMIViewArray);
                break;
            }
            case 40093: {
                this.executeConditionnavMemPoiDetailsScreen(n, hMIViewArray);
                break;
            }
            case 40094: {
                this.executeConditionnavMemPoiFoundScreen(n, hMIViewArray);
                break;
            }
            case 40092: {
                this.executeConditionnavMemPoiNotFoundScreen(n, hMIViewArray);
                break;
            }
            case 40065: {
                this.executeConditionnavMemRouteDelScreen(n, hMIViewArray);
                break;
            }
            case 40067: {
                this.executeConditionnavMemRouteDelSuccessScreen(n, hMIViewArray);
                break;
            }
            case 40064: {
                this.executeConditionnavMemRouteLoadScreen(n, hMIViewArray);
                break;
            }
            case 40063: {
                this.executeConditionnavMemRouteSaveScreen(n, hMIViewArray);
                break;
            }
            case 40066: {
                this.executeConditionnavMemRouteSaveSuccessScreen(n, hMIViewArray);
                break;
            }
            case 40091: {
                this.executeConditionnavMemTopPOISelScreen(n, hMIViewArray);
                break;
            }
            case 40096: {
                this.executeConditionnavMemTopXListScreen(n, hMIViewArray);
                break;
            }
            case 40020: {
                this.executeConditionnavMemoryLastScreen(n, hMIViewArray);
                break;
            }
            case 40019: {
                this.executeConditionnavMemoryMainScreen(n, hMIViewArray);
                break;
            }
            case 40101: {
                this.executeConditionnavRPDeleteScreen(n, hMIViewArray);
                break;
            }
            case 40042: {
                this.executeConditionnavRPStageDeleteScreen(n, hMIViewArray);
                break;
            }
            case 40040: {
                this.executeConditionnavRPStageFormScreen(n, hMIViewArray);
                break;
            }
            case 40041: {
                this.executeConditionnavRPStageMainScreen(n, hMIViewArray);
                break;
            }
            case 40043: {
                this.executeConditionnavRPStageMoveScreen(n, hMIViewArray);
                break;
            }
            case 40023: {
                this.executeConditionnavRgCalcWaitScreen(n, hMIViewArray);
                break;
            }
            case 40022: {
                this.executeConditionnavRgConfirmScreen(n, hMIViewArray);
                break;
            }
            case 40025: {
                this.executeConditionnavRgFailRouteScreen(n, hMIViewArray);
                break;
            }
            case 40024: {
                this.executeConditionnavRgFailSingleScreen(n, hMIViewArray);
                break;
            }
            case 40035: {
                this.executeConditionnavRouteplanDestDeleteAllScreen(n, hMIViewArray);
                break;
            }
            case 40003: {
                this.executeConditionnavRouteplanDestFormScreen(n, hMIViewArray);
                break;
            }
            case 40034: {
                this.executeConditionnavRouteplanDestPosScreen(n, hMIViewArray);
                break;
            }
            case 40088: {
                this.executeConditionnavRouteplanDestPosFullScreen(n, hMIViewArray);
                break;
            }
            case 40089: {
                this.executeConditionnavRouteplanDestPosFullDeleteScreen(n, hMIViewArray);
                break;
            }
            case 40158: {
                this.executeConditionnavRpBlockScreen(n, hMIViewArray);
                break;
            }
            case 40191: {
                this.executeConditionnavRpBlockBasicScreen(n, hMIViewArray);
                break;
            }
            case 40039: {
                this.executeConditionnavRpCalcListEmptyScreen(n, hMIViewArray);
                break;
            }
            case 40038: {
                this.executeConditionnavRpCalcListMainScreen(n, hMIViewArray);
                break;
            }
            case 40095: {
                this.executeConditionnavRpCalcListNotAvailableScreen(n, hMIViewArray);
                break;
            }
            case 40036: {
                this.executeConditionnavRpMainScreen(n, hMIViewArray);
                break;
            }
            case 40037: {
                this.executeConditionnavRpRouteOptScreen(n, hMIViewArray);
                break;
            }
            case 40159: {
                this.executeConditionnavSDSDestPOIAreaPopupScreen(n, hMIViewArray);
                break;
            }
            case 40164: {
                this.executeConditionnavSDSDestPOIClassCatNameScreen(n, hMIViewArray);
                break;
            }
            case 40102: {
                this.executeConditionnavSDSPOIPopupScreen(n, hMIViewArray);
                break;
            }
            case 40062: {
                this.executeConditionnavSDSPopupScreen(n, hMIViewArray);
                break;
            }
            case 40006: {
                this.executeConditionnavSelectAmbCityScreen(n, hMIViewArray);
                break;
            }
            case 40005: {
                this.executeConditionnavSelectCityScreen(n, hMIViewArray);
                break;
            }
            case 40004: {
                this.executeConditionnavSelectCountryScreen(n, hMIViewArray);
                break;
            }
            case 40007: {
                this.executeConditionnavSelectHnScreen(n, hMIViewArray);
                break;
            }
            case 40027: {
                this.executeConditionnavSetupMainScreen(n, hMIViewArray);
                break;
            }
            case 40170: {
                this.executeConditionnavSetupMapScreen(n, hMIViewArray);
                break;
            }
            case 40028: {
                this.executeConditionnavSetupMapContentScreen(n, hMIViewArray);
                break;
            }
            case 40029: {
                this.executeConditionnavSetupPModeScreen(n, hMIViewArray);
                break;
            }
            case 40169: {
                this.executeConditionnavSetupPosConfirmScreen(n, hMIViewArray);
                break;
            }
            case 40030: {
                this.executeConditionnavSetupPosMenuScreen(n, hMIViewArray);
                break;
            }
            case 40166: {
                this.executeConditionnavSetupVolNavDecScreen(n, hMIViewArray);
                break;
            }
            case 40165: {
                this.executeConditionnavSetupVolNavTMCScreen(n, hMIViewArray);
                break;
            }
            case 40009: {
                this.executeConditionnavStreetFollowupScreen(n, hMIViewArray);
                break;
            }
            case 40194: {
                this.executeConditionnaviErrorBasicScreen(n, hMIViewArray);
                break;
            }
            case 40193: {
                this.executeConditionnaviErrorEvolutionScreen(n, hMIViewArray);
                break;
            }
            case 40197: {
                this.executeConditionnaviNewDbFoundScreen(n, hMIViewArray);
                break;
            }
            case 40097: {
                this.executeConditionnaviNotAuthorizedScreen(n, hMIViewArray);
                break;
            }
            case 40192: {
                this.executeConditionnaviNotCalibratedScreen(n, hMIViewArray);
                break;
            }
            default:
        }
    }

    public void executeConditionadrEditNavDestFormScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40015: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateAdrEditNavDestFormScreenStreetStreetdisabled7Condition());
                break;
            }
            case 40016: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateAdrEditNavDestFormScreenCityCitydisabled6Condition());
                break;
            }
            case 40017: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateAdrEditNavDestFormScreenPoiChoiceDestformpoi9Condition());
                ((TextfieldWidgetEvolution)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateAdrEditNavDestFormScreenEmptystreetDestformstreet6Condition());
                ((TextfieldWidgetEvolution)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateAdrEditNavDestFormScreenEmptycitycenterDestformcitycenter6Condition());
                ((TextfieldWidgetEvolution)hMIViewArray[3]).setVisible(NaviScreenFactory.evaluateAdrEditNavDestFormScreenCrossingDestformcrossing6Condition());
                ((TextfieldWidgetEvolution)hMIViewArray[4]).setVisible(NaviScreenFactory.evaluateAdrEditNavDestFormScreenGeoposNavDestFormGeopos4Condition());
                ((TextfieldWidgetEvolution)hMIViewArray[5]).setVisible(NaviScreenFactory.evaluateAdrEditNavDestFormScreenHouseNumberDestformhousenumber6Condition());
                ((TextfieldWidgetEvolution)hMIViewArray[6]).setVisible(NaviScreenFactory.evaluateAdrEditNavDestFormScreenPoiDestformpoi8Condition());
                break;
            }
            case 40097: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[8]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40368: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateAdrEditNavDestFormScreenLastDestinationsDisableEntryCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionfuelFeatureWarningScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditioninfoMapRCCIScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateInfoMapRCCIScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateInfoMapRCCIScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateInfoMapRCCIScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateInfoMapRCCIScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditioninfoMapRCCIBasicScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavAddDestFormScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40054: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavAddDestFormScreenCountryCountrydisabled3Condition());
                break;
            }
            case 40056: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavAddDestFormScreenCrossingCrossingdisabled3Condition());
                break;
            }
            case 40058: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavAddDestFormScreenEmptystreetEmptystreetdisabled3Condition());
                break;
            }
            case 40062: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavAddDestFormScreenHouseNumberHousenumberdisabled3Condition());
                break;
            }
            case 40065: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavAddDestFormScreenAddDestOffroadDisabled222Condition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavAddDestFormScreenAddDestDisabled2Condition());
                break;
            }
            case 40067: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavAddDestFormScreenStreetStreetdisabled4Condition());
                break;
            }
            case 40069: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavAddDestFormScreenCityCitydisabled3Condition());
                break;
            }
            case 40070: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavAddDestFormScreenEmptycitycenterEmptycitycenterdisabled3Condition());
                break;
            }
            case 40071: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavAddDestFormScreenPoiChoiceDestformpoi5Condition());
                ((TextfieldWidgetEvolution)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavAddDestFormScreenEmptystreetDestformstreet3Condition());
                ((TextfieldWidgetEvolution)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavAddDestFormScreenEmptycitycenterDestformcitycenter4Condition());
                ((TextfieldWidgetEvolution)hMIViewArray[3]).setVisible(NaviScreenFactory.evaluateNavAddDestFormScreenCrossingDestformcrossing3Condition());
                ((TextfieldWidgetEvolution)hMIViewArray[4]).setVisible(NaviScreenFactory.evaluateNavAddDestFormScreenGeoposNavDestFormGeopos2Condition());
                ((TextfieldWidgetEvolution)hMIViewArray[5]).setVisible(NaviScreenFactory.evaluateNavAddDestFormScreenHouseNumberDestformhousenumber3Condition());
                ((TextfieldWidgetEvolution)hMIViewArray[6]).setVisible(NaviScreenFactory.evaluateNavAddDestFormScreenPoiDestformpoi4Condition());
                break;
            }
            case 40097: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[8]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40108: {
                if (NaviScreenFactory.evaluateNavAddDestFormScreenNoTopxAvailableTopxLengthIsNull2Condition()) {
                    ((MultilineLabelWidget)hMIViewArray[0]).setVisible(false);
                    break;
                }
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(false);
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                ((SubmenuWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavAddDestFormScreenAddDestOffroadVisible16Condition());
                ((SubmenuWidget)hMIViewArray[3]).setVisible(NaviScreenFactory.evaluateNavAddDestFormScreenAddDestVisible9Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavCityFollowupScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((ActionWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavCityFollowupScreenInputMapInvisbleCondition());
                ((SubmenuWidget)hMIViewArray[4]).setVisible(!NaviScreenFactory.evaluateNavCityFollowupScreenCityPartsCityPartsInvisibleCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40018: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavCityFollowupScreenPOIGreyout6Condition());
                break;
            }
            case 40019: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavCityFollowupScreenStreetStreetdisabled2Condition());
                break;
            }
            case 40080: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavCityFollowupScreenStreetStreetdisabled2Condition());
                break;
            }
            case 40082: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavCityFollowupScreenCenterSubSubcentersAvailableCondition());
                ((ActionWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavCityFollowupScreenCenterNoSubcenterCondition());
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                ((ActionWidget)hMIViewArray[12]).setVisible(!NaviScreenFactory.evaluateNavCityFollowupScreenInputMapInvisbleCondition());
                ((ActionWidget)hMIViewArray[13]).setEnabled(!NaviScreenFactory.evaluateNavCityFollowupScreenPOIGreyout6Condition());
                ((ActionWidget)hMIViewArray[14]).setVisible(!NaviScreenFactory.evaluateNavCityFollowupScreenPOIInvisibleForSetupCondition());
                ((ActionWidget)hMIViewArray[15]).setEnabled(!NaviScreenFactory.evaluateNavCityFollowupScreenStreetStreetdisabled2Condition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40434: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavCityFollowupScreenPOIGreyout6Condition());
                break;
            }
            case 40580: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavCityFollowupScreenCityPartsCityPartsInvisibleCondition());
                break;
            }
            case 40630: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavCityFollowupScreenInputMapDisableCondition());
                ((ActionWidget)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavCityFollowupScreenCenterInvalidDestinationCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDataErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSetupMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavDataExistingDataScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSetupMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavDataNospaceScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSetupMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavDataSelectSlotScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSetupMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavDataTransferActiveScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSetupMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavDataTransferActiveOkScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSetupMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavDataTransferCancelScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSetupMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavDataTransferStartScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSetupMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 292: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavDataTransferStartScreenStartCopyEnabledCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDebugPopupScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestCityFollowUpPartsListScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestCityFollowUpPartsSpellerScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestEditCrossScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestEditGeoposScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[8]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestEditPOITelScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestEditStreetAfterCityScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestMainFormScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40090: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenCountryCountrydisabledCondition());
                break;
            }
            case 40093: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenEmptystreetEmptystreetdisabledCondition());
                break;
            }
            case 40095: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenHouseNumberHousenumberdisabledCondition());
                break;
            }
            case 40097: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[8]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40099: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenAddDestEnable2Condition());
                ((ActionWidget)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenStartGuidanceStartGuidancedisabledCondition());
                break;
            }
            case 40100: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenStreetStreetdisabledCondition());
                break;
            }
            case 40101: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenCityCitydisabledCondition());
                break;
            }
            case 40103: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenPoiChoiceDestformpoi2Condition());
                ((TextfieldWidgetEvolution)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenEmptystreetDestformstreetCondition());
                ((TextfieldWidgetEvolution)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenEmptycitycenterDestformcitycenterCondition());
                ((TextfieldWidgetEvolution)hMIViewArray[3]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenCrossingDestformcrossingCondition());
                ((TextfieldWidgetEvolution)hMIViewArray[4]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenGeoposNavDestFormGeoposCondition());
                ((TextfieldWidgetEvolution)hMIViewArray[5]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenHouseNumberDestformhousenumberCondition());
                ((TextfieldWidgetEvolution)hMIViewArray[6]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenPoiDestformpoiCondition());
                break;
            }
            case 40108: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenNoTopxAvailableTopxLengthIsNullCondition()) {
                    ((MultilineLabelWidget)hMIViewArray[0]).setVisible(false);
                    break;
                }
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(false);
                break;
            }
            case 40234: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenOffroadNavigationDevModeCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40569: {
                ((ActionWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenStopGuidanceRouteGuidanceStateActiveCondition());
                ((ActionWidget)hMIViewArray[1]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenStartGuidanceNaviRouteGuidanceActiveCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIAreaScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SubmenuWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestPOIAreaScreenSearchInvisibleInNARCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40437: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestPOIAreaScreenGoogleSearchGoogleAvailableCondition());
                break;
            }
            case 40569: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavDestPOIAreaScreenRouteNaviRouteGuidanceActiveCondition());
                break;
            }
            case 40609: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestPOIAreaScreenDestinationZzShowWidgetCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestPOIAreaScreenDestinationDisableCondition());
                ((SubmenuWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavDestPOIAreaScreenDestinationShowWidgetCondition());
                break;
            }
            case 40611: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestPOIAreaScreenTelephoneNumberDisableEntryCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestPOIAreaScreenNationalDisableEntryCondition());
                ((SubmenuWidget)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestPOIAreaScreenCitiesDisableEntryCondition());
                ((SubmenuWidget)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestPOIAreaScreenSearchDisableEntryCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIAreaDefScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIClassScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40216: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestPOIClassScreenSearchHide2newsearchCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIClassCatScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40128: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestPOIClassCatScreenAllEntriesAllEntriesVisibleCondition());
                break;
            }
            case 40215: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestPOIClassCatScreenSearchSearchDisabledCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIClassCatListScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40214: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestPOIClassCatListScreenSearchHide41Condition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40447: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestPOIClassCatListScreenSearchHide41Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIClassCatListNoneScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40618: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestPOIClassCatListNoneScreenInfoTextMilesHideifKmCondition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(!NaviScreenFactory.evaluateNavDestPOIClassCatListNoneScreenInfoTextHideifMilesCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIClassCatListUniqScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIClassNameinputListScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIClassNameinputListUniqScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIClassNameinputSpellerScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIDetailsScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 60: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestPOIDetailsScreenTelNumberTelNumberAvailable2Condition());
                ((ActionWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavDestPOIDetailsScreenCallNumberPhonenumberavailableandphoneavailableCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30176: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavDestPOIDetailsScreenCallNumberEnabled2Condition());
                break;
            }
            case 40001: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestPOIDetailsScreenSaveInAdrNaviADBnotavailableCondition());
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                ((ActionWidget)hMIViewArray[12]).setVisible(!NaviScreenFactory.evaluateNavDestPOIDetailsScreenSaveInAdrInvisibleInAdrCondition());
                break;
            }
            case 40166: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestPOIDetailsScreenTelNumberTelNumberAvailable2Condition());
                ((ActionWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavDestPOIDetailsScreenCallNumberPhonenumberavailableandphoneavailableCondition());
                break;
            }
            case 40168: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestPOIDetailsScreenParentChildParentChildAvailableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIDetailsBrowserScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestPOIDetailsBrowserScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestPOIDetailsBrowserScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestPOIDetailsBrowserScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestPOIDetailsBrowserScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIDetailsParentChildScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 60: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestPOIDetailsParentChildScreenTelNumberTelNumberAvailable222Condition());
                ((ActionWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavDestPOIDetailsParentChildScreenCallNumberPhonenumberavailableandphoneavailable22Condition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30176: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavDestPOIDetailsParentChildScreenCallNumberEnabled222Condition());
                break;
            }
            case 40001: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestPOIDetailsParentChildScreenSaveInAdrNaviADBnotavailableCondition());
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                ((ActionWidget)hMIViewArray[12]).setVisible(!NaviScreenFactory.evaluateNavDestPOIDetailsParentChildScreenSaveInAdrInvisibleInAdrCondition());
                break;
            }
            case 40166: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestPOIDetailsParentChildScreenTelNumberTelNumberAvailable222Condition());
                ((ActionWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavDestPOIDetailsParentChildScreenCallNumberPhonenumberavailableandphoneavailable22Condition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIDetailsParentChildTravelGuideScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 60: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestPOIDetailsParentChildTravelGuideScreenTelNumberTelNumberAvailable22222Condition());
                ((ActionWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavDestPOIDetailsParentChildTravelGuideScreenCallNumberPhonenumberavailableandphoneavailable2222Condition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30176: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavDestPOIDetailsParentChildTravelGuideScreenCallNumberEnabled22222Condition());
                break;
            }
            case 40001: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestPOIDetailsParentChildTravelGuideScreenSaveInAdrNaviADBnotavailableCondition());
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                ((ActionWidget)hMIViewArray[12]).setVisible(!NaviScreenFactory.evaluateNavDestPOIDetailsParentChildTravelGuideScreenSaveInAdrInvisibleInAdrCondition());
                break;
            }
            case 40166: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestPOIDetailsParentChildTravelGuideScreenTelNumberTelNumberAvailable22222Condition());
                ((ActionWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavDestPOIDetailsParentChildTravelGuideScreenCallNumberPhonenumberavailableandphoneavailable2222Condition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIDetailsTravelGuideScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 60: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestPOIDetailsTravelGuideScreenTelNumberTelNumberAvailable232Condition());
                ((ActionWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavDestPOIDetailsTravelGuideScreenCallNumberPhonenumberavailableandphoneavailable32Condition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30176: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavDestPOIDetailsTravelGuideScreenCallNumberEnabled232Condition());
                break;
            }
            case 40001: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestPOIDetailsTravelGuideScreenSaveInAdrNaviADBnotavailableCondition());
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                ((ActionWidget)hMIViewArray[12]).setVisible(!NaviScreenFactory.evaluateNavDestPOIDetailsTravelGuideScreenSaveInAdrInvisiInAdrCondition());
                break;
            }
            case 40166: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestPOIDetailsTravelGuideScreenTelNumberTelNumberAvailable232Condition());
                ((ActionWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavDestPOIDetailsTravelGuideScreenCallNumberPhonenumberavailableandphoneavailable32Condition());
                break;
            }
            case 40168: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestPOIDetailsTravelGuideScreenParentChildParentChildAvailable32Condition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIFilter1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIGoogleDetailsScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 60: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestPOIGoogleDetailsScreenTelNumberTelNumberAvailableCondition());
                ((ActionWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavDestPOIGoogleDetailsScreenCallNumberPhonenumberavailableandphoneavailableCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30176: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavDestPOIGoogleDetailsScreenCallNumberEnabledCondition());
                break;
            }
            case 40001: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestPOIGoogleDetailsScreenSaveInAdrNaviADBnotavailableCondition());
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                ((ActionWidget)hMIViewArray[12]).setVisible(!NaviScreenFactory.evaluateNavDestPOIGoogleDetailsScreenSaveInAdrDisableInadrCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40588: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestPOIGoogleDetailsScreenTelNumberTelNumberAvailableCondition());
                ((ActionWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavDestPOIGoogleDetailsScreenCallNumberPhonenumberavailableandphoneavailableCondition());
                break;
            }
            case 40612: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestPOIGoogleDetailsScreenInformationDisableEntryCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIGoogleEmptyScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIGoogleErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIGoogleHistoryScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIGoogleListScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40595: {
                ((ActionWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestPOIGoogleListScreenNextPageHideNextPageButtonCondition());
                break;
            }
            case 40596: {
                ((ActionWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestPOIGoogleListScreenPreviousPageNoPreviousPageVisibileCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIGoogleListOLDScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[8]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIGoogleSpellerScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIGoogleWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOINoCategoryScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIParentChildScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOIParentChildFoundAlphaScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40199: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestPOIParentChildFoundAlphaScreenSearchNameHide199Condition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOISelAmbCityScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOISelCityScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOISelCityListScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOISelCitySpellerScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOITelListScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestPOITelUniqueScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestSelAmbStreetAfterCityScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestSelAmbZipScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestSelCrossScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestSelStreetAfterCityScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestSelStreetAmbCItySpellerScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestSelStreetAmbCityChoiceScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestSelStreetAmbCityListScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavDestTopScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavEditCitynameScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavEditHnScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavEditStreetSelCityScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavInfoScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavMapAdrFormScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40326: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMapAdrFormScreenAdrSaveEntryNavMemoryAdrFormValidEntryCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavMapAdrFormScreenAdrEditNavMemoryAdrFormValidEntryCondition());
                ((CheckBoxWidget)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavMapAdrFormScreenAdrTopDisabledCondition());
                ((ComboBoxWidget)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavMapAdrFormScreenAdrCategoryNavMemoryAdrFormValidEntryCondition());
                ((TextfieldWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavMapAdrFormScreenAdrForeNameNavMemoryAdrFormValidEntryCondition());
                break;
            }
            case 40371: {
                ((CheckBoxWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMapAdrFormScreenAdrTopDisabledCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavMapAdrFormEditScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavMapAdrSearchScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavMapAdrStoreScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40329: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMapAdrStoreScreenSearchEntryDisableSearchEntry22Condition());
                break;
            }
            case 40333: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMapAdrStoreScreenNewEntryDisableNewEntry2222Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavMapAdrStoreSuccessScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavMapFollowUpOLDREFScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavMapFullScreenScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavMapFullScreenScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavMapFullScreenScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavMapFullScreenScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavMapFullScreenScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40278: {
                if (NaviScreenFactory.evaluateNavMapFullScreenScreenSideBarMenuCursorPosElseCondition()) {
                    ((SideBarMenuWidgetEvolution)hMIViewArray[0]).setCursorPosition(-1);
                }
                if (NaviScreenFactory.evaluateNavMapFullScreenScreenSideBarMenuCursorPos5Condition()) {
                    ((SideBarMenuWidgetEvolution)hMIViewArray[1]).setCursorPosition(5);
                }
                break;
            }
            case 40281: {
                ((TopBarWidgetEvolution)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavMapFullScreenScreenTopBarLatLongTopbarVisibleCondition());
                break;
            }
            case 40284: {
                ((SideBarMagnificationWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMapFullScreenScreenSideBarMagnificationMapMagificationDisabled32Condition());
                break;
            }
            case 40289: {
                ((SideBarOrientationWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMapFullScreenScreenSideBarOrientationMapOrientationDisabled32Condition());
                break;
            }
            case 40295: {
                ((SideBarMenuWidgetEvolution)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavMapFullScreenScreenSideBarMenuRouteSelectionRouteSelectionNotVisibleCondition());
                ((SideBarMenuWidgetEvolution)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavMapFullScreenScreenSideBarMenuDisableRouteSelectionCondition());
                break;
            }
            case 40296: {
                ((SideBarRangeActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMapFullScreenScreenSideBarScrollDisable2332Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavMapFullScreenBasicScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavMapFullScreenBasicScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavMapFullScreenBasicScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavMapFullScreenBasicScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavMapFullScreenBasicScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40289: {
                ((SideBarOrientationWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMapFullScreenBasicScreenSideBarOrientationDisabledCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavMapSelFollowupNoPOIScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40001: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMapSelFollowupNoPOIScreenSaveInAdrNaviADBnotavailableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavMapSelFollowupNoPOIPosScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavMapSelFollowupPOIScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavMapSelFollowupPOIScreenTelNumberTelNumberAvailable4Condition());
                ((ActionWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavMapSelFollowupPOIScreenCallNumberTelNumberAvailable3Condition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30176: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavMapSelFollowupPOIScreenCallNumberNaviTelUnlockedCondition());
                break;
            }
            case 40001: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMapSelFollowupPOIScreenSaveInAdrNaviADBnotavailableCondition());
                break;
            }
            case 40308: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavMapSelFollowupPOIScreenTelNumberTelNumberAvailable4Condition());
                ((ActionWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavMapSelFollowupPOIScreenCallNumberTelNumberAvailable3Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavMapSelFollowupPOIPosScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavMapSelFollowupPOITravelGuideScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavMapSelFollowupPOITravelGuideScreenTelNumberTelNumberAvailable4Condition());
                ((ActionWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavMapSelFollowupPOITravelGuideScreenCallNumberTelNumberAvailable3Condition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30176: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavMapSelFollowupPOITravelGuideScreenCallNumberNaviTelUnlockedCondition());
                break;
            }
            case 40001: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMapSelFollowupPOITravelGuideScreenSaveInAdrNaviADBnotavailableCondition());
                break;
            }
            case 40308: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavMapSelFollowupPOITravelGuideScreenTelNumberTelNumberAvailable4Condition());
                ((ActionWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavMapSelFollowupPOITravelGuideScreenCallNumberTelNumberAvailable3Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavMapStageDestScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavMapStoreSuccessScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemAdrFormScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40326: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMemAdrFormScreenAdrSaveEntryDisabledCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavMemAdrFormScreenAdrEditDisableCondition());
                ((CheckBoxWidget)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavMemAdrFormScreenAdrTopDisabled29Condition());
                ((ComboBoxWidget)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavMemAdrFormScreenAdrCategoryNavMemoryAdrFormValidEntryCondition());
                ((TextfieldWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavMemAdrFormScreenAdrForeNameNavMemoryAdrFormValidEntryCondition());
                break;
            }
            case 40333: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMemAdrFormScreenAdrSaveEntryDisabledCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavMemAdrFormScreenAdrEditDisableCondition());
                break;
            }
            case 40371: {
                ((CheckBoxWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMemAdrFormScreenAdrTopDisabled29Condition());
                break;
            }
            case 40610: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMemAdrFormScreenAdrSaveEntryDisabledCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavMemAdrFormScreenAdrEditDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemAdrFormEditScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemAdrLoadMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 48: {
                ((MenuWidgetInfiniteSDS)hMIViewArray[0]).setSDSSymbolsVisible(NaviScreenFactory.evaluateNavMemAdrLoadMainScreenMenuInfiniteSDSListImagesshownCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40329: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMemAdrLoadMainScreenSearchEntryDisabled5Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemAdrSearchScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemAdrStoreMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40329: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMemAdrStoreMainScreenSearchEntryDisableSearchEntryCondition());
                break;
            }
            case 40333: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMemAdrStoreMainScreenNewEntryDisableNewEntry22Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemAdrStoreSuccessScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemDestTopScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemLastDeleteAllScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemLastDeleteMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemLastDeleteSingleScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemPetrolStationDetailsScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavMemPetrolStationDetailsScreenTelNumberTelNumberAvailableCondition());
                ((ActionWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavMemPetrolStationDetailsScreenCallNumberTelNumberAvailableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30176: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavMemPetrolStationDetailsScreenCallNumberNaviTelUnlockedCondition());
                break;
            }
            case 40001: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMemPetrolStationDetailsScreenSaveInAdrNaviADBnotavailableCondition());
                break;
            }
            case 40357: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavMemPetrolStationDetailsScreenTelNumberTelNumberAvailableCondition());
                ((ActionWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavMemPetrolStationDetailsScreenCallNumberTelNumberAvailableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemPetrolStationDetailsTravelGuideScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavMemPetrolStationDetailsTravelGuideScreenTelNumberTelNumberAvailable5Condition());
                ((ActionWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavMemPetrolStationDetailsTravelGuideScreenCallNumberTelNumberAvailable4Condition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30176: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavMemPetrolStationDetailsTravelGuideScreenCallNumberNaviTelUnlockedCondition());
                break;
            }
            case 40001: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMemPetrolStationDetailsTravelGuideScreenSaveInAdrNaviADBnotavailableCondition());
                break;
            }
            case 40357: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavMemPetrolStationDetailsTravelGuideScreenTelNumberTelNumberAvailable5Condition());
                ((ActionWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavMemPetrolStationDetailsTravelGuideScreenCallNumberTelNumberAvailable4Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemPetrolStationFoundScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemPoiDetailsScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemPoiFoundScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemPoiNotFoundScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemRouteDelScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemRouteDelSuccessScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemRouteLoadScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemRouteSaveScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemRouteSaveSuccessScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemTopPOISelScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemTopXListScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 48: {
                ((MenuWidgetSDS)hMIViewArray[0]).setSDSSymbolsVisible(NaviScreenFactory.evaluateNavMemTopXListScreenMenuSDSListImagesshownCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemoryLastScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 48: {
                ((MenuWidgetSDS)hMIViewArray[0]).setSDSSymbolsVisible(NaviScreenFactory.evaluateNavMemoryLastScreenMenuSDSListImagesshownCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavMemoryMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40001: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMemoryMainScreenSaveCLToAddressbookNaviADBnotavailableCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavMemoryMainScreenSaveAddressbookShowONlyIfValidDestinationCondition());
                ((SubmenuWidget)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavMemoryMainScreenLoadAddressbookNoAddressesAvailableornoadbavailableCondition());
                break;
            }
            case 40099: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavMemoryMainScreenSaveAddressbookShowONlyIfValidDestinationCondition());
                break;
            }
            case 40338: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMemoryMainScreenLoadAddressbookNoAddressesAvailableornoadbavailableCondition());
                break;
            }
            case 40362: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavMemoryMainScreenSaveRouteRouteAvailableCondition());
                break;
            }
            case 40368: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMemoryMainScreenDeleteLastDestinationsLDListDisabled2Condition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavMemoryMainScreenLastDestinationLDdisabledCondition());
                break;
            }
            case 40370: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavMemoryMainScreenDeleteRouteRouteListdisabled2Condition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavMemoryMainScreenLoadRouteRouteListdisabledCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavRPDeleteScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[8]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavRPStageDeleteScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavRPStageFormScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40054: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavRPStageFormScreenCountryCountrydisabled4Condition());
                break;
            }
            case 40056: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavRPStageFormScreenCrossingCrossingdisabled4Condition());
                break;
            }
            case 40058: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavRPStageFormScreenEmptystreetEmptystreetdisabled4Condition());
                break;
            }
            case 40062: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavRPStageFormScreenHouseNumberHousenumberdisabled4Condition());
                break;
            }
            case 40067: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavRPStageFormScreenStreetStreetdisabled5Condition());
                break;
            }
            case 40069: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavRPStageFormScreenCityCitydisabled4Condition());
                break;
            }
            case 40070: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavRPStageFormScreenEmptycitycenterEmptycitycenterdisabled4Condition());
                break;
            }
            case 40071: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavRPStageFormScreenPoiChoiceDestformpoi7Condition());
                ((TextfieldWidgetEvolution)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavRPStageFormScreenEmptystreetDestformstreet4Condition());
                ((TextfieldWidgetEvolution)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavRPStageFormScreenEmptycitycenterDestformcitycenter5Condition());
                ((TextfieldWidgetEvolution)hMIViewArray[3]).setVisible(NaviScreenFactory.evaluateNavRPStageFormScreenCrossingDestformcrossing4Condition());
                ((TextfieldWidgetEvolution)hMIViewArray[4]).setVisible(NaviScreenFactory.evaluateNavRPStageFormScreenGeoposNavDestFormGeopos3Condition());
                ((TextfieldWidgetEvolution)hMIViewArray[5]).setVisible(NaviScreenFactory.evaluateNavRPStageFormScreenHouseNumberDestformhousenumber4Condition());
                ((TextfieldWidgetEvolution)hMIViewArray[6]).setVisible(NaviScreenFactory.evaluateNavRPStageFormScreenPoiDestformpoi6Condition());
                break;
            }
            case 40097: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[8]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40108: {
                if (NaviScreenFactory.evaluateNavRPStageFormScreenNoTopxAvailableTopxLengthIsNull3Condition()) {
                    ((MultilineLabelWidget)hMIViewArray[0]).setVisible(false);
                    break;
                }
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(false);
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavRPStageFormScreenSubTitleOffroadNavigationOffroadActiveCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavRPStageFormScreenSubTitleNavigationOffroadActiveCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavRPStageMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40453: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavRPStageMainScreenDeleteDestNaviRPCurrentDestinationnoteditableCondition());
                ((SubmenuWidget)hMIViewArray[1]).setVisible(!NaviScreenFactory.evaluateNavRPStageMainScreenMoveDestNaviRPCurrentDestinationnoteditableCondition());
                ((SubmenuWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavRPStageMainScreenChangeDestNaviRPCurrentDestinationnoteditableCondition());
                break;
            }
            case 40573: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavRPStageMainScreenChangeDestDestinationNotChangeableCondition());
                break;
            }
            case 40582: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavRPStageMainScreenMoveDestNotMoveableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavRPStageMoveScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40494: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRPStageMoveScreenSpace4LinesNavRouteplanSpace4LinesCondition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavRPStageMoveScreenSpace3LinesNavRouteplanSpace3LinesCondition());
                ((MultilineLabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavRPStageMoveScreenSpace2LinesNavRouteplanSpace2LinesCondition());
                ((MultilineLabelWidget)hMIViewArray[3]).setVisible(NaviScreenFactory.evaluateNavRPStageMoveScreenSpace1LineSpace1LineCondition());
                break;
            }
            case 40569: {
                ((ActionWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRPStageMoveScreenStopRGRouteGuidanceStateActiveCondition());
                ((ActionWidget)hMIViewArray[1]).setVisible(!NaviScreenFactory.evaluateNavRPStageMoveScreenStartRGRouteGuidanceStateActiveCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavRgCalcWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavRgCalcWaitScreenTunnelOptionInvisibleInNARCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40470: {
                ((LabelWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavRgCalcWaitScreenFerryOptionFerryCondition());
                break;
            }
            case 40471: {
                ((LabelWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavRgCalcWaitScreenHighwayOptionHighwayCondition());
                break;
            }
            case 40472: {
                ((LabelWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavRgCalcWaitScreenTollOptionTollCondition());
                break;
            }
            case 40474: {
                ((LabelWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavRgCalcWaitScreenTunnelOptionTunnelEnabledCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavRgConfirmScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40041: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavRgConfirmScreenDemoModeEnableInDemoModeCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavRgFailRouteScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavRgFailSingleScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavRouteplanDestDeleteAllScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavRouteplanDestFormScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40482: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavRouteplanDestFormScreenStartRGDisableCondition());
                break;
            }
            case 40494: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenSpace4LinesNavRouteplanSpace4LinesCondition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenSpace3LinesNavRouteplanSpace3LinesCondition());
                ((MultilineLabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenSpace2LinesNavRouteplanSpace2LinesCondition());
                ((MultilineLabelWidget)hMIViewArray[3]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenSpace1LineNavRouteplanSpace1LineCondition());
                break;
            }
            case 40569: {
                ((ActionWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenStopRGRouteGuidanceStateActive42Condition());
                ((ActionWidget)hMIViewArray[1]).setVisible(!NaviScreenFactory.evaluateNavRouteplanDestFormScreenStartRGRouteGuidanceStateActive5Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavRouteplanDestPosScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40494: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestPosScreenSpace4LinesNavRouteplanSpace4LinesCondition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestPosScreenSpace3LinesNavRouteplanSpace3LinesCondition());
                ((MultilineLabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestPosScreenSpace2LinesNavRouteplanSpace2LinesCondition());
                ((MultilineLabelWidget)hMIViewArray[3]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestPosScreenSpace1LineSpace1LineCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavRouteplanDestPosFullScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[8]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavRouteplanDestPosFullDeleteScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavRpBlockScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRpBlockScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRpBlockScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRpBlockScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRpBlockScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavRpBlockBasicScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavRpCalcListEmptyScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavRpCalcListMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavRpCalcListNotAvailableScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavRpMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40569: {
                ((SubmenuCheckBoxWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavRpMainScreenRouteBlockNaviRouteGuidanceActiveCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavRpMainScreenRouteListNaviRouteGuidanceActiveCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavRpRouteOptScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavRpRouteOptScreenOptionTrainHUVariantNARCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!NaviScreenFactory.evaluateNavRpRouteOptScreenOptionTunnelHUVariantNARCondition());
                ((ComboBoxWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavRpRouteOptScreenOptionVignetteInvisibleInNarCondition());
                ((ComboBoxWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavRpRouteOptScreenAltRoutesHUTypeBasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavSDSDestPOIAreaPopupScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40467: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSDSDestPOIAreaPopupScreenDestinationZzNavinavRouteLoadedfalseCondition());
                ((SubmenuWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSDSDestPOIAreaPopupScreenDestinationNavinavRouteLoadedfalseCondition());
                break;
            }
            case 40569: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavSDSDestPOIAreaPopupScreenRouteNaviRouteGuidanceActiveCondition());
                break;
            }
            case 40632: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavSDSDestPOIAreaPopupScreenDestinationDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavSDSDestPOIClassCatNameScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40503: {
                ((LabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSDSDestPOIClassCatNameScreenSubTitlePOIPoiSubtitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSDSDestPOIClassCatNameScreenSubTitleShortcutSubtitleShortcutCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSDSDestPOIClassCatNameScreenSubTitleDefaultCatSubtitleCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavSDSPOIPopupScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavSDSPopupScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavSelectAmbCityScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavSelectCityScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavSelectCountryScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[6]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                ((LabelWidget)hMIViewArray[10]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[11]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavSelectHnScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavSetupMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSetupMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SubmenuWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSetupMainScreenDataTransferShowOnlyIfBasicCondition());
                ((ComboBoxWidget)hMIViewArray[3]).setVisible(NaviScreenFactory.evaluateNavSetupMainScreenSpeechNotesBasicHUTypeBasicCondition());
                ((ComboBoxWidget)hMIViewArray[4]).setVisible(!NaviScreenFactory.evaluateNavSetupMainScreenSpeechNotesHUTypeBasicCondition());
                ((ComboBoxWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavSetupMainScreenAddInfosHUTypeBasicCondition());
                ((ComboBoxWidget)hMIViewArray[6]).setVisible(NaviScreenFactory.evaluateNavSetupMainScreenMapTypeBasicHUTypeBasicCondition());
                ((ComboBoxWidget)hMIViewArray[7]).setVisible(!NaviScreenFactory.evaluateNavSetupMainScreenMapTypeHUTypeBasicCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 67: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenDataTransferEnabledCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 292: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenDataTransferEnabledCondition());
                break;
            }
            case 40534: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenMapOrientationDisabled27Condition());
                break;
            }
            case 40631: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenDataTransferEnabledCondition());
                break;
            }
            case 100022: {
                ((RotaryActionWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSetupMainScreenEntertainmentVolumeInvisibleCondition());
                ((RotaryActionWidget)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenEntertainmentVolumeDisabledCondition());
                break;
            }
            case 100023: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenNaviAnnVolumeDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavSetupMapScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSetupMapScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavSetupMapScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavSetupMapScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavSetupMapScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavSetupMapContentScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSetupMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavSetupPModeScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSetupMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40041: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavSetupPModeScreenDemoModeEnableOnlyIfCarIsNotMovingAtAllCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavSetupPosConfirmScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSetupMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavSetupPosMenuScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSetupMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SubmenuWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSetupPosMenuScreenAsDestinationBasicHUTypeBasicCondition());
                ((SubmenuWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavSetupPosMenuScreenPlaceInMapHUTypeBasicCondition());
                if (NaviScreenFactory.evaluateNavSetupPosMenuScreenGapHUTypeBasicCondition()) {
                    ((ComboBoxWidget)hMIViewArray[4]).setVisible(false);
                } else {
                    ((ComboBoxWidget)hMIViewArray[4]).setVisible(false);
                }
                ((TextfieldWidgetEvolution)hMIViewArray[5]).setVisible(NaviScreenFactory.evaluateNavSetupPosMenuScreenCrossingHUTypeBasicCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40543: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavSetupPosMenuScreenCityCitydisabled5Condition());
                break;
            }
            case 40549: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavSetupPosMenuScreenAsDestinationBasicDisableIfDestNotReadyCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavSetupPosMenuScreenPlaceInMapDisabled4Condition());
                break;
            }
            case 40551: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavSetupPosMenuScreenStreetStreetdisabled6Condition());
                break;
            }
            case 40583: {
                ((TextfieldWidgetEvolution)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavSetupPosMenuScreenCrossingEnableCrossingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavSetupVolNavDecScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSetupMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 100022: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSetupVolNavDecScreenRotaryInvisibleCondition());
                ((RotaryWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavSetupVolNavDecScreenRotaryDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavSetupVolNavTMCScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSetupMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(NaviScreenFactory.evaluateNavSetupMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 69: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavSetupVolNavTMCScreenRotaryTAMessageActiveCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 100023: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavSetupVolNavTMCScreenRotaryTAMessageActiveCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnavStreetFollowupScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[2]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((ActionWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavStreetFollowupScreenInputMapInvisible11Condition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavSelectCountryScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 79: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavDestMainFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40011: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavStreetFollowupScreenHousenumberHndisabledCondition());
                break;
            }
            case 40020: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavStreetFollowupScreenCrossingEnabledCondition());
                break;
            }
            case 40097: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviContainerShowNaviTitleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleAdrShowAdrTitleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNavSelectCountryScreenTitleNaviSetupShowSetupTitleCondition());
                ((ChoiceLabelWidget)hMIViewArray[3]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNELabelInvisibleInAdrCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((ChoiceLabelWidget)hMIViewArray[5]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSELabelSkLayoutADRAndTelephoneNotInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSESkLayoutIsADRCondition());
                ((ChoiceLabelWidget)hMIViewArray[7]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[8]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLabelLayoutADRAndNavNotPresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[9]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkSWLayoutIsAdrCondition());
                ((ChoiceLabelWidget)hMIViewArray[10]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWLabelSetupAndTimeSettingsHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[11]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                ((ActionWidget)hMIViewArray[12]).setVisible(!NaviScreenFactory.evaluateNavStreetFollowupScreenInputMapInvisible11Condition());
                ((ActionWidget)hMIViewArray[13]).setEnabled(!NaviScreenFactory.evaluateNavStreetFollowupScreenCrossingEnabledCondition());
                ((ActionWidget)hMIViewArray[14]).setVisible(!NaviScreenFactory.evaluateNavStreetFollowupScreenHousenumberInvisibleForSetupScreensCondition());
                ((ActionWidget)hMIViewArray[15]).setEnabled(!NaviScreenFactory.evaluateNavStreetFollowupScreenHousenumberHndisabledCondition());
                break;
            }
            case 40396: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNEOffroadnaviOrAdrProfileDeactivatedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!NaviScreenFactory.evaluateNavDestMainFormScreenSkNWDisableCondition());
                break;
            }
            case 40562: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavStreetFollowupScreenCrossingEnabledCondition());
                break;
            }
            case 40564: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavStreetFollowupScreenHousenumberHndisabledCondition());
                break;
            }
            case 40622: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!NaviScreenFactory.evaluateNavStreetFollowupScreenInputMapDisabledIfNoValidDestCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnaviErrorBasicScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 292: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNaviErrorBasicScreenInstallDBEnabledCondition());
                break;
            }
            case 40251: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNaviErrorBasicScreenNoMediumSatNoMediumSatCondition());
                ((ActionWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNaviErrorBasicScreenInstallDBOnlyVisibleForErrorCode7Condition());
                ((MultilineLabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNaviErrorBasicScreenCheckingMediumErrorcode8Condition());
                ((MultilineLabelWidget)hMIViewArray[3]).setVisible(NaviScreenFactory.evaluateNaviErrorBasicScreenUnknownErrorcode0Condition());
                ((MultilineLabelWidget)hMIViewArray[4]).setVisible(NaviScreenFactory.evaluateNaviErrorBasicScreenNotIdenticalMediumErrorcode7Condition());
                ((MultilineLabelWidget)hMIViewArray[5]).setVisible(NaviScreenFactory.evaluateNaviErrorBasicScreenNotCompatibleErrorcode6Condition());
                ((MultilineLabelWidget)hMIViewArray[6]).setVisible(NaviScreenFactory.evaluateNaviErrorBasicScreenDiskrequestNotActivatedErrorcode1Condition());
                ((MultilineLabelWidget)hMIViewArray[7]).setVisible(NaviScreenFactory.evaluateNaviErrorBasicScreenDiskrequestDiskerrorErrorcode4Condition());
                ((MultilineLabelWidget)hMIViewArray[8]).setVisible(NaviScreenFactory.evaluateNaviErrorBasicScreenDiskrequestDamagedErrorcode2Condition());
                ((MultilineLabelWidget)hMIViewArray[9]).setVisible(NaviScreenFactory.evaluateNaviErrorBasicScreenDiskrequestEjectDiskrequestEjectCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnaviErrorEvolutionScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 40251: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNaviErrorEvolutionScreenNoMediumSatNoMediumSatCondition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(NaviScreenFactory.evaluateNaviErrorEvolutionScreenUnknownErrorcode0Condition());
                ((MultilineLabelWidget)hMIViewArray[2]).setVisible(NaviScreenFactory.evaluateNaviErrorEvolutionScreenNotCompatibleErrorcode6Condition());
                ((MultilineLabelWidget)hMIViewArray[3]).setVisible(NaviScreenFactory.evaluateNaviErrorEvolutionScreenDiskrequestNotActivatedErrorcode1Condition());
                ((MultilineLabelWidget)hMIViewArray[4]).setVisible(NaviScreenFactory.evaluateNaviErrorEvolutionScreenDiskrequestDiskerrorErrorcode4Condition());
                ((MultilineLabelWidget)hMIViewArray[5]).setVisible(NaviScreenFactory.evaluateNaviErrorEvolutionScreenDiskrequestDamagedErrorcode2Condition());
                ((MultilineLabelWidget)hMIViewArray[6]).setVisible(NaviScreenFactory.evaluateNaviErrorEvolutionScreenDiskrequestEjectDiskrequestEjectCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnaviNewDbFoundScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 67: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(NaviScreenFactory.evaluateNaviNewDbFoundScreenInstallDbEnabledCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnaviNotAuthorizedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnaviNotCalibratedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!NaviScreenFactory.evaluateNavDestMainFormScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (NaviScreenFactory.evaluateNavRouteplanDestFormScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    static {
        refWidgets = new AbstractWidget[77];
    }
}

