package de.audi.tghu.settings.hmi.evolution;

import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.hmi.view.HMIView;
import de.audi.atip.hmi.view.Screen;
import de.audi.tghu.fwhmi.PhoneLink;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ComboBoxWidget;
import de.audi.tghu.hmi.view.FileImageWidget;
import de.audi.tghu.hmi.view.LabelWidget;
import de.audi.tghu.hmi.view.MenuWidget;
import de.audi.tghu.hmi.view.ScreenWidget;
import de.audi.tghu.hmi.view.SnakeWidget;
import de.audi.tghu.hmi.view.TextCheckBoxWidget;
import de.audi.tghu.hmi.view.TextSubmenuWidget;
import de.audi.tghu.hmi.view.evolution.CommonWidgetTemplatesEvolution;
import de.audi.tghu.hmi.view.evolution.CursorBarWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.FishcanWidgetEvolution;
import de.audi.tghu.settings.app.EndgameInfo;
import de.audi.tghu.settings.app.ThemeTexts;

public class SettingsScreenEndgame {
    public static Screen endgameMain(SettingsScreenFactory settingsScreenFactory) {
        TextCheckBoxWidget textCheckBoxWidget = new TextCheckBoxWidget(PhoneLink.NAME);
        textCheckBoxWidget.setModelID(110199);
        TextCheckBoxWidget textCheckBoxWidget2 = new TextCheckBoxWidget("Load stock navigation");
        textCheckBoxWidget2.setModelID(110200);
        TextCheckBoxWidget textCheckBoxWidget3 = new TextCheckBoxWidget("Bluetooth AAC audio");
        textCheckBoxWidget3.setModelID(110201);
        TextCheckBoxWidget textCheckBoxWidget4 = new TextCheckBoxWidget("Volume pop-up");
        textCheckBoxWidget4.setModelID(110206);
        TextCheckBoxWidget textCheckBoxWidget5 = new TextCheckBoxWidget("Latin letters in cluster");
        textCheckBoxWidget5.setModelID(110207);
        TextCheckBoxWidget textCheckBoxWidget6 = new TextCheckBoxWidget("    Rotary-only mode");
        textCheckBoxWidget6.setModelID(110208);
        ComboBoxWidget comboBoxWidget = new ComboBoxWidget();
        comboBoxWidget.setLabelId(ThemeTexts.LABEL);
        comboBoxWidget.setContent(ThemeTexts.names());
        comboBoxWidget.setBitmaps(new int[]{8135, 8136, 8137, 8138, -1});
        comboBoxWidget.setFonts(FontFactory.getFonts(4));
        comboBoxWidget.setModelID(110209);
        TextSubmenuWidget textSubmenuWidget2 = new TextSubmenuWidget("Restart MMI to apply");
        textSubmenuWidget2.setVisible(false);
        TextSubmenuWidget textSubmenuWidget = new TextSubmenuWidget("Project page");
        textSubmenuWidget.setMulticolorBitmaps(new int[][]{{-1, 8140, 8103, 8104}, {8041, 8096, 8097, 8098}});
        textSubmenuWidget.setEvent(110251);
        MenuWidget menuWidget = new MenuWidget(59, 142, 594, 271);
        menuWidget.setToolTipTime(10000);
        menuWidget.add(SettingsScreenEndgame.cursorBar());
        menuWidget.add(textCheckBoxWidget);
        menuWidget.add(textCheckBoxWidget6);
        menuWidget.add(textCheckBoxWidget2);
        menuWidget.add(textCheckBoxWidget3);
        menuWidget.add(textCheckBoxWidget4);
        menuWidget.add(textCheckBoxWidget5);
        menuWidget.add(comboBoxWidget);
        menuWidget.add(textSubmenuWidget2);
        menuWidget.add(textSubmenuWidget);
        return SettingsScreenEndgame.screen(settingsScreenFactory, 110107, SettingsScreenEndgame.subtitle(EndgameInfo.TITLE), new AbstractWidget[]{menuWidget}, new HMIView[]{textCheckBoxWidget, textCheckBoxWidget2, textCheckBoxWidget3, textCheckBoxWidget4, textCheckBoxWidget5, textCheckBoxWidget6, comboBoxWidget}, textSubmenuWidget2);
    }

    public static void executeCondition(SettingsScreenFactory settingsScreenFactory, int n, HMIView[] hMIViewArray) {
        if (n == 110202) {
            ((AbstractWidget)hMIViewArray[0]).setVisible(((ChoiceModel)SettingsScreenFactory.getModel(110202)).getValue() == 1);
        } else {
            settingsScreenFactory.executeConditionsettingsSkinWaitScreen(n, hMIViewArray);
        }
    }

    public static Screen endgameProject(SettingsScreenFactory settingsScreenFactory) {
        FileImageWidget fileImageWidget = new FileImageWidget(100, 122, 600, 198, EndgameInfo.QR);
        LabelWidget labelWidget = SettingsScreenEndgame.subtitle("Project page");
        String[] stringArray = EndgameInfo.lines();
        AbstractWidget[] abstractWidgetArray = new AbstractWidget[]{fileImageWidget, SettingsScreenEndgame.line(322, "github.com/rtammekivi/mmi3g-endgame"), SettingsScreenEndgame.line(352, stringArray[0] + ", " + stringArray[2]), SettingsScreenEndgame.line(382, stringArray[1])};
        AbstractWidget[] abstractWidgetArray2 = new AbstractWidget[abstractWidgetArray.length + 1];
        System.arraycopy(abstractWidgetArray, 0, abstractWidgetArray2, 0, abstractWidgetArray.length);
        abstractWidgetArray2[abstractWidgetArray.length] = new SnakeWidget(136, 138, 24, 36, abstractWidgetArray, labelWidget, SettingsScreenEndgame.score(148, 66, 120, 50, 1), SettingsScreenEndgame.score(492, 66, 160, 50, 3));
        return SettingsScreenEndgame.screen(settingsScreenFactory, 110108, labelWidget, abstractWidgetArray2, new HMIView[0], null);
    }

