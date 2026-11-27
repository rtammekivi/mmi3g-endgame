/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.slidinglist.poi;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.slidinglist.poi.DistanceDifferentiationRow;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.PosPosition;

public class DistanceUtil {
    public static void updateRRDfor(DistanceDifferentiationRow distanceDifferentiationRow, int n) {
        if (distanceDifferentiationRow != null) {
            if (n >= 0) {
                distanceDifferentiationRow.setRRDDistance(n);
            } else {
                Navigation.getLogChannel().log(10000000, 263946);
                PosPosition posPosition = Util.getVehiclePosition();
                int n2 = distanceDifferentiationRow.getLongitude();
                int n3 = distanceDifferentiationRow.getLatitude();
                int n4 = Util.computeAirDistance(posPosition.longitude, posPosition.latitude, n2, n3);
                distanceDifferentiationRow.setAirDistance(n4);
            }
        } else {
            Navigation.getLogChannel().log(100000, 263947);
        }
    }
}

