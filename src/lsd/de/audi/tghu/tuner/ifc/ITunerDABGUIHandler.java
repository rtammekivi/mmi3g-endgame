/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.ifc;

import de.audi.tghu.tuner.app.TunerObjectContainer;
import de.audi.tghu.tuner.app.dab.DABDataServiceHandler;
import de.audi.tghu.tuner.app.dab.DABStationListHandler;
import de.audi.tghu.tuner.ifc.ITunerGUIHandler;

public interface ITunerDABGUIHandler
extends ITunerGUIHandler {
    public DABStationListHandler getDabListHandler();

    public DABDataServiceHandler getDabDataHandler();

    public void setActiveTunerObject(TunerObjectContainer var1, boolean var2);

    public void startDABListBlockTimer();

    public void cancelDABListBlockTimer();
}

