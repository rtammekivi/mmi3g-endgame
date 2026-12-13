/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.guidance;

import de.audi.atip.hmi.model.ModelGroup;
import de.audi.atip.interapp.CombiService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.metrics.DateMetric;
import de.audi.atip.metrics.Distance;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.sysapp.SystemModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.util.AdaptiveDateMetrics;
import de.audi.tghu.navi.app.util.Util;
import java.util.Date;
import org.dsi.ifc.navigation.DistanceToNextManeuver;

public class ClusterService {
    private SystemModelBank modelBank;
    private static ClusterService clusterService;
    private LogChannel logChannel;
    private boolean combiServiceNotification = false;
    private boolean rgiDataValid = false;
    private DateMetric etaDateMetric = new AdaptiveDateMetrics(new Date(), 1);
    private Distance distanceToManeuver = new Distance(0.0f, 1);
    private Distance distanceToDestination = new Distance(0.0f, 1);
    private CombiService combiService;
    private ModelGroup travelParametersGroup;
    private ModelGroup nextManeuverGroup;
    private boolean showBargraph = false;
    private boolean turnToStreetValid = false;
    private boolean externalGuidance = false;

    private ClusterService() {
        this.modelBank = SysApp.getInstance().getModelBank();
        this.logChannel = Navigation.getLogChannel();
        this.travelParametersGroup = new ModelGroup();
        this.nextManeuverGroup = new ModelGroup();
        this.initializeModels();
    }

    public static ClusterService getInstance() {
        if (clusterService == null) {
            clusterService = new ClusterService();
        }
        return clusterService;
    }

    private void initializeModels() {
        this.logChannel.log(10000000, 262310);
        this.modelBank.combiNavCurrentStreetLabel.setText("");
        this.modelBank.combiNavTurnToStreetLabel.setText("");
        this.modelBank.combiNavStreetModeChoice.setValue(0);
        this.turnToStreetValid = false;
        this.modelBank.combiNavETAMetrics.setStatus(3);
        this.modelBank.combiNavETAMetrics.setMetric(this.etaDateMetric);
        this.modelBank.combiNavDistanceToDestinationMetrics.setStatus(3);
        this.modelBank.combiNavDistanceToDestinationMetrics.setMetric(this.distanceToDestination);
        this.travelParametersGroup.add(this.modelBank.combiNavETAMetrics);
        this.travelParametersGroup.add(this.modelBank.combiNavDistanceToDestinationMetrics);
        this.modelBank.combiNavDistanceToNextManeuverMetrics.setStatus(3);
        this.modelBank.combiNavDistanceToNextManeuverMetrics.setMetric(this.distanceToManeuver);
        this.modelBank.combiNavDistanceToNextManeuverBargraphChoice.setValue(-1);
        this.showBargraph = false;
        this.nextManeuverGroup.add(this.modelBank.combiNavDistanceToNextManeuverMetrics);
        this.nextManeuverGroup.add(this.modelBank.combiNavDistanceToNextManeuverBargraphChoice);
    }

    public void setCombiService(CombiService combiService) {
        this.combiService = combiService;
    }

    public void updateCurrentStreet(String string) {
        if (string != null && string.length() > 0) {
            this.modelBank.combiNavCurrentStreetLabel.setText(string);
        } else {
            Navigation.getLogChannel().log(10000000, 262311, (Object)string);
            this.modelBank.combiNavCurrentStreetLabel.setText("");
        }
    }

    public void updateTurnToStreet(String string) {
        if (string != null && string.length() > 0) {
            this.modelBank.combiNavTurnToStreetLabel.setText(string);
            this.turnToStreetValid = true;
        } else {
            Navigation.getLogChannel().log(10000000, 262312, (Object)string);
            this.modelBank.combiNavTurnToStreetLabel.setText("");
            this.turnToStreetValid = false;
        }
        this.refreshStreetMode();
    }

    private void refreshStreetMode() {
        this.logChannel.log(10000000, 262313, this.turnToStreetValid, this.showBargraph);
        if (this.turnToStreetValid && this.showBargraph) {
            this.modelBank.combiNavStreetModeChoice.setValue(1);
        } else {
            this.modelBank.combiNavStreetModeChoice.setValue(0);
        }
    }

