/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.util;

import de.audi.atip.interapp.StorageNaviKeys;

public class Consts
extends StorageNaviKeys {
    public static final int[] PATH_FUNCTIONCOUNTER_KEYS = new int[]{StorageNaviKeys.NAMESPACE, 7, 0};
    public static final int[] PATH_FUNCTIONCOUNTER_VALUES = new int[]{StorageNaviKeys.NAMESPACE, 7, 1};
    public static final int[] PATH_IGNORE_CALIBRATION = new int[]{StorageNaviKeys.NAMESPACE, 8, 0};
    public static final long COMMAND_TIMEOUT_HIGH = 60000L;
    public static final long COMMAND_TIMEOUT_BASIC = 180000L;
    public static final long COMMAND_TIMEOUT_NONE = -1L;
    public static final long ETA_UPDATE_TIME = 60000L;
    public static final int DESTINATION_TYPE_CENTER = 1;
    public static final int DESTINATION_TYPE_STREET = 2;
    public static final int DESTINATION_TYPE_INTERSECTION = 3;
    public static final int DESTINATION_TYPE_HOUSE_NUMBER = 4;
    public static final int DESTINATION_TYPE_POI = 5;
    public static final int DESTINATION_TYPE_GEOPOS = 6;
    public static final int NAV_DEST_FORM_CURSOR_POS_CHOICE_COUNTRY = 0;
    public static final int NAV_DEST_FORM_CURSOR_POS_CHOICE_CITY = 1;
    public static final int NAV_DEST_FORM_CURSOR_POS_CHOICE_STREET = 2;
    public static final int NAV_DEST_FORM_CURSOR_POS_CHOICE_HOUSENUMBER = 3;
    public static final int NAV_DEST_FORM_CURSOR_POS_CHOICE_POI = 4;
    public static final int NAV_DEST_FORM_CURSOR_POS_CHOICE_START_GUIDANCE = 5;
    public static final int NAV_DEST_FORM_CURSOR_POS_CHOICE_PLACE_IN_MAP = 5;
    public static final int NAV_DEST_FORM_CURSOR_POS_CHOICE_ADD_DESTINATION = 5;
    public static final int NAV_DEST_FORM_CURSOR_POS_CHOICE_GEOPOS = 6;
    public static final int NAV_DEST_FORM_CURSOR_POS_CHOICE_CROSSING = 7;
    public static final int NAV_DEST_FORM_CURSOR_POS_CHOICE_STOP_GUIDANCE = 8;
    public static final int NAV_ROUTEPLAN_CURSOR_POS_START_GUIDANCE = 0;
    public static final int NAV_ROUTEPLAN_CURSOR_POS_STOP_GUIDANCE = 1;
    public static final int NAV_DEST_FORM_DISABLED_ELEMENTS_CHOICE_NO_ELEMENT = 0;
    public static final int NAV_DEST_FORM_DISABLED_ELEMENTS_CHOICE_START_HN_STREET = 1;
    public static final int NAV_DEST_FORM_DISABLED_ELEMENTS_CHOICE_START_HN = 2;
    public static final int NAV_DEST_FORM_DISABLED_ELEMENTS_CHOICE_START = 3;
    public static final int NAV_DEST_UNAMBIGUOUS_SELECTION = 0;
    public static final int NAV_DEST_AMBIGUOUS_SELECTION = 1;
    public static final int NAV_DEST_LIST_SELECTION = 3;
    public static final int NAVGUIDANCESTATE_ACTIVE = 2;
    public static final int NAVGUIDANCESTATE_INACTIVE = 0;
    public static final int ROUTE_CALC_TYPE_FAST = 0;
    public static final int ROUTE_CALC_TYPE_SHORT = 1;
    public static final int ROUTE_CALC_TYPE_MIXED = 2;
    public static final int DONT_AVOID = 0;
    public static final int AVOID = 1;
    public static final int DYNAMIC_RG_ON = 0;
    public static final int DYNAMIC_RG_OFF = 1;
    public static final int MAX_PREVIEWLIST_LENGTH = 4;
    public static final int MAX_LAST_DEST_LIST_LENGTH = 20;
    public static final int MAX_NUMBER_OF_ON_ROAD_DESTINATIONS = 10;
    public static final int MAX_NUMBER_OF_WAYPOINTS = 20;
    public static final int MAX_SPELLER_TEXTFIELD_LENGTH = 128;
    public static final char ROTATION_CHAR = '%';
    public static final int MAX_STORE_SPELLER_TEXTFIELD_LENGTH = 40;
    public static final int LAST_CITY_LIST_OFFSET = -1;
    public static final String PHONE_APP_NAME = "AppPhone";
    public static final int ALTERNATIVE_ROUTE_ON = 0;
    public static final int ALTERNATIVE_ROUTE_OFF = 1;
    public static final int DEMO_MODE_ON = 0;
    public static final int DEMO_MODE_OFF = 1;
    public static final int ALTERNATIVE_ROUTES_COUNT = 3;
    public static final int ANNOUNCEMENT_ON_CALL_ON = 0;
    public static final int ANNOUNCEMENT_ON_CALL_OFF = 1;
    public static final int OFFR_MEM_STATUS_FULL = 2;
    public static final int OFFR_MEM_STATUS_NEARLY_FULL = 1;
    public static final int OFFR_MEM_STATUS_OK = 0;
    public static final int OFFROAD_RECORDING_INACTIVE = 0;
    public static final int OFFROAD_RECORDING_ACTIVE = 1;
    public static final int NAV_OFFR_BT_TRACING_INACTIVE = 0;
    public static final int NAV_OFFR_BT_TRACING_ACTIVE = 1;
    public static final int NAV_OFFR_BT_TRACING_REVERSE_ACTIVE = 2;
    public static final int COMBI_STREETMODE_CURRENTSTREET = 0;
    public static final int COMBI_STREETMODE_TURNTOSTREET = 1;
}

