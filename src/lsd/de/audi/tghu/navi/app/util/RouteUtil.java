/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.util;

import de.audi.atip.hmi.model.IconCell;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.util.LocationFormatter;
import de.audi.tghu.navi.app.util.Title;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteDestination;

public class RouteUtil {
    public static String formatRoute(Route route, String string) {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("Route: ").append(string).append('\n');
        if (route != null) {
            stringBuffer.append("index: ").append(route.getIndexOfCurrentDestination()).append(", length: ").append(RouteUtil.getRouteLength(route)).append('\n');
            RouteDestination[] routeDestinationArray = route.getRoutelist();
            if (routeDestinationArray != null && routeDestinationArray.length > 0) {
                for (int i = 0; i < routeDestinationArray.length; ++i) {
                    stringBuffer.append("Destination #").append(i).append(':').append('\n');
                    stringBuffer.append(LocationFormatter.formatLocation(routeDestinationArray[i].getRouteLocation(), "\t"));
                    stringBuffer.append("---10");
                }
            } else {
                stringBuffer.append("empty10");
            }
        } else {
            stringBuffer.append("empty10");
        }
        return stringBuffer.toString();
    }

    public static String formatRouteShort(Route route) {
        StringBuffer stringBuffer = new StringBuffer();
        if (route != null) {
            stringBuffer.append("index: ").append(route.getIndexOfCurrentDestination()).append(", length: ").append(RouteUtil.getRouteLength(route)).append('\n');
            RouteDestination[] routeDestinationArray = route.getRoutelist();
            if (routeDestinationArray != null && routeDestinationArray.length > 0) {
                for (int i = 0; i < routeDestinationArray.length; ++i) {
                    stringBuffer.append('\t').append("Destination #").append(i).append(": ");
                    stringBuffer.append(LocationFormatter.formatLocationShort(routeDestinationArray[i].getRouteLocation()));
                    stringBuffer.append('\n');
                }
            } else {
                stringBuffer.append("empty10");
            }
        } else {
            stringBuffer.append("empty10");
        }
        return stringBuffer.toString();
    }

    public static int getRouteLength(Route route) {
        int n = 0;
        try {
            n = route.getRoutelist().length;
        }
        catch (Exception exception) {
            Navigation.getLogChannel().log(100000, 263961, (Object)exception.getMessage());
        }
        return n;
    }

    public static int getIndexOfCurrentDestination(Route route) {
        int n = -1;
        try {
            n = (int)route.getIndexOfCurrentDestination();
        }
        catch (Exception exception) {
            Navigation.getLogChannel().log(100000, "RouteUtil#getIndexOfCurrentDestination() - failed to determine index: %1", (Object)exception.getMessage());
        }
        return n;
    }

    public static boolean isRouteNavigable(Route route) {
        int n = RouteUtil.getRouteLength(route);
        boolean bl = n > 0;
        for (int i = 0; i < n; ++i) {
            Location location = route.getDestinationAtPosition(i).getRouteLocation();
            bl &= location.isNavigable();
        }
        return bl;
    }

    public static Location getFinalDestination(Route route) {
        Location location = null;
        int n = RouteUtil.getRouteLength(route);
        if (n > 0) {
            location = route.getDestinationAtPosition(n - 1).getRouteLocation();
        }
        return location;
    }

    public static Location getCurrentDestination(Route route) {
        int n = RouteUtil.getIndexOfCurrentDestination(route);
        int n2 = RouteUtil.getRouteLength(route);
        Location location = null;
        if (0 <= n && n < n2) {
            location = route.getDestinationAtPosition(n).getRouteLocation();
        }
        return location;
    }

    public static void fillRouteListModel(ListModelApp listModelApp, boolean bl, boolean bl2) {
        Route route = RouteManager.getInstance().getRoute((int)0);
        if (route == null) {
            Navigation.getLogChannel().log((int)10000, (int)263962);
            return;
        }
        RouteDestination[] routeDestinationArray = route.getRoutelist();
        int n = 0;
        int n2 = routeDestinationArray.length;
        if (!bl) {
            n = (int)route.getIndexOfCurrentDestination();
        }
        if (!bl2) {
            n2 = (int)route.getIndexOfCurrentDestination();
        }
        if (n < 0 || n2 < 0 || n > n2) {
            return;
        }
        listModelApp.beginTransaction();
        listModelApp.setMaxRows((int)routeDestinationArray.length);
        listModelApp.clear();
        for (int i = n2 - 1; i >= n; --i) {
            boolean bl3 = i < routeDestinationArray.length - 1;
            Title title = new Title((Location)routeDestinationArray[i].getRouteLocation(), (boolean)true);
            IntegerListCell integerListCell = new IntegerListCell((int)(bl3 ? 1 : 0));
            TextListCell textListCell = new TextListCell((String)Integer.toString((int)(i + 1)));
            TextListCell textListCell2 = new TextListCell((String)title.getDefaultTitle());
            IntegerListCell integerListCell2 = null;
            IconCell iconCell = null;
            if (title.hasIcon()) {
                int n3 = Util.resolvePOIIconRessourceID((int)title.getIconIndex(), (int)title.getSubIndex());
                if (n3 != -1) {
                    iconCell = new IconCell((int)n3);
                } else {
                    Navigation.getLogChannel().log((int)10000000, (String)"RouteUtil#fillRouteListModel() - failed to resolve icon for %1", (Object)title);
                }
            }
            if (iconCell != null) {
                integerListCell2 = new IntegerListCell((int)(bl3 ? 3 : 2));
            } else {
                integerListCell2 = new IntegerListCell((int)(bl3 ? 1 : 0));
            }
            ListCell[] listCellArray = new ListCell[]{integerListCell, textListCell, textListCell2, integerListCell2, iconCell};
            listModelApp.addRow(listCellArray);
        }
        listModelApp.endTransaction();
    }
}

