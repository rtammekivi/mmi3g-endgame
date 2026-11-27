/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.poi;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.poi.POIContextManager;

public class POISetSortOrderCommand
extends Command {
    public static final int SORT_ORDER_ALPHABETICAL = 0;
    public static final int SORT_ORDER_NATURAL = 1;
    public static final int SORT_ORDER_BY_DISTANCE = 2;
    private int sortOrder;

    public POISetSortOrderCommand(int n) {
        this.sortOrder = n;
    }

    public static POISetSortOrderCommand sortOrderByRefinementCriterion(int n) {
        int n2 = POISetSortOrderCommand.computeRefinementDependentSortOrder(n);
        return new POISetSortOrderCommand(n2);
    }

    public static POISetSortOrderCommand sortOrderBySelectionCriterion(int n) {
        int n2 = POISetSortOrderCommand.computeSelectionCriterionDependentSortOrder(n);
        return new POISetSortOrderCommand(n2);
    }

    public void execute() {
        try {
            Command.logChannel.log(1000000, 262661, (Object)POISetSortOrderCommand.sortOrderToString(this.sortOrder));
            Navigation.getInstance().getDSINav().poiSetSortOrder(this.getMappedSortOrder());
            this.getCommandList().commandFinished();
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    private static int computeRefinementDependentSortOrder(int n) {
        int n2;
        switch (n) {
            case 1: {
                n2 = 0;
                break;
            }
            case 3: {
                n2 = 2;
                break;
            }
            default: {
                n2 = POISetSortOrderCommand.computeContextDependentSortOrder();
            }
        }
        return n2;
    }

    private static int computeSelectionCriterionDependentSortOrder(int n) {
        int n2;
        switch (n) {
            case 32769: {
                n2 = 1;
                break;
            }
            case 32770: 
            case 32771: 
            case 32774: 
            case 32776: {
                n2 = 0;
                break;
            }
            case 32777: {
                n2 = 2;
                break;
            }
            default: {
                n2 = POISetSortOrderCommand.computeContextDependentSortOrder();
            }
        }
        return n2;
    }

    private static int computeContextDependentSortOrder() {
        int n;
        switch (POIContextManager.getInstance().getCurrentContext().getPOIInputType()) {
            case 4: 
            case 5: 
            case 6: 
            case 9: 
            case 10: {
                n = 2;
                break;
            }
            default: {
                n = 0;
            }
        }
        return n;
    }

    private boolean getMappedSortOrder() {
        if (this.sortOrder == 0) {
            return false;
        }
        return true;
    }

    public static String sortOrderToString(int n) {
        String string;
        switch (n) {
            case 0: {
                string = "ALPHABETICA";
                break;
            }
            case 1: {
                string = "NATURAL";
                break;
            }
            case 2: {
                string = "BY_DISTANCE";
                break;
            }
            default: {
                string = "UNKNOWN";
            }
        }
        return string;
    }
}

