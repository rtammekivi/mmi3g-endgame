/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.content;

import de.audi.atip.util.SimpleIntIntMap;
import de.audi.tghu.media.app.ATIPServices;

public class ISO639LanguageMapping {
    private static final int LC_AF = 26209;
    private static final int LC_AR = 29281;
    private static final int LC_AZ = 31329;
    private static final int LC_BE = 25954;
    private static final int LC_BG = 26466;
    private static final int LC_BR = 29282;
    private static final int LC_CA = 24931;
    private static final int LC_CS = 29539;
    private static final int LC_CY = 31075;
    private static final int LC_DA = 24932;
    private static final int LC_DE = 25956;
    private static final int LC_EL = 27749;
    private static final int LC_EN = 28261;
    private static final int LC_EO = 28517;
    private static final int LC_ES = 29541;
    private static final int LC_ET = 29797;
    private static final int LC_EU = 30053;
    private static final int LC_FI = 26982;
    private static final int LC_FO = 28518;
    private static final int LC_FR = 29286;
    private static final int LC_FY = 31078;
    private static final int LC_GA = 24935;
    private static final int LC_GD = 25703;
    private static final int LC_GV = 30311;
    private static final int LC_HE = 25960;
    private static final int LC_HR = 29288;
    private static final int LC_HU = 30056;
    private static final int LC_ID = 25705;
    private static final int LC_IS = 29545;
    private static final int LC_IT = 29801;
    private static final int LC_JA = 24938;
    private static final int LC_KL = 27755;
    private static final int LC_KU = 30059;
    private static final int LC_LA = 24940;
    private static final int LC_LB = 25196;
    private static final int LC_LT = 29804;
    private static final int LC_LV = 30316;
    private static final int LC_MK = 27501;
    private static final int LC_MT = 29805;
    private static final int LC_NL = 27758;
    private static final int LC_NO = 28526;
    private static final int LC_PL = 27760;
    private static final int LC_PT = 29808;
    private static final int LC_RM = 28018;
    private static final int LC_RO = 28530;
    private static final int LC_RU = 30066;
    private static final int LC_SE = 25971;
    private static final int LC_SK = 27507;
    private static final int LC_SL = 27763;
    private static final int LC_SO = 28531;
    private static final int LC_SQ = 29043;
    private static final int LC_SR = 29299;
    private static final int LC_SV = 30323;
    private static final int LC_SW = 30579;
    private static final int LC_TR = 29300;
    private static final int LC_UK = 27509;
    private static final int LC_VI = 26998;
    private static final int LC_YI = 27001;
    private static final int LC_ZH = 26746;
    private static final SimpleIntIntMap map = new SimpleIntIntMap(100);

    public static int getTextID(int n) {
        return map.get(n);
    }

    public static String getText(int n) {
        String string = null;
        int n2 = ISO639LanguageMapping.getTextID(n);
        if (n2 != -1) {
            string = ATIPServices.getHMIService().getText(n2);
        }
        return string;
    }

    public static String languageCodeToString(long l) {
        if (l == 65535L) {
            return "aus";
        }
        char c = (char)(l & 0xFFL);
        char c2 = (char)((l & 0xFF00L) >>> 8);
        return new String(new char[]{c, c2});
    }

    public static int createLanguageCode(char c, char n) {
        int n2 = n;
        n2 <<= 8;
        return n2 += c;
    }

    static {
        map.add(26209, 27001);
        map.add(29281, 27002);
        map.add(31329, 27003);
        map.add(25954, 27004);
        map.add(26466, 27005);
        map.add(29282, 27006);
        map.add(24931, 27007);
        map.add(29539, 27008);
        map.add(31075, 27009);
        map.add(24932, 27010);
        map.add(25956, 27011);
        map.add(27749, 27012);
        map.add(28261, 27013);
        map.add(28517, 27014);
        map.add(29541, 27015);
        map.add(29797, 27016);
        map.add(30053, 27017);
        map.add(26982, 27018);
        map.add(28518, 27019);
        map.add(29286, 27020);
        map.add(31078, 27021);
        map.add(24935, 27022);
        map.add(25703, 27023);
        map.add(30311, 27024);
        map.add(25960, 27025);
        map.add(29288, 27026);
        map.add(30056, 27027);
        map.add(25705, 27028);
        map.add(29545, 27029);
        map.add(29801, 27030);
        map.add(24938, 27031);
        map.add(27755, 27032);
        map.add(30059, 27033);
        map.add(24940, 27034);
        map.add(25196, 27035);
        map.add(29804, 27036);
        map.add(30316, 27037);
        map.add(27501, 27038);
        map.add(29805, 27040);
        map.add(27758, 27040);
        map.add(28526, 27041);
        map.add(27760, 27042);
        map.add(29808, 27043);
        map.add(28018, 27044);
        map.add(28530, 27045);
        map.add(30066, 27046);
        map.add(25971, 27047);
        map.add(27507, 27048);
        map.add(27763, 27049);
        map.add(28531, 27050);
        map.add(29043, 27051);
        map.add(29299, 27052);
        map.add(30323, 27053);
        map.add(30579, 27054);
        map.add(29300, 27055);
        map.add(27509, 27056);
        map.add(26998, 27057);
        map.add(27001, 27058);
        map.add(26746, 27059);
    }
}

