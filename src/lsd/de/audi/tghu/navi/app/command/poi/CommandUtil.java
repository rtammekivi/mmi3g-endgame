/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.poi;

import de.audi.tghu.navi.app.Navigation;
import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.LIValuelistelement;

public class CommandUtil {
    public static int getIndexForRefinementCriterion(int n, LIValuelist lIValuelist) {
        int n2 = -1;
        switch (n) {
            case 1: {
                n2 = CommandUtil.getIndexForCriteria(2, lIValuelist);
                if (!(n2 != -1 || (n2 = CommandUtil.getIndexForCriteria(11, lIValuelist)) != -1)) {
                    n2 = CommandUtil.getIndexForCriteria(13, lIValuelist);
                }
                break;
            }
            case 2: {
                n2 = CommandUtil.getIndexForCriteria(1, lIValuelist);
                if (!(n2 != -1 || (n2 = CommandUtil.getIndexForCriteria(18, lIValuelist)) != -1)) {
                    n2 = CommandUtil.getIndexForCriteria(16, lIValuelist);
                }
                break;
            }
            case 3: {
                n2 = CommandUtil.getIndexForCriteria(16, lIValuelist);
                break;
            }
            default: {
                Navigation.getLogChannel().log(10000, "CommandUtil#getIndexForRefinementCriterion: unknown refinement criterion: %1", (long)n);
            }
        }
        return n2;
    }

    private static int getIndexForCriteria(int n, LIValuelist lIValuelist) {
        int n2 = -1;
        LIValuelistelement[] lIValuelistelementArray = lIValuelist.getList();
        for (int i = 0; i < lIValuelistelementArray.length; ++i) {
            if (lIValuelistelementArray[i].criteriaNumber == n) {
                n2 = i;
                break;
            }
        }
        return n2;
    }
}

