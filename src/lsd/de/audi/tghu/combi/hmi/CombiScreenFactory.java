/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.combi.hmi;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.model.LabelModel;
import de.audi.tghu.fwhmi.AndroidAutoClusterScreen;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.HMIView;
import de.audi.atip.hmi.view.Screen;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ListLineDescription;
import de.audi.tghu.hmi.view.combi.CombiAction;
import de.audi.tghu.hmi.view.combi.CombiBar;
import de.audi.tghu.hmi.view.combi.CombiChoiceLabel;
import de.audi.tghu.hmi.view.combi.CombiController;
import de.audi.tghu.hmi.view.combi.CombiCursorBar;
import de.audi.tghu.hmi.view.combi.CombiFastScroll;
import de.audi.tghu.hmi.view.combi.CombiFolderList;
import de.audi.tghu.hmi.view.combi.CombiLabel;
import de.audi.tghu.hmi.view.combi.CombiList;
import de.audi.tghu.hmi.view.combi.CombiMenu;
import de.audi.tghu.hmi.view.combi.CombiMenuInfinite;
import de.audi.tghu.hmi.view.combi.CombiMultiline;
import de.audi.tghu.hmi.view.combi.CombiMultilineChoiceLabel;
import de.audi.tghu.hmi.view.combi.CombiProgressBar;
import de.audi.tghu.hmi.view.combi.CombiReceptionStrength;
import de.audi.tghu.hmi.view.combi.CombiScreen;
import de.audi.tghu.hmi.view.combi.CombiTitle;
import de.audi.tghu.hmi.view.combi.RGIWidget;
import de.audi.tghu.hmi.view.combi.Separator;
import java.util.NoSuchElementException;

