package de.audi.tghu.settings.hmi.evolution;

import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.hmi.view.HMIView;
import de.audi.atip.hmi.view.Screen;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.FileImageWidget;
import de.audi.tghu.hmi.view.LabelWidget;
import de.audi.tghu.hmi.view.MenuWidget;
import de.audi.tghu.hmi.view.ScreenWidget;
import de.audi.tghu.hmi.view.TextCheckBoxWidget;
import de.audi.tghu.hmi.view.TextSubmenuWidget;
import de.audi.tghu.hmi.view.evolution.CommonWidgetTemplatesEvolution;
import de.audi.tghu.hmi.view.evolution.CursorBarWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.FishcanWidgetEvolution;
import java.io.FileInputStream;
import java.io.IOException;
import java.io.InputStreamReader;

public class SettingsScreenEndgame {
    public static final String TITLE = "MMI 3G endgame";
    private static final String DIR = "/mnt/efs-system/etc/";

    public static Screen endgameMain(SettingsScreenFactory settingsScreenFactory) {
        String string = SettingsScreenEndgame.read("endgame.txt");
        TextCheckBoxWidget textCheckBoxWidget = new TextCheckBoxWidget("Android Auto");
        textCheckBoxWidget.setModelID(110199);
        TextCheckBoxWidget textCheckBoxWidget2 = new TextCheckBoxWidget("Navigation maps");
        textCheckBoxWidget2.setModelID(110200);
        TextCheckBoxWidget textCheckBoxWidget3 = new TextCheckBoxWidget("Bluetooth AAC audio");
        textCheckBoxWidget3.setModelID(110201);
        TextSubmenuWidget textSubmenuWidget2 = new TextSubmenuWidget("Restart MMI to apply");
        textSubmenuWidget2.setVisible(false);
        TextSubmenuWidget textSubmenuWidget = new TextSubmenuWidget("Project page");
        textSubmenuWidget.setMulticolorBitmaps(new int[][]{{-1, 8140, 8103, 8104}, {8041, 8096, 8097, 8098}});
        textSubmenuWidget.setEvent(110251);
        MenuWidget menuWidget = new MenuWidget(59, 142, 594, 271);
        menuWidget.setToolTipTime(10000);
        menuWidget.add(SettingsScreenEndgame.cursorBar());
        menuWidget.add(textCheckBoxWidget);
        menuWidget.add(textCheckBoxWidget2);
        menuWidget.add(textCheckBoxWidget3);
        menuWidget.add(textSubmenuWidget2);
        menuWidget.add(textSubmenuWidget);
        menuWidget.add(new TextSubmenuWidget("Version " + SettingsScreenEndgame.value(string, "version")));
        menuWidget.add(new TextSubmenuWidget("on " + SettingsScreenEndgame.value(string, "base")));
        menuWidget.add(new TextSubmenuWidget("Build " + SettingsScreenEndgame.value(string, "build")));
        return SettingsScreenEndgame.screen(settingsScreenFactory, 110107, TITLE, new AbstractWidget[]{menuWidget}, new HMIView[]{textCheckBoxWidget, textCheckBoxWidget2, textCheckBoxWidget3}, textSubmenuWidget2);
    }

    public static void executeCondition(SettingsScreenFactory settingsScreenFactory, int n, HMIView[] hMIViewArray) {
        if (n == 110202) {
            ((AbstractWidget)hMIViewArray[0]).setVisible(((ChoiceModel)SettingsScreenFactory.getModel(110202)).getValue() == 1);
        } else {
            settingsScreenFactory.executeConditionsettingsSkinWaitScreen(n, hMIViewArray);
        }
    }

    public static Screen endgameProject(SettingsScreenFactory settingsScreenFactory) {
        FileImageWidget fileImageWidget = new FileImageWidget(100, 122, 600, 198, DIR + "endgame-qr.png");
        return SettingsScreenEndgame.screen(settingsScreenFactory, 110108, "Project page", new AbstractWidget[]{fileImageWidget, SettingsScreenEndgame.url(326, "github.com/rtammekivi/"), SettingsScreenEndgame.url(362, "mmi3g-endgame")}, new HMIView[0], null);
    }

    private static LabelWidget url(int n, String string) {
        LabelWidget labelWidget = new LabelWidget(100, n, 600, 36);
        labelWidget.setAlignment(2, 5);
        labelWidget.setFonts(FontFactory.getFonts(2));
        labelWidget.setText(string);
        return labelWidget;
    }

    private static CursorBarWidgetEvolution cursorBar() {
        CursorBarWidgetEvolution cursorBarWidgetEvolution = new CursorBarWidgetEvolution(61, 129, 115, 271);
        cursorBarWidgetEvolution.setBitmaps(new int[]{8129, 8130, -1});
        return cursorBarWidgetEvolution;
    }

    private static Screen screen(SettingsScreenFactory settingsScreenFactory, int n, String string, AbstractWidget[] abstractWidgetArray, HMIView[] hMIViewArray, AbstractWidget abstractWidget6) {
        AbstractWidget abstractWidget = SettingsScreenFactory.getRefWidget(0);
        AbstractWidget abstractWidget2 = SettingsScreenFactory.getRefWidget(2);
        AbstractWidget abstractWidget3 = SettingsScreenFactory.getRefWidget(3);
        AbstractWidget abstractWidget4 = SettingsScreenFactory.getRefWidget(5);
        AbstractWidget abstractWidget5 = SettingsScreenFactory.getRefWidget(6);
        LabelWidget labelWidget = CommonWidgetTemplatesEvolution.getEvolutionTitleLabel(117004);
        labelWidget.setFonts(FontFactory.getFonts(1));
        LabelWidget labelWidget2 = CommonWidgetTemplatesEvolution.getEvolutionSubtitleLabel(-1);
        labelWidget2.setText(string);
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

    private static String value(String string, String string2) {
        String string3 = "\n" + string;
        int n = string3.indexOf("\n" + string2 + "=");
        if (n < 0) {
            return "unknown";
        }
        n += string2.length() + 2;
        int n2 = string3.indexOf(10, n);
        return n2 < 0 ? string3.substring(n) : string3.substring(n, n2);
    }

    private static String read(String string) {
        StringBuffer stringBuffer = new StringBuffer();
        InputStreamReader inputStreamReader = null;
        try {
            inputStreamReader = new InputStreamReader(new FileInputStream(DIR + string), "UTF-8");
            char[] cArray = new char[1024];
            int n;
            while ((n = inputStreamReader.read(cArray)) > 0) {
                stringBuffer.append(cArray, 0, n);
            }
        }
        catch (IOException iOException) {
            AbstractWidget.logChannel.log(10000, "SettingsScreenEndgame#read %1 failed", (Object)string);
        }
        finally {
            if (inputStreamReader != null) {
                try {
                    inputStreamReader.close();
                }
                catch (IOException iOException) {}
            }
        }
        return stringBuffer.toString();
    }
}
