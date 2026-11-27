/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.combi.CombiConnector;
import de.audi.tghu.hmi.view.combi.CombiScreen;
import de.audi.tghu.hmi.view.combi.CombiUtil;

public class CombiSignConverter {
    private static final String[] specialSignSetVersion1 = new String[39];
    private static final String[] specialSignSetVersion2;

    public static String convertSign(int n) {
        if (0 < n && n < 39) {
            CombiConnector combiConnector = CombiScreen.getCombiConnector();
            if (combiConnector != null && combiConnector.getSignSetVersion() == 2) {
                return specialSignSetVersion2[n];
            }
            return specialSignSetVersion1[n];
        }
        CombiUtil.getLogChannel().log(10000, "CombiSignConverter#convertSign - sign %1 is not defined!", (long)n);
        return specialSignSetVersion2[0];
    }

    static {
        CombiSignConverter.specialSignSetVersion1[0] = "";
        CombiSignConverter.specialSignSetVersion1[1] = "\ue000";
        CombiSignConverter.specialSignSetVersion1[2] = "\ue001";
        CombiSignConverter.specialSignSetVersion1[3] = "\ue002";
        CombiSignConverter.specialSignSetVersion1[4] = "\ue003";
        CombiSignConverter.specialSignSetVersion1[5] = "\ue004";
        CombiSignConverter.specialSignSetVersion1[6] = "\ue005";
        CombiSignConverter.specialSignSetVersion1[7] = "\ue006";
        CombiSignConverter.specialSignSetVersion1[8] = "\ue006";
        CombiSignConverter.specialSignSetVersion1[9] = "\ue008";
        CombiSignConverter.specialSignSetVersion1[10] = "\ue009";
        CombiSignConverter.specialSignSetVersion1[11] = null;
        CombiSignConverter.specialSignSetVersion1[12] = null;
        CombiSignConverter.specialSignSetVersion1[13] = "\ue01c";
        CombiSignConverter.specialSignSetVersion1[14] = "\ue01d";
        CombiSignConverter.specialSignSetVersion1[15] = "\ue01e";
        CombiSignConverter.specialSignSetVersion1[16] = null;
        CombiSignConverter.specialSignSetVersion1[17] = ">";
        CombiSignConverter.specialSignSetVersion1[18] = null;
        CombiSignConverter.specialSignSetVersion1[19] = null;
        CombiSignConverter.specialSignSetVersion1[20] = null;
        CombiSignConverter.specialSignSetVersion1[21] = null;
        CombiSignConverter.specialSignSetVersion1[22] = null;
        CombiSignConverter.specialSignSetVersion1[23] = null;
        CombiSignConverter.specialSignSetVersion1[24] = null;
        CombiSignConverter.specialSignSetVersion1[25] = null;
        CombiSignConverter.specialSignSetVersion1[26] = null;
        CombiSignConverter.specialSignSetVersion1[27] = null;
        CombiSignConverter.specialSignSetVersion1[28] = null;
        CombiSignConverter.specialSignSetVersion1[29] = "-";
        CombiSignConverter.specialSignSetVersion1[30] = "+";
        CombiSignConverter.specialSignSetVersion1[31] = "#";
        CombiSignConverter.specialSignSetVersion1[32] = "#";
        CombiSignConverter.specialSignSetVersion1[33] = "#";
        CombiSignConverter.specialSignSetVersion1[34] = "#";
        CombiSignConverter.specialSignSetVersion1[35] = "#";
        CombiSignConverter.specialSignSetVersion1[36] = "#";
        CombiSignConverter.specialSignSetVersion1[37] = "#";
        CombiSignConverter.specialSignSetVersion1[38] = "#";
        specialSignSetVersion2 = new String[39];
        CombiSignConverter.specialSignSetVersion2[0] = "";
        CombiSignConverter.specialSignSetVersion2[1] = "\ue000";
        CombiSignConverter.specialSignSetVersion2[2] = "\ue001";
        CombiSignConverter.specialSignSetVersion2[3] = "\ue002";
        CombiSignConverter.specialSignSetVersion2[4] = "\ue003";
        CombiSignConverter.specialSignSetVersion2[5] = "\ue004";
        CombiSignConverter.specialSignSetVersion2[6] = "\ue005";
        CombiSignConverter.specialSignSetVersion2[7] = "\ue006";
        CombiSignConverter.specialSignSetVersion2[8] = "\ue007";
        CombiSignConverter.specialSignSetVersion2[9] = "\ue008";
        CombiSignConverter.specialSignSetVersion2[10] = "\ue009";
        CombiSignConverter.specialSignSetVersion2[11] = "\ue01a";
        CombiSignConverter.specialSignSetVersion2[12] = "\ue01b";
        CombiSignConverter.specialSignSetVersion2[13] = "\ue01c";
        CombiSignConverter.specialSignSetVersion2[14] = "\ue01d";
        CombiSignConverter.specialSignSetVersion2[15] = "\ue01e";
        CombiSignConverter.specialSignSetVersion2[16] = "\ue01f";
        CombiSignConverter.specialSignSetVersion2[17] = "\ue020";
        CombiSignConverter.specialSignSetVersion2[18] = "\ue021";
        CombiSignConverter.specialSignSetVersion2[19] = "\ue022";
        CombiSignConverter.specialSignSetVersion2[20] = "\ue024";
        CombiSignConverter.specialSignSetVersion2[21] = "\ue025";
        CombiSignConverter.specialSignSetVersion2[22] = "\ue026";
        CombiSignConverter.specialSignSetVersion2[23] = "\ue027";
        CombiSignConverter.specialSignSetVersion2[24] = "\ue028";
        CombiSignConverter.specialSignSetVersion2[25] = "\ue029";
        CombiSignConverter.specialSignSetVersion2[26] = "\ue02a";
        CombiSignConverter.specialSignSetVersion2[27] = "\ue02b";
        CombiSignConverter.specialSignSetVersion2[28] = "\ue02c";
        CombiSignConverter.specialSignSetVersion2[29] = "\ue02d";
        CombiSignConverter.specialSignSetVersion2[30] = "\ue02e";
        CombiSignConverter.specialSignSetVersion2[31] = "\ue02f";
        CombiSignConverter.specialSignSetVersion2[32] = "\ue034";
        CombiSignConverter.specialSignSetVersion2[33] = "\ue039";
        CombiSignConverter.specialSignSetVersion2[34] = "\ue043";
        CombiSignConverter.specialSignSetVersion2[35] = "\ue044";
        CombiSignConverter.specialSignSetVersion2[36] = "\ue045";
        CombiSignConverter.specialSignSetVersion2[37] = "\ue046";
        CombiSignConverter.specialSignSetVersion2[38] = "\ue047";
    }
}

