/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.util;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.Location;

public class ScreenUtil {
    public static final int NAV_DEST_FORM = 0;
    public static final int ADD_DEST_FORM = 1;
    private static LogChannel logChannel = Navigation.getLogChannel();

    public static boolean isNDFScreenType(int n) {
        return Navigation.getModelBank().navDestFormScreenChoice.getValue() == n;
    }

    public static void preScreenNavDestMainForm() {
        logChannel.log(10000000, 263951);
        Navigation.getModelBank().navDestFormScreenChoice.setValue(0);
        Navigation.getModelBank().navDestFormColorChoice.setValue(0);
        Navigation.getModelBank().navRPStageFormFinishedChoice.setValue(0);
        Navigation.getModelBank().navRouteplanDestChoice.setValue(0);
        Navigation.getModelBank().navDestFormSKLayoutChoice.setValue(0);
    }

    public static void preScreenSetupPModeSetPos() {
        logChannel.log(10000000, 263952);
        Navigation.getModelBank().navDestFormScreenChoice.setValue(3);
        Navigation.getModelBank().navDestFormColorChoice.setValue(0);
        Navigation.getModelBank().navRPStageFormFinishedChoice.setValue(0);
        Navigation.getModelBank().navRouteplanDestChoice.setValue(0);
        Navigation.getModelBank().navDestFormSKLayoutChoice.setValue(1);
    }

    public static void preScreenNavAddDestForm() {
        logChannel.log(10000000, 263953);
        Navigation.getModelBank().navDestFormScreenChoice.setValue(1);
        Navigation.getModelBank().navDestFormColorChoice.setValue(0);
        Navigation.getModelBank().navRPStageFormFinishedChoice.setValue(0);
        Navigation.getModelBank().navRouteplanDestChoice.setValue(0);
    }

    public static void preScreenNavRouteplanDestPos() {
        logChannel.log(10000000, 263954);
        Navigation.getModelBank().navDestFormScreenChoice.setValue(-1);
        Navigation.getModelBank().navDestFormColorChoice.setValue(0);
        Navigation.getModelBank().navRPStageFormFinishedChoice.setValue(1);
        Navigation.getModelBank().navRouteplanDestChoice.setValue(1);
        Navigation.getModelBank().navDestFormSKLayoutChoice.setValue(0);
    }

    public static void preScreenNavRouteplanDestForm() {
        logChannel.log(10000000, 263955);
        Navigation.getModelBank().navDestFormScreenChoice.setValue(-1);
        Navigation.getModelBank().navDestFormColorChoice.setValue(0);
        Navigation.getModelBank().navRPStageFormFinishedChoice.setValue(0);
        Navigation.getModelBank().navRouteplanDestChoice.setValue(0);
        Navigation.getModelBank().navDestFormSKLayoutChoice.setValue(0);
    }

    public static void preScreenNavRPStageMain() {
        logChannel.log(10000000, 263956);
        Navigation.getModelBank().navDestFormScreenChoice.setValue(-1);
        Navigation.getModelBank().navDestFormColorChoice.setValue(0);
        Navigation.getModelBank().navRPStageFormFinishedChoice.setValue(0);
        Navigation.getModelBank().navRouteplanDestChoice.setValue(0);
    }

    public static void preScreenNavRPStageForm() {
        logChannel.log(10000000, 263957);
        Navigation.getModelBank().navDestFormScreenChoice.setValue(2);
        Navigation.getModelBank().navDestFormColorChoice.setValue(0);
        Navigation.getModelBank().navRPStageFormFinishedChoice.setValue(0);
        Navigation.getModelBank().navRouteplanDestChoice.setValue(0);
    }

    public static void preScreenNavRPStageDelete() {
        logChannel.log(10000000, 263958);
        Navigation.getModelBank().navDestFormScreenChoice.setValue(-1);
        Navigation.getModelBank().navDestFormColorChoice.setValue(0);
        Navigation.getModelBank().navRPStageFormFinishedChoice.setValue(0);
        Navigation.getModelBank().navRouteplanDestChoice.setValue(0);
    }

    public static void preScreenNavRPStageMove() {
        logChannel.log(10000000, 263959);
        Navigation.getModelBank().navDestFormScreenChoice.setValue(-1);
        Navigation.getModelBank().navDestFormColorChoice.setValue(0);
        Navigation.getModelBank().navRPStageFormFinishedChoice.setValue(0);
        Navigation.getModelBank().navRouteplanDestChoice.setValue(0);
    }

    public static void preScreenAdrEditNavDestForm() {
        logChannel.log(10000000, 263960);
        Navigation.getModelBank().navDestFormScreenChoice.setValue(4);
        Navigation.getModelBank().navDestFormColorChoice.setValue(1);
        Navigation.getModelBank().navRPStageFormFinishedChoice.setValue(0);
        Navigation.getModelBank().navDestFormSKLayoutChoice.setValue(2);
    }

    public static int computeNDFTypeByLocation(Location location) {
        int n = 2;
        if (location == null) {
            return 2;
        }
        int n2 = location.getType();
        if (n2 == 32768) {
            return 5;
        }
        if (!Util.isEmpty(location.getTowncenter())) {
            return 1;
        }
        if (!Util.isEmpty(location.getJunction())) {
            return 3;
        }
        if (!Util.isEmpty(location.getHousenumber())) {
            return 4;
        }
        if (n2 == 124) {
            return 6;
        }
        return 2;
    }

    public static String getNDFScreenDescription() {
        int n = Navigation.getModelBank().navDestFormScreenChoice.getValue();
        int n2 = Navigation.getModelBank().navRPStageFormFinishedChoice.getValue();
        int n3 = Navigation.getModelBank().navRouteplanDestChoice.getValue();
        int n4 = Navigation.getModelBank().navDestFormSKLayoutChoice.getValue();
        int n5 = Navigation.getModelBank().navRouteplanDestinationCountChoice.getValue();
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("navDestFormScreenChoice: ").append(n).append("\n");
        stringBuffer.append("navRPStageFormFinishedChoice: ").append(n2).append("\n");
        stringBuffer.append("navRouteplanDestChoice: ").append(n3).append("\n");
        stringBuffer.append("navDestFormSKLayoutChoice: ").append(n4).append("\n");
        stringBuffer.append("navRouteplanDestinationCountChoice: ").append(n5).append("\n");
        return stringBuffer.toString();
    }
}

