/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;
import org.dsi.ifc.navigation.LISpellerData;
import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteOptions;

public interface DSINavigation
extends DSIGlobal {
    public static final int VERSION_MAJOR = 72;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_AFAMODE = 1;
    public static final int ATTR_AFASPEAKING = 2;
    public static final int ATTR_DISKDATABASEACCESS = 3;
    public static final int ATTR_ETCDEMOMODESTATE = 4;
    public static final int ATTR_ETCLANGUAGE_LOADPROGRESS = 5;
    public static final int ATTR_ETCLANGUAGE_LOADSTATUS = 6;
    public static final int ATTR_ETCMETRICSYSTEM = 7;
    public static final int ATTR_DMLASTDESTINATIONSLIST = 8;
    public static final int ATTR_DMRECENTROUTESLIST = 9;
    public static final int ATTR_LISPISSPELLERACTIVE = 10;
    public static final int ATTR_RGACTIVE = 11;
    public static final int ATTR_RGAIRDISTANCETONEXTDESTINATION = 12;
    public static final int ATTR_RGCURRENTROUTE = 13;
    public static final int ATTR_RGCURRENTROUTEOPTIONS = 14;
    public static final int ATTR_RGCURRENTSTREET = 15;
    public static final int ATTR_RGDIRECTIONTONEXTDESTINATION = 16;
    public static final int ATTR_RGDISTANCETONEXTDESTINATION = 17;
    public static final int ATTR_RGLANERECOMMENDATION = 18;
    public static final int ATTR_RGSTOPPED = 19;
    public static final int ATTR_RGTIMETONEXTDESTINATION = 20;
    public static final int ATTR_RGTURNTOSTREET = 21;
    public static final int ATTR_RGUNFULFILLEDROUTEOPTIONS = 22;
    public static final int ATTR_RGDESTINATIONINFO = 23;
    public static final int ATTR_RGSTREETLIST = 24;
    public static final int ATTR_RGPOIINFO = 25;
    public static final int ATTR_RGNEXTMANEUVER = 26;
    public static final int ATTR_RGBLOCKACTIVE = 27;
    public static final int ATTR_SOPOSPOSITION = 28;
    public static final int ATTR_SOPOSPOSITIONDESCRIPTION = 29;
    public static final int ATTR_SDSCALLSTATUS = 30;
    public static final int ATTR_RRDACTIVE = 31;
    public static final int ATTR_RRDCALCULATIONINFO = 32;
    public static final int ATTR_SOHEIGHT = 33;
    public static final int ATTR_ETCVERSIONINFO = 34;
    public static final int ATTR_RGISTRING = 35;
    public static final int ATTR_AFAREQUESTAUDIO = 36;
    public static final int ATTR_RGDETAILEDSTREETLIST = 37;
    public static final int ATTR_RMPERSISTENTROUTE = 38;
    public static final int ATTR_RGTIMEAFATODESTINATION = 39;
    public static final int ATTR_ETCSENSORDATAREPLAYROUTE = 40;
    public static final int ATTR_ETCSENSORDATAREPLAYGUIDANCE = 41;
    public static final int ATTR_RGCALCULATEDROUTES = 42;
    public static final int ATTR_RGROUTECOSTCHANGEINFORMATION = 43;
    public static final int ATTR_SOPOSPOSITIONCOUNTRYABBREVIATION = 44;
    public static final int ATTR_TRMEMORYUTILIZATION = 45;
    public static final int ATTR_TROPERATINGMODE = 46;
    public static final int ATTR_TRTRACELIST = 47;
    public static final int ATTR_RMROUTELIST = 48;
    public static final int ATTR_RGROUTECALCULATIONSTATE = 49;
    public static final int ATTR_LIISSTREETNAMEFIRSTAVAILABLE = 50;
    public static final int ATTR_LIISSTREETNAMEINCITYAVAILABLE = 51;
    public static final int ATTR_NAVSTATEOFOPERATION = 52;
    public static final int ATTR_NAVMEDIA = 53;
    public static final int ATTR_RGTURNLIST = 54;
    public static final int ATTR_AVAILABLELANGUAGES = 55;
    public static final int ATTR_LANGUAGE = 56;
    public static final int ATTR_DISTANCETONEXTMANEUVER = 57;
    public static final int ATTR_ETCCONFIGBASE = 58;
    public static final int ATTR_CURRENTSEGMENTIDLIST = 59;
    public static final int NAVLANLOADSTATUS_NLS_IDLE = 0;
    public static final int NAVLANLOADSTATUS_NLS_LOADING = 1;
    public static final int NAVLANLOADSTATUS_NLS_SUCCEEDED = 2;
    public static final int NAVLANLOADSTATUS_NLS_FAILED = 3;
    public static final int AFAMODE_AFAMODE_OFF = 0;
    public static final int AFAMODE_AFAMODE_CURRENTGUIDANCEOFF = 1;
    public static final int AFAMODE_AFAMODE_ON = 2;
    public static final int SELCRITDES_RESERVED = 0;
    public static final int SELCRITDES_COUNTRY = 1;
    public static final int SELCRITDES_TOWN = 2;
    public static final int SELCRITDES_STREET = 3;
    public static final int SELCRITDES_JUNCTION = 4;
    public static final int SELCRITDES_HOUSENUMBER = 5;
    public static final int SELCRITDES_ZIP_CODE = 6;
    public static final int SELCRITDES_TELEPHONENUMBER = 8;
    public static final int SELCRITDES_TOWNCENTER = 16;
    public static final int SELCRITDES_ROAD_DISTANCE = 122;
    public static final int SELCRITDES_NAVIGATION_INTERNAL_DATA = 121;
    public static final int SELCRITDES_AIR_DISTANCE = 123;
    public static final int SELCRITDES_GEOGRAPHICAL_POSITION = 124;
    public static final int SELCRITDES_REFINEBYADDITONALCRITERIA = 125;
    public static final int SELCRITDES_REFINEBYINCLUSION = 126;
    public static final int SELCRITDES_REFINEBYASSOCIATION = 127;
    public static final int SELCRITDES_COUNTRYABBREVIATION = 263;
    public static final int SELCRITDES_SUBICONINDEX = 282;
    public static final int SELCRITDES_ICONINDEX = 520;
    public static final int SELCRITDES_MMI_INTERNAL_DATA = 768;
    public static final int SELCRITDES_POI_INDEX = 1279;
    public static final int SELCRITDES_XAC_POI = 1281;
    public static final int SELCRITDES_XAC_POI_MAX = 1455;
    public static final int SELCRITDES_INDEX_TYPE = 4096;
    public static final int SELCRITDES_INDEX_VALUE = 4097;
    public static final int SELCRITDES_POI_INDEX_NAME = 16641;
    public static final int SELCRITDES_POI_INDEX_TYPE = 16642;
    public static final int SELCRITDES_POI = 32768;
    public static final int SELCRITDES_POI_BY_CLASS = 32769;
    public static final int SELCRITDES_POI_BY_CATEGORY = 32770;
    public static final int SELCRITDES_POI_BY_NAME = 32771;
    public static final int SELCRITDES_POI_BY_CHILD = 32772;
    public static final int SELCRITDES_POI_BY_CHILD_CLASS = 32773;
    public static final int SELCRITDES_POI_BY_CHILD_CATEGORY = 32774;
    public static final int SELCRITDES_POI_BY_CHILD_NAME = 32775;
    public static final int SELCRITDES_POI_BY_PHONE = 32776;
    public static final int SELCRITDES_POI_BY_TOP_POI = 32777;
    public static final int SELCRITDES_MAX = 65535;
    public static final int ISLIT_ATTR_UNKNOWN = 0;
    public static final int ISLIT_ATTR_NAME = 1;
    public static final int ISLIT_ATTR_TYPE = 2;
    public static final int ISLIT_ATTR_SUBTYPE = 3;
    public static final int ISLIT_ATTR_COUNTRY = 4;
    public static final int ISLIT_ATTR_CITYNAME = 5;
    public static final int ISLIT_ATTR_HOUSENUMBER = 6;
    public static final int ISLIT_ATTR_STREET = 7;
    public static final int ISLIT_ATTR_POSTALAREA = 8;
    public static final int ISLIT_ATTR_PHONENUMBER = 9;
    public static final int ISLIT_ATTR_FAXNUMBER = 10;
    public static final int ISLIT_ATTR_BRAND = 11;
    public static final int ISLIT_ATTR_TOCOUNTRY = 12;
    public static final int ISLIT_ATTR_FOODTYPE = 13;
    public static final int ISLIT_ATTR_PARKINGTYPE = 14;
    public static final int ISLIT_ATTR_SPECIAL = 15;
    public static final int ISLIT_ATTR_GEOPOS = 16;
    public static final int ISLIT_ATTR_TOCOUNTRYID = 17;
    public static final int ISLIT_ATTR_ONAME = 18;
    public static final int ISLIT_ATTR_PREMIUMTYPE = 19;
    public static final int ISLIT_ATTR_SUPERTYPE = 20;
    public static final int ISLIT_ATTR_ROUTEPATCHEDGEOPOS = 21;
    public static final int ISLIT_ATTR_HTMLFILEREFERENCE = 22;
    public static final int ISLIT_NUMBEROFATTRS = 23;
    public static final int ISLIT_ATTR_ALTROTATIONBIT = 128;
    public static final int DATATYPE_NODATA = 0;
    public static final int DATATYPE_STRING = 1;
    public static final int DATATYPE_U8 = 2;
    public static final int DATATYPE_S8 = 3;
    public static final int DATATYPE_U16 = 4;
    public static final int DATATYPE_S16 = 5;
    public static final int DATATYPE_U32 = 6;
    public static final int DATATYPE_S32 = 7;
    public static final int DATATYPE_E8 = 8;
    public static final int DATATYPE_B8 = 9;
    public static final int DATATYPE_S16_LENGTH10M = 10;
    public static final int DATATYPE_S16_LENGTH100M = 11;
    public static final int DATATYPE_CLOCKTIME = 12;
    public static final int DATATYPE_DATE = 13;
    public static final int DATATYPE_S16_TIMEMINUTES = 14;
    public static final int DATATYPE_S16_SPEEDCMS = 15;
    public static final int DATATYPE_U8_DIRECTIONABSOLUTE = 16;
    public static final int DATATYPE_U8_DIRECTIONRELATIVE = 17;
    public static final int DATATYPE_POSITIONWGS84 = 18;
    public static final int DATATYPE_LOCATIONDESCRIPTION = 19;
    public static final int DATATYPE_S32_LENGTH10M = 20;
    public static final int DATATYPE_CONTAINER = 21;
    public static final int DATATYPE_B16 = 22;
    public static final int DATATYPE_OLDCONTAINER = 23;
    public static final int ROUTE_DESTINATIONTYPE_RESERVED = 0;
    public static final int ROUTE_DESTINATIONTYPE_HARDDESTINATION = 1;
    public static final int ROUTE_DESTINATIONTYPE_SOFTDESTINATION = 2;
    public static final int METRICSYSTEM_RESERVED = 0;
    public static final int METRICSYSTEM_DEFAULT = 1;
    public static final int METRICSYSTEM_KILOMETERS_METERS = 2;
    public static final int METRICSYSTEM_IMPERIAL_GB_MILES_YARDS = 3;
    public static final int METRICSYSTEM_IMPERIAL_US_MILES_FEET = 4;
    public static final int SDSFILETYPE_SDS_FILE_TYPE_SCL = 0;
    public static final int SDSFILETYPE_SDS_FILE_TYPE_SCT = 1;
    public static final int SDSFILETYPE_SDS_FILE_TYPE_SML = 2;
    public static final int SDSFILETYPE_SDS_FILE_TYPE_TEF = 3;
    public static final int SDSFILETYPE_SDS_FILE_TYPE_UNKNOWN = 4;
    public static final int DESTINATIONTYPE_DESTINATION_TYPE_CENTER = 0;
    public static final int DESTINATIONTYPE_DESTINATION_TYPE_CITY = 1;
    public static final int DESTINATIONTYPE_DESTINATION_TYPE_COUNTRY = 2;
    public static final int DESTINATIONTYPE_DESTINATION_TYPE_HOUSENR = 3;
    public static final int DESTINATIONTYPE_DESTINATION_TYPE_LASTDEST = 4;
    public static final int DESTINATIONTYPE_DESTINATION_TYPE_STREET = 5;
    public static final int DESTINATIONTYPE_DESTINATION_TYPE_ZIP = 6;
    public static final int DESTINATIONTYPE_DESTINATION_TYPE_POI = 7;
    public static final int DESTINATIONTYPE_DESTINATION_TYPE_JUNCTION = 8;
    public static final int DESTINATIONTYPE_DESTINATION_TYPE_POI_TYPE = 9;
    public static final int DESTINATIONTYPE_DESTINATION_TYPE_POI_VALUE = 10;
    public static final int DESTINATIONTYPE_DESTINATION_TYPE_STREET_FOR_VICINITY = 11;
    public static final int INPUTTYPE_FULL_WORD = 0;
    public static final int INPUTTYPE_SPELLING = 1;
    public static final int SDSRESULT_NAVI_RESULT_BUSY = 0;
    public static final int SDSRESULT_NAVI_RESULT_ERROR = 1;
    public static final int SDSRESULT_NAVI_RESULT_NO_DVD = 2;
    public static final int SDSRESULT_NAVI_RESULT_OK = 3;
    public static final int SDSRESULT_NAVI_RESULT_TIMEOUT = 4;
    public static final int FILESTATUS_FILE_STATUS_AVAILABLE = 0;
    public static final int FILESTATUS_FILE_STATUS_PROVIDING_NOT_FINISHED = 1;
    public static final int CODINGTYPE_CODING_BASE64 = 0;
    public static final int CODINGTYPE_CODING_HEX = 1;
    public static final int COLUMS_COLUMN_ORTHO = 0;
    public static final int COLUMS_COLUMN_ORTHO_PHONETICS = 1;
    public static final int POIMODE_CURRENT_POSITION = 0;
    public static final int POIMODE_NATIONWIDE = 1;
    public static final int POIMODE_ON_ROUTE = 2;
    public static final int POIMODE_OTHER_TOWN = 3;
    public static final int POIMODE_POI_PHONE_NUMBER = 4;
    public static final int POIMODE_POI_SHORTCUT = 5;
    public static final int POIMODE_STOPOVER_POSITION = 6;
    public static final int POIMODE_TARGET_POSITION = 7;
    public static final int DESTINATIONSET_AMBIGUOUS = 0;
    public static final int DESTINATIONSET_NOT_AMBIGUOUS = 1;
    public static final int DESTINATIONSET_INVALID = 2;
    public static final int ITEMCHECK_ITEM_CHECK_AMBIGUOUS = 0;
    public static final int ITEMCHECK_ITEM_CHECK_HIERARCHICAL = 1;
    public static final int ITEMCHECK_ITEM_CHECK_NOTAMBIGUOUS = 2;
    public static final int ITEMCHECK_ITEM_CHECK_NOTVALID = 3;
    public static final int ITEMCHECK_ITEM_CHECK_INVALIDVALUE = 4;
    public static final int MANEUVERELEMENT_ELEMENT_NOSYMBOL = 0;
    public static final int MANEUVERELEMENT_ELEMENT_NOINFO = 1;
    public static final int MANEUVERELEMENT_ELEMENT_DIRECTIONTODESTINATION = 2;
    public static final int MANEUVERELEMENT_ELEMENT_ARRIVED = 3;
    public static final int MANEUVERELEMENT_ELEMENT_NEARDESTINATION = 4;
    public static final int MANEUVERELEMENT_ELEMENT_ARRIVEDDESTINATIONOFFROAD = 5;
    public static final int MANEUVERELEMENT_ELEMENT_OFFROAD = 6;
    public static final int MANEUVERELEMENT_ELEMENT_OFFMAP = 7;
    public static final int MANEUVERELEMENT_ELEMENT_NOROUTE = 8;
    public static final int MANEUVERELEMENT_ELEMENT_CALCROUTE = 9;
    public static final int MANEUVERELEMENT_ELEMENT_RECALCROUTE = 10;
    public static final int MANEUVERELEMENT_ELEMENT_FOLLOWSTREET = 11;
    public static final int MANEUVERELEMENT_ELEMENT_CHANGELANE = 12;
    public static final int MANEUVERELEMENT_ELEMENT_TURN = 13;
    public static final int MANEUVERELEMENT_ELEMENT_TURNONMAINROAD = 14;
    public static final int MANEUVERELEMENT_ELEMENT_EXITRIGHT = 15;
    public static final int MANEUVERELEMENT_ELEMENT_EXITLEFT = 16;
    public static final int MANEUVERELEMENT_ELEMENT_SERVICEROADRIGHT = 17;
    public static final int MANEUVERELEMENT_ELEMENT_SERVICEROADLEFT = 18;
    public static final int MANEUVERELEMENT_ELEMENT_FORK2 = 19;
    public static final int MANEUVERELEMENT_ELEMENT_FORK3 = 20;
    public static final int MANEUVERELEMENT_ELEMENT_ROUNDABOUTTRSRIGHT = 21;
    public static final int MANEUVERELEMENT_ELEMENT_ROUNDABOUTTRSLEFT = 22;
    public static final int MANEUVERELEMENT_ELEMENT_SQUARETRSRIGHT = 23;
    public static final int MANEUVERELEMENT_ELEMENT_SQUARETRSLEFT = 24;
    public static final int MANEUVERELEMENT_ELEMENT_UTURN = 25;
    public static final int MANEUVERELEMENT_ELEMENT_EXITROUNDABOUTTRSRIGHT = 26;
    public static final int MANEUVERELEMENT_ELEMENT_EXITROUNDABOUTTRSLEFT = 27;
    public static final int MANEUVERELEMENT_ELEMENT_PREPARETURN = 28;
    public static final int MANEUVERELEMENT_ELEMENT_PREPAREROUNDABOUT = 29;
    public static final int MANEUVERELEMENT_ELEMENT_PREPARESQUARE = 30;
    public static final int MANEUVERELEMENT_ELEMENT_PREPAREUTURN = 31;
    public static final int MANEUVERELEMENT_ELEMENT_EXITRIGHTRAMPUP = 32;
    public static final int MANEUVERELEMENT_ELEMENT_EXITRIGHTRAMPDOWN = 33;
    public static final int MANEUVERELEMENT_ELEMENT_SIDESTREET = 129;
    public static final int MANEUVERELEMENT_ELEMENT_PROHIBITEDSIDESTREET = 130;
    public static final int MANEUVERELEMENT_ATTRIBUTE_ENTRYSTREET = 128;
    public static final int MANEUVERELEMENT_ATTRIBUTE_SINGLECARRIAGE = 64;
    public static final int MANEUVERELEMENT_ATTRIBUTE_MULTICARRIAGE = 32;
    public static final int MANEUVERELEMENT_ATTRIBUTE_AUDIBLE = 1;
    public static final int CRITERIANUMBER_CLASS_PARK_AND_REFUEL = 41;
    public static final int CRITERIANUMBER_CATEGORY_PETROLSTATION = 56;
    public static final int CRITERIANUMBER_CATEGORY_MOTORWAYEXIT = 1;
    public static final int CRITERIANUMBER_CATEGORY_NEXT_PETROLSTATION = 101;
    public static final int CRITERIANUMBER_CATEGORY_NEXT_PARKINGLOT = 102;
    public static final int CRITERIANUMBER_CATEGORY_NEXT_RESTSTOP = 103;
    public static final int CRITERIANUMBER_CATEGORY_NEXT_RESTAURANT = 104;
    public static final int CRITERIANUMBER_CATEGORY_NEXT_HOTEL = 105;
    public static final int CRITERIANUMBER_CATEGORY_NEXT_AUDISERVICE = 106;
    public static final int CRITERIANUMBER_CATEGORY_NEXT_RAILROADSTATION = 107;
    public static final int CRITERIANUMBER_CATEGORY_NEXT_AIRPORT = 108;
    public static final int CRITERIANUMBER_CATEGORY_NEXT_HOSPITAL = 109;
    public static final int CRITERIANUMBER_CATEGORY_NEXT_PETROLSTATION_NAR = 120;
    public static final int CRITERIANUMBER_CATEGORY_NEXT_PETROLSTATION_DIESEL_NAR = 121;
    public static final int CRITERIANUMBER_CATEGORY_NEXT_PARKING_NAR = 122;
    public static final int CRITERIANUMBER_CATEGORY_NEXT_RESTAURANT_NAR = 123;
    public static final int CRITERIANUMBER_CATEGORY_NEXT_ACCOMODATION_NAR = 124;
    public static final int CRITERIANUMBER_CATEGORY_NEXT_HOSPITAL_NAR = 125;
    public static final int CRITERIANUMBER_CATEGORY_NEXT_AUDIDEALER_NAR = 126;
    public static final int CRITERIANUMBER_CATEGORY_NEXT_POLICE_NAR = 127;
    public static final int CRITERIANUMBER_CATEGORY_NEXT_ATM_NAR = 128;
    public static final int CRITERIANUMBER_CATEGORY_NEXT_COFFEESHOP_NAR = 129;
    public static final int TBMST_OK = 0;
    public static final int TBMST_UNKNOWN = 1;
    public static final int TBMST_MISSING = 2;
    public static final int TBMST_AMBIGIOUS = 3;
    public static final int TBMST_INCONSISTENT = 4;
    public static final int TBMST_INCOMPLETE = 5;
    public static final int SDSTOPPOICATEGORY_AIRPORT = 0;
    public static final int SDSTOPPOICATEGORY_AUDI_DEALER = 1;
    public static final int SDSTOPPOICATEGORY_CAR_PARK = 2;
    public static final int SDSTOPPOICATEGORY_GAS_STATION = 3;
    public static final int SDSTOPPOICATEGORY_HOSPITAL = 4;
    public static final int SDSTOPPOICATEGORY_HOTEL = 5;
    public static final int SDSTOPPOICATEGORY_RESTAURANT = 6;
    public static final int SDSTOPPOICATEGORY_SERVICE_AREA = 7;
    public static final int SDSTOPPOICATEGORY_TRAIN_STATION = 8;
    public static final int SDSTOPPOICATEGORY_ACCOMODATION_NAR = 9;
    public static final int SDSTOPPOICATEGORY_ATM_NAR = 10;
    public static final int SDSTOPPOICATEGORY_AUDIDEALER_NAR = 11;
    public static final int SDSTOPPOICATEGORY_COFFEESHOP_NAR = 12;
    public static final int SDSTOPPOICATEGORY_HOSPITAL_NAR = 13;
    public static final int SDSTOPPOICATEGORY_PARKING_NAR = 14;
    public static final int SDSTOPPOICATEGORY_PETROLSTATION_DIESEL_NAR = 15;
    public static final int SDSTOPPOICATEGORY_PETROLSTATION_NAR = 16;
    public static final int SDSTOPPOICATEGORY_POLICE_NAR = 17;
    public static final int SDSTOPPOICATEGORY_RESTAURANT_NAR = 18;
    public static final int GUIDANCE_MODE_COMPACT = 0;
    public static final int GUIDANCE_MODE_COMPLETE = 1;
    public static final int GUIDANCE_MODE_OFF = 2;
    public static final int TRACE_RECORDING_MODE_DELETESTART = 0;
    public static final int TRACE_RECORDING_MODE_RESUMESTART = 1;
    public static final int NAV_RESULT_CODE_OK = 0;
    public static final int NAV_RESULT_CODE_NOT_OPERABLE = 1;
    public static final int NAV_RESULT_CODE_ERROR = 2;
    public static final int TRACE_ERROR_NOERROR = 0;
    public static final int TRACE_ERROR_COMMUNICATION = 1;
    public static final int TRACE_ERROR_WRONGTRACEID = 2;
    public static final int TRACE_ERROR_NOTRACEMEMORY = 3;
    public static final int TR_OPERATING_MODE_DEFAULT = 0;
    public static final int TR_OPERATING_MODE_AUTOMATIC = 1;
    public static final int TR_OPERATING_MODE_EQUIDISTANT = 2;
    public static final int TR_OPERATING_MODE_DISABLE = 3;
    public static final int RMID_WAYPOINTROUTES = 0;
    public static final int RMID_ROUTEPLAN = 1;
    public static final int DESTINATION_DATA_TYPE_ALPHA_NUMERIC = 0;
    public static final int DESTINATION_DATA_TYPE_NUMERIC = 1;
    public static final int DESTINATION_DATA_TYPE_UNKNOWN = 2;
    public static final int ROUTECALCULATIONSTATE_IDLE = 0;
    public static final int ROUTECALCULATIONSTATE_CALCULATING = 1;
    public static final int ROUTECALCULATIONSTATE_READY = 2;
    public static final int AFAREPEATSOURCE_NAV_INFO_REPEAT = 0;
    public static final int AFAREPEATSOURCE_MFL_REPEAT = 1;
    public static final int AFAREPEATSOURCE_SDS_REPEAT = 2;
    public static final int AFAREPEATSOURCE_ANNOUNCE_SELECT_ROUTE = 3;
    public static final int NAVSTATEOFOPERATION_UNKNOWN = 0;
    public static final int NAVSTATEOFOPERATION_DISKREQUEST_NOT_ACTIVATED = 1;
    public static final int NAVSTATEOFOPERATION_DISKREQUEST_DAMAGED = 2;
    public static final int NAVSTATEOFOPERATION_DISKREQUEST_EJECT = 3;
    public static final int NAVSTATEOFOPERATION_DISKREQUEST_DISKERROR = 4;
    public static final int NAVSTATEOFOPERATION_FULLY_OPERABLE = 5;
    public static final int NAVSTATEOFOPERATION_NOT_COMPATIBLE = 6;
    public static final int NAVSTATEOFOPERATION_NOT_IDENTICAL_MEDIUM = 7;
    public static final int NAVSTATEOFOPERATION_CHECKING_MEDIUM = 8;
    public static final int POI_ADDITIONAL_FLAG_24H = 1;
    public static final int POI_ADDITIONAL_FLAG_3D = 2;
    public static final int POI_ADDITIONAL_FLAG_PREMIUM = 4;
    public static final int POI_ADDITIONAL_FLAG_DIESEL = 8;
    public static final int POI_SORT_ORDER_NATURAL = 0;
    public static final int POI_SORT_ORDER_ALPHABETICALLY = 1;
    public static final int POI_SORT_ORDER_BY_DISTANCE = 2;
    public static final int DESTINATION_STATUS_AVAILABLE = 0;
    public static final int DESTINATION_STATUS_NAVIGABLE = 1;
    public static final int DESTINATION_STATUS_NOT_AVAILABLE = 2;
    public static final int DESTINATION_STATUS_NOT_DEFINED = 3;
    public static final int DESTINATION_STATUS_NOT_NAVIGABLE = 4;
    public static final int CALCULATION_STATE_NOT_CALCULATED = 0;
    public static final int CALCULATION_STATE_CALCULATING = 1;
    public static final int CALCULATION_STATE_PRELIMINARY_CALCULATED = 2;
    public static final int CALCULATION_STATE_CALCULATED = 3;
    public static final int CALCULATION_STATE_CALCULATION_FAILED = 4;
    public static final short RT_AFAABORT = 1000;
    public static final short RT_AFAREPEAT = 1001;
    public static final short RT_RGSETROUTEGUIDANCEMODE = 1002;
    public static final short RT_AFASETMODE = 1003;
    public static final short RT_ETCSETDEMOMODE = 1004;
    public static final short RT_ETCSETMETRICSYSTEM = 1005;
    public static final short RT_ETCSETDEMOMODESPEED = 1006;
    public static final short RT_DMLASTDESTINATIONSADD = 1007;
    public static final short RT_DMLASTDESTINATIONSDELETEALL = 1008;
    public static final short RT_DMLASTDESTINATIONSDELETE = 1009;
    public static final short RT_DMLASTDESTINATIONSGET = 1010;
    public static final short RT_DMLASTDESTINATIONSREPLACE = 1011;
    public static final short RT_DMRECENTROUTESADD = 1012;
    public static final short RT_DMRECENTROUTESDELETEALL = 1013;
    public static final short RT_DMRECENTROUTESDELETE = 1014;
    public static final short RT_DMRECENTROUTESGET = 1015;
    public static final short RT_DMRECENTROUTESREPLACE = 1016;
    public static final short RT_LIGETSTATE = 1017;
    public static final short RT_LIRESTORESTATE = 1018;
    public static final short RT_LISETCURRENTLD = 1019;
    public static final short RT_LISPADDCHARACTER = 1020;
    public static final short RT_LISPCANCELSPELLER = 1021;
    public static final short RT_LISPDELETEALLCHARACTERS = 1022;
    public static final short RT_LISPREQUESTVALUELIST = 1023;
    public static final short RT_LISPSELECTINPUT = 1024;
    public static final short RT_LISPSELECTLISTITEM = 1025;
    public static final short RT_LISPSETINPUT = 1026;
    public static final short RT_LISPUNDOCHARACTER = 1027;
    public static final short RT_LISTARTMULTICRITERIASPELLER = 1028;
    public static final short RT_LISTARTSPELLER = 1029;
    public static final short RT_RGSETDEFAULTROUTEOPTIONS = 1030;
    public static final short RT_RGSETROUTEOPTIONS = 1031;
    public static final short RT_RGSTARTGUIDANCEROUTE = 1032;
    public static final short RT_RGSTOPGUIDANCE = 1033;
    public static final short RT_RGRESTARTGUIDANCE = 1034;
    public static final short RT_RGSETPOSITION = 1035;
    public static final short RT_LIGETCURRENTSTATE = 1036;
    public static final short RT_POISETCONTEXT = 1037;
    public static final short RT_POISTARTSPELLERALONGROUTE = 1038;
    public static final short RT_POIGETDETAILS = 1039;
    public static final short RT_POISELECTSELECTIONCRITERIA = 1040;
    public static final short RT_GETDETAILSFORLD = 1041;
    public static final short RT_SDSFILEFROMDBIDGET = 1042;
    public static final short RT_SDSFILEGET = 1043;
    public static final short RT_SDSFILEINFO = 1044;
    public static final short RT_SDSFILESTATUS = 1045;
    public static final short RT_SDSFILEWAIT = 1046;
    public static final short RT_SDSSETPOIMODE = 1047;
    public static final short RT_SDSSETDESTINATION = 1048;
    public static final short RT_SDSSETPOIATTRIBUTE = 1049;
    public static final short RT_RRDSTARTCALCULATION = 1050;
    public static final short RT_RRDSTOPCALCULATION = 1051;
    public static final short RT_RGDETOURSET = 1052;
    public static final short RT_RGDETOURREMOVE = 1053;
    public static final short RT_LIGETLOCATIONDESCRIPTIONTRANSFORM = 1054;
    public static final short RT_RMMAKEROUTEPERSISTENT = 1055;
    public static final short RT_SDSNAVIINFO = 1056;
    public static final short RT_POISETSORTORDER = 1057;
    public static final short RT_POISETSORTORDER2 = 1058;
    public static final short RT_RRDSTARTCALCULATIONFORVALUELIST = 1059;
    public static final short RT_AUDIOTRIGGER = 1060;
    public static final short RT_RGCALCULATEROUTE = 1061;
    public static final short RT_RGSTARTGUIDANCECALCULATEDROUTE = 1062;
    public static final short RT_LITRYBESTMATCH = 1063;
    public static final short RT_ETCGETCOUNTRYABBREVIATION = 1064;
    public static final short RT_SDSPOISHORTCUTSET = 1065;
    public static final short RT_RRDSTARTCALCULATIONFORPOSITION = 1066;
    public static final short RT_SDSABORT = 1067;
    public static final short RT_TRSTARTTRACERECORDING = 1068;
    public static final short RT_TRSTOPTRACERECORDING = 1069;
    public static final short RT_TRSTORETRACE = 1070;
    public static final short RT_TRRENAMETRACE = 1071;
    public static final short RT_TRDELETETRACE = 1072;
    public static final short RT_TRDELETEALLTRACES = 1073;
    public static final short RT_TRSTARTGUIDANCE = 1074;
    public static final short RT_TRRESTARTGUIDANCEAFTERREBOOT = 1075;
    public static final short RT_RMROUTEADD = 1076;
    public static final short RT_RMROUTEDELETE = 1077;
    public static final short RT_RMROUTEDELETEALL = 1078;
    public static final short RT_RMROUTEGET = 1079;
    public static final short RT_RMROUTERENAME = 1080;
    public static final short RT_SDSNAVIDESTINATIONDATATYPEGET = 1081;
    public static final short RT_SETLANGUAGE = 1082;
    public static final short RT_CREATEEXPORTFILE = 1083;
    public static final short RT_IMPORTFILE = 1084;
    public static final short RT_LANGUAGESPELLABLECHARACTERS = 1085;
    public static final short RT_ENABLERGSTREETLIST = 1086;
    public static final short RT_ENABLERGDETAILEDSTREETLIST = 1087;
    public static final short RT_ENABLERGPOIINFO = 1088;
    public static final short RT_SDSSCRIPTFILEGET = 1089;
    public static final short RT_SDSDESTINATIONGET = 1090;
    public static final short RP_RGSETROUTEGUIDANCEMODERESULT = 2000;
    public static final short RP_DMLASTDESTINATIONSGETRESULT = 2001;
    public static final short RP_DMRECENTROUTESGETRESULT = 2002;
    public static final short RP_DMRESULT = 2003;
    public static final short RP_LIGETSTATERESULT = 2004;
    public static final short RP_LIRESULT = 2005;
    public static final short RP_LISPUPDATESPELLERRESULT = 2006;
    public static final short RP_LICURRENTSTATE = 2007;
    public static final short RP_LIVALUELIST = 2008;
    public static final short RP_POIGETDETAILSRESULT = 2009;
    public static final short RP_POIVALUELIST = 2010;
    public static final short RP_SDSFILEFROMDBIDGETRESULT = 2011;
    public static final short RP_SDSFILEINFORESULT = 2012;
    public static final short RP_SDSFILESTATUSRESULT = 2013;
    public static final short RP_SDSSETPOIMODERESULT = 2014;
    public static final short RP_SDSSETDESTINATIONRESULT = 2015;
    public static final short RP_SDSSETPOIATTRIBUTERESULT = 2016;
    public static final short RP_SOSATELLITES = 2017;
    public static final short RP_LIGETLOCATIONDESCRIPTIONTRANSFORMRESULT = 2018;
    public static final short RP_RMMAKEROUTEPERSISTENTRESULT = 2019;
    public static final short RP_LITRYBESTMATCHRESULT = 2020;
    public static final short RP_ETCGETCOUNTRYABBREVIATIONRESULT = 2021;
    public static final short RP_SDSPOISHORTCUTSETRESULT = 2022;
    public static final short RP_TRSTARTTRACERECORDINGRESULT = 2023;
    public static final short RP_TRSTOPTRACERECORDINGRESULT = 2024;
    public static final short RP_TRSTORETRACERESULT = 2025;
    public static final short RP_TRRENAMETRACERESULT = 2026;
    public static final short RP_TRDELETETRACERESULT = 2027;
    public static final short RP_TRDELETEALLTRACESRESULT = 2028;
    public static final short RP_TRRESTARTGUIDANCEAFTERREBOOTRESULT = 2029;
    public static final short RP_RMROUTEADDRESULT = 2030;
    public static final short RP_RMROUTEDELETERESULT = 2031;
    public static final short RP_RMROUTEDELETEALLRESULT = 2032;
    public static final short RP_RMROUTEGETRESULT = 2033;
    public static final short RP_RMROUTERENAMERESULT = 2034;
    public static final short RP_SDSNAVIDESTINATIONDATATYPEGETRESULT = 2035;
    public static final short RP_UPDATECREATEEXPORTFILE = 2036;
    public static final short RP_UPDATEIMPORTFILE = 2037;
    public static final short RP_LANGUAGESPELLABLECHARACTERSRESULT = 2038;
    public static final short RP_RGNOTPOSSIBLE = 2039;
    public static final short RP_SDSSCRIPTFILEGETRESULT = 2040;
    public static final short RP_SDSDESTINATIONGETRESULT = 2041;

    public void afaAbort() throws DSINonFatalException, DSIFatalException;

    public void afaRepeat(boolean var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void rgSetRouteGuidanceMode(int var1) throws DSINonFatalException, DSIFatalException;

    public void afaSetMode(int var1) throws DSINonFatalException, DSIFatalException;

    public void etcSetDemoMode(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void etcSetMetricSystem(int var1) throws DSINonFatalException, DSIFatalException;

    public void etcSetDemoModeSpeed(long var1) throws DSINonFatalException, DSIFatalException;

    public void dmLastDestinationsAdd(Location var1, String var2) throws DSINonFatalException, DSIFatalException;

    public void dmLastDestinationsDeleteAll() throws DSINonFatalException, DSIFatalException;

    public void dmLastDestinationsDelete(long var1) throws DSINonFatalException, DSIFatalException;

    public void dmLastDestinationsGet(long var1) throws DSINonFatalException, DSIFatalException;

    public void dmLastDestinationsReplace(long var1, Location var3, String var4) throws DSINonFatalException, DSIFatalException;

    public void dmRecentRoutesAdd(Route var1, String var2) throws DSINonFatalException, DSIFatalException;

    public void dmRecentRoutesDeleteAll() throws DSINonFatalException, DSIFatalException;

    public void dmRecentRoutesDelete(long var1) throws DSINonFatalException, DSIFatalException;

    public void dmRecentRoutesGet(long var1) throws DSINonFatalException, DSIFatalException;

    public void dmRecentRoutesReplace(long var1, Route var3, String var4) throws DSINonFatalException, DSIFatalException;

    public void liGetState() throws DSINonFatalException, DSIFatalException;

    public void liRestoreState(LISpellerData var1) throws DSINonFatalException, DSIFatalException;

    public void liSetCurrentLD(Location var1) throws DSINonFatalException, DSIFatalException;

    public void lispAddCharacter(String var1) throws DSINonFatalException, DSIFatalException;

    public void lispCancelSpeller() throws DSINonFatalException, DSIFatalException;

    public void lispDeleteAllCharacters() throws DSINonFatalException, DSIFatalException;

    public void lispRequestValueList(String var1, boolean var2) throws DSINonFatalException, DSIFatalException;

    public void lispSelectInput() throws DSINonFatalException, DSIFatalException;

    public void lispSelectListItem(long var1) throws DSINonFatalException, DSIFatalException;

    public void lispSetInput(String var1, boolean var2) throws DSINonFatalException, DSIFatalException;

    public void lispUndoCharacter() throws DSINonFatalException, DSIFatalException;

    public void liStartMultiCriteriaSpeller(int var1, int var2, boolean var3, boolean var4, boolean var5) throws DSINonFatalException, DSIFatalException;

    public void liStartSpeller(int var1, boolean var2, boolean var3, boolean var4) throws DSINonFatalException, DSIFatalException;

    public void rgSetDefaultRouteOptions(RouteOptions var1) throws DSINonFatalException, DSIFatalException;

    public void rgSetRouteOptions(RouteOptions var1) throws DSINonFatalException, DSIFatalException;

    public void rgStartGuidanceRoute(Route var1) throws DSINonFatalException, DSIFatalException;

    public void rgStopGuidance() throws DSINonFatalException, DSIFatalException;

    public void rgRestartGuidance() throws DSINonFatalException, DSIFatalException;

    public void rgSetPosition(Location var1) throws DSINonFatalException, DSIFatalException;

    public void liGetCurrentState() throws DSINonFatalException, DSIFatalException;

    public void poiSetContext(Location var1) throws DSINonFatalException, DSIFatalException;

    public void poiStartSpellerAlongRoute(int var1, long var2, long var4) throws DSINonFatalException, DSIFatalException;

    public void poiGetDetails(long var1) throws DSINonFatalException, DSIFatalException;

    public void poiSelectSelectionCriteria(long var1) throws DSINonFatalException, DSIFatalException;

    public void getDetailsForLD(Location var1) throws DSINonFatalException, DSIFatalException;

    public void sdsFileFromDBIDGet(int var1, String[] var2, String var3, String var4, int var5) throws DSINonFatalException, DSIFatalException;

    public void sdsFileGet(int var1, int var2, int var3, String var4, String var5) throws DSINonFatalException, DSIFatalException;

    public void sdsFileInfo(int var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void sdsFileStatus() throws DSINonFatalException, DSIFatalException;

    public void sdsFileWait() throws DSINonFatalException, DSIFatalException;

    public void sdsSetPoiMode(int var1) throws DSINonFatalException, DSIFatalException;

    public void sdsSetDestination(int var1, String var2, int var3, String var4, int var5) throws DSINonFatalException, DSIFatalException;

    public void sdsSetPoiAttribute(int var1, String var2, short var3) throws DSINonFatalException, DSIFatalException;

    public void rrdStartCalculation(String var1, long var2) throws DSINonFatalException, DSIFatalException;

    public void rrdStopCalculation() throws DSINonFatalException, DSIFatalException;

    public void rgDetourSet(long var1) throws DSINonFatalException, DSIFatalException;

    public void rgDetourRemove() throws DSINonFatalException, DSIFatalException;

    public void liGetLocationDescriptionTransform(Location var1) throws DSINonFatalException, DSIFatalException;

    public void rmMakeRoutePersistent(Route var1) throws DSINonFatalException, DSIFatalException;

    public void sdsNaviInfo() throws DSINonFatalException, DSIFatalException;

    public void poiSetSortOrder(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void poiSetSortOrder2(int var1) throws DSINonFatalException, DSIFatalException;

    public void rrdStartCalculationForValueList(LIValuelist var1) throws DSINonFatalException, DSIFatalException;

    public void audioTrigger() throws DSINonFatalException, DSIFatalException;

    public void rgCalculateRoute(Route var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void rgStartGuidanceCalculatedRoute(int var1) throws DSINonFatalException, DSIFatalException;

    public void liTryBestMatch(short var1, ADBEntry var2, short var3) throws DSINonFatalException, DSIFatalException;

    public void etcGetCountryAbbreviation(String var1) throws DSINonFatalException, DSIFatalException;

    public void sdsPoiShortcutSet(int var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void rrdStartCalculationForPosition(String[] var1) throws DSINonFatalException, DSIFatalException;

    public void sdsAbort() throws DSINonFatalException, DSIFatalException;

    public void trStartTraceRecording(int var1) throws DSINonFatalException, DSIFatalException;

    public void trStopTraceRecording() throws DSINonFatalException, DSIFatalException;

    public void trStoreTrace(String var1) throws DSINonFatalException, DSIFatalException;

    public void trRenameTrace(long var1, String var3) throws DSINonFatalException, DSIFatalException;

    public void trDeleteTrace(long var1) throws DSINonFatalException, DSIFatalException;

    public void trDeleteAllTraces() throws DSINonFatalException, DSIFatalException;

    public void trStartGuidance(long var1, RouteOptions var3) throws DSINonFatalException, DSIFatalException;

    public void trRestartGuidanceAfterReboot() throws DSINonFatalException, DSIFatalException;

    public void rmRouteAdd(int var1, Route var2, String var3) throws DSINonFatalException, DSIFatalException;

    public void rmRouteDelete(int var1, long var2) throws DSINonFatalException, DSIFatalException;

    public void rmRouteDeleteAll(int var1) throws DSINonFatalException, DSIFatalException;

    public void rmRouteGet(int var1, long var2) throws DSINonFatalException, DSIFatalException;

    public void rmRouteRename(int var1, long var2, String var4) throws DSINonFatalException, DSIFatalException;

    public void sdsNaviDestinationDataTypeGet() throws DSINonFatalException, DSIFatalException;

    public void setLanguage(String var1) throws DSINonFatalException, DSIFatalException;

    public void createExportFile(String var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void importFile(String var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void languageSpellableCharacters(String var1) throws DSINonFatalException, DSIFatalException;

    public void enableRgStreetList(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void enableRgDetailedStreetList(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void enableRgPoiInfo(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void sdsScriptFileGet(int var1, String var2) throws DSINonFatalException, DSIFatalException;

    public void sdsDestinationGet(int var1) throws DSINonFatalException, DSIFatalException;
}

