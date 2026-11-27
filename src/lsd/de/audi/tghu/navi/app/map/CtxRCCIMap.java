/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.atip.base.Framework;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.navi.app.map.CtxOverviewMap;
import de.audi.tghu.navi.app.map.NaviInterface;
import de.audi.tghu.navi.app.map.RCCI;
import de.audi.tghu.navi.app.map.RouteInfo;
import de.audi.tghu.navi.app.util.AdaptiveDateMetrics;
import java.util.Date;
import org.dsi.ifc.navigation.CalculatedRouteListElement;
import org.dsi.ifc.navigation.NavRectangle;
import org.dsi.ifc.navigation.RgRouteCostChangeInformation;
import org.dsi.ifc.tmc.TmcMessageExt;

class CtxRCCIMap
extends CtxOverviewMap {
    private static SwitchBackTimer sSwitchBackTimer = null;

    CtxRCCIMap() {
        if (sSwitchBackTimer == null) {
            sSwitchBackTimer = new SwitchBackTimer();
        }
    }

    void enter() {
        super.enter();
        this.shutdownAdditionalInfos();
        RouteInfo.GetInstance().hide();
        RgRouteCostChangeInformation rgRouteCostChangeInformation = this.getRgRouteCostChangeInformation();
        this.getLogChannel().log(1000000, "RCCI: " + rgRouteCostChangeInformation.toString());
        CtxRCCIMap.sSwitchBackTimer.restart();
        this.showRCCIInfo();
    }

    void exit() {
        super.exit();
        CtxRCCIMap.sSwitchBackTimer.cancel();
        this.hideRCCIInfo();
    }

    void joystick(int n, int n2) {
    }

    void increment(int n, int n2) {
    }

    void keyPressed(int n) {
        super.keyPressed(n);
        if (n == 40293) {
            Framework.getHMIService().removePopup(40002);
        }
    }

    private void showRCCIInfo() {
        RgRouteCostChangeInformation rgRouteCostChangeInformation = this.getRgRouteCostChangeInformation();
        NavRectangle navRectangle = rgRouteCostChangeInformation.getBoundingRectangle();
        this.getLogChannel().log(1000000, "RCCI rectangle: " + navRectangle.getX_left() + ", " + navRectangle.getY_up() + ", " + navRectangle.getX_right() + ", " + navRectangle.getY_bottom());
        this.getLogChannel().log(1000000, 263105, (long)rgRouteCostChangeInformation.getTmcMsgId());
        NaviInterface.GetInstance().requestTmcMessage(rgRouteCostChangeInformation.getTmcMsgId());
    }

    void updateTmcMessage(final TmcMessageExt tmcMessageExt) {
        super.updateTmcMessage(tmcMessageExt);
        if (tmcMessageExt.getEventText().length > 0) {
            this.getLogChannel().log(1000000, 263106, tmcMessageExt.getEventText()[0]);
        }
        else {
            this.getLogChannel().log(1000000, 263107);
        }
        final RgRouteCostChangeInformation rgRouteCostChangeInformation = this.getRgRouteCostChangeInformation();
        final CalculatedRouteListElement oldRoute = rgRouteCostChangeInformation.getOldRoute();
        final CalculatedRouteListElement newRoute = rgRouteCostChangeInformation.getNewRoute();
        String s;
        if (newRoute.getDistance() != oldRoute.getDistance()) {
            if (tmcMessageExt != null) {
                RCCI.GetInstance().showDiversion(this.getMessageCount(tmcMessageExt), this.getDistance(tmcMessageExt), this.getMessage(tmcMessageExt), this.getReason(tmcMessageExt), this.getDelay(tmcMessageExt), this.getTimeDiff(oldRoute, newRoute) + "(" + this.getDistDiff(oldRoute, newRoute) + ")");
                s = this.getMessageCount(tmcMessageExt) + " in " + this.getDistance(tmcMessageExt) + ":\n" + this.getMessage(tmcMessageExt) + "\n" + this.getReason(tmcMessageExt) + "\nAnkunftszeit " + this.getDelay(tmcMessageExt) + "\nNeue Route\n" + this.getTimeDiff(oldRoute, newRoute) + "(" + this.getDistDiff(oldRoute, newRoute) + ")";
            }
            else {
                RCCI.GetInstance().showExpiredDiversion(this.getTimeDiff(oldRoute, newRoute) + " (" + this.getDistDiff(oldRoute, newRoute) + ")", this.getETA(newRoute));
                s = "Neue Verkehrslage:\n" + this.getTimeDiff(oldRoute, newRoute) + " (" + this.getDistDiff(oldRoute, newRoute) + ")\n\nNeue Ankunftszeit:\n" + this.getETA(newRoute);
            }
        }
        else if (tmcMessageExt != null) {
            RCCI.GetInstance().showDelay(this.getMessageCount(tmcMessageExt), this.getDistance(tmcMessageExt), this.getMessage(tmcMessageExt), this.getReason(tmcMessageExt), this.getDelay(tmcMessageExt));
            s = this.getMessageCount(tmcMessageExt) + " in " + this.getDistance(tmcMessageExt) + ":\n" + this.getMessage(tmcMessageExt) + "\n" + this.getReason(tmcMessageExt) + "\n\nAnkunftszeit: " + this.getDelay(tmcMessageExt);
        }
        else {
            RCCI.GetInstance().showExpiredDelay(this.getTimeDiff(newRoute, oldRoute), this.getETA(newRoute));
            s = "Neue Verkehrslage:\n" + this.getTimeDiff(newRoute, oldRoute) + "\n\nNeue Ankunftszeit:\n" + this.getETA(newRoute);
        }
        this.getLogChannel().log(1000000, 263108, s);
    }

    private void hideRCCIInfo() {
        this.getLogChannel().log(1000000, 263109);
        RCCI.GetInstance().hide();
    }

    private String getMessageCount(TmcMessageExt tmcMessageExt) {
        return tmcMessageExt.getMessageCount() + "/" + this.getTMCMessageAhead().length;
    }

    private String getMessage(TmcMessageExt tmcMessageExt) {
        String[] stringArray = tmcMessageExt.getEventText();
        if (stringArray.length > 0) {
            return stringArray[0];
        }
        return "no message";
    }

    private String getReason(TmcMessageExt tmcMessageExt) {
        String[] stringArray = tmcMessageExt.getEventText();
        if (stringArray.length > 1) {
            return stringArray[1];
        }
        return "no reason";
    }

    private String getDistance(TmcMessageExt tmcMessageExt) {
        return tmcMessageExt.getDistanceToEvent() + " km";
    }

    private String getDelay(TmcMessageExt tmcMessageExt) {
        long l = tmcMessageExt.getEventDelay() / 60000L;
        return (l >= 0L ? "+" : "") + l + " min";
    }

    private String getETA(CalculatedRouteListElement calculatedRouteListElement) {
        SysApp.getInstance();
        long l = SysApp.getCurrentTime() + calculatedRouteListElement.getEta();
        AdaptiveDateMetrics adaptiveDateMetrics = new AdaptiveDateMetrics(new Date(l), 1);
        return adaptiveDateMetrics.format();
    }

    private String getDistDiff(CalculatedRouteListElement calculatedRouteListElement, CalculatedRouteListElement calculatedRouteListElement2) {
        long l = (calculatedRouteListElement2.getDistance() - calculatedRouteListElement.getDistance()) / 1000L;
        return (l >= 0L ? "+" : "") + l + " km";
    }

    private String getTimeDiff(CalculatedRouteListElement calculatedRouteListElement, CalculatedRouteListElement calculatedRouteListElement2) {
        long l = (calculatedRouteListElement2.getEta() - calculatedRouteListElement.getEta()) / 60000L;
        return (l >= 0L ? "+" : "") + l + " min";
    }

    private final class SwitchBackTimer
    implements TimerListener {
        private final Timer mTimer = new Timer(15000L, true, this);

        SwitchBackTimer() {
        }

        private void restart() {
            this.mTimer.restart();
        }

        private void cancel() {
            this.mTimer.cancel();
        }

        public void fireTimer(Timer timer) {
            Framework.getHMIService().removePopup(40002);
        }

        public void cancelTimer(Timer timer) {
        }
    }
}

