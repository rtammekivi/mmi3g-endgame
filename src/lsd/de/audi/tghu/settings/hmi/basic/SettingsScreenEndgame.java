package de.audi.tghu.settings.hmi.basic;

import de.audi.atip.hmi.view.HMIView;
import de.audi.atip.hmi.view.Screen;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.FileImageWidget;
import de.audi.tghu.hmi.view.LabelWidget;
import de.audi.tghu.hmi.view.MenuWidget;
import de.audi.tghu.hmi.view.ScreenWidget;
import de.audi.tghu.hmi.view.TextSubmenuWidget;
import de.audi.tghu.hmi.view.basic.CommonWidgetTemplatesBasic;
import de.audi.tghu.hmi.view.basic.CursorBarWidgetBasic;
import de.audi.tghu.hmi.view.basic.FishcanWidgetBasic;
import de.audi.tghu.settings.app.EndgameInfo;

public class SettingsScreenEndgame {
    public static Screen endgameMain(SettingsScreenFactory settingsScreenFactory) {
        TextSubmenuWidget textSubmenuWidget = new TextSubmenuWidget("Project page");
        textSubmenuWidget.setMulticolorBitmaps(new int[][]{{-1, 8140, 8103, 8104}, {8041, 8096, 8097, 8098}});
        textSubmenuWidget.setEvent(110251);
        CursorBarWidgetBasic cursorBarWidgetBasic = new CursorBarWidgetBasic(39, 60, 33, 147);
        cursorBarWidgetBasic.setBitmaps(new int[]{8129, 8130, 8517});
        MenuWidget menuWidget = new MenuWidget(40, 72, 303, 125);
        menuWidget.setToolTipTime(10000);
        menuWidget.add(cursorBarWidgetBasic);
        menuWidget.add(textSubmenuWidget);
        String[] stringArray = EndgameInfo.lines();
        for (int i = 0; i < stringArray.length; ++i) {
            menuWidget.add(new TextSubmenuWidget(stringArray[i]));
        }
        return SettingsScreenEndgame.screen(settingsScreenFactory, 110107, EndgameInfo.TITLE, new AbstractWidget[]{menuWidget});
    }

    public static Screen endgameProject(SettingsScreenFactory settingsScreenFactory) {
        FileImageWidget fileImageWidget = new FileImageWidget(56, 68, 132, 132, EndgameInfo.QR);
        return SettingsScreenEndgame.screen(settingsScreenFactory, 110108, "Project page", new AbstractWidget[]{fileImageWidget, SettingsScreenEndgame.url(96, "github.com/"), SettingsScreenEndgame.url(121, "rtammekivi/"), SettingsScreenEndgame.url(146, "mmi3g-endgame")});
    }

    private static LabelWidget url(int n, String string) {
        LabelWidget labelWidget = new LabelWidget(198, n, 158, 25);
        labelWidget.setAlignment(1, 5);
        labelWidget.setText(string);
        return labelWidget;
    }

    private static Screen screen(SettingsScreenFactory settingsScreenFactory, int n, String string, AbstractWidget[] abstractWidgetArray) {
        LabelWidget labelWidget = new LabelWidget(100, 2, 200, 25);
        labelWidget.setAlignment(2, 5);
        labelWidget.setTextId(117004);
        labelWidget.setFonts(FontFactory.getFonts(1));
        LabelWidget labelWidget2 = CommonWidgetTemplatesBasic.getBasicSubtitleLabel(-1);
        labelWidget2.setText(string);
        FishcanWidgetBasic fishcanWidgetBasic = new FishcanWidgetBasic(1, 39, 31, 322, 178);
        fishcanWidgetBasic.setMulticolorBitmaps(new int[][]{{8124, 8125, 8126}, {8010, 8011, 8012}});
        fishcanWidgetBasic.add(labelWidget2);
        for (int i = 0; i < abstractWidgetArray.length; ++i) {
            fishcanWidgetBasic.add(abstractWidgetArray[i]);
        }
        AbstractWidget abstractWidget = SettingsScreenFactory.getRefWidget(0);
        AbstractWidget abstractWidget2 = SettingsScreenFactory.getRefWidget(2);
        AbstractWidget abstractWidget3 = SettingsScreenFactory.getRefWidget(3);
        AbstractWidget abstractWidget4 = SettingsScreenFactory.getRefWidget(5);
        AbstractWidget abstractWidget5 = SettingsScreenFactory.getRefWidget(6);
        HMIView[] hMIViewArray = new HMIView[14];
        for (int i = 0; i < hMIViewArray.length; ++i) {
            hMIViewArray[i] = SettingsScreenFactory.refWidgets[7 + i];
        }
        ScreenWidget screenWidget = new ScreenWidget(n);
        screenWidget.setScreenFactory(settingsScreenFactory);
        screenWidget.setDefaultSK(11);
        screenWidget.setColorModelId(110102);
        screenWidget.setFonts(FontFactory.getFonts(0));
        screenWidget.setPaints(SettingsScreenFactory.getPaintArray(0));
        screenWidget.setViews(hMIViewArray);
        screenWidget.setConditionWidgets(new int[]{-1, 61, 65, 79, 86}, new AbstractWidget[][]{{SettingsScreenFactory.refWidgets[4], SettingsScreenFactory.refWidgets[3]}, {SettingsScreenFactory.refWidgets[0]}, {SettingsScreenFactory.refWidgets[19]}, {SettingsScreenFactory.refWidgets[1], SettingsScreenFactory.refWidgets[0]}, {SettingsScreenFactory.refWidgets[19], SettingsScreenFactory.refWidgets[19], SettingsScreenFactory.refWidgets[19]}});
        screenWidget.setReplacementWidgets(new int[]{68}, new AbstractWidget[]{SettingsScreenFactory.getRefWidget(16)});
        screenWidget.add(labelWidget);
        screenWidget.add(fishcanWidgetBasic);
        screenWidget.add(abstractWidget);
        screenWidget.add(abstractWidget2);
        screenWidget.add(abstractWidget3);
        screenWidget.add(abstractWidget4);
        screenWidget.add(abstractWidget5);
        return screenWidget;
    }
}