    private static LabelWidget subtitle(String string) {
        LabelWidget labelWidget = CommonWidgetTemplatesEvolution.getEvolutionSubtitleLabel(-1);
        labelWidget.setText(string);
        return labelWidget;
    }

    private static LabelWidget score(int n, int n2, int n3, int n4, int n5) {
        LabelWidget labelWidget = new LabelWidget(n, n2, n3, n4);
        labelWidget.setAlignment(n5, 5);
        return labelWidget;
    }

    private static LabelWidget line(int n, String string) {
        LabelWidget labelWidget = new LabelWidget(100, n, 600, 30);
        labelWidget.setAlignment(2, 5);
        labelWidget.setFonts(FontFactory.getFonts(3));
        labelWidget.setText(string);
        return labelWidget;
    }

    private static CursorBarWidgetEvolution cursorBar() {
        CursorBarWidgetEvolution cursorBarWidgetEvolution = new CursorBarWidgetEvolution(61, 129, 115, 271);
        cursorBarWidgetEvolution.setBitmaps(new int[]{8129, 8130, -1});
        return cursorBarWidgetEvolution;
    }

    private static Screen screen(SettingsScreenFactory settingsScreenFactory, int n, LabelWidget labelWidget2, AbstractWidget[] abstractWidgetArray, HMIView[] hMIViewArray, AbstractWidget abstractWidget6) {
        AbstractWidget abstractWidget = SettingsScreenFactory.getRefWidget(0);
        AbstractWidget abstractWidget2 = SettingsScreenFactory.getRefWidget(2);
        AbstractWidget abstractWidget3 = SettingsScreenFactory.getRefWidget(3);
        AbstractWidget abstractWidget4 = SettingsScreenFactory.getRefWidget(5);
        AbstractWidget abstractWidget5 = SettingsScreenFactory.getRefWidget(6);
        LabelWidget labelWidget = CommonWidgetTemplatesEvolution.getEvolutionTitleLabel(117004);
        labelWidget.setFonts(FontFactory.getFonts(1));
        FishcanWidgetEvolution fishcanWidgetEvolution = new FishcanWidgetEvolution(1, 100, 60, 600, 362);
        fishcanWidgetEvolution.setMulticolorBitmaps(new int[][]{{8124, 8125, 8126}, {8010, 8011, 8012}});
        fishcanWidgetEvolution.add(labelWidget2);
        for (int i = 0; i < abstractWidgetArray.length; ++i) {
            fishcanWidgetEvolution.add(abstractWidgetArray[i]);
        }
        HMIView[] hMIViewArray2 = new HMIView[hMIViewArray.length + 14];
        System.arraycopy(hMIViewArray, 0, hMIViewArray2, 0, hMIViewArray.length);
        for (int i = 0; i < 14; ++i) {
            hMIViewArray2[hMIViewArray.length + i] = SettingsScreenFactory.refWidgets[7 + i];
        }
        ScreenWidget screenWidget = new ScreenWidget(n);
        screenWidget.setScreenFactory(settingsScreenFactory);
        screenWidget.setDefaultSK(11);
        screenWidget.setColorModelId(110102);
        screenWidget.setFonts(FontFactory.getFonts(0));
        screenWidget.setPaints(SettingsScreenFactory.getPaintArray(0));
        screenWidget.setViews(hMIViewArray2);
        int[] nArray = new int[]{-1, 61, 65, 79, 86};
        AbstractWidget[][] abstractWidgetArray2 = new AbstractWidget[][]{{SettingsScreenFactory.refWidgets[4], SettingsScreenFactory.refWidgets[3]}, {SettingsScreenFactory.refWidgets[0]}, {SettingsScreenFactory.refWidgets[19]}, {SettingsScreenFactory.refWidgets[1], SettingsScreenFactory.refWidgets[0]}, {SettingsScreenFactory.refWidgets[19], SettingsScreenFactory.refWidgets[19], SettingsScreenFactory.refWidgets[19]}};
        if (abstractWidget6 != null) {
            nArray = new int[]{-1, 61, 65, 79, 86, 110202};
            AbstractWidget[][] abstractWidgetArray3 = new AbstractWidget[6][];
            System.arraycopy(abstractWidgetArray2, 0, abstractWidgetArray3, 0, 5);
            abstractWidgetArray3[5] = new AbstractWidget[]{abstractWidget6};
            abstractWidgetArray2 = abstractWidgetArray3;
        }
        screenWidget.setConditionWidgets(nArray, abstractWidgetArray2);
        screenWidget.setReplacementWidgets(new int[]{68}, new AbstractWidget[]{SettingsScreenFactory.getRefWidget(16)});
        screenWidget.add(labelWidget);
        screenWidget.add(fishcanWidgetEvolution);
        screenWidget.add(abstractWidget);
        screenWidget.add(abstractWidget2);
        screenWidget.add(abstractWidget3);
        screenWidget.add(abstractWidget4);
        screenWidget.add(abstractWidget5);
        return screenWidget;
    }
}
