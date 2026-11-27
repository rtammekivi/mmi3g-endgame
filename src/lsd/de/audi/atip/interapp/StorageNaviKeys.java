/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.interapp;

import de.audi.atip.storage.StorageUtils;

public class StorageNaviKeys {
    public static final int NAMESPACE = StorageUtils.getNamespaceHash("de.audi.tghu.navi.app");
    public static final int NODE_NAV_GUIDANCE = 1;
    public static final int NODE_NAV_ROUTE = 2;
    public static final int NODE_NAV_SETUP = 3;
    public static final int NODE_NAV_STORED = 5;
    public static final int NODE_NAV_MAP = 6;
    public static final int NODE_NAV_FUNCTION_COUNTER = 7;
    public static final int NODE_NAV_OTHER = 8;
    public static final int[] PATH_GUIDANCE_STATUS = new int[]{NAMESPACE, 1, 0};
    public static final int[] PATH_GUIDANCE_INSIDEAREA = new int[]{NAMESPACE, 1, 3};
    public static final int[] PATH_GUIDANCE_TIME = new int[]{NAMESPACE, 1, 2};
    public static final int[] PATH_R_OW = new int[]{NAMESPACE, 2, 0};
    public static final int[] PATH_R_OF = new int[]{NAMESPACE, 2, 1};
    public static final int[] PATH_S_MC = new int[]{NAMESPACE, 3, 0};
    public static final int[] PATH_S_AZ = new int[]{NAMESPACE, 3, 1};
    public static final int[] PATH_S_MM = new int[]{NAMESPACE, 3, 2};
    public static final int[] PATH_S_AR = new int[]{NAMESPACE, 3, 3};
    public static final int[] PATH_S_OR = new int[]{NAMESPACE, 3, 4};
    public static final int[] PATH_S_AI = new int[]{NAMESPACE, 3, 5};
    public static final int[] PATH_S_TMC = new int[]{NAMESPACE, 3, 6};
    public static final int[] PATH_S_3DI = new int[]{NAMESPACE, 3, 7};
    public static final int[] PATH_S_TOPB = new int[]{NAMESPACE, 3, 8};
    public static final int[] PATH_S_GM = new int[]{NAMESPACE, 3, 11};
    public static final int[] PATH_S_ST = new int[]{NAMESPACE, 3, 12};
    public static final int[] PATH_S_TOPP = new int[]{NAMESPACE, 3, 13};
    public static final int[] PATH_S_3DB = new int[]{NAMESPACE, 3, 14};
    public static final int[] PATH_S_POI = new int[]{NAMESPACE, 3, 15};
    public static final int[] PATH_S_POI2 = new int[]{NAMESPACE, 3, 16};
    public static final int[] PATH_M_LC = new int[]{NAMESPACE, 5, 0};
    public static final int[] PATH_M_GSH = new int[]{NAMESPACE, 5, 1};
    public static final int[] PATH_MAP_ZOOM = new int[]{NAMESPACE, 6, 0};
    public static final int[] PATH_MAP_LASTMODE = new int[]{NAMESPACE, 6, 1};
    public static final boolean DEFAULT_GUIDANCE_STATUS = false;
    public static final int DEFAULT_GUIDANCE_INSIDEAREA = -1;
    public static final long DEFAULT_GUIDANCE_TIME = 0L;
    public static final int DEFAULT_ROUTE_GUIDEANCE_STATE = 1;
    public static final int DEFAULT_ROUTE_OPTIONS = 1;
    public static final int DEFAULT_ROUTE_GUIDANCE_VARIANT = 0;
    public static final int DEFAULT_MAP_COLOR = 2;
    public static final int DEFAULT_AUTO_ZOOM = 0;
    public static final int DEFAULT_MAP_ORIENTATION = 2;
    public static final int DEFAULT_MAP_TYPE = 1;
    public static final int DEFAULT_MAP_ADDON = 0;
    public static final boolean DEFAULT_TMC_SYMBOLS = true;
    public static final boolean DEFAULT_3D_ICONS = true;
    public static final boolean DEFAULT_TOP_DESINATIONS = false;
    public static final int[] DEFAULT_POI_CATEGORIES = new int[0];
    public static final int[] DEFAULT_POI_CATEGORY_VISIBLE = new int[0];
    public static final int DEFAULT_HINT_MODE = 1;
    public static final int DEFAULT_ZOOM_LEVEL_INDEX = -1;
    public static final int DEFAULT_ALTERNATIVE_ROUTES = 0;
    public static final String[] DEFAULT_LAST_CITY_HISTORY = new String[0];
    public static final int DEFAULT_AUDIO_PRIO = 0;
}

