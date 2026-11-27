/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.poi;

import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.li.AddressInputManager;
import de.audi.tghu.navi.app.li.sc.POISpellerContext;
import de.audi.tghu.navi.app.li.sc.SpellerContext;
import de.audi.tghu.navi.app.util.LocationFormatter;
import org.dsi.ifc.navigation.Location;

public class POIContext {
    public static final int POI_NONE = -1;
    public static final int POI_TEL = 0;
    public static final int POI_NAME = 1;
    public static final int POI_FILTER = 2;
    public static final int POI_CITY = 3;
    public static final int POI_DEST = 4;
    public static final int POI_AR = 5;
    public static final int POI_POS = 6;
    public static final int POI_NAT = 7;
    public static final int POI_AFTER_CITY = 8;
    public static final int POI_TOP = 9;
    public static final int POI_PETROL = 10;
    public static final int POI_SETUP = 11;
    public static final int POI_GOOGLE = 12;
    private int contextID;
    private boolean active;
    private int poiInputType;
    private String countryAbbreviation;
    private DistanceContainer distanceContainer;

    public POIContext(int n) {
        this.contextID = n;
        this.distanceContainer = new DistanceContainer(this);
    }

    public void reset() {
        NaviModelBank naviModelBank = Navigation.getModelBank();
        if (this.contextID == 0) {
            switch (this.poiInputType) {
                case 9: {
                    naviModelBank.navMemPOIFoundSlidingList.clear();
                    break;
                }
                case 12: {
                    naviModelBank.navPOIGoogleResultsList.clear();
                    break;
                }
                default: {
                    naviModelBank.navDestPOIClassCatListSlidingList.clear();
                    naviModelBank.navDestPOIClassNameinputListSlidingList.clear();
                    break;
                }
            }
        } else if (this.contextID == 1) {
            naviModelBank.navMemPetrolStationFoundAlongRouteList.clear();
            naviModelBank.navMemPetrolStationFoundVicinityList.clear();
        } else if (this.contextID == 2) {
            naviModelBank.navSDSPOINameList.clear();
        }
        this.active = false;
        this.poiInputType = -1;
        this.countryAbbreviation = null;
        this.distanceContainer.resetDistances();
    }

    public boolean isActive() {
        return this.active;
    }

    public void setActive(boolean bl) {
        this.active = bl;
    }

    public int getPOIInputType() {
        return this.poiInputType;
    }

    public void setPOIInputType(int n, String string) {
        Navigation.getLogChannel().log(10000000, 263539, (Object)string, (long)n);
        this.poiInputType = n;
        this.countryAbbreviation = string;
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.navDestPOIClassCatAllEntriesAvailableChoice.setValue(0);
        switch (n) {
            case 5: {
                Navigation.getLogChannel().log(100000, 263540, (long)n);
                naviModelBank.navDestPoiClassSearchEnabledChoice.setValue(0);
                naviModelBank.navDestPoiClassCatSearchEnabledChoice.setValue(0);
                naviModelBank.navDestPoiClassCatListSearchEnabledChoice.setValue(0);
                break;
            }
            case 4: 
            case 6: {
                Navigation.getLogChannel().log(100000, 263541, (long)n);
                naviModelBank.navDestPoiClassSearchEnabledChoice.setValue(0);
                naviModelBank.navDestPoiClassCatSearchEnabledChoice.setValue(0);
                naviModelBank.navDestPoiClassCatListSearchEnabledChoice.setValue(1);
                break;
            }
            default: {
                naviModelBank.navDestPoiClassSearchEnabledChoice.setValue(1);
                naviModelBank.navDestPoiClassCatSearchEnabledChoice.setValue(1);
                naviModelBank.navDestPoiClassCatListSearchEnabledChoice.setValue(1);
            }
        }
    }

    public String getCountryAbbreviation() {
        return this.countryAbbreviation;
    }

    public Location getPOIContext() {
        POISpellerContext pOISpellerContext = (POISpellerContext)AddressInputManager.getInstance().getSpellerStack().getActiveSC();
        return pOISpellerContext.getPOIContext();
    }

    public void setPOIContext(Location location) {
        POISpellerContext pOISpellerContext = (POISpellerContext)AddressInputManager.getInstance().getSpellerStack().getActiveSC();
        pOISpellerContext.setPOIContext(location);
    }

