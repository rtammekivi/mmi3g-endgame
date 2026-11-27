/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.map.MapInterface;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.tmc.DSITmcOnRoute;
import org.dsi.ifc.tmc.DSITmcOnRouteListener;
import org.dsi.ifc.tmc.TmcMessageExt;

public final class TMCOnRouteService
implements DSITmcOnRouteListener {
    private static TMCOnRouteService instance;
    private LogChannel logChannel = Navigation.getLogChannel();
    private LogChannel dsiLogChannel = Navigation.getDSILogChannel();
    private DSITmcOnRoute tmcOnRoute;

    private TMCOnRouteService() {
        this.logChannel.log(10000000, 262361);
    }

    public static TMCOnRouteService getInstance() {
        if (instance == null) {
            instance = new TMCOnRouteService();
        }
        return instance;
    }

    public void setDSI(DSITmcOnRoute dSITmcOnRoute) {
        this.logChannel.log(10000000, 262362, (Object)this.tmcOnRoute);
        if (this.tmcOnRoute != null) {
            try {
                this.dsiLogChannel.log(10000000, 262363);
                this.tmcOnRoute.clearNotification(this);
            }
            catch (Exception exception) {
                Navigation.handleDSIException(exception, "TMCOnRouteService#setDSI() - failed to clear notification");
            }
        }
        this.tmcOnRoute = dSITmcOnRoute;
        if (this.tmcOnRoute != null) {
            try {
                this.dsiLogChannel.log(10000000, 262364);
                this.tmcOnRoute.setNotification((short)1, (DSIListener)this);
            }
            catch (Exception exception) {
                Navigation.handleDSIException(exception, "TMCOnRouteService#setDSI() - failed to set notifications");
            }
        }
    }

    public void getTmcMessage(int n) {
        this.logChannel.log(10000000, 262365);
        try {
            this.tmcOnRoute.getTmcMessage(n);
        }
        catch (Exception exception) {
            Navigation.handleDSIException(exception);
        }
    }

    public void updateTmcMessagesAhead(TmcMessageExt[] tmcMessageExtArray, int n) {
        this.dsiLogChannel.log(10000000, 262366);
        if (n == 1) {
            MapInterface.GetInstance().updateTmcMessagesAhead(tmcMessageExtArray);
        }
    }

    public void updateUrgentMessages(TmcMessageExt[] tmcMessageExtArray, int n) {
        this.dsiLogChannel.log(10000000, 262367);
    }

    public void tmcMessage(TmcMessageExt tmcMessageExt) {
        this.dsiLogChannel.log(10000000, 262368);
        MapInterface.GetInstance().updateTmcMessage(tmcMessageExt);
    }

    public void asyncException(int n, String string, int n2) {
        this.dsiLogChannel.log(10000, 262369, (Object)string, (long)n2);
    }
}