    public void refreshDistanceToNextManeuver() {
        DistanceToNextManeuver distanceToNextManeuver = DSIResponseContainer.getInstance().getDistanceToNextManeuver();
        if (distanceToNextManeuver == null) {
            this.logChannel.log(10000000, 262314);
            return;
        }
        this.updateDistanceToNextManeuver(distanceToNextManeuver.showDistance, distanceToNextManeuver.distance, distanceToNextManeuver.showBargraph, distanceToNextManeuver.bargraph);
    }

    public void updateDistanceToNextManeuver(boolean bl, int n, boolean bl2, int n2) {
        this.showBargraph = bl2;
        if (bl && !this.showBargraph && n > 0) {
            this.distanceToManeuver.setValue((float)n / 1000.0f);
            this.modelBank.combiNavDistanceToNextManeuverMetrics.setMetric(this.distanceToManeuver);
            Util.setModelStatus(this.modelBank.combiNavDistanceToNextManeuverMetrics, 1);
        } else {
            Util.setModelStatus(this.modelBank.combiNavDistanceToNextManeuverMetrics, 3);
        }
        int n3 = this.showBargraph ? n2 * 100 / 255 : -1;
        this.modelBank.combiNavDistanceToNextManeuverBargraphChoice.setValue(n3);
        this.refreshStreetMode();
        this.nextManeuverGroup.flush();
    }

    public void updateTravelParameters(boolean bl, long l, int n) {
        this.updateArrivalTime(bl, l);
        this.updateDistanceToDestination(n);
        this.travelParametersGroup.flush();
    }

    private void updateArrivalTime(boolean bl, long l) {
        if (bl) {
            this.etaDateMetric.setDate(l);
            this.modelBank.combiNavETAMetrics.setMetric(this.etaDateMetric);
            Util.setModelStatus(this.modelBank.combiNavETAMetrics, 1);
        } else {
            this.logChannel.log(10000000, 262315);
            Util.setModelStatus(this.modelBank.combiNavETAMetrics, 3);
        }
    }

    private void updateDistanceToDestination(int n) {
        if (n > 0) {
            this.distanceToDestination.setValue((float)n / 1000.0f);
            this.modelBank.combiNavDistanceToDestinationMetrics.setMetric(this.distanceToDestination);
            Util.setModelStatus(this.modelBank.combiNavDistanceToDestinationMetrics, 1);
        } else {
            this.logChannel.log(10000000, 262316);
            Util.setModelStatus(this.modelBank.combiNavDistanceToDestinationMetrics, 3);
        }
    }

    public void updateRGIString(short[] sArray) {
        if (sArray != null && sArray.length > 0) {
            short[] sArray2 = ClusterService.reformatRGIString(sArray);
            this.rgiDataValid = true;
            this.modelBank.combiNavRGIData.set(sArray2);
        } else {
            this.rgiDataValid = false;
            this.logChannel.log(10000000, 262317);
        }
        this.notifyCombiService();
    }

    public void initializeCombiService(CombiService combiService) {
        if (combiService != null) {
            this.notifyCombiService();
        }
    }

    public void updateRouteGuidanceState(boolean bl) {
        Navigation.getLogChannel().log(10000000, 262318, bl);
        this.notifyCombiService();
        if (!bl) {
            this.initializeModels();
        }
    }

    public void setExternalGuidance(boolean bl) {
        if (bl == this.externalGuidance) {
            return;
        }
        this.externalGuidance = bl;
        if (!bl) {
            this.rgiDataValid = false;
        }
        this.notifyCombiService();
        if (!bl) {
            this.initializeModels();
        }
    }

    public boolean isExternalGuidance() {
        return this.externalGuidance;
    }

    private void notifyCombiService() {
        boolean bl = DSIResponseContainer.getInstance().isRgActive() || this.externalGuidance;
        boolean bl2 = bl & this.rgiDataValid;
        this.logChannel.log(10000000, 262319, bl, this.rgiDataValid);
        if (bl2 != this.combiServiceNotification) {
            if (this.combiService != null) {
                this.logChannel.log(10000000, 262320, bl2);
                this.combiService.updateRgActive(bl2);
                this.combiServiceNotification = bl2;
            } else {
                this.logChannel.log(100000, 262321);
            }
        }
    }

    private static short[] reformatRGIString(short[] sArray) {
        short[] sArray2 = new short[sArray.length + 2];
        sArray2[0] = 220;
        sArray2[1] = (short)sArray.length;
        System.arraycopy((Object)sArray, 0, (Object)sArray2, 2, sArray.length);
        return sArray2;
    }
}