    public Location getSelectedPOILocation() {
        POISpellerContext pOISpellerContext = (POISpellerContext)AddressInputManager.getInstance().getSpellerStack().getActiveSC();
        return pOISpellerContext.getSelectedPOILocation();
    }

    public void setSelectedPOILocation(Location location) {
        POISpellerContext pOISpellerContext = (POISpellerContext)AddressInputManager.getInstance().getSpellerStack().getActiveSC();
        pOISpellerContext.setSelectedPOILocation(location);
    }

    public void setChildrenAvailable(boolean bl) {
        POISpellerContext pOISpellerContext = (POISpellerContext)AddressInputManager.getInstance().getSpellerStack().getActiveSC();
        pOISpellerContext.setChildrenAvailable(bl);
    }

    public boolean hasChildren() {
        POISpellerContext pOISpellerContext = (POISpellerContext)AddressInputManager.getInstance().getSpellerStack().getActiveSC();
        return pOISpellerContext.hasChildren();
    }

    public boolean isParentChildInputActive() {
        SpellerContext spellerContext = AddressInputManager.getInstance().getSpellerStack().getActiveSC();
        int n = spellerContext == null ? 0 : spellerContext.getContextID();
        return n == 5;
    }

    public DistanceContainer getDistanceContainer() {
        return this.distanceContainer;
    }

    public void setContextID(int n) {
        this.contextID = n;
    }

    public int getContextID() {
        return this.contextID;
    }

    public String toString() {
        String string;
        switch (this.contextID) {
            case 0: {
                string = "CTX_DEFAULT";
                break;
            }
            case 1: {
                string = "CTX_PETROL";
                break;
            }
            case 2: {
                string = "CTX_SDS";
                break;
            }
            default: {
                string = "CTX_UNKNOWN";
            }
        }
        return string;
    }

    public String printStatus() {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append(this).append('\n');
        stringBuffer.append("active: ").append(this.active).append('\n');
        stringBuffer.append("poiInputType: ").append(this.poiInputType).append('\n');
        stringBuffer.append("poiContext: ").append(LocationFormatter.formatLocationShort(this.getPOIContext())).append('\n');
        stringBuffer.append("selectedPOILocation: ").append(LocationFormatter.formatLocationShort(this.getSelectedPOILocation())).append('\n');
        stringBuffer.append("childrenAvailable: ").append(this.hasChildren()).append('\n');
        stringBuffer.append("parentChildInputActive: ").append(this.isParentChildInputActive()).append('\n');
        stringBuffer.append("distanceContainer: ").append(this.distanceContainer.printStatus()).append('\n');
        return stringBuffer.toString();
    }

    public static class DistanceContainer {
        private POIContext context;
        private int listType;
        private int[] distances;

        private DistanceContainer(POIContext pOIContext) {
            this.context = pOIContext;
            if (pOIContext.getContextID() == 0) {
                this.distances = new int[20];
            }
            this.resetDistances();
        }

        private void resetDistances() {
            if (this.distances != null) {
                for (int i = 0; i < this.distances.length; ++i) {
                    this.distances[i] = -1;
                }
            }
        }

        public int getDistance(int n) {
            int n2 = -1;
            if (this.distances != null && 0 <= n && n < this.distances.length) {
                n2 = this.distances[n];
            }
            return n2;
        }

        public void storeRRDDistances(int[] nArray) {
            if (this.distances != null) {
                for (int i = 0; i < this.distances.length && i < nArray.length; ++i) {
                    this.distances[i] = nArray[i];
                }
            }
        }

        public POIContext getPOIContext() {
            return this.context;
        }

        public int getListType() {
            return this.listType;
        }

        public void setListType(int n) {
            this.listType = n;
            this.resetDistances();
        }

        public String toString() {
            return "ctx: " + this.context + " | listType: " + this.listType;
        }

        public String printStatus() {
            StringBuffer stringBuffer = new StringBuffer();
            stringBuffer.append(this).append('\n');
            if (this.distances != null) {
                for (int i = 0; i < this.distances.length; ++i) {
                    stringBuffer.append('\t').append(i).append(": ").append(this.distances[i]).append('\n');
                }
            }
            return stringBuffer.toString();
        }
    }
}

