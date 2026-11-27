/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.combi.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.interapp.CombiService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.statemachine.ap.CombiActionProxy;
import de.audi.tghu.combi.app.CombiDisplayStatus;
import de.audi.tghu.combi.app.CombiDriver;
import de.audi.tghu.combi.app.commandqueue.CombiCommandQueue;

public class CombiAppConnector
implements CombiService,
CombiActionProxy {
    private static CombiAppConnector instance;
    private LogChannel logChan;
    private boolean rgActive;

    private CombiAppConnector() {
        this.logChan = CombiDriver.getInstance().getLogger().COMBI_WIDGETCONNECTOR;
    }

    public static synchronized CombiAppConnector getInstance() {
        if (instance == null) {
            instance = new CombiAppConnector();
        }
        return instance;
    }

    public void updateRgActive(boolean bl) {
        this.rgActive = bl;
        if (!bl) {
            this.logChan.log(10000000, 1245218);
            CombiCommandQueue.getInstance().addCommand(CombiCommandQueue.getInstance().getNaviHideCommand());
            ChoiceModelApp choiceModelApp = (ChoiceModelApp)((Object)Framework.getHMIService().getModel(18));
            choiceModelApp.setValue(0);
            ChoiceModelApp choiceModelApp2 = (ChoiceModelApp)((Object)Framework.getHMIService().getModel(21));
            int n = choiceModelApp2.getValue();
            choiceModelApp2.setValue(n <= 0 ? 1 : 0);
            ChoiceModelApp choiceModelApp3 = (ChoiceModelApp)((Object)Framework.getHMIService().getModel(11));
            choiceModelApp3.setValue(CombiDisplayStatus.BC_SCREEN_STATE_NORMAL);
            CombiDisplayStatus.getInstance().bcScreenState = CombiDisplayStatus.BC_SCREEN_STATE_NORMAL;
        } else {
            this.logChan.log(10000000, 1245219);
            ChoiceModelApp choiceModelApp = (ChoiceModelApp)((Object)Framework.getHMIService().getModel(18));
            choiceModelApp.setValue(2);
            ChoiceModelApp choiceModelApp4 = (ChoiceModelApp)((Object)Framework.getHMIService().getModel(20));
            int n = choiceModelApp4.getValue();
            choiceModelApp4.setValue(n <= 0 ? 1 : 0);
            ChoiceModelApp choiceModelApp5 = (ChoiceModelApp)((Object)Framework.getHMIService().getModel(11));
            choiceModelApp5.setValue(CombiDisplayStatus.BC_SCREEN_STATE_NAVI);
            CombiDisplayStatus.getInstance().bcScreenState = CombiDisplayStatus.BC_SCREEN_STATE_NAVI;
        }
    }

    public boolean isRgActive() {
        return this.rgActive;
    }

    public void checkForPrioMessage() {
        CombiDisplayStatus.getInstance().setProcessMFLEvents(false);
    }
}