public class CombiScreenFactory
extends AbstractScreenFactory {
    private static final int MODULE_ID = 19;
    private static final int SIZE = 103;
    static final int DISPLAY_OFF_TEXT = 197999;
    private static HMIService hmiService;
    private static CombiScreenFactory screenFactory;

    private CombiScreenFactory() {
        super(19, 103);
    }

    public static CombiScreenFactory getInstance() {
        if (screenFactory == null) {
            screenFactory = new CombiScreenFactory();
            hmiService = Framework.getHMIService();
        }
        return screenFactory;
    }

    protected Screen createDefaultScreen(int n) {
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setText("ScreenID " + n + " not found");
        combiLabel.setLogicalWidgetID(9);
        CombiScreen combiScreen = new CombiScreen();
        combiScreen.add(combiLabel);
        combiScreen.setLogicalWidgetID(2);
        return null;
    }

    public static HMIModel getModel(int n) throws NoSuchElementException {
        HMIModel hMIModel = hmiService.getModel(n);
        if (hMIModel == null) {
            throw new NoSuchElementException("Model with id " + n + " not available.");
        }
        return hMIModel;
    }

    public String getName() {
        return "combi";
    }

    public String getText(int n) {
        return n == DISPLAY_OFF_TEXT ? "Display off" : super.getText(n);
    }

    public static Screen kombiAudioTP(CombiScreenFactory combiScreenFactory) {
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197000);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197009);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        ListLineDescription listLineDescription = new ListLineDescription();
        listLineDescription.evaluationDirection = 0;
        listLineDescription.cellTypes = new int[]{1};
        listLineDescription.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription.cellSpaces = new int[]{10};
        listLineDescription.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription.setColumnMapping(new int[]{0});
        ListLineDescription[] listLineDescriptionArray = new ListLineDescription[]{listLineDescription};
        CombiList combiList = new CombiList();
        combiList.setLineDescriptions(listLineDescriptionArray);
        combiList.setModelID(50034);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.notifyFocused(true);
        combiMenu.setCursorMode(2);
        combiMenu.setWrapAround(true);
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiList);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190001);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiList});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(2);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiBCAudioTP(CombiScreenFactory combiScreenFactory) {
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197000);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197010);
        combiLabel2.setLogicalWidgetID(13);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.setAutoExitEvent(1038);
        combiController.add(combiLabel);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel2);
        CombiScreen combiScreen = new CombiScreen(190002);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(3);
        combiScreen.setStyle(0);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiAudioTPRecording(CombiScreenFactory combiScreenFactory) {
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197000);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197011);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197012);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.notifyFocused(true);
        combiMenu.setCursorMode(2);
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190003);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(2);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiAudioTPNoMessages(CombiScreenFactory combiScreenFactory) {
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197000);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197011);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197013);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.notifyFocused(true);
        combiMenu.setCursorMode(2);
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190004);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(2);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiMediaMain(CombiScreenFactory combiScreenFactory) {
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197014);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197015);
        combiAction.setEvent(20042);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197016, 197017, 197018, 197019, 197020, 197021, 197022, 197023, 197024, 197025, 197026, 197027, 197028, 197029, 197030, 197031, 197032, 197033, 197034, 197035});
        combiChoiceLabel3.setType(1);
        combiChoiceLabel3.setLogicalWidgetID(9);
        combiChoiceLabel3.setModelID(15);
        combiChoiceLabel3.setReplacementIDs(new int[]{20004, 20010, 20172, 20216, 20036});
        CombiChoiceLabel combiChoiceLabel4 = new CombiChoiceLabel();
        combiChoiceLabel4.setContent(new int[]{197016, 197036, 197037, 197038, 197039, 197040, 197041, 197042, 197043, 197005, 197005, 197005, 197005, 197044, 197029, 197044, 197044, 197044});
        combiChoiceLabel4.setLogicalWidgetID(13);
        combiChoiceLabel4.setModelID(14);
        combiChoiceLabel4.setReplacementIDs(new int[]{20134, 20103, 20184, 20027});
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiChoiceLabel3}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiMenu);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiChoiceLabel4);
        CombiScreen combiScreen = new CombiScreen(190005);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel4});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(6);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 20004, 20010, 20027, 20036, 20103, 20134, 20172, 20184, 20216}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel4, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel3});
        return combiScreen;
    }

    public static Screen kombiMediaData(CombiScreenFactory combiScreenFactory) {
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        ListLineDescription listLineDescription = new ListLineDescription();
        listLineDescription.evaluationDirection = 0;
        listLineDescription.cellTypes = new int[]{11, 1};
        listLineDescription.cellAttributes = new int[][]{{-1, 0, -1, 1, -1, 1, 0, 0}, {-1, 1, -1, 0, -1, 1, 0, 0}};
        listLineDescription.cellSpaces = new int[]{10, 10};
        listLineDescription.setLabelIndex(new int[]{0});
        listLineDescription.setAlignment(new int[][]{{1, -1, -1, -1}, {1, 0, 0, -1}});
        listLineDescription.setColumnMapping(new int[]{5, -1});
        ListLineDescription listLineDescription2 = new ListLineDescription();
        listLineDescription2.evaluationDirection = 0;
        listLineDescription2.cellTypes = new int[]{11, 2, 11};
        listLineDescription2.cellAttributes = new int[][]{{-1, 0, -1, 1, -1, 1, 0, 0}, {-1, 1, -1, 1, -1, 1, 0, 0}, {-1, 1, -1, 0, -1, 1, 0, 0}};
        listLineDescription2.cellSpaces = new int[]{10, 10, 10};
        listLineDescription2.setBitmapIndex(new int[]{20});
        listLineDescription2.setLabelIndex(new int[]{1});
        listLineDescription2.setAlignment(new int[][]{{1, -1, -1, -1}, {1, 0, 0, -1}, {1, -1, -1, -1}});
        listLineDescription2.setColumnMapping(new int[]{5, 1, 6});
        ListLineDescription listLineDescription3 = new ListLineDescription();
        listLineDescription3.evaluationDirection = 0;
        listLineDescription3.cellTypes = new int[]{11, 1, 11};
        listLineDescription3.cellAttributes = new int[][]{{-1, 0, -1, 1, -1, 1, 0, 0}, {-1, 1, -1, 1, -1, 1, 0, 0}, {-1, 1, -1, 0, -1, 1, 0, 0}};
        listLineDescription3.cellSpaces = new int[]{10, 10, 10};
        listLineDescription3.setAlignment(new int[][]{{1, -1, -1, -1}, {1, 0, 0, -1}, {1, -1, -1, -1}});
        listLineDescription3.setColumnMapping(new int[]{5, 3, 6});
        ListLineDescription listLineDescription4 = new ListLineDescription();
        listLineDescription4.evaluationDirection = 0;
        listLineDescription4.cellTypes = new int[]{1};
        listLineDescription4.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription4.cellSpaces = new int[]{10};
        listLineDescription4.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription4.setColumnMapping(new int[]{3});
        ListLineDescription listLineDescription5 = new ListLineDescription();
        listLineDescription5.evaluationDirection = 0;
        listLineDescription5.cellTypes = new int[]{1};
        listLineDescription5.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription5.cellSpaces = new int[]{10};
        listLineDescription5.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription5.setColumnMapping(new int[]{4});
        ListLineDescription[] listLineDescriptionArray = new ListLineDescription[]{listLineDescription, listLineDescription2, listLineDescription3, listLineDescription4, listLineDescription5};
        CombiList combiList = new CombiList();
        combiList.setLineDescriptions(listLineDescriptionArray);
        combiList.setLabelData(new int[]{197045, 197046, 197047, 197048, 197049, 197050, 197051, 197052, 197053, 197054, 197055, 197056, 197057, 197058, 197059, 197060, 197061, 197062, 197063, 197064, 197065, 197066});
        combiList.setRecordSetColumn(0);
        combiList.setDeferredAutoExitModelID(20248);
        combiList.setModelID(20026);
        CombiMenuInfinite combiMenuInfinite = new CombiMenuInfinite();
        combiMenuInfinite.setCursorMode(2);
        combiMenuInfinite.setFastScrollModelID(20334);
        combiMenuInfinite.setSeparator(new Separator());
        combiMenuInfinite.setModelID(20026);
        combiMenuInfinite.add(combiCursorBar);
        combiMenuInfinite.add(combiList);
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197016, 197017, 197018, 197019, 197020, 197021, 197022, 197023, 197024, 197025, 197026, 197027, 197028, 197029, 197030, 197031, 197032, 197033, 197034, 197035});
        combiChoiceLabel3.setType(1);
        combiChoiceLabel3.setLogicalWidgetID(9);
        combiChoiceLabel3.setModelID(15);
        combiChoiceLabel3.setReplacementIDs(new int[]{20004, 20010, 20172, 20216, 20036});
        CombiChoiceLabel combiChoiceLabel4 = new CombiChoiceLabel();
        combiChoiceLabel4.setContent(new int[]{197016, 197036, 197037, 197038, 197039, 197040, 197041, 197042, 197043, 197005, 197005, 197005, 197005, 197044, 197029, 197044, 197044, 197044});
        combiChoiceLabel4.setLogicalWidgetID(13);
        combiChoiceLabel4.setModelID(14);
        combiChoiceLabel4.setReplacementIDs(new int[]{20134, 20103, 20184, 20027});
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiChoiceLabel3}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiMenuInfinite);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiChoiceLabel4);
        CombiScreen combiScreen = new CombiScreen(190006);
        combiScreen.setViews(new HMIView[]{combiMenuInfinite, combiList, combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel4});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(6);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 20004, 20010, 20027, 20036, 20103, 20134, 20172, 20184, 20216}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel4, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel3});
        return combiScreen;
    }

    public static Screen kombiMediaCD(CombiScreenFactory combiScreenFactory) {
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        ListLineDescription listLineDescription = new ListLineDescription();
        listLineDescription.evaluationDirection = 0;
        listLineDescription.cellTypes = new int[]{1};
        listLineDescription.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription.cellSpaces = new int[]{10};
        listLineDescription.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription.setColumnMapping(new int[]{1});
        ListLineDescription listLineDescription2 = new ListLineDescription();
        listLineDescription2.evaluationDirection = 0;
        listLineDescription2.cellTypes = new int[]{1};
        listLineDescription2.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription2.cellSpaces = new int[]{10};
        listLineDescription2.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription2.setColumnMapping(new int[]{2});
        ListLineDescription[] listLineDescriptionArray = new ListLineDescription[]{listLineDescription, listLineDescription2};
        CombiList combiList = new CombiList();
        combiList.setLineDescriptions(listLineDescriptionArray);
        combiList.setRecordSetColumn(0);
        combiList.setDeferredAutoExitModelID(20248);
        combiList.setModelID(20171);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setCursorMode(2);
        combiMenu.setWrapAround(true);
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiList);
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197016, 197017, 197018, 197019, 197020, 197021, 197022, 197023, 197024, 197025, 197026, 197027, 197028, 197029, 197030, 197031, 197032, 197033, 197034, 197035});
        combiChoiceLabel3.setType(1);
        combiChoiceLabel3.setLogicalWidgetID(9);
        combiChoiceLabel3.setModelID(15);
        combiChoiceLabel3.setReplacementIDs(new int[]{20004, 20010, 20172, 20216, 20036});
        CombiChoiceLabel combiChoiceLabel4 = new CombiChoiceLabel();
        combiChoiceLabel4.setContent(new int[]{197016, 197036, 197037, 197038, 197039, 197040, 197041, 197042, 197043, 197005, 197005, 197005, 197005, 197044, 197029, 197044, 197044, 197044});
        combiChoiceLabel4.setLogicalWidgetID(13);
        combiChoiceLabel4.setModelID(14);
        combiChoiceLabel4.setReplacementIDs(new int[]{20134, 20103, 20184, 20027});
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiChoiceLabel3}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiMenu);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiChoiceLabel4);
        CombiScreen combiScreen = new CombiScreen(190007);
        combiScreen.setViews(new HMIView[]{combiList, combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel4});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(6);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 20004, 20010, 20027, 20036, 20103, 20134, 20172, 20184, 20216}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel4, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel3});
        return combiScreen;
    }

    public static Screen kombiMedia(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197016, 197017, 197018, 197019, 197020, 197021, 197022, 197023, 197024, 197025, 197026, 197027, 197028, 197029, 197030, 197031, 197032, 197033, 197034, 197035});
        combiChoiceLabel3.setType(1);
        combiChoiceLabel3.setLogicalWidgetID(9);
        combiChoiceLabel3.setModelID(15);
        combiChoiceLabel3.setReplacementIDs(new int[]{20004, 20010, 20172, 20216, 20036});
        CombiChoiceLabel combiChoiceLabel4 = new CombiChoiceLabel();
        combiChoiceLabel4.setContent(new int[]{197016, 197036, 197037, 197038, 197039, 197040, 197041, 197042, 197043, 197005, 197005, 197005, 197005, 197044, 197029, 197044, 197044, 197044});
        combiChoiceLabel4.setLogicalWidgetID(13);
        combiChoiceLabel4.setModelID(14);
        combiChoiceLabel4.setReplacementIDs(new int[]{20134, 20103, 20184, 20027});
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiChoiceLabel3}, combiChoiceLabel, combiChoiceLabel2);
        combiController.setAutoExitEvent(1038);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiChoiceLabel4);
        CombiProgressBar combiProgressBar = new CombiProgressBar();
        combiProgressBar.setModelID(20363);
        combiController.add(combiProgressBar);
        CombiScreen combiScreen = new CombiScreen(190010);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel4, combiProgressBar});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(3);
        combiScreen.setStyle(0);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 20004, 20010, 20027, 20036, 20103, 20134, 20172, 20184, 20216}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel4, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel3});
        return combiScreen;
    }

    public static Screen kombiMediaTV(CombiScreenFactory combiScreenFactory) {
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        ListLineDescription listLineDescription = new ListLineDescription();
        listLineDescription.evaluationDirection = 0;
        listLineDescription.cellTypes = new int[]{1};
        listLineDescription.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription.cellSpaces = new int[]{10};
        listLineDescription.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription.setColumnMapping(new int[]{0});
        ListLineDescription[] listLineDescriptionArray = new ListLineDescription[]{listLineDescription};
        CombiList combiList = new CombiList();
        combiList.setLineDescriptions(listLineDescriptionArray);
        combiList.setDeferredAutoExitModelID(20248);
        combiList.setModelID(20190);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setCursorMode(2);
        combiMenu.setWrapAround(true);
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiList);
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197016, 197017, 197018, 197019, 197020, 197021, 197022, 197023, 197024, 197025, 197026, 197027, 197028, 197029, 197030, 197031, 197032, 197033, 197034, 197035});
        combiChoiceLabel3.setType(1);
        combiChoiceLabel3.setLogicalWidgetID(9);
        combiChoiceLabel3.setModelID(15);
        combiChoiceLabel3.setReplacementIDs(new int[]{20004, 20010, 20172, 20216, 20036});
        CombiChoiceLabel combiChoiceLabel4 = new CombiChoiceLabel();
        combiChoiceLabel4.setContent(new int[]{197016, 197036, 197037, 197038, 197039, 197040, 197041, 197042, 197043, 197005, 197005, 197005, 197005, 197044, 197029, 197044, 197044, 197044});
        combiChoiceLabel4.setLogicalWidgetID(13);
        combiChoiceLabel4.setModelID(14);
        combiChoiceLabel4.setReplacementIDs(new int[]{20134, 20103, 20184, 20027});
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiChoiceLabel3}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiMenu);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiChoiceLabel4);
        CombiScreen combiScreen = new CombiScreen(190012);
        combiScreen.setViews(new HMIView[]{combiList, combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel4});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(6);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 20004, 20010, 20027, 20036, 20103, 20134, 20172, 20184, 20216}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel4, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel3});
        return combiScreen;
    }

    public static Screen kombiMediaAV(CombiScreenFactory combiScreenFactory) {
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197067);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setCursorMode(2);
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197016, 197017, 197018, 197019, 197020, 197021, 197022, 197023, 197024, 197025, 197026, 197027, 197028, 197029, 197030, 197031, 197032, 197033, 197034, 197035});
        combiChoiceLabel3.setType(1);
        combiChoiceLabel3.setLogicalWidgetID(9);
        combiChoiceLabel3.setModelID(15);
        combiChoiceLabel3.setReplacementIDs(new int[]{20004, 20010, 20172, 20216, 20036});
        CombiChoiceLabel combiChoiceLabel4 = new CombiChoiceLabel();
        combiChoiceLabel4.setContent(new int[]{197016, 197036, 197037, 197038, 197039, 197040, 197041, 197042, 197043, 197005, 197005, 197005, 197005, 197044, 197029, 197044, 197044, 197044});
        combiChoiceLabel4.setLogicalWidgetID(13);
        combiChoiceLabel4.setModelID(14);
        combiChoiceLabel4.setReplacementIDs(new int[]{20134, 20103, 20184, 20027});
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiChoiceLabel3}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiMenu);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiChoiceLabel4);
        CombiScreen combiScreen = new CombiScreen(190013);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel4});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(6);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 20004, 20010, 20027, 20036, 20103, 20134, 20172, 20184, 20216}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel4, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel3});
        return combiScreen;
    }

    public static Screen kombiMediaWaitScreen(CombiScreenFactory combiScreenFactory) {
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197068);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197001);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197069);
        combiMultiline.setFixedNumberOfRows(4);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiProgressBar combiProgressBar = new CombiProgressBar();
        combiProgressBar.setModelID(20363);
        combiController.add(combiProgressBar);
        CombiScreen combiScreen = new CombiScreen(190014);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiProgressBar});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(6);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiMediaBCWaitScreen(CombiScreenFactory combiScreenFactory) {
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197068);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197001);
        combiLabel2.setLogicalWidgetID(13);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel2);
        CombiProgressBar combiProgressBar = new CombiProgressBar();
        combiProgressBar.setModelID(20363);
        combiController.add(combiProgressBar);
        CombiScreen combiScreen = new CombiScreen(190015);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiProgressBar});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(3);
        combiScreen.setStyle(0);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiMediaUnavailable(CombiScreenFactory combiScreenFactory) {
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setCursorMode(2);
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197016, 197017, 197018, 197019, 197020, 197021, 197022, 197023, 197024, 197025, 197026, 197027, 197028, 197029, 197030, 197031, 197032, 197033, 197034, 197035});
        combiChoiceLabel3.setType(1);
        combiChoiceLabel3.setLogicalWidgetID(9);
        combiChoiceLabel3.setModelID(15);
        combiChoiceLabel3.setReplacementIDs(new int[]{20004, 20010, 20172, 20216, 20036});
        CombiChoiceLabel combiChoiceLabel4 = new CombiChoiceLabel();
        combiChoiceLabel4.setContent(new int[]{197016, 197036, 197037, 197038, 197039, 197040, 197041, 197042, 197043, 197005, 197005, 197005, 197005, 197044, 197029, 197044, 197044, 197044});
        combiChoiceLabel4.setLogicalWidgetID(13);
        combiChoiceLabel4.setModelID(14);
        combiChoiceLabel4.setReplacementIDs(new int[]{20134, 20103, 20184, 20027});
        CombiController combiController = new CombiController();
        combiController.setProcessingMode(2);
        combiController.setDeferredAutoExitTime(2000L);
        combiController.setTitles(new CombiTitle[]{combiChoiceLabel3}, combiChoiceLabel, combiChoiceLabel2);
        combiController.setAutoExitEvent(20149);
        combiController.add(combiMenu);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiChoiceLabel4);
        CombiProgressBar combiProgressBar = new CombiProgressBar();
        combiProgressBar.setModelID(20363);
        combiController.add(combiProgressBar);
        CombiScreen combiScreen = new CombiScreen(190016);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel4, combiProgressBar});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(6);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 20004, 20010, 20027, 20036, 20103, 20134, 20172, 20184, 20216}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel4, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel3});
        return combiScreen;
    }

    public static Screen kombiMediaDataEmpty(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197016, 197017, 197018, 197019, 197020, 197021, 197022, 197023, 197024, 197025, 197026, 197027, 197028, 197029, 197030, 197031, 197032, 197033, 197034, 197035});
        combiChoiceLabel3.setType(1);
        combiChoiceLabel3.setLogicalWidgetID(9);
        combiChoiceLabel3.setModelID(15);
        combiChoiceLabel3.setReplacementIDs(new int[]{20004, 20010, 20172, 20216, 20036});
        CombiChoiceLabel combiChoiceLabel4 = new CombiChoiceLabel();
        combiChoiceLabel4.setContent(new int[]{197016, 197036, 197037, 197038, 197039, 197040, 197041, 197042, 197043, 197005, 197005, 197005, 197005, 197044, 197029, 197044, 197044, 197044});
        combiChoiceLabel4.setLogicalWidgetID(13);
        combiChoiceLabel4.setModelID(14);
        combiChoiceLabel4.setReplacementIDs(new int[]{20134, 20103, 20184, 20027});
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197070);
        combiAction.setModelID(20028);
        combiAction.setReplacementIDs(new int[]{13});
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197071);
        combiMultiline.setFixedNumberOfRows(3);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setCursorMode(2);
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiAction);
        combiMenu.add(combiMultiline);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiChoiceLabel3}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiChoiceLabel4);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190017);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel4, combiAction});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(6);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{13, 19, 297, 20004, 20010, 20027, 20036, 20103, 20134, 20172, 20184, 20216}, new AbstractWidget[]{combiAction, combiChoiceLabel2, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel4, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel3});
        return combiScreen;
    }

    public static Screen kombiMediaAux(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197016, 197017, 197018, 197019, 197020, 197021, 197022, 197023, 197024, 197025, 197026, 197027, 197028, 197029, 197030, 197031, 197032, 197033, 197034, 197035});
        combiChoiceLabel3.setType(1);
        combiChoiceLabel3.setLogicalWidgetID(9);
        combiChoiceLabel3.setModelID(15);
        combiChoiceLabel3.setReplacementIDs(new int[]{20004, 20010, 20172, 20216, 20036});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197001);
        combiLabel.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197072);
        combiMultiline.setFixedNumberOfRows(4);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        CombiController combiController = new CombiController();
        combiController.setProcessingMode(2);
        combiController.setDeferredAutoExitTime(2000L);
        combiController.setTitles(new CombiTitle[]{combiChoiceLabel3}, combiChoiceLabel, combiChoiceLabel2);
        combiController.setAutoExitEvent(20124);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiLabel);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190096);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(6);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 20004, 20010, 20036, 20172, 20216}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel3, combiChoiceLabel3, combiChoiceLabel3, combiChoiceLabel3});
        return combiScreen;
    }

    public static Screen kombiMediaFastScroll(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197016, 197017, 197018, 197019, 197020, 197021, 197022, 197023, 197024, 197025, 197026, 197027, 197028, 197029, 197030, 197031, 197032, 197033, 197034, 197035});
        combiChoiceLabel3.setType(1);
        combiChoiceLabel3.setLogicalWidgetID(9);
        combiChoiceLabel3.setModelID(15);
        combiChoiceLabel3.setReplacementIDs(new int[]{20004, 20010, 20172, 20216, 20036});
        CombiChoiceLabel combiChoiceLabel4 = new CombiChoiceLabel();
        combiChoiceLabel4.setContent(new int[]{197016, 197036, 197037, 197038, 197039, 197040, 197041, 197042, 197043, 197005, 197005, 197005, 197005, 197044, 197029, 197044, 197044, 197044});
        combiChoiceLabel4.setLogicalWidgetID(13);
        combiChoiceLabel4.setModelID(14);
        combiChoiceLabel4.setReplacementIDs(new int[]{20134, 20103, 20184, 20027});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197073);
        combiLabel.setLogicalWidgetID(1);
        CombiChoiceLabel combiChoiceLabel5 = new CombiChoiceLabel();
        combiChoiceLabel5.setContent(new int[]{197005, 197074});
        combiChoiceLabel5.setLogicalWidgetID(2);
        combiChoiceLabel5.setModelID(20343);
        combiChoiceLabel5.setReplacementIDs(new int[]{20335, 20342});
        CombiFastScroll combiFastScroll = new CombiFastScroll();
        combiFastScroll.setCurrentValueID(197075);
        combiFastScroll.setMaxValueID(197076);
        combiFastScroll.setLogicalWidgetID(3);
        combiFastScroll.setModelID(20332);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiChoiceLabel3}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiChoiceLabel4);
        combiController.add(combiLabel);
        combiController.add(combiChoiceLabel5);
        combiController.add(combiFastScroll);
        CombiScreen combiScreen = new CombiScreen(190098);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel5, combiFastScroll});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(6);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setIdleTimer(20333, 3000);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 20004, 20010, 20027, 20036, 20103, 20134, 20172, 20184, 20216, 20335, 20342}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel4, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel3, combiChoiceLabel5, combiChoiceLabel5});
        return combiScreen;
    }

    public static Screen kombiMediaAuxUnavailable(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197016, 197017, 197018, 197019, 197020, 197021, 197022, 197023, 197024, 197025, 197026, 197027, 197028, 197029, 197030, 197031, 197032, 197033, 197034, 197035});
        combiChoiceLabel3.setType(1);
        combiChoiceLabel3.setLogicalWidgetID(9);
        combiChoiceLabel3.setModelID(15);
        combiChoiceLabel3.setReplacementIDs(new int[]{20004, 20010, 20172, 20216, 20036});
        CombiChoiceLabel combiChoiceLabel4 = new CombiChoiceLabel();
        combiChoiceLabel4.setContent(new int[]{197016, 197036, 197037, 197038, 197039, 197040, 197041, 197042, 197043, 197005, 197005, 197005, 197005, 197044, 197029, 197044, 197044, 197044});
        combiChoiceLabel4.setLogicalWidgetID(13);
        combiChoiceLabel4.setModelID(14);
        combiChoiceLabel4.setReplacementIDs(new int[]{20134, 20103, 20184, 20027});
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197072);
        combiMultiline.setFixedNumberOfRows(4);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        CombiController combiController = new CombiController();
        combiController.setProcessingMode(2);
        combiController.setDeferredAutoExitTime(2000L);
        combiController.setTitles(new CombiTitle[]{combiChoiceLabel3}, combiChoiceLabel, combiChoiceLabel2);
        combiController.setAutoExitEvent(20124);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiChoiceLabel4);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190099);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel4});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(6);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 20004, 20010, 20027, 20036, 20103, 20134, 20172, 20184, 20216}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel4, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel3});
        return combiScreen;
    }

    public static Screen kombiMediaDVDV(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197016, 197017, 197018, 197019, 197020, 197021, 197022, 197023, 197024, 197025, 197026, 197027, 197028, 197029, 197030, 197031, 197032, 197033, 197034, 197035});
        combiChoiceLabel3.setType(1);
        combiChoiceLabel3.setLogicalWidgetID(9);
        combiChoiceLabel3.setModelID(15);
        combiChoiceLabel3.setReplacementIDs(new int[]{20004, 20010, 20172, 20216, 20036});
        CombiChoiceLabel combiChoiceLabel4 = new CombiChoiceLabel();
        combiChoiceLabel4.setContent(new int[]{197016, 197036, 197037, 197038, 197039, 197040, 197041, 197042, 197043, 197005, 197005, 197005, 197005, 197044, 197029, 197044, 197044, 197044});
        combiChoiceLabel4.setLogicalWidgetID(13);
        combiChoiceLabel4.setModelID(14);
        combiChoiceLabel4.setReplacementIDs(new int[]{20134, 20103, 20184, 20027});
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197072);
        combiMultiline.setFixedNumberOfRows(4);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        CombiController combiController = new CombiController();
        combiController.setProcessingMode(2);
        combiController.setDeferredAutoExitTime(2000L);
        combiController.setTitles(new CombiTitle[]{combiChoiceLabel3}, combiChoiceLabel, combiChoiceLabel2);
        combiController.setAutoExitEvent(20124);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiChoiceLabel4);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190102);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel4});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(6);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 20004, 20010, 20027, 20036, 20103, 20134, 20172, 20184, 20216}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel4, combiChoiceLabel3, combiChoiceLabel4, combiChoiceLabel3});
        return combiScreen;
    }

    public static Screen kombiNav(CombiScreenFactory combiScreenFactory) {
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197077);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        combiLabel.setReplacementIDs(new int[]{10018, 10169});
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197005, 197078});
        combiChoiceLabel.setLogicalWidgetID(5);
        combiChoiceLabel.setModelID(287);
        combiChoiceLabel.setReplacementIDs(new int[]{281, 288, 16});
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setLogicalWidgetID(7);
        combiLabel2.setMetricsFormat(1);
        combiLabel2.setModelID(282);
        CombiBar combiBar = new CombiBar();
        combiBar.setLogicalWidgetID(18);
        combiBar.setModelID(284);
        CombiLabel combiLabel3 = new CombiLabel();
        combiLabel3.setLogicalWidgetID(8);
        combiLabel3.setModelID(285);
        CombiLabel combiLabel4 = new CombiLabel();
        combiLabel4.setLogicalWidgetID(6);
        combiLabel4.setMetricsFormat(1);
        combiLabel4.setModelID(283);
        RGIWidget rGIWidget = new RGIWidget();
        rGIWidget.setLogicalWidgetID(17);
        rGIWidget.setModelID(286);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel2.setType(2);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(22);
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel3.setType(3);
        combiChoiceLabel3.setLogicalWidgetID(9);
        combiChoiceLabel3.setModelID(48);
        combiChoiceLabel3.setReplacementIDs(new int[]{19, 297});
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel2, combiChoiceLabel3);
        combiController.setAutoExitEvent(1038);
        combiController.add(combiLabel);
        combiController.add(combiChoiceLabel);
        combiController.add(combiLabel2);
        combiController.add(combiBar);
        combiController.add(combiLabel3);
        combiController.add(combiLabel4);
        combiController.add(rGIWidget);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        CombiScreen combiScreen = new CombiScreen(190019);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiLabel2, combiBar, combiLabel3, combiLabel4, rGIWidget, combiChoiceLabel2, combiChoiceLabel3});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(1);
        combiScreen.setStyle(5);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setEventProcessing(1);
        combiScreen.setReplacementWidgets(new int[]{16, 19, 281, 288, 297, 10018, 10169}, new AbstractWidget[]{combiChoiceLabel, combiChoiceLabel3, combiChoiceLabel, combiChoiceLabel, combiChoiceLabel3, combiLabel, combiLabel});
        return combiScreen;
    }

    public static Screen kombiNavMedia(CombiScreenFactory combiScreenFactory) {
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setLogicalWidgetID(7);
        combiLabel.setMetricsFormat(1);
        combiLabel.setModelID(282);
        CombiBar combiBar = new CombiBar();
        combiBar.setLogicalWidgetID(18);
        combiBar.setModelID(284);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setLogicalWidgetID(8);
        combiLabel2.setModelID(285);
        CombiLabel combiLabel3 = new CombiLabel();
        combiLabel3.setLogicalWidgetID(6);
        combiLabel3.setMetricsFormat(1);
        combiLabel3.setModelID(283);
        RGIWidget rGIWidget = new RGIWidget();
        rGIWidget.setLogicalWidgetID(17);
        rGIWidget.setModelID(286);
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197016, 197017, 197018, 197019, 197020, 197021, 197022, 197023, 197024, 197025, 197026, 197027, 197028, 197029, 197030, 197031, 197032, 197033, 197034, 197035});
        combiChoiceLabel3.setType(1);
        combiChoiceLabel3.setLogicalWidgetID(9);
        combiChoiceLabel3.setModelID(15);
        combiChoiceLabel3.setReplacementIDs(new int[]{20004, 20010, 20172, 20216, 20036});
        CombiChoiceLabel combiChoiceLabel4 = new CombiChoiceLabel();
        combiChoiceLabel4.setContent(new int[]{197005, 197078});
        combiChoiceLabel4.setLogicalWidgetID(5);
        combiChoiceLabel4.setModelID(287);
        combiChoiceLabel4.setReplacementIDs(new int[]{281, 288, 16});
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiChoiceLabel3}, combiChoiceLabel, combiChoiceLabel2);
        combiController.setAutoExitEvent(1038);
        combiController.add(combiLabel);
        combiController.add(combiBar);
        combiController.add(combiLabel2);
        combiController.add(combiLabel3);
        combiController.add(rGIWidget);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiChoiceLabel4);
        CombiScreen combiScreen = new CombiScreen(190020);
        combiScreen.setViews(new HMIView[]{combiLabel, combiBar, combiLabel2, combiLabel3, rGIWidget, combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel4});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(1);
        combiScreen.setStyle(5);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setEventProcessing(1);
        combiScreen.setReplacementWidgets(new int[]{16, 19, 281, 288, 297, 20004, 20010, 20036, 20172, 20216}, new AbstractWidget[]{combiChoiceLabel4, combiChoiceLabel2, combiChoiceLabel4, combiChoiceLabel4, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel3, combiChoiceLabel3, combiChoiceLabel3, combiChoiceLabel3});
        return combiScreen;
    }

    public static Screen kombiNavTP(CombiScreenFactory combiScreenFactory) {
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setLogicalWidgetID(7);
        combiLabel.setMetricsFormat(1);
        combiLabel.setModelID(282);
        CombiBar combiBar = new CombiBar();
        combiBar.setLogicalWidgetID(18);
        combiBar.setModelID(284);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setLogicalWidgetID(8);
        combiLabel2.setModelID(285);
        CombiLabel combiLabel3 = new CombiLabel();
        combiLabel3.setLogicalWidgetID(6);
        combiLabel3.setMetricsFormat(1);
        combiLabel3.setModelID(283);
        RGIWidget rGIWidget = new RGIWidget();
        rGIWidget.setLogicalWidgetID(17);
        rGIWidget.setModelID(286);
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel4 = new CombiLabel();
        combiLabel4.setTextId(197000);
        combiLabel4.setType(1);
        combiLabel4.setLogicalWidgetID(9);
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197005, 197078});
        combiChoiceLabel3.setLogicalWidgetID(5);
        combiChoiceLabel3.setModelID(287);
        combiChoiceLabel3.setReplacementIDs(new int[]{281, 288, 16});
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel4}, combiChoiceLabel, combiChoiceLabel2);
        combiController.setAutoExitEvent(1038);
        combiController.add(combiLabel);
        combiController.add(combiBar);
        combiController.add(combiLabel2);
        combiController.add(combiLabel3);
        combiController.add(rGIWidget);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel4);
        combiController.add(combiChoiceLabel3);
        CombiScreen combiScreen = new CombiScreen(190021);
        combiScreen.setViews(new HMIView[]{combiLabel, combiBar, combiLabel2, combiLabel3, rGIWidget, combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(1);
        combiScreen.setStyle(5);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setEventProcessing(1);
        combiScreen.setReplacementWidgets(new int[]{16, 19, 281, 288, 297}, new AbstractWidget[]{combiChoiceLabel3, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel3, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiNavTel(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197079, 197079, 197080, 197079, 197079, 197081, 197080, 197081, 197080, 197081, 197080, 197079, 197082, 197082, 197082, 197080, 197082, 197079});
        combiChoiceLabel3.setType(1);
        combiChoiceLabel3.setLogicalWidgetID(11);
        combiChoiceLabel3.setModelID(301);
        combiChoiceLabel3.setReplacementIDs(new int[]{30013, 30195});
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        RGIWidget rGIWidget = new RGIWidget();
        rGIWidget.setLogicalWidgetID(17);
        rGIWidget.setModelID(286);
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setLogicalWidgetID(6);
        combiLabel.setMetricsFormat(1);
        combiLabel.setModelID(283);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setLogicalWidgetID(8);
        combiLabel2.setModelID(285);
        CombiBar combiBar = new CombiBar();
        combiBar.setLogicalWidgetID(18);
        combiBar.setModelID(284);
        CombiLabel combiLabel3 = new CombiLabel();
        combiLabel3.setLogicalWidgetID(7);
        combiLabel3.setMetricsFormat(1);
        combiLabel3.setModelID(282);
        CombiChoiceLabel combiChoiceLabel4 = new CombiChoiceLabel();
        combiChoiceLabel4.setContent(new int[]{197005, 197078});
        combiChoiceLabel4.setLogicalWidgetID(5);
        combiChoiceLabel4.setModelID(287);
        combiChoiceLabel4.setReplacementIDs(new int[]{281, 288, 16});
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiChoiceLabel3}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiReceptionStrength);
        combiController.add(rGIWidget);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiBar);
        combiController.add(combiLabel3);
        combiController.add(combiChoiceLabel4);
        CombiScreen combiScreen = new CombiScreen(190022);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiReceptionStrength, rGIWidget, combiLabel, combiLabel2, combiBar, combiLabel3, combiChoiceLabel4});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(1);
        combiScreen.setStyle(5);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setEventProcessing(1);
        combiScreen.setReplacementWidgets(new int[]{16, 19, 281, 288, 297, 30013, 30195}, new AbstractWidget[]{combiChoiceLabel4, combiChoiceLabel2, combiChoiceLabel4, combiChoiceLabel4, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel3});
        return combiScreen;
    }

    public static Screen kombiTelOff(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197011);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197083);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197084);
        combiAction.setEvent(30302);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190023);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelInitWait(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197011);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197085);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197084);
        combiAction.setEvent(30302);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190024);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelSupplementary(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197011);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197086);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197084);
        combiAction.setEvent(30302);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190025);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelNotConnected(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197011);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197087);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197084);
        combiAction.setEvent(30302);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190026);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelSimNotAttached(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197011);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197088);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197084);
        combiAction.setEvent(30302);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190027);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelNotFunctional(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197011);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197089);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197084);
        combiAction.setEvent(30302);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190028);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelSimNotReady(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197011);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197090);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197084);
        combiAction.setEvent(30302);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190030);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelSimNotFunc(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197011);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197091);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197084);
        combiAction.setEvent(30302);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190031);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelPinEdit(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197011);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197092);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197084);
        combiAction.setEvent(30302);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190032);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelPukEdit(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197011);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197093);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197084);
        combiAction.setEvent(30302);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190033);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelPukBlocked(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197011);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197094);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197084);
        combiAction.setEvent(30302);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190034);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelSeccoRequired(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197011);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197095);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197084);
        combiAction.setEvent(30302);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190035);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelSeccoBlocked(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197011);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197096);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197084);
        combiAction.setEvent(30302);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190036);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(9);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelSosNoConnection(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197097);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(11);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setLogicalWidgetID(13);
        combiLabel2.setModelID(30216);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultilineChoiceLabel combiMultilineChoiceLabel = new CombiMultilineChoiceLabel();
        combiMultilineChoiceLabel.setFixedNumberOfRows(4);
        combiMultilineChoiceLabel.setContent(new int[]{197098, 197099, 197100, 197101, 197100, 197100, 197102, 197103, 197104, 197105, 197106, 197107, 197108, 197109, 197110, 197111});
        combiMultilineChoiceLabel.setModelID(30158);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultilineChoiceLabel);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        combiController.add(combiReceptionStrength);
        CombiScreen combiScreen = new CombiScreen(190037);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiLabel2, combiMultilineChoiceLabel, combiReceptionStrength});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelSosConnecting(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197112);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(11);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setLogicalWidgetID(13);
        combiLabel2.setModelID(30216);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197113);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197114);
        combiAction.setModelID(30285);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        combiController.add(combiReceptionStrength);
        CombiScreen combiScreen = new CombiScreen(190038);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiLabel2, combiAction, combiReceptionStrength});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelSosConnected1(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197097);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(11);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setLogicalWidgetID(13);
        combiLabel2.setModelID(30216);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197115);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197114);
        combiAction.setModelID(30285);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        combiController.add(combiReceptionStrength);
        CombiScreen combiScreen = new CombiScreen(190039);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiLabel2, combiAction, combiReceptionStrength});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelSosConnected2(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197097);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(11);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setLogicalWidgetID(13);
        combiLabel2.setModelID(30216);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197116);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197114);
        combiAction.setModelID(30285);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiReceptionStrength);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190040);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiReceptionStrength, combiLabel2, combiAction});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelMemAdrSel(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197079, 197079, 197080, 197079, 197079, 197081, 197080, 197081, 197080, 197081, 197080, 197079, 197082, 197082, 197082, 197080, 197082, 197079});
        combiChoiceLabel3.setType(1);
        combiChoiceLabel3.setLogicalWidgetID(11);
        combiChoiceLabel3.setModelID(301);
        combiChoiceLabel3.setReplacementIDs(new int[]{30013, 30195});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197117);
        combiLabel.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197118);
        combiAction.setModelID(30128);
        CombiAction combiAction2 = new CombiAction();
        combiAction2.setTextID(197119);
        combiAction2.setEvent(30327);
        CombiAction combiAction3 = new CombiAction();
        combiAction3.setTextID(197120);
        combiAction3.setEvent(30328);
        CombiAction combiAction4 = new CombiAction();
        combiAction4.setTextID(197121);
        combiAction4.setEvent(30329);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiAction);
        combiMenu.add(combiAction2);
        combiMenu.add(combiAction3);
        combiMenu.add(combiAction4);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiChoiceLabel3}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiLabel);
        combiController.add(combiMenu);
        combiController.add(combiReceptionStrength);
        CombiScreen combiScreen = new CombiScreen(190041);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiAction, combiReceptionStrength});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 30013, 30195}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel3});
        return combiScreen;
    }

    public static Screen kombiTelMemMsg(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197079, 197079, 197080, 197079, 197079, 197081, 197080, 197081, 197080, 197081, 197080, 197079, 197082, 197082, 197082, 197080, 197082, 197079});
        combiChoiceLabel3.setType(1);
        combiChoiceLabel3.setLogicalWidgetID(11);
        combiChoiceLabel3.setModelID(301);
        combiChoiceLabel3.setReplacementIDs(new int[]{30013, 30195});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197118);
        combiLabel.setLogicalWidgetID(13);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197122);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197123);
        combiAction.setEvent(30368);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiChoiceLabel3}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiLabel);
        combiController.add(combiReceptionStrength);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190042);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiReceptionStrength});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 30013, 30195}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel3});
        return combiScreen;
    }

    public static Screen kombiTelMemAdr(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197079, 197079, 197080, 197079, 197079, 197081, 197080, 197081, 197080, 197081, 197080, 197079, 197082, 197082, 197082, 197080, 197082, 197079});
        combiChoiceLabel3.setType(1);
        combiChoiceLabel3.setLogicalWidgetID(11);
        combiChoiceLabel3.setModelID(301);
        combiChoiceLabel3.setReplacementIDs(new int[]{30013, 30195});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197118);
        combiLabel.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        ListLineDescription listLineDescription = new ListLineDescription();
        listLineDescription.evaluationDirection = 0;
        listLineDescription.cellTypes = new int[]{1};
        listLineDescription.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription.cellSpaces = new int[]{10};
        listLineDescription.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription.setColumnMapping(new int[]{1});
        ListLineDescription[] listLineDescriptionArray = new ListLineDescription[]{listLineDescription};
        CombiList combiList = new CombiList();
        combiList.setLineDescriptions(listLineDescriptionArray);
        combiList.setModelID(30134);
        CombiMenuInfinite combiMenuInfinite = new CombiMenuInfinite();
        combiMenuInfinite.setSeparator(new Separator());
        combiMenuInfinite.setModelID(30134);
        combiMenuInfinite.add(combiCursorBar);
        combiMenuInfinite.add(combiList);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiChoiceLabel3}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiReceptionStrength);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiLabel);
        combiController.add(combiMenuInfinite);
        CombiScreen combiScreen = new CombiScreen(190043);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiReceptionStrength, combiChoiceLabel3, combiMenuInfinite, combiList});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 30013, 30195}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel3});
        return combiScreen;
    }

    public static Screen kombiTelMemAmbAdr(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(11);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setLogicalWidgetID(13);
        combiLabel2.setModelID(30133);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        ListLineDescription listLineDescription = new ListLineDescription();
        listLineDescription.evaluationDirection = 0;
        listLineDescription.cellTypes = new int[]{1};
        listLineDescription.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription.cellSpaces = new int[]{10};
        listLineDescription.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription.setColumnMapping(new int[]{1});
        ListLineDescription[] listLineDescriptionArray = new ListLineDescription[]{listLineDescription};
        CombiList combiList = new CombiList();
        combiList.setLineDescriptions(listLineDescriptionArray);
        combiList.setModelID(30129);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setWrapAround(true);
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiList);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        combiController.add(combiReceptionStrength);
        CombiScreen combiScreen = new CombiScreen(190044);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiLabel2, combiList, combiReceptionStrength});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelMemEmptyAdr(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197124);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(11);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197125);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197126);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197123);
        combiAction.setEvent(30314);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        combiController.add(combiReceptionStrength);
        CombiScreen combiScreen = new CombiScreen(190045);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiReceptionStrength});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelBuildConnection(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(11);
        combiLabel.setModelID(30146);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197127);
        combiMultiline.setFixedNumberOfRows(3);
        combiMultiline.setReplacementIDs(new int[]{30147});
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197114);
        combiAction.setModelID(30166);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setLogicalWidgetID(13);
        combiLabel2.setModelID(30216);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiReceptionStrength);
        combiController.add(combiMenu);
        combiController.add(combiLabel2);
        CombiScreen combiScreen = new CombiScreen(190046);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiLabel, combiReceptionStrength, combiAction, combiLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 30147}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiMultiline});
        return combiScreen;
    }

    public static Screen kombiTelConnectedSingle(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197079, 197079, 197080, 197079, 197079, 197081, 197080, 197081, 197080, 197081, 197080, 197079, 197082, 197082, 197082, 197080, 197082, 197079});
        combiChoiceLabel3.setType(1);
        combiChoiceLabel3.setLogicalWidgetID(11);
        combiChoiceLabel3.setModelID(301);
        combiChoiceLabel3.setReplacementIDs(new int[]{30013, 30195});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setLogicalWidgetID(13);
        combiLabel.setModelID(30216);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setWidgetID(99);
        combiMultiline.setFixedNumberOfRows(1);
        combiMultiline.setModelID(30014);
        CombiMultilineChoiceLabel combiMultilineChoiceLabel = new CombiMultilineChoiceLabel();
        combiMultilineChoiceLabel.setContent(new int[]{197128, 197129});
        combiMultilineChoiceLabel.setModelID(30182);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197130);
        combiAction.setWidgetID(1);
        combiAction.setModelID(30170);
        CombiAction combiAction2 = new CombiAction();
        combiAction2.setTextID(197114);
        combiAction2.setWidgetID(0);
        combiAction2.setModelID(30164);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.setModelID(30355);
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiMultilineChoiceLabel);
        combiMenu.add(combiAction);
        combiMenu.add(combiAction2);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiChoiceLabel3}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiLabel);
        combiController.add(combiReceptionStrength);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190047);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiLabel, combiReceptionStrength, combiMenu, combiMultiline, combiMultilineChoiceLabel, combiAction, combiAction2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 30013, 30195}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel3});
        combiScreen.setConditionWidgets(new int[]{30305, 30308, 30338}, new AbstractWidget[][]{{combiAction}, {combiAction}, {combiAction}});
        return combiScreen;
    }

    public static Screen kombiTelConnectedHold(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197079, 197079, 197080, 197079, 197079, 197081, 197080, 197081, 197080, 197081, 197080, 197079, 197082, 197082, 197082, 197080, 197082, 197079});
        combiChoiceLabel3.setType(1);
        combiChoiceLabel3.setLogicalWidgetID(11);
        combiChoiceLabel3.setModelID(301);
        combiChoiceLabel3.setReplacementIDs(new int[]{30013, 30195});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setLogicalWidgetID(13);
        combiLabel.setModelID(30216);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setModelID(30196);
        CombiMultiline combiMultiline2 = new CombiMultiline();
        combiMultiline2.setTextId(197131);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197132);
        combiAction.setModelID(30222);
        CombiAction combiAction2 = new CombiAction();
        combiAction2.setTextID(197114);
        combiAction2.setModelID(30169);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiMultiline2);
        combiMenu.add(combiAction);
        combiMenu.add(combiAction2);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiChoiceLabel3}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiLabel);
        combiController.add(combiMenu);
        combiController.add(combiReceptionStrength);
        CombiScreen combiScreen = new CombiScreen(190049);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiLabel, combiMultiline, combiAction, combiAction2, combiReceptionStrength});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 30013, 30195}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel3});
        return combiScreen;
    }

    public static Screen kombiTelConnectedMp2(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197079, 197079, 197080, 197079, 197079, 197081, 197080, 197081, 197080, 197081, 197080, 197079, 197082, 197082, 197082, 197080, 197082, 197079});
        combiChoiceLabel3.setType(1);
        combiChoiceLabel3.setLogicalWidgetID(11);
        combiChoiceLabel3.setModelID(301);
        combiChoiceLabel3.setReplacementIDs(new int[]{30013, 30195});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setLogicalWidgetID(13);
        combiLabel.setModelID(30216);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setModelID(30014);
        CombiMultilineChoiceLabel combiMultilineChoiceLabel = new CombiMultilineChoiceLabel();
        combiMultilineChoiceLabel.setContent(new int[]{197133, 197128, 197134});
        combiMultilineChoiceLabel.setModelID(30291);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197135);
        combiAction.setModelID(30297);
        CombiAction combiAction2 = new CombiAction();
        combiAction2.setTextID(197114);
        combiAction2.setModelID(30164);
        CombiAction combiAction3 = new CombiAction();
        combiAction3.setTextID(197082);
        combiAction3.setModelID(30174);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiMultilineChoiceLabel);
        combiMenu.add(combiAction);
        combiMenu.add(combiAction2);
        combiMenu.add(combiAction3);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiChoiceLabel3}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiLabel);
        combiController.add(combiReceptionStrength);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190050);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiLabel, combiReceptionStrength, combiMultiline, combiMultilineChoiceLabel, combiAction, combiAction2, combiAction3});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 30013, 30195}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel3});
        combiScreen.setConditionWidgets(new int[]{30305, 30306, 30308, 30338}, new AbstractWidget[][]{{combiAction}, {combiAction3}, {combiAction}, {combiAction3, combiAction}});
        return combiScreen;
    }

    public static Screen kombiTelError(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197136);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197084);
        combiAction.setEvent(30315);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197117);
        combiLabel2.setLogicalWidgetID(13);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiMenu);
        combiController.add(combiLabel2);
        CombiScreen combiScreen = new CombiScreen(190051);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelErrorMsg(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(11);
        combiLabel.setModelID(30151);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197133);
        combiLabel2.setType(1);
        combiLabel2.setLogicalWidgetID(11);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiLabel combiLabel3 = new CombiLabel();
        combiLabel3.setLogicalWidgetID(13);
        combiLabel3.setModelID(30216);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultilineChoiceLabel combiMultilineChoiceLabel = new CombiMultilineChoiceLabel();
        combiMultilineChoiceLabel.setFixedNumberOfRows(4);
        combiMultilineChoiceLabel.setContent(new int[]{197137, 197138, 197100, 197100, 197139, 197140, 197111, 197105, 197106, 197107, 197108, 197109, 197141, 197110, 197111});
        combiMultilineChoiceLabel.setModelID(30158);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultilineChoiceLabel);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel, combiLabel2}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiReceptionStrength);
        combiController.add(combiLabel3);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190052);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiLabel, combiReceptionStrength, combiLabel3, combiMultilineChoiceLabel});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        combiScreen.setConditionWidgets(new int[]{30151}, new AbstractWidget[][]{{combiLabel2, combiLabel}});
        return combiScreen;
    }

    public static Screen kombiTelAutomaticRedial(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(11);
        combiLabel.setModelID(30151);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setLogicalWidgetID(13);
        combiLabel2.setModelID(30216);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197142);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197084);
        combiAction.setModelID(30352);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        combiController.add(combiReceptionStrength);
        CombiScreen combiScreen = new CombiScreen(190053);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiLabel, combiLabel2, combiAction, combiReceptionStrength});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelIncomingCall11(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197143);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(11);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setLogicalWidgetID(13);
        combiLabel2.setModelID(30216);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setFixedNumberOfRows(1);
        combiMultiline.setModelID(30171);
        CombiMultiline combiMultiline2 = new CombiMultiline();
        combiMultiline2.setFixedNumberOfRows(1);
        combiMultiline2.setModelID(30172);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197144);
        combiAction.setModelID(30008);
        CombiAction combiAction2 = new CombiAction();
        combiAction2.setTextID(197145);
        combiAction2.setModelID(30168);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiMultiline2);
        combiMenu.add(combiAction);
        combiMenu.add(combiAction2);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        combiController.add(combiReceptionStrength);
        CombiScreen combiScreen = new CombiScreen(190054);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiLabel2, combiMultiline, combiMultiline2, combiAction, combiAction2, combiReceptionStrength});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelIncomingCall21(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197143);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(11);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setLogicalWidgetID(13);
        combiLabel2.setModelID(30216);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setFixedNumberOfRows(1);
        combiMultiline.setModelID(30171);
        CombiMultiline combiMultiline2 = new CombiMultiline();
        combiMultiline2.setFixedNumberOfRows(1);
        combiMultiline2.setModelID(30172);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197144);
        combiAction.setModelID(30037);
        CombiAction combiAction2 = new CombiAction();
        combiAction2.setTextID(197145);
        combiAction2.setModelID(30168);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiMultiline2);
        combiMenu.add(combiAction);
        combiMenu.add(combiAction2);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiReceptionStrength);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190055);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiLabel2, combiReceptionStrength, combiMultiline, combiMultiline2, combiAction, combiAction2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelIncomingCall3(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197143);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(11);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setFixedNumberOfRows(1);
        combiMultiline.setModelID(30171);
        CombiMultiline combiMultiline2 = new CombiMultiline();
        combiMultiline2.setFixedNumberOfRows(1);
        combiMultiline2.setModelID(30172);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197144);
        combiAction.setModelID(30037);
        CombiAction combiAction2 = new CombiAction();
        combiAction2.setTextID(197145);
        combiAction2.setModelID(30168);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiMultiline2);
        combiMenu.add(combiAction);
        combiMenu.add(combiAction2);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setLogicalWidgetID(13);
        combiLabel2.setModelID(30216);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiMenu);
        combiController.add(combiLabel2);
        combiController.add(combiReceptionStrength);
        CombiScreen combiScreen = new CombiScreen(190056);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiMultiline, combiMultiline2, combiAction, combiAction2, combiLabel2, combiReceptionStrength});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelIncomingCall4(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197143);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(11);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setFixedNumberOfRows(1);
        combiMultiline.setModelID(30171);
        CombiMultiline combiMultiline2 = new CombiMultiline();
        combiMultiline2.setFixedNumberOfRows(1);
        combiMultiline2.setModelID(30172);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197146);
        combiAction.setModelID(30219);
        CombiAction combiAction2 = new CombiAction();
        combiAction2.setTextID(197145);
        combiAction2.setModelID(30168);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiMultiline2);
        combiMenu.add(combiAction);
        combiMenu.add(combiAction2);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setLogicalWidgetID(13);
        combiLabel2.setModelID(30216);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiReceptionStrength);
        combiController.add(combiMenu);
        combiController.add(combiLabel2);
        CombiScreen combiScreen = new CombiScreen(190057);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiReceptionStrength, combiMultiline, combiMultiline2, combiAction, combiAction2, combiLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelMemDialed(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(11);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        ListLineDescription listLineDescription = new ListLineDescription();
        listLineDescription.evaluationDirection = 0;
        listLineDescription.cellTypes = new int[]{1};
        listLineDescription.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription.cellSpaces = new int[]{10};
        listLineDescription.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription.setColumnMapping(new int[]{1});
        ListLineDescription[] listLineDescriptionArray = new ListLineDescription[]{listLineDescription};
        CombiList combiList = new CombiList();
        combiList.setLineDescriptions(listLineDescriptionArray);
        combiList.setModelID(30302);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setWrapAround(true);
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiList);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197147);
        combiLabel2.setLogicalWidgetID(13);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiMenu);
        combiController.add(combiLabel2);
        combiController.add(combiReceptionStrength);
        CombiScreen combiScreen = new CombiScreen(190059);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiList, combiReceptionStrength});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelMemMissed(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(11);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        ListLineDescription listLineDescription = new ListLineDescription();
        listLineDescription.evaluationDirection = 0;
        listLineDescription.cellTypes = new int[]{1};
        listLineDescription.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription.cellSpaces = new int[]{10};
        listLineDescription.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription.setColumnMapping(new int[]{1});
        ListLineDescription[] listLineDescriptionArray = new ListLineDescription[]{listLineDescription};
        CombiList combiList = new CombiList();
        combiList.setLineDescriptions(listLineDescriptionArray);
        combiList.setModelID(30303);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setWrapAround(true);
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiList);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197148);
        combiLabel2.setLogicalWidgetID(13);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiMenu);
        combiController.add(combiLabel2);
        combiController.add(combiReceptionStrength);
        CombiScreen combiScreen = new CombiScreen(190060);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiList, combiReceptionStrength});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelMemReceived(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(11);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        ListLineDescription listLineDescription = new ListLineDescription();
        listLineDescription.evaluationDirection = 0;
        listLineDescription.cellTypes = new int[]{1};
        listLineDescription.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription.cellSpaces = new int[]{10};
        listLineDescription.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription.setColumnMapping(new int[]{1});
        ListLineDescription[] listLineDescriptionArray = new ListLineDescription[]{listLineDescription};
        CombiList combiList = new CombiList();
        combiList.setLineDescriptions(listLineDescriptionArray);
        combiList.setModelID(30304);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setWrapAround(true);
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiList);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197149);
        combiLabel2.setLogicalWidgetID(13);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiMenu);
        combiController.add(combiLabel2);
        combiController.add(combiReceptionStrength);
        CombiScreen combiScreen = new CombiScreen(190061);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiList, combiReceptionStrength});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTel(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197079, 197079, 197080, 197079, 197079, 197081, 197080, 197081, 197080, 197081, 197080, 197079, 197082, 197082, 197082, 197080, 197082, 197079});
        combiChoiceLabel3.setType(1);
        combiChoiceLabel3.setLogicalWidgetID(11);
        combiChoiceLabel3.setModelID(301);
        combiChoiceLabel3.setReplacementIDs(new int[]{30013, 30195});
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setLogicalWidgetID(13);
        combiLabel.setModelID(30216);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiChoiceLabel3}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiReceptionStrength);
        combiController.add(combiLabel);
        CombiScreen combiScreen = new CombiScreen(190062);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiReceptionStrength, combiLabel});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(3);
        combiScreen.setStyle(2);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 30013, 30195}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel3});
        return combiScreen;
    }

    public static Screen kombiTelMemMsgDialed(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(11);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197147);
        combiLabel2.setLogicalWidgetID(13);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197122);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197123);
        combiAction.setEvent(30368);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiReceptionStrength);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190063);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiReceptionStrength});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelMemMsgMissed(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(11);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197150);
        combiLabel2.setLogicalWidgetID(13);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197122);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197123);
        combiAction.setEvent(30368);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiReceptionStrength);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190064);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiReceptionStrength});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelMemMsgReceived(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(11);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197151);
        combiLabel2.setLogicalWidgetID(13);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197122);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197123);
        combiAction.setEvent(30368);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiReceptionStrength);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190065);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiReceptionStrength});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelWaitScreen(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197011);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197152);
        combiMultiline.setFixedNumberOfRows(4);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190066);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelReconnect(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197011);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197153);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197084);
        combiAction.setEvent(30302);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190067);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelTempOff(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197011);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197154);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197084);
        combiAction.setEvent(30302);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190068);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelNoSwitchOn(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197011);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197155);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197084);
        combiAction.setEvent(30302);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190069);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelNoMeInCaradle(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197011);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197156);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197084);
        combiAction.setEvent(30302);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190070);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelNadNotFunc(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197079);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197011);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197157);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197084);
        combiAction.setEvent(30302);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190071);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelIncomingCall12(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197143);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(11);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setLogicalWidgetID(13);
        combiLabel2.setModelID(30216);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setFixedNumberOfRows(1);
        combiMultiline.setModelID(30171);
        CombiMultiline combiMultiline2 = new CombiMultiline();
        combiMultiline2.setFixedNumberOfRows(1);
        combiMultiline2.setModelID(30172);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197144);
        combiAction.setModelID(30008);
        CombiAction combiAction2 = new CombiAction();
        combiAction2.setTextID(197158);
        combiAction2.setModelID(30170);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiMultiline2);
        combiMenu.add(combiAction);
        combiMenu.add(combiAction2);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        combiController.add(combiReceptionStrength);
        CombiScreen combiScreen = new CombiScreen(190073);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiLabel2, combiMultiline, combiMultiline2, combiAction, combiAction2, combiReceptionStrength});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelIncomingCall22(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197143);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(11);
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setLogicalWidgetID(13);
        combiLabel2.setModelID(30216);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setFixedNumberOfRows(1);
        combiMultiline.setModelID(30171);
        CombiMultiline combiMultiline2 = new CombiMultiline();
        combiMultiline2.setFixedNumberOfRows(1);
        combiMultiline2.setModelID(30172);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197159);
        combiAction.setModelID(30219);
        CombiAction combiAction2 = new CombiAction();
        combiAction2.setTextID(197145);
        combiAction2.setModelID(30168);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiMultiline2);
        combiMenu.add(combiAction);
        combiMenu.add(combiAction2);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiReceptionStrength);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190074);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiLabel2, combiReceptionStrength, combiMultiline, combiMultiline2, combiAction, combiAction2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiTelConnectedHoldCC(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(11);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(11);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197079, 197079, 197080, 197079, 197079, 197081, 197080, 197081, 197080, 197081, 197080, 197079, 197082, 197082, 197082, 197080, 197082, 197079});
        combiChoiceLabel3.setType(1);
        combiChoiceLabel3.setLogicalWidgetID(11);
        combiChoiceLabel3.setModelID(301);
        combiChoiceLabel3.setReplacementIDs(new int[]{30013, 30195});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setLogicalWidgetID(13);
        combiLabel.setModelID(30216);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setModelID(30196);
        CombiMultiline combiMultiline2 = new CombiMultiline();
        combiMultiline2.setTextId(197131);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197132);
        combiAction.setModelID(30222);
        CombiAction combiAction2 = new CombiAction();
        combiAction2.setTextID(197114);
        combiAction2.setModelID(30165);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiMultiline2);
        combiMenu.add(combiAction);
        combiMenu.add(combiAction2);
        CombiReceptionStrength combiReceptionStrength = new CombiReceptionStrength();
        combiReceptionStrength.setModelID(30235);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiChoiceLabel3}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiLabel);
        combiController.add(combiMenu);
        combiController.add(combiReceptionStrength);
        CombiScreen combiScreen = new CombiScreen(190101);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiLabel, combiMultiline, combiAction, combiAction2, combiReceptionStrength});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(1);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 30013, 30195}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiChoiceLabel3, combiChoiceLabel3});
        return combiScreen;
    }

    public static Screen kombiRadio(CombiScreenFactory combiScreenFactory) {
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197077);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        combiLabel.setReplacementIDs(new int[]{10018, 10169});
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167, 197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167});
        combiChoiceLabel.setLogicalWidgetID(13);
        combiChoiceLabel.setModelID(10013);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel2.setType(2);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(22);
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel3.setType(3);
        combiChoiceLabel3.setLogicalWidgetID(9);
        combiChoiceLabel3.setModelID(48);
        combiChoiceLabel3.setReplacementIDs(new int[]{19, 297});
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel2, combiChoiceLabel3);
        combiController.setAutoExitEvent(1038);
        combiController.add(combiLabel);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        CombiProgressBar combiProgressBar = new CombiProgressBar();
        combiProgressBar.setModelID(20363);
        combiController.add(combiProgressBar);
        CombiScreen combiScreen = new CombiScreen(190075);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiProgressBar});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(3);
        combiScreen.setStyle(0);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 10018, 10169}, new AbstractWidget[]{combiChoiceLabel3, combiChoiceLabel3, combiLabel, combiLabel});
        return combiScreen;
    }

    public static Screen kombiRadioUpdate(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197077);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        combiLabel.setReplacementIDs(new int[]{10018, 10169});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167, 197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167});
        combiChoiceLabel3.setLogicalWidgetID(13);
        combiChoiceLabel3.setModelID(10013);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197168);
        combiMultiline.setFixedNumberOfRows(3);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197169);
        combiAction.setModelID(10090);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiAction);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190076);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiAction});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(2);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 10018, 10169}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiLabel, combiLabel});
        return combiScreen;
    }

    public static Screen kombiRadioSpeicher(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197077);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        combiLabel.setReplacementIDs(new int[]{10018, 10169});
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197170);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        ListLineDescription listLineDescription = new ListLineDescription();
        listLineDescription.evaluationDirection = 0;
        listLineDescription.cellTypes = new int[]{2};
        listLineDescription.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription.cellSpaces = new int[]{10};
        listLineDescription.setBitmapIndex(new int[]{7});
        listLineDescription.setLabelIndex(new int[]{0});
        listLineDescription.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription.setColumnMapping(new int[]{0});
        ListLineDescription[] listLineDescriptionArray = new ListLineDescription[]{listLineDescription};
        CombiList combiList = new CombiList();
        combiList.setLineDescriptions(listLineDescriptionArray);
        combiList.setLabelData(new int[]{197171, 197161, 197172, 197163, 197173, 197165, 197166, 197167, DISPLAY_OFF_TEXT});
        combiList.setWidgetID(0);
        combiList.setModelID(10012);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197170);
        combiAction.setModelID(10151);
        ListLineDescription listLineDescription2 = new ListLineDescription();
        listLineDescription2.evaluationDirection = 0;
        listLineDescription2.cellTypes = new int[]{1, 1};
        listLineDescription2.cellAttributes = new int[][]{{-1, 0, 50, 0, -1, 1, 0, 0}, {50, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription2.cellSpaces = new int[]{10, 10};
        listLineDescription2.setAlignment(new int[][]{{1, 0, 0, -1}, {1, 0, 0, -1}});
        listLineDescription2.setColumnMapping(new int[]{8, 0});
        ListLineDescription listLineDescription3 = new ListLineDescription();
        listLineDescription3.evaluationDirection = 0;
        listLineDescription3.cellTypes = new int[]{1, 1};
        listLineDescription3.cellAttributes = new int[][]{{-1, 0, 50, 0, -1, 1, 0, 0}, {50, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription3.cellSpaces = new int[]{10, 10};
        listLineDescription3.setAlignment(new int[][]{{1, 0, 0, -1}, {1, 0, 0, -1}});
        listLineDescription3.setColumnMapping(new int[]{8, 0});
        ListLineDescription listLineDescription4 = new ListLineDescription();
        listLineDescription4.evaluationDirection = 0;
        listLineDescription4.cellTypes = new int[]{-1, -1};
        listLineDescription4.cellAttributes = new int[][]{{-1, 0, 50, 0, -1, 1, 0, 0}, {50, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription4.cellSpaces = new int[]{10, 10};
        listLineDescription4.setAlignment(new int[][]{{-1, -1, -1, -1}, {-1, -1, -1, -1}});
        listLineDescription4.setColumnMapping(new int[]{-1, -1});
        ListLineDescription[] listLineDescriptionArray2 = new ListLineDescription[]{listLineDescription2, listLineDescription3, listLineDescription4};
        CombiList combiList2 = new CombiList();
        combiList2.setLineDescriptions(listLineDescriptionArray2);
        combiList2.setRecordSetColumn(10);
        combiList2.setWidgetID(1);
        combiList2.setDeferredAutoExitModelID(10148);
        combiList2.setModelID(10016);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setCursorMode(2);
        combiMenu.setWrapAround(true);
        combiMenu.setSeparator(new Separator());
        combiMenu.setModelID(10149);
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiList);
        combiMenu.add(combiAction);
        combiMenu.add(combiList2);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190077);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiMenu, combiList, combiAction, combiList2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(2);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 10018, 10169}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiLabel, combiLabel});
        return combiScreen;
    }

    public static Screen kombiRadioFM(CombiScreenFactory combiScreenFactory) {
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197077);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        combiLabel.setReplacementIDs(new int[]{10018, 10169});
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167, 197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167});
        combiChoiceLabel3.setLogicalWidgetID(13);
        combiChoiceLabel3.setModelID(10013);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        ListLineDescription listLineDescription = new ListLineDescription();
        listLineDescription.evaluationDirection = 0;
        listLineDescription.cellTypes = new int[]{2};
        listLineDescription.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription.cellSpaces = new int[]{10};
        listLineDescription.setBitmapIndex(new int[]{7});
        listLineDescription.setLabelIndex(new int[]{0});
        listLineDescription.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription.setColumnMapping(new int[]{0});
        ListLineDescription[] listLineDescriptionArray = new ListLineDescription[]{listLineDescription};
        CombiList combiList = new CombiList();
        combiList.setLineDescriptions(listLineDescriptionArray);
        combiList.setLabelData(new int[]{197171, 197161, 197172, 197163, 197173, 197165, 197166, 197167, DISPLAY_OFF_TEXT});
        combiList.setWidgetID(0);
        combiList.setModelID(10012);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197170);
        combiAction.setModelID(10151);
        ListLineDescription listLineDescription2 = new ListLineDescription();
        listLineDescription2.evaluationDirection = 0;
        listLineDescription2.cellTypes = new int[]{1};
        listLineDescription2.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription2.cellSpaces = new int[]{10};
        listLineDescription2.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription2.setColumnMapping(new int[]{5});
        ListLineDescription listLineDescription3 = new ListLineDescription();
        listLineDescription3.evaluationDirection = 0;
        listLineDescription3.cellTypes = new int[]{1};
        listLineDescription3.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription3.cellSpaces = new int[]{10};
        listLineDescription3.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription3.setColumnMapping(new int[]{5});
        ListLineDescription listLineDescription4 = new ListLineDescription();
        listLineDescription4.evaluationDirection = 0;
        listLineDescription4.cellTypes = new int[]{1, 1};
        listLineDescription4.cellAttributes = new int[][]{{-1, 0, -1, 1, -1, 1, 0, 0}, {-1, 1, -1, 0, -1, 1, 0, 0}};
        listLineDescription4.cellSpaces = new int[]{10, 10};
        listLineDescription4.setAlignment(new int[][]{{1, 0, 0, -1}, {1, 0, 0, -1}});
        listLineDescription4.setColumnMapping(new int[]{6, 17});
        ListLineDescription listLineDescription5 = new ListLineDescription();
        listLineDescription5.evaluationDirection = 0;
        listLineDescription5.cellTypes = new int[]{1, 1};
        listLineDescription5.cellAttributes = new int[][]{{-1, 0, -1, 1, -1, 1, 0, 0}, {-1, 1, -1, 0, -1, 1, 0, 0}};
        listLineDescription5.cellSpaces = new int[]{10, 10};
        listLineDescription5.setAlignment(new int[][]{{1, 0, 0, -1}, {1, 0, 0, -1}});
        listLineDescription5.setColumnMapping(new int[]{6, 17});
        ListLineDescription listLineDescription6 = new ListLineDescription();
        listLineDescription6.evaluationDirection = 0;
        listLineDescription6.cellTypes = new int[]{1, 1};
        listLineDescription6.cellAttributes = new int[][]{{-1, 0, -1, 1, -1, 1, 0, 0}, {-1, 1, -1, 0, -1, 1, 0, 0}};
        listLineDescription6.cellSpaces = new int[]{10, 10};
        listLineDescription6.setAlignment(new int[][]{{1, 0, 0, -1}, {1, 0, 0, -1}});
        listLineDescription6.setColumnMapping(new int[]{6, 17});
        ListLineDescription listLineDescription7 = new ListLineDescription();
        listLineDescription7.evaluationDirection = 0;
        listLineDescription7.cellTypes = new int[]{1, 1};
        listLineDescription7.cellAttributes = new int[][]{{-1, 0, -1, 1, -1, 1, 0, 0}, {-1, 1, -1, 0, -1, 1, 0, 0}};
        listLineDescription7.cellSpaces = new int[]{10, 10};
        listLineDescription7.setAlignment(new int[][]{{1, 0, 0, -1}, {1, 0, 0, -1}});
        listLineDescription7.setColumnMapping(new int[]{6, 17});
        ListLineDescription listLineDescription8 = new ListLineDescription();
        listLineDescription8.evaluationDirection = 0;
        listLineDescription8.cellTypes = new int[]{1, 1};
        listLineDescription8.cellAttributes = new int[][]{{-1, 0, -1, 1, -1, 1, 0, 0}, {-1, 1, -1, 0, -1, 1, 0, 0}};
        listLineDescription8.cellSpaces = new int[]{10, 10};
        listLineDescription8.setAlignment(new int[][]{{1, 0, 0, -1}, {1, 0, 0, -1}});
        listLineDescription8.setColumnMapping(new int[]{6, 17});
        ListLineDescription[] listLineDescriptionArray2 = new ListLineDescription[]{listLineDescription2, listLineDescription3, listLineDescription4, listLineDescription5, listLineDescription6, listLineDescription7, listLineDescription8};
        CombiFolderList combiFolderList = new CombiFolderList();
        combiFolderList.setLineDescriptions(listLineDescriptionArray2);
        combiFolderList.setRecordSetColumn(7);
        combiFolderList.setWidgetID(1);
        combiFolderList.setDeferredAutoExitModelID(10148);
        combiFolderList.setModelID(10152);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.notifyFocused(true);
        combiMenu.setCursorMode(2);
        combiMenu.setWrapAround(true);
        combiMenu.setSeparator(new Separator());
        combiMenu.setModelID(10147);
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiList);
        combiMenu.add(combiAction);
        combiMenu.add(combiFolderList);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190078);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiMenu, combiList, combiAction, combiFolderList});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(2);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 10018, 10169}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiLabel, combiLabel});
        return combiScreen;
    }

    public static Screen kombiRadioSat(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197005);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        combiLabel.setReplacementIDs(new int[]{10018});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167, 197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167});
        combiChoiceLabel3.setLogicalWidgetID(13);
        combiChoiceLabel3.setModelID(10013);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        ListLineDescription listLineDescription = new ListLineDescription();
        listLineDescription.evaluationDirection = 0;
        listLineDescription.cellTypes = new int[]{2};
        listLineDescription.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription.cellSpaces = new int[]{10};
        listLineDescription.setBitmapIndex(new int[]{7});
        listLineDescription.setLabelIndex(new int[]{0});
        listLineDescription.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription.setColumnMapping(new int[]{0});
        ListLineDescription[] listLineDescriptionArray = new ListLineDescription[]{listLineDescription};
        CombiList combiList = new CombiList();
        combiList.setLineDescriptions(listLineDescriptionArray);
        combiList.setLabelData(new int[]{197171, 197161, 197172, 197163, 197173, 197165, 197166, 197167, DISPLAY_OFF_TEXT});
        combiList.setWidgetID(0);
        combiList.setModelID(10012);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197170);
        combiAction.setModelID(10151);
        ListLineDescription listLineDescription2 = new ListLineDescription();
        listLineDescription2.evaluationDirection = 0;
        listLineDescription2.cellTypes = new int[]{1};
        listLineDescription2.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription2.cellSpaces = new int[]{10};
        listLineDescription2.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription2.setColumnMapping(new int[]{1});
        ListLineDescription[] listLineDescriptionArray2 = new ListLineDescription[]{listLineDescription2};
        CombiList combiList2 = new CombiList();
        combiList2.setLineDescriptions(listLineDescriptionArray2);
        combiList2.setWidgetID(1);
        combiList2.setDeferredAutoExitModelID(10148);
        combiList2.setModelID(10017);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.notifyFocused(true);
        combiMenu.setCursorMode(2);
        combiMenu.setWrapAround(true);
        combiMenu.setSeparator(new Separator());
        combiMenu.setModelID(10147);
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiList);
        combiMenu.add(combiAction);
        combiMenu.add(combiList2);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190079);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiMenu, combiList, combiAction, combiList2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(2);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 10018}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiLabel});
        return combiScreen;
    }

    public static Screen kombiRadioDabMain(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        ListLineDescription listLineDescription = new ListLineDescription();
        listLineDescription.evaluationDirection = 0;
        listLineDescription.cellTypes = new int[]{2};
        listLineDescription.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription.cellSpaces = new int[]{10};
        listLineDescription.setBitmapIndex(new int[]{7});
        listLineDescription.setLabelIndex(new int[]{0});
        listLineDescription.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription.setColumnMapping(new int[]{0});
        ListLineDescription[] listLineDescriptionArray = new ListLineDescription[]{listLineDescription};
        CombiList combiList = new CombiList();
        combiList.setLineDescriptions(listLineDescriptionArray);
        combiList.setLabelData(new int[]{197171, 197161, 197172, 197163, 197173, 197165, 197166, 197167, DISPLAY_OFF_TEXT});
        combiList.setWidgetID(0);
        combiList.setModelID(10012);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197170);
        combiAction.setModelID(10151);
        ListLineDescription listLineDescription2 = new ListLineDescription();
        listLineDescription2.evaluationDirection = 0;
        listLineDescription2.cellTypes = new int[]{11, 1};
        listLineDescription2.cellAttributes = new int[][]{{-1, 0, -1, 1, -1, 1, 0, 0}, {-1, 1, -1, 0, -1, 1, 0, 0}};
        listLineDescription2.cellSpaces = new int[]{10, 10};
        listLineDescription2.setAlignment(new int[][]{{1, -1, -1, -1}, {1, 0, 0, -1}});
        listLineDescription2.setColumnMapping(new int[]{11, 12});
        ListLineDescription listLineDescription3 = new ListLineDescription();
        listLineDescription3.evaluationDirection = 0;
        listLineDescription3.cellTypes = new int[]{11, 1};
        listLineDescription3.cellAttributes = new int[][]{{-1, 0, -1, 1, -1, 1, 0, 0}, {-1, 1, -1, 0, -1, 1, 0, 0}};
        listLineDescription3.cellSpaces = new int[]{10, 10};
        listLineDescription3.setAlignment(new int[][]{{1, -1, -1, -1}, {1, 0, 0, -1}});
        listLineDescription3.setColumnMapping(new int[]{11, 12});
        ListLineDescription listLineDescription4 = new ListLineDescription();
        listLineDescription4.evaluationDirection = 0;
        listLineDescription4.cellTypes = new int[]{11, 1};
        listLineDescription4.cellAttributes = new int[][]{{-1, 0, -1, 1, -1, 1, 0, 0}, {-1, 1, -1, 0, -1, 1, 0, 0}};
        listLineDescription4.cellSpaces = new int[]{10, 10};
        listLineDescription4.setAlignment(new int[][]{{1, -1, -1, -1}, {1, 0, 0, -1}});
        listLineDescription4.setColumnMapping(new int[]{10, 12});
        ListLineDescription listLineDescription5 = new ListLineDescription();
        listLineDescription5.evaluationDirection = 0;
        listLineDescription5.cellTypes = new int[]{1};
        listLineDescription5.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription5.cellSpaces = new int[]{10};
        listLineDescription5.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription5.setColumnMapping(new int[]{12});
        ListLineDescription listLineDescription6 = new ListLineDescription();
        listLineDescription6.evaluationDirection = 0;
        listLineDescription6.cellTypes = new int[]{1};
        listLineDescription6.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription6.cellSpaces = new int[]{10};
        listLineDescription6.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription6.setColumnMapping(new int[]{12});
        ListLineDescription listLineDescription7 = new ListLineDescription();
        listLineDescription7.evaluationDirection = 0;
        listLineDescription7.cellTypes = new int[]{1};
        listLineDescription7.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription7.cellSpaces = new int[]{10};
        listLineDescription7.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription7.setColumnMapping(new int[]{12});
        ListLineDescription listLineDescription8 = new ListLineDescription();
        listLineDescription8.evaluationDirection = 0;
        listLineDescription8.cellTypes = new int[]{1};
        listLineDescription8.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription8.cellSpaces = new int[]{10};
        listLineDescription8.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription8.setColumnMapping(new int[]{12});
        ListLineDescription listLineDescription9 = new ListLineDescription();
        listLineDescription9.evaluationDirection = 0;
        listLineDescription9.cellTypes = new int[]{1};
        listLineDescription9.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription9.cellSpaces = new int[]{10};
        listLineDescription9.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription9.setColumnMapping(new int[]{12});
        ListLineDescription listLineDescription10 = new ListLineDescription();
        listLineDescription10.evaluationDirection = 0;
        listLineDescription10.cellTypes = new int[]{1};
        listLineDescription10.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription10.cellSpaces = new int[]{10};
        listLineDescription10.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription10.setColumnMapping(new int[]{12});
        ListLineDescription[] listLineDescriptionArray2 = new ListLineDescription[]{listLineDescription2, listLineDescription3, listLineDescription4, listLineDescription5, listLineDescription6, listLineDescription7, listLineDescription8, listLineDescription9, listLineDescription10};
        CombiFolderList combiFolderList = new CombiFolderList();
        combiFolderList.setLineDescriptions(listLineDescriptionArray2);
        combiFolderList.setRecordSetColumn(5);
        combiFolderList.setWidgetID(1);
        combiFolderList.setDeferredAutoExitModelID(10148);
        combiFolderList.setModelID(10015);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.notifyFocused(true);
        combiMenu.setCursorMode(2);
        combiMenu.setWrapAround(true);
        combiMenu.setSeparator(new Separator());
        combiMenu.setModelID(10147);
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiList);
        combiMenu.add(combiAction);
        combiMenu.add(combiFolderList);
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167, 197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167});
        combiChoiceLabel3.setLogicalWidgetID(13);
        combiChoiceLabel3.setModelID(10013);
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197005);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        combiLabel.setReplacementIDs(new int[]{10018});
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiMenu);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiLabel);
        CombiScreen combiScreen = new CombiScreen(190080);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiMenu, combiList, combiAction, combiFolderList, combiChoiceLabel3});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(2);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 10018}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiLabel});
        return combiScreen;
    }

    public static Screen kombiRadioMW(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197077);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        combiLabel.setReplacementIDs(new int[]{10018, 10169});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167, 197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167});
        combiChoiceLabel3.setLogicalWidgetID(13);
        combiChoiceLabel3.setModelID(10013);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        ListLineDescription listLineDescription = new ListLineDescription();
        listLineDescription.evaluationDirection = 0;
        listLineDescription.cellTypes = new int[]{2};
        listLineDescription.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription.cellSpaces = new int[]{10};
        listLineDescription.setBitmapIndex(new int[]{7});
        listLineDescription.setLabelIndex(new int[]{0});
        listLineDescription.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription.setColumnMapping(new int[]{0});
        ListLineDescription[] listLineDescriptionArray = new ListLineDescription[]{listLineDescription};
        CombiList combiList = new CombiList();
        combiList.setLineDescriptions(listLineDescriptionArray);
        combiList.setLabelData(new int[]{197171, 197161, 197172, 197163, 197173, 197165, 197166, 197167, DISPLAY_OFF_TEXT});
        combiList.setWidgetID(0);
        combiList.setModelID(10012);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197170);
        combiAction.setModelID(10151);
        CombiAction combiAction2 = new CombiAction();
        combiAction2.setTextID(197174);
        combiAction2.setModelID(10005);
        ListLineDescription listLineDescription2 = new ListLineDescription();
        listLineDescription2.evaluationDirection = 0;
        listLineDescription2.cellTypes = new int[]{1};
        listLineDescription2.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription2.cellSpaces = new int[]{10};
        listLineDescription2.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription2.setColumnMapping(new int[]{0});
        ListLineDescription listLineDescription3 = new ListLineDescription();
        listLineDescription3.evaluationDirection = 0;
        listLineDescription3.cellTypes = new int[]{1};
        listLineDescription3.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription3.cellSpaces = new int[]{10};
        listLineDescription3.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription3.setColumnMapping(new int[]{0});
        ListLineDescription listLineDescription4 = new ListLineDescription();
        listLineDescription4.evaluationDirection = 0;
        listLineDescription4.cellTypes = new int[]{1, 1};
        listLineDescription4.cellAttributes = new int[][]{{-1, 0, -1, 1, -1, 1, 0, 0}, {-1, 1, -1, 0, -1, 1, 0, 0}};
        listLineDescription4.cellSpaces = new int[]{10, 10};
        listLineDescription4.setAlignment(new int[][]{{1, 0, 0, -1}, {1, 0, 0, -1}});
        listLineDescription4.setColumnMapping(new int[]{0, 9});
        ListLineDescription[] listLineDescriptionArray2 = new ListLineDescription[]{listLineDescription2, listLineDescription3, listLineDescription4};
        CombiList combiList2 = new CombiList();
        combiList2.setLineDescriptions(listLineDescriptionArray2);
        combiList2.setRecordSetColumn(5);
        combiList2.setWidgetID(1);
        combiList2.setDeferredAutoExitModelID(10148);
        combiList2.setModelID(10066);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setCursorMode(2);
        combiMenu.setWrapAround(true);
        combiMenu.setSeparator(new Separator());
        combiMenu.setModelID(10147);
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiList);
        combiMenu.add(combiAction);
        combiMenu.add(combiAction2);
        combiMenu.add(combiList2);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190082);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiMenu, combiList, combiAction, combiAction2, combiList2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(2);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 10018, 10169}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiLabel, combiLabel});
        return combiScreen;
    }

    public static Screen kombiRadioLW(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197077);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        combiLabel.setReplacementIDs(new int[]{10018, 10169});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167, 197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167});
        combiChoiceLabel3.setLogicalWidgetID(13);
        combiChoiceLabel3.setModelID(10013);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        ListLineDescription listLineDescription = new ListLineDescription();
        listLineDescription.evaluationDirection = 0;
        listLineDescription.cellTypes = new int[]{2};
        listLineDescription.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription.cellSpaces = new int[]{10};
        listLineDescription.setBitmapIndex(new int[]{7});
        listLineDescription.setLabelIndex(new int[]{0});
        listLineDescription.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription.setColumnMapping(new int[]{0});
        ListLineDescription[] listLineDescriptionArray = new ListLineDescription[]{listLineDescription};
        CombiList combiList = new CombiList();
        combiList.setLineDescriptions(listLineDescriptionArray);
        combiList.setLabelData(new int[]{197171, 197161, 197172, 197163, 197173, 197165, 197166, 197167, DISPLAY_OFF_TEXT});
        combiList.setWidgetID(0);
        combiList.setModelID(10012);
        CombiAction combiAction = new CombiAction();
        combiAction.setTextID(197170);
        combiAction.setModelID(10151);
        CombiAction combiAction2 = new CombiAction();
        combiAction2.setTextID(197174);
        combiAction2.setModelID(10005);
        ListLineDescription listLineDescription2 = new ListLineDescription();
        listLineDescription2.evaluationDirection = 0;
        listLineDescription2.cellTypes = new int[]{1};
        listLineDescription2.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription2.cellSpaces = new int[]{10};
        listLineDescription2.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription2.setColumnMapping(new int[]{0});
        ListLineDescription[] listLineDescriptionArray2 = new ListLineDescription[]{listLineDescription2};
        CombiList combiList2 = new CombiList();
        combiList2.setLineDescriptions(listLineDescriptionArray2);
        combiList2.setWidgetID(1);
        combiList2.setDeferredAutoExitModelID(10148);
        combiList2.setModelID(10063);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setCursorMode(2);
        combiMenu.setWrapAround(true);
        combiMenu.setSeparator(new Separator());
        combiMenu.setModelID(10147);
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiList);
        combiMenu.add(combiAction);
        combiMenu.add(combiAction2);
        combiMenu.add(combiList2);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190083);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiMenu, combiList, combiAction, combiAction2, combiList2});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(2);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 10018, 10169}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiLabel, combiLabel});
        return combiScreen;
    }

    public static Screen kombiRadioBCWaitScreen(CombiScreenFactory combiScreenFactory) {
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197175);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197001);
        combiLabel2.setLogicalWidgetID(13);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel2);
        CombiProgressBar combiProgressBar = new CombiProgressBar();
        combiProgressBar.setModelID(20363);
        combiController.add(combiProgressBar);
        CombiScreen combiScreen = new CombiScreen(190085);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiProgressBar});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(3);
        combiScreen.setStyle(0);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiRadioWaitScreen(CombiScreenFactory combiScreenFactory) {
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197175);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel2 = new CombiLabel();
        combiLabel2.setTextId(197001);
        combiLabel2.setLogicalWidgetID(13);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197176);
        combiMultiline.setFixedNumberOfRows(4);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setSeparator(new Separator());
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiMultiline);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel2);
        combiController.add(combiMenu);
        CombiProgressBar combiProgressBar = new CombiProgressBar();
        combiProgressBar.setModelID(20363);
        combiController.add(combiProgressBar);
        CombiScreen combiScreen = new CombiScreen(190086);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiProgressBar});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(2);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2});
        return combiScreen;
    }

    public static Screen kombiRadioSatErrorChannelListUpdate(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197005);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        combiLabel.setReplacementIDs(new int[]{10018});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167, 197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167});
        combiChoiceLabel3.setLogicalWidgetID(13);
        combiChoiceLabel3.setModelID(10013);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        ListLineDescription listLineDescription = new ListLineDescription();
        listLineDescription.evaluationDirection = 0;
        listLineDescription.cellTypes = new int[]{2};
        listLineDescription.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription.cellSpaces = new int[]{10};
        listLineDescription.setBitmapIndex(new int[]{7});
        listLineDescription.setLabelIndex(new int[]{0});
        listLineDescription.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription.setColumnMapping(new int[]{0});
        ListLineDescription[] listLineDescriptionArray = new ListLineDescription[]{listLineDescription};
        CombiList combiList = new CombiList();
        combiList.setLineDescriptions(listLineDescriptionArray);
        combiList.setLabelData(new int[]{197171, 197161, 197172, 197163, 197173, 197165, 197166, 197167, DISPLAY_OFF_TEXT});
        combiList.setModelID(10012);
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197170);
        combiMultiline.setFixedNumberOfRows(1);
        CombiMultiline combiMultiline2 = new CombiMultiline();
        combiMultiline2.setTextId(197177);
        combiMultiline2.setWidgetID(0);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setCursorMode(2);
        combiMenu.setSeparator(new Separator());
        combiMenu.setModelID(315);
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiList);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiMultiline2);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190087);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiMenu, combiList});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(2);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 10018}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiLabel});
        return combiScreen;
    }

    public static Screen kombiRadioSatErrorNotSubscribed(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197005);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        combiLabel.setReplacementIDs(new int[]{10018});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167, 197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167});
        combiChoiceLabel3.setLogicalWidgetID(13);
        combiChoiceLabel3.setModelID(10013);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        ListLineDescription listLineDescription = new ListLineDescription();
        listLineDescription.evaluationDirection = 0;
        listLineDescription.cellTypes = new int[]{2};
        listLineDescription.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription.cellSpaces = new int[]{10};
        listLineDescription.setBitmapIndex(new int[]{7});
        listLineDescription.setLabelIndex(new int[]{0});
        listLineDescription.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription.setColumnMapping(new int[]{0});
        ListLineDescription[] listLineDescriptionArray = new ListLineDescription[]{listLineDescription};
        CombiList combiList = new CombiList();
        combiList.setLineDescriptions(listLineDescriptionArray);
        combiList.setLabelData(new int[]{197171, 197161, 197172, 197163, 197173, 197165, 197166, 197167, DISPLAY_OFF_TEXT});
        combiList.setModelID(10012);
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197170);
        combiMultiline.setFixedNumberOfRows(1);
        CombiMultiline combiMultiline2 = new CombiMultiline();
        combiMultiline2.setTextId(197178);
        combiMultiline2.setWidgetID(0);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setCursorMode(2);
        combiMenu.setSeparator(new Separator());
        combiMenu.setModelID(315);
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiList);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiMultiline2);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190088);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiMenu, combiList});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(2);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 10018}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiLabel});
        return combiScreen;
    }

    public static Screen kombiRadioSatErrorAntenna(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197005);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        combiLabel.setReplacementIDs(new int[]{10018});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167, 197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167});
        combiChoiceLabel3.setLogicalWidgetID(13);
        combiChoiceLabel3.setModelID(10013);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        ListLineDescription listLineDescription = new ListLineDescription();
        listLineDescription.evaluationDirection = 0;
        listLineDescription.cellTypes = new int[]{2};
        listLineDescription.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription.cellSpaces = new int[]{10};
        listLineDescription.setBitmapIndex(new int[]{7});
        listLineDescription.setLabelIndex(new int[]{0});
        listLineDescription.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription.setColumnMapping(new int[]{0});
        ListLineDescription[] listLineDescriptionArray = new ListLineDescription[]{listLineDescription};
        CombiList combiList = new CombiList();
        combiList.setLineDescriptions(listLineDescriptionArray);
        combiList.setLabelData(new int[]{197171, 197161, 197172, 197163, 197173, 197165, 197166, 197167, DISPLAY_OFF_TEXT});
        combiList.setModelID(10012);
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197170);
        combiMultiline.setFixedNumberOfRows(1);
        CombiMultiline combiMultiline2 = new CombiMultiline();
        combiMultiline2.setTextId(197179);
        combiMultiline2.setWidgetID(0);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setCursorMode(2);
        combiMenu.setSeparator(new Separator());
        combiMenu.setModelID(315);
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiList);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiMultiline2);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190089);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiMenu, combiList});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(2);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 10018}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiLabel});
        return combiScreen;
    }

    public static Screen kombiRadioSatErrorGeneral(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197005);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        combiLabel.setReplacementIDs(new int[]{10018});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167, 197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167});
        combiChoiceLabel3.setLogicalWidgetID(13);
        combiChoiceLabel3.setModelID(10013);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        ListLineDescription listLineDescription = new ListLineDescription();
        listLineDescription.evaluationDirection = 0;
        listLineDescription.cellTypes = new int[]{2};
        listLineDescription.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription.cellSpaces = new int[]{10};
        listLineDescription.setBitmapIndex(new int[]{7});
        listLineDescription.setLabelIndex(new int[]{0});
        listLineDescription.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription.setColumnMapping(new int[]{0});
        ListLineDescription[] listLineDescriptionArray = new ListLineDescription[]{listLineDescription};
        CombiList combiList = new CombiList();
        combiList.setLineDescriptions(listLineDescriptionArray);
        combiList.setLabelData(new int[]{197171, 197161, 197172, 197163, 197173, 197165, 197166, 197167, DISPLAY_OFF_TEXT});
        combiList.setModelID(10012);
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197170);
        combiMultiline.setFixedNumberOfRows(1);
        CombiMultiline combiMultiline2 = new CombiMultiline();
        combiMultiline2.setTextId(197180);
        combiMultiline2.setWidgetID(0);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setCursorMode(2);
        combiMenu.setSeparator(new Separator());
        combiMenu.setModelID(315);
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiList);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiMultiline2);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190090);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiMenu, combiList});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(2);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 10018}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiLabel});
        return combiScreen;
    }

    public static Screen kombiRadioSatErrorSubscriptionUpdate(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197005);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        combiLabel.setReplacementIDs(new int[]{10018});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167, 197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167});
        combiChoiceLabel3.setLogicalWidgetID(13);
        combiChoiceLabel3.setModelID(10013);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        ListLineDescription listLineDescription = new ListLineDescription();
        listLineDescription.evaluationDirection = 0;
        listLineDescription.cellTypes = new int[]{2};
        listLineDescription.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription.cellSpaces = new int[]{10};
        listLineDescription.setBitmapIndex(new int[]{7});
        listLineDescription.setLabelIndex(new int[]{0});
        listLineDescription.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription.setColumnMapping(new int[]{0});
        ListLineDescription[] listLineDescriptionArray = new ListLineDescription[]{listLineDescription};
        CombiList combiList = new CombiList();
        combiList.setLineDescriptions(listLineDescriptionArray);
        combiList.setLabelData(new int[]{197171, 197161, 197172, 197163, 197173, 197165, 197166, 197167, DISPLAY_OFF_TEXT});
        combiList.setModelID(10012);
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197170);
        combiMultiline.setFixedNumberOfRows(1);
        CombiMultiline combiMultiline2 = new CombiMultiline();
        combiMultiline2.setTextId(197181);
        combiMultiline2.setWidgetID(0);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setCursorMode(2);
        combiMenu.setSeparator(new Separator());
        combiMenu.setModelID(315);
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiList);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiMultiline2);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190091);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiMenu, combiList});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(2);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 10018}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiLabel});
        return combiScreen;
    }

    public static Screen kombiRadioSatErrorSubscriptionUpdated(CombiScreenFactory combiScreenFactory) {
        CombiChoiceLabel combiChoiceLabel = new CombiChoiceLabel();
        combiChoiceLabel.setContent(new int[]{197001, 197002, 197003});
        combiChoiceLabel.setType(2);
        combiChoiceLabel.setLogicalWidgetID(9);
        combiChoiceLabel.setModelID(22);
        CombiChoiceLabel combiChoiceLabel2 = new CombiChoiceLabel();
        combiChoiceLabel2.setContent(new int[]{197001, 197004, 197005, 197006, 197007, 197008, 197005, 197005});
        combiChoiceLabel2.setType(3);
        combiChoiceLabel2.setLogicalWidgetID(9);
        combiChoiceLabel2.setModelID(48);
        combiChoiceLabel2.setReplacementIDs(new int[]{19, 297});
        CombiLabel combiLabel = new CombiLabel();
        combiLabel.setTextId(197005);
        combiLabel.setType(1);
        combiLabel.setLogicalWidgetID(9);
        combiLabel.setReplacementIDs(new int[]{10018});
        CombiChoiceLabel combiChoiceLabel3 = new CombiChoiceLabel();
        combiChoiceLabel3.setContent(new int[]{197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167, 197160, 197161, 197162, 197163, 197164, 197165, 197166, 197167});
        combiChoiceLabel3.setLogicalWidgetID(13);
        combiChoiceLabel3.setModelID(10013);
        CombiCursorBar combiCursorBar = new CombiCursorBar();
        ListLineDescription listLineDescription = new ListLineDescription();
        listLineDescription.evaluationDirection = 0;
        listLineDescription.cellTypes = new int[]{2};
        listLineDescription.cellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
        listLineDescription.cellSpaces = new int[]{10};
        listLineDescription.setBitmapIndex(new int[]{7});
        listLineDescription.setLabelIndex(new int[]{0});
        listLineDescription.setAlignment(new int[][]{{1, 0, 0, -1}});
        listLineDescription.setColumnMapping(new int[]{0});
        ListLineDescription[] listLineDescriptionArray = new ListLineDescription[]{listLineDescription};
        CombiList combiList = new CombiList();
        combiList.setLineDescriptions(listLineDescriptionArray);
        combiList.setLabelData(new int[]{197171, 197161, 197172, 197163, 197173, 197165, 197166, 197167, DISPLAY_OFF_TEXT});
        combiList.setModelID(10012);
        CombiMultiline combiMultiline = new CombiMultiline();
        combiMultiline.setTextId(197170);
        combiMultiline.setFixedNumberOfRows(1);
        CombiMultiline combiMultiline2 = new CombiMultiline();
        combiMultiline2.setTextId(197182);
        combiMultiline2.setWidgetID(0);
        CombiMenu combiMenu = new CombiMenu();
        combiMenu.setCursorMode(2);
        combiMenu.setSeparator(new Separator());
        combiMenu.setModelID(315);
        combiMenu.add(combiCursorBar);
        combiMenu.add(combiList);
        combiMenu.add(combiMultiline);
        combiMenu.add(combiMultiline2);
        CombiController combiController = new CombiController();
        combiController.setTitles(new CombiTitle[]{combiLabel}, combiChoiceLabel, combiChoiceLabel2);
        combiController.add(combiChoiceLabel);
        combiController.add(combiChoiceLabel2);
        combiController.add(combiLabel);
        combiController.add(combiChoiceLabel3);
        combiController.add(combiMenu);
        CombiScreen combiScreen = new CombiScreen(190100);
        combiScreen.setViews(new HMIView[]{combiChoiceLabel, combiChoiceLabel2, combiChoiceLabel3, combiMenu, combiList});
        combiScreen.add(combiController);
        combiScreen.setLogicalWidgetID(2);
        combiScreen.setStyle(2);
        combiScreen.setScreenFactory(combiScreenFactory);
        combiScreen.setReplacementWidgets(new int[]{19, 297, 10018}, new AbstractWidget[]{combiChoiceLabel2, combiChoiceLabel2, combiLabel});
        return combiScreen;
    }

    protected Screen createScreen(int n) {
        switch (n) {
            case 190089: {
                return CombiScreenFactory.kombiRadioSatErrorAntenna(this);
            }
            case 190088: {
                return CombiScreenFactory.kombiRadioSatErrorNotSubscribed(this);
            }
            case 190091: {
                return CombiScreenFactory.kombiRadioSatErrorSubscriptionUpdate(this);
            }
            case 190090: {
                return CombiScreenFactory.kombiRadioSatErrorGeneral(this);
            }
            case 190080: {
                return CombiScreenFactory.kombiRadioDabMain(this);
            }
            case 190083: {
                return CombiScreenFactory.kombiRadioLW(this);
            }
            case 190082: {
                return CombiScreenFactory.kombiRadioMW(this);
            }
            case 190085: {
                return CombiScreenFactory.kombiRadioBCWaitScreen(this);
            }
            case 190087: {
                return CombiScreenFactory.kombiRadioSatErrorChannelListUpdate(this);
            }
            case 190086: {
                return CombiScreenFactory.kombiRadioWaitScreen(this);
            }
            case 190096: {
                return CombiScreenFactory.kombiMediaAux(this);
            }
            case 190097: {
                return new AndroidAutoClusterScreen(this);
            }
            case 190098: {
                return CombiScreenFactory.kombiMediaFastScroll(this);
            }
            case 190099: {
                return CombiScreenFactory.kombiMediaAuxUnavailable(this);
            }
            case 190100: {
                return CombiScreenFactory.kombiRadioSatErrorSubscriptionUpdated(this);
            }
            case 190101: {
                return CombiScreenFactory.kombiTelConnectedHoldCC(this);
            }
            case 190102: {
                return CombiScreenFactory.kombiMediaDVDV(this);
            }
            case 190003: {
                return CombiScreenFactory.kombiAudioTPRecording(this);
            }
            case 190002: {
                return CombiScreenFactory.kombiBCAudioTP(this);
            }
            case 190001: {
                return CombiScreenFactory.kombiAudioTP(this);
            }
            case 190007: {
                return CombiScreenFactory.kombiMediaCD(this);
            }
            case 190006: {
                return CombiScreenFactory.kombiMediaData(this);
            }
            case 190005: {
                return CombiScreenFactory.kombiMediaMain(this);
            }
            case 190004: {
                return CombiScreenFactory.kombiAudioTPNoMessages(this);
            }
            case 190010: {
                return CombiScreenFactory.kombiMedia(this);
            }
            case 190015: {
                return CombiScreenFactory.kombiMediaBCWaitScreen(this);
            }
            case 190014: {
                return CombiScreenFactory.kombiMediaWaitScreen(this);
            }
            case 190013: {
                return CombiScreenFactory.kombiMediaAV(this);
            }
            case 190012: {
                return CombiScreenFactory.kombiMediaTV(this);
            }
            case 190020: {
                return CombiScreenFactory.kombiNavMedia(this);
            }
            case 190021: {
                return CombiScreenFactory.kombiNavTP(this);
            }
            case 190022: {
                return CombiScreenFactory.kombiNavTel(this);
            }
            case 190023: {
                return CombiScreenFactory.kombiTelOff(this);
            }
            case 190016: {
                return CombiScreenFactory.kombiMediaUnavailable(this);
            }
            case 190017: {
                return CombiScreenFactory.kombiMediaDataEmpty(this);
            }
            case 190019: {
                return CombiScreenFactory.kombiNav(this);
            }
            case 190028: {
                return CombiScreenFactory.kombiTelNotFunctional(this);
            }
            case 190030: {
                return CombiScreenFactory.kombiTelSimNotReady(this);
            }
            case 190031: {
                return CombiScreenFactory.kombiTelSimNotFunc(this);
            }
            case 190024: {
                return CombiScreenFactory.kombiTelInitWait(this);
            }
            case 190025: {
                return CombiScreenFactory.kombiTelSupplementary(this);
            }
            case 190026: {
                return CombiScreenFactory.kombiTelNotConnected(this);
            }
            case 190027: {
                return CombiScreenFactory.kombiTelSimNotAttached(this);
            }
            case 190037: {
                return CombiScreenFactory.kombiTelSosNoConnection(this);
            }
            case 190036: {
                return CombiScreenFactory.kombiTelSeccoBlocked(this);
            }
            case 190039: {
                return CombiScreenFactory.kombiTelSosConnected1(this);
            }
            case 190038: {
                return CombiScreenFactory.kombiTelSosConnecting(this);
            }
            case 190033: {
                return CombiScreenFactory.kombiTelPukEdit(this);
            }
            case 190032: {
                return CombiScreenFactory.kombiTelPinEdit(this);
            }
            case 190035: {
                return CombiScreenFactory.kombiTelSeccoRequired(this);
            }
            case 190034: {
                return CombiScreenFactory.kombiTelPukBlocked(this);
            }
            case 190045: {
                return CombiScreenFactory.kombiTelMemEmptyAdr(this);
            }
            case 190044: {
                return CombiScreenFactory.kombiTelMemAmbAdr(this);
            }
            case 190047: {
                return CombiScreenFactory.kombiTelConnectedSingle(this);
            }
            case 190046: {
                return CombiScreenFactory.kombiTelBuildConnection(this);
            }
            case 190041: {
                return CombiScreenFactory.kombiTelMemAdrSel(this);
            }
            case 190040: {
                return CombiScreenFactory.kombiTelSosConnected2(this);
            }
            case 190043: {
                return CombiScreenFactory.kombiTelMemAdr(this);
            }
            case 190042: {
                return CombiScreenFactory.kombiTelMemMsg(this);
            }
            case 190054: {
                return CombiScreenFactory.kombiTelIncomingCall11(this);
            }
            case 190055: {
                return CombiScreenFactory.kombiTelIncomingCall21(this);
            }
            case 190052: {
                return CombiScreenFactory.kombiTelErrorMsg(this);
            }
            case 190053: {
                return CombiScreenFactory.kombiTelAutomaticRedial(this);
            }
            case 190050: {
                return CombiScreenFactory.kombiTelConnectedMp2(this);
            }
            case 190051: {
                return CombiScreenFactory.kombiTelError(this);
            }
            case 190049: {
                return CombiScreenFactory.kombiTelConnectedHold(this);
            }
            case 190062: {
                return CombiScreenFactory.kombiTel(this);
            }
            case 190063: {
                return CombiScreenFactory.kombiTelMemMsgDialed(this);
            }
            case 190060: {
                return CombiScreenFactory.kombiTelMemMissed(this);
            }
            case 190061: {
                return CombiScreenFactory.kombiTelMemReceived(this);
            }
            case 190059: {
                return CombiScreenFactory.kombiTelMemDialed(this);
            }
            case 190056: {
                return CombiScreenFactory.kombiTelIncomingCall3(this);
            }
            case 190057: {
                return CombiScreenFactory.kombiTelIncomingCall4(this);
            }
            case 190071: {
                return CombiScreenFactory.kombiTelNadNotFunc(this);
            }
            case 190070: {
                return CombiScreenFactory.kombiTelNoMeInCaradle(this);
            }
            case 190069: {
                return CombiScreenFactory.kombiTelNoSwitchOn(this);
            }
            case 190068: {
                return CombiScreenFactory.kombiTelTempOff(this);
            }
            case 190067: {
                return CombiScreenFactory.kombiTelReconnect(this);
            }
            case 190066: {
                return CombiScreenFactory.kombiTelWaitScreen(this);
            }
            case 190065: {
                return CombiScreenFactory.kombiTelMemMsgReceived(this);
            }
            case 190064: {
                return CombiScreenFactory.kombiTelMemMsgMissed(this);
            }
            case 190079: {
                return CombiScreenFactory.kombiRadioSat(this);
            }
            case 190078: {
                return CombiScreenFactory.kombiRadioFM(this);
            }
            case 190077: {
                return CombiScreenFactory.kombiRadioSpeicher(this);
            }
            case 190076: {
                return CombiScreenFactory.kombiRadioUpdate(this);
            }
            case 190075: {
                return CombiScreenFactory.kombiRadio(this);
            }
            case 190074: {
                return CombiScreenFactory.kombiTelIncomingCall22(this);
            }
            case 190073: {
                return CombiScreenFactory.kombiTelIncomingCall12(this);
            }
        }
        return this.createDefaultScreen(n);
    }

    private static boolean evaluateKombiTelConnectedMp2ScreenMakelnButtonHideCondition() {
        try {
            return (((ChoiceModel)CombiScreenFactory.getModel(30305)).getValue() == 0 || ((ChoiceModel)CombiScreenFactory.getModel(30308)).getValue() == 0) && ((ChoiceModel)CombiScreenFactory.getModel(30338)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateKombiTelConnectedMp2ScreenConferenceButtonHideConfCondition() {
        try {
            return ((ChoiceModel)CombiScreenFactory.getModel(30306)).getValue() == 0 && ((ChoiceModel)CombiScreenFactory.getModel(30338)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateKombiTelConnectedSingleScreenHoldButtonDisabletFeatCondition() {
        try {
            return (((ChoiceModel)CombiScreenFactory.getModel(30308)).getValue() == 0 || ((ChoiceModel)CombiScreenFactory.getModel(30305)).getValue() == 0) && ((ChoiceModel)CombiScreenFactory.getModel(30338)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateKombiTelErrorMsgScreenUnknownUnknownNumberCondition() {
        try {
            return ((LabelModel)CombiScreenFactory.getModel(30151)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateKombiTelErrorMsgScreenDisconnectingNameLabelCondition() {
        try {
            return ((LabelModel)CombiScreenFactory.getModel(30151)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    public void executeCondition(int n, int n2, HMIView[] hMIViewArray) {
        switch (n2) {
            case 190050: {
                this.executeConditionkombiTelConnectedMp2Screen(n, hMIViewArray);
                break;
            }
            case 190047: {
                this.executeConditionkombiTelConnectedSingleScreen(n, hMIViewArray);
                break;
            }
            case 190052: {
                this.executeConditionkombiTelErrorMsgScreen(n, hMIViewArray);
                break;
            }
            default:
        }
    }

    public void executeConditionkombiTelConnectedMp2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 30305: {
                if (CombiScreenFactory.evaluateKombiTelConnectedMp2ScreenMakelnButtonHideCondition()) {
                    ((CombiAction)hMIViewArray[0]).setVisible(false);
                    break;
                }
                ((CombiAction)hMIViewArray[0]).setVisible(true);
                break;
            }
            case 30306: {
                if (CombiScreenFactory.evaluateKombiTelConnectedMp2ScreenConferenceButtonHideConfCondition()) {
                    ((CombiAction)hMIViewArray[0]).setVisible(false);
                    break;
                }
                ((CombiAction)hMIViewArray[0]).setVisible(true);
                break;
            }
            case 30308: {
                if (CombiScreenFactory.evaluateKombiTelConnectedMp2ScreenMakelnButtonHideCondition()) {
                    ((CombiAction)hMIViewArray[0]).setVisible(false);
                    break;
                }
                ((CombiAction)hMIViewArray[0]).setVisible(true);
                break;
            }
            case 30338: {
                if (CombiScreenFactory.evaluateKombiTelConnectedMp2ScreenConferenceButtonHideConfCondition()) {
                    ((CombiAction)hMIViewArray[0]).setVisible(false);
                } else {
                    ((CombiAction)hMIViewArray[0]).setVisible(true);
                }
                if (CombiScreenFactory.evaluateKombiTelConnectedMp2ScreenMakelnButtonHideCondition()) {
                    ((CombiAction)hMIViewArray[1]).setVisible(false);
                    break;
                }
                ((CombiAction)hMIViewArray[1]).setVisible(true);
                break;
            }
            default:
        }
    }

    public void executeConditionkombiTelConnectedSingleScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 30305: {
                if (CombiScreenFactory.evaluateKombiTelConnectedSingleScreenHoldButtonDisabletFeatCondition()) {
                    ((CombiAction)hMIViewArray[0]).setVisible(false);
                    break;
                }
                ((CombiAction)hMIViewArray[0]).setVisible(true);
                break;
            }
            case 30308: {
                if (CombiScreenFactory.evaluateKombiTelConnectedSingleScreenHoldButtonDisabletFeatCondition()) {
                    ((CombiAction)hMIViewArray[0]).setVisible(false);
                    break;
                }
                ((CombiAction)hMIViewArray[0]).setVisible(true);
                break;
            }
            case 30338: {
                if (CombiScreenFactory.evaluateKombiTelConnectedSingleScreenHoldButtonDisabletFeatCondition()) {
                    ((CombiAction)hMIViewArray[0]).setVisible(false);
                    break;
                }
                ((CombiAction)hMIViewArray[0]).setVisible(true);
                break;
            }
            default:
        }
    }

    public void executeConditionkombiTelErrorMsgScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 30151: {
                if (CombiScreenFactory.evaluateKombiTelErrorMsgScreenUnknownUnknownNumberCondition()) {
                    ((CombiLabel)hMIViewArray[0]).setVisible(true);
                } else {
                    ((CombiLabel)hMIViewArray[0]).setVisible(false);
                }
                if (CombiScreenFactory.evaluateKombiTelErrorMsgScreenDisconnectingNameLabelCondition()) {
                    ((CombiLabel)hMIViewArray[1]).setVisible(false);
                    break;
                }
                ((CombiLabel)hMIViewArray[1]).setVisible(true);
                break;
            }
            default:
        }
    }
}

