/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast.asia;

import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.tghu.media.app.tvbroadcast.DSIHandler;
import de.audi.tghu.media.app.tvbroadcast.TVContent;
import de.audi.tghu.media.app.tvbroadcast.TVLogger;
import de.audi.tghu.media.app.tvbroadcast.asia.Autostore;
import de.audi.tghu.media.app.tvbroadcast.asia.Databroadcast;
import de.audi.tghu.media.app.tvbroadcast.asia.DynamicListAsia;
import de.audi.tghu.media.app.tvbroadcast.asia.EWS;

public class TVAsia {
    public static final boolean REGION_JAPAN = SysConst.getSysConst(29) == 3;
    public static final boolean REGION_CHINA = SysConst.getSysConst(29) == 2;
    public static final boolean REGION_ASIA = REGION_JAPAN || REGION_CHINA;
    public final Autostore browseListUpdater;
    public final DynamicListAsia dynamicList;
    public final Databroadcast databroadcast;
    public final EWS ews;
    final DSIHandler dsi;
    final TVLogger logger;
    final MediaModelBank mmb;

    public TVAsia(TVContent tVContent) {
        this.logger = tVContent.logger;
        this.dsi = tVContent.dsi;
        this.mmb = tVContent.modelBank;
        this.logger.main.log(1000000, "TVAsia() REGION_JAPAN:%1 REGION_CHINA:%2", REGION_JAPAN, REGION_CHINA);
        this.browseListUpdater = new Autostore(this);
        this.dynamicList = new DynamicListAsia(tVContent);
        this.databroadcast = new Databroadcast(this);
        this.ews = new EWS(this);
        this.mmb.tvDebugModeChoice.setValue(1);
    }
}

