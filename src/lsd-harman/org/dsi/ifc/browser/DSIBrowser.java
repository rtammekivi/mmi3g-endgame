/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.browser;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSIBrowser
extends DSIGlobal {
    public static final int VERSION_MAJOR = 4;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_BROWSERSTATE = 1;
    public static final int ATTR_PAGETITLE = 2;
    public static final int ATTR_ACTIVEURL = 3;
    public static final int ATTR_ZOOMFACTOR = 4;
    public static final int ATTR_AVAILABLEMEDIALIST = 5;
    public static final int ATTR_CURRMEDIUM = 6;
    public static final int PREFERENCE_ACCESSKEYFOCUSONLYSUBMITRESET = 1;
    public static final int PREFERENCE_ALLOWHTTPANDHTTPS = 2;
    public static final int PREFERENCE_ANIMATEIMAGE = 3;
    public static final int PREFERENCE_ANIMATIONIMAGEMAXLOOPS = 4;
    public static final int PREFERENCE_AUTOLOADIMAGE = 5;
    public static final int PREFERENCE_AUTOSETFOCUS = 6;
    public static final int PREFERENCE_BLINKLIMITTIME = 7;
    public static final int PREFERENCE_BLINKOFFPERIOD = 8;
    public static final int PREFERENCE_BLINKONPERIOD = 9;
    public static final int PREFERENCE_BLOCKQUOTEMARGIN_BOTTOM = 10;
    public static final int PREFERENCE_BLOCKQUOTEMARGIN_LEFT = 11;
    public static final int PREFERENCE_BLOCKQUOTEMARGIN_RIGHT = 12;
    public static final int PREFERENCE_BLOCKQUOTEMARGIN_TOP = 13;
    public static final int PREFERENCE_CSSDISABLES = 14;
    public static final int PREFERENCE_CSSMEDIATYPES = 15;
    public static final int PREFERENCE_CACHEEXPIREPERIOD = 16;
    public static final int PREFERENCE_CACHEMODE = 17;
    public static final int PREFERENCE_CACHEPROTECTINMEMORYCRISIS = 18;
    public static final int PREFERENCE_CANVASMARGINHEIGHT = 19;
    public static final int PREFERENCE_CANVASMARGINWIDTH = 20;
    public static final int PREFERENCE_CONTENTPARSERMAXSTAYTIME = 21;
    public static final int PREFERENCE_COOKIEMODE = 22;
    public static final int PREFERENCE_DNSMAXCACHEENTRIES = 23;
    public static final int PREFERENCE_DNSMAXRETRY = 24;
    public static final int PREFERENCE_DNSPORT = 25;
    public static final int PREFERENCE_DNSPRIMARY = 26;
    public static final int PREFERENCE_DNSRETRYINTERVAL = 27;
    public static final int PREFERENCE_DNSSECONDARY = 28;
    public static final int PREFERENCE_DAYSTOEXPIREVISITS = 29;
    public static final int PREFERENCE_DEFAULTSTYLESHEET = 30;
    public static final int PREFERENCE_DELETEIMAGEBOUND = 31;
    public static final int PREFERENCE_DISABLEFILEP = 32;
    public static final int PREFERENCE_DISPLAYCOMPACT = 33;
    public static final int PREFERENCE_DISPLAYIMAGE = 34;
    public static final int PREFERENCE_DISPLAYTABLE = 35;
    public static final int PREFERENCE_EDITORMAXSTAYTIMEBG = 36;
    public static final int PREFERENCE_EDITORMAXSTAYTIMEFG = 37;
    public static final int PREFERENCE_ENABLECLIENTPULL = 38;
    public static final int PREFERENCE_ENABLEEMBED = 39;
    public static final int PREFERENCE_ENABLEFRAMESET = 40;
    public static final int PREFERENCE_ENABLEIECOMPATDOM = 41;
    public static final int PREFERENCE_ENABLEIFRAME = 42;
    public static final int PREFERENCE_ENABLETABINDEX = 43;
    public static final int PREFERENCE_FITINTOPANE = 44;
    public static final int PREFERENCE_FOCUSOUTLINEWIDTH = 45;
    public static final int PREFERENCE_FOCUSOUTLINEWIDTHFORCONTROL = 46;
    public static final int PREFERENCE_FOCUSOUTLINEWIDTHFORIFRAME = 47;
    public static final int PREFERENCE_FRAMESETTHUMBNAIL = 48;
    public static final int PREFERENCE_HTTPCONNECTTIMEOUT = 49;
    public static final int PREFERENCE_HTTPKEEPALIVETIMEOUT = 50;
    public static final int PREFERENCE_HTTPMAXSTREAMS = 51;
    public static final int PREFERENCE_HTTPPORT = 52;
    public static final int PREFERENCE_HTTPREQTIMEOUT = 53;
    public static final int PREFERENCE_HTTPRSPTIMEOUT = 54;
    public static final int PREFERENCE_HTTPSPORT = 55;
    public static final int PREFERENCE_I18NARCHLANGSET = 56;
    public static final int PREFERENCE_I18NAUTODETECTLANGSET = 57;
    public static final int PREFERENCE_I18NREQUESTEDCHARSET = 58;
    public static final int PREFERENCE_IMAGERECTALT = 59;
    public static final int PREFERENCE_IMAGERESIZEALGORITHM = 60;
    public static final int PREFERENCE_INCREMENTALREFLOW = 61;
    public static final int PREFERENCE_INHIBITLINEOVERLAP = 62;
    public static final int PREFERENCE_JAVASCRIPTADJUSTTIME = 63;
    public static final int PREFERENCE_KEEPRESIZEDIMAGE = 64;
    public static final int PREFERENCE_KINSOKU = 65;
    public static final int PREFERENCE_L1CONTENTSIZE = 66;
    public static final int PREFERENCE_L1ENTRIES = 67;
    public static final int PREFERENCE_L1TOTALSIZE = 68;
    public static final int PREFERENCE_L2CONTENTSIZE = 69;
    public static final int PREFERENCE_L2ENTRIES = 70;
    public static final int PREFERENCE_L2TOTALSIZE = 71;
    public static final int PREFERENCE_LISTMARKERPADDING = 72;
    public static final int PREFERENCE_LOADPAGEASIS = 73;
    public static final int PREFERENCE_MAG = 74;
    public static final int PREFERENCE_MAXACTIVEDECODERS = 75;
    public static final int PREFERENCE_MAXCOOKIESPERDOMAIN = 76;
    public static final int PREFERENCE_MAXHISTORIES = 77;
    public static final int PREFERENCE_MAXIMAGEDELAYTIME = 78;
    public static final int PREFERENCE_MAXIMAGEHEIGHT = 79;
    public static final int PREFERENCE_MAXIMAGEWIDTH = 80;
    public static final int PREFERENCE_MAXLENPERCOOKIE = 81;
    public static final int PREFERENCE_MAXPAGEAUTH = 82;
    public static final int PREFERENCE_MAXPIXELSPERDECODEDPIXELMAP = 83;
    public static final int PREFERENCE_MAXPIXELSPERIMAGE = 84;
    public static final int PREFERENCE_MAXPROXYAUTH = 85;
    public static final int PREFERENCE_MAXREDIRECT = 86;
    public static final int PREFERENCE_MAXREQUESTBODY = 87;
    public static final int PREFERENCE_MAXREQUESTHEADER = 88;
    public static final int PREFERENCE_MAXSTREAMS = 89;
    public static final int PREFERENCE_MAXTOTALCONTENTSSIZE = 90;
    public static final int PREFERENCE_MAXTOTALCOOKIES = 91;
    public static final int PREFERENCE_MAXVISITS = 92;
    public static final int PREFERENCE_MINIMAGEDELAYTIME = 93;
    public static final int PREFERENCE_MINSLEEPTIMEINNETWORKING = 94;
    public static final int PREFERENCE_MULTIPLESELECTDEFAULTSIZE = 95;
    public static final int PREFERENCE_NAVIGATORLANGUAGE = 96;
    public static final int PREFERENCE_NAVIGATORPLATFORM = 97;
    public static final int PREFERENCE_NAVIGATORUSERAGENT = 98;
    public static final int PREFERENCE_NOPROXYHOSTS = 99;
    public static final int PREFERENCE_NOTIFYINCLERROR = 100;
    public static final int PREFERENCE_NOTIFYSTREAMSTATE = 101;
    public static final int PREFERENCE_OMISSIVEINTERPRETATION = 102;
    public static final int PREFERENCE_PDCONFIG = 103;
    public static final int PREFERENCE_PAGEMAKERMAXSTAYTIME = 104;
    public static final int PREFERENCE_PIXELMAPPROTECTINMEMORYCRISIS = 105;
    public static final int PREFERENCE_PRIORITYOVERMETAHTTPEQUIV_CACHE_CONTROL = 106;
    public static final int PREFERENCE_PRIORITYOVERMETAHTTPEQUIV_REFRESH = 107;
    public static final int PREFERENCE_PROGRESSIVEONLYDISPLAYED = 108;
    public static final int PREFERENCE_PROXYHTTPPORT = 109;
    public static final int PREFERENCE_PROXYHTTPSPORT = 110;
    public static final int PREFERENCE_PROXYHOST = 111;
    public static final int PREFERENCE_REMEMBERFORMVALUE = 112;
    public static final int PREFERENCE_RUNJAVASCRIPT = 113;
    public static final int PREFERENCE_SSLVERSION = 114;
    public static final int PREFERENCE_SCRIPTDISABLES = 115;
    public static final int PREFERENCE_SENDCOOKIE = 116;
    public static final int PREFERENCE_SENDPROXYKEEPALIVE = 117;
    public static final int PREFERENCE_SENDREFERER = 118;
    public static final int PREFERENCE_SINGLESELECTDEFAULTSIZE = 119;
    public static final int PREFERENCE_SPLITBLTTHRESHOLD = 120;
    public static final int PREFERENCE_STARTPAGE = 121;
    public static final int PREFERENCE_TABORDER = 122;
    public static final int PREFERENCE_TABWIDTH = 123;
    public static final int PREFERENCE_TABLELAYOUT = 124;
    public static final int PREFERENCE_TEXTMAG = 125;
    public static final int PREFERENCE_TEXTAREACOLS = 126;
    public static final int PREFERENCE_TEXTAREAROWS = 127;
    public static final int PREFERENCE_UTF8ENCODEDURL = 128;
    public static final int PREFERENCE_USEHTTP11OVERPROXY = 129;
    public static final int PREFERENCE_USEHTTP11PIPELINE = 130;
    public static final int PREFERENCE_USEPROXY = 131;
    public static final int PREFERENCE_USERSTYLESHEET = 132;
    public static final int PREFERENCE_WAITDECODEIMAGE = 133;
    public static final int PREFERENCE_WAITSTARTMARQUEE = 134;
    public static final int PREFERENCE_WAPMARQUEESPEEDFAST = 135;
    public static final int PREFERENCE_WAPMARQUEESPEEDNORMAL = 136;
    public static final int PREFERENCE_WAPMARQUEESPEEDSLOW = 137;
    public static final int PREFERENCE_WINDOWINHERITS = 138;
    public static final int PREFERENCE_WINDOWINHERITSX = 139;
    public static final int PREFERENCE_WORDWRAP = 140;
    public static final int SCROLLDIRECTION_LEFT = 0;
    public static final int SCROLLDIRECTION_RIGHT = 1;
    public static final int SCROLLDIRECTION_UP = 2;
    public static final int SCROLLDIRECTION_DOWN = 3;
    public static final int SCROLLDIRECTION_LEFT_UP = 4;
    public static final int SCROLLDIRECTION_LEFT_DOWN = 5;
    public static final int SCROLLDIRECTION_RIGHT_UP = 6;
    public static final int SCROLLDIRECTION_RIGHT_DOWN = 7;
    public static final int SCROLLDIRECTION_PAGE_DOWN = 8;
    public static final int SCROLLDIRECTION_PAGE_UP = 9;
    public static final int SCROLLDIRECTION_PAGE_BOTTOM = 10;
    public static final int SCROLLDIRECTION_PAGE_TOP = 11;
    public static final int SCROLLDIRECTION_STOP_SCROLLING = 12;
    public static final int BROWSERMODE_DAB = 0;
    public static final int BROWSERMODE_MMS = 1;
    public static final int BROWSERMODE_HANDBOOK = 2;
    public static final int BUTTON_BACK = 0;
    public static final int BUTTON_FORWARD = 1;
    public static final int BUTTON_HOME = 2;
    public static final int BUTTON_CANCEL = 3;
    public static final int BUTTON_RELOAD = 4;
    public static final int ERROR_SYSREAD = 0;
    public static final int ERROR_OTHER = 1;
    public static final int BUTTONSTATE_ACTIVE = 0;
    public static final int BUTTONSTATE_INACTIVE = 1;
    public static final int BROWSERSTATE_LOADING = 0;
    public static final int BROWSERSTATE_IDLE = 1;
    public static final int BROWSERSTATE_NOT_FOUND = 2;
    public static final int BROWSERSTATE_SUSPENDED = 3;
    public static final int BROWSERSTATE_FORMATTING = 4;
    public static final int BROWSERSTATE_CONNECTING = 5;
    public static final int BROWSERSTATE_COMPLETE = 6;
    public static final int RETURNCODE_OK = 0;
    public static final int RETURNCODE_STARTUPFAILURE = 1;
    public static final int MEDIUM_HDD = 0;
    public static final int MEDIUM_SCD = 1;
    public static final int MEDIUM_DVD = 2;
    public static final int MEDIUM_USB = 3;
    public static final int MEDIUM_SD_LEFT = 4;
    public static final int MEDIUM_SD_RIGHT = 5;
    public static final int MEDIUM_INTERNET = 6;
    public static final int MEDIUM_RADIO = 7;
    public static final int MEDIUM_CDC = 8;
    public static final int MEDIUMSTATE_AVAILABLE = 0;
    public static final int MEDIUMSTATE_NOTAVAILABLE = 1;
    public static final int MEDIUMSTATE_ACCESSIBLE = 2;
    public static final int MEDIUMSTATE_NOTACCESSIBLE = 3;
    public static final short RT_CANCELLOADING = 1000;
    public static final short RT_FOLLOWLINK = 1001;
    public static final short RT_GETPREFERENCE = 1002;
    public static final short RT_GOBACK = 1003;
    public static final short RT_GOFORWARD = 1004;
    public static final short RT_GOTOHOMEURL = 1005;
    public static final short RT_LOADURL = 1006;
    public static final short RT_NEXTFOCUS = 1007;
    public static final short RT_PREVIOUSFOCUS = 1008;
    public static final short RT_SCROLL = 1009;
    public static final short RT_RELOADURL = 1010;
    public static final short RT_SETPREFERENCE = 1011;
    public static final short RT_STARTBROWSER = 1012;
    public static final short RT_STOPBROWSER = 1013;
    public static final short RT_ZOOM = 1014;
    public static final short RT_DELHISTORY = 1015;
    public static final short RT_SUSPENDBROWSER = 1016;
    public static final short RT_RESUMEBROWSER = 1017;
    public static final short RT_SETLANGUAGE = 1018;
    public static final short RT_SETMEDIUM = 1019;
    public static final short RP_UPDATEPREFERENCE = 2000;
    public static final short RP_STARTBROWSER = 2001;
    public static final short RP_UPDATEBUTTONSTATE = 2002;
    public static final short RP_UPDATEERROR = 2003;

    public void cancelLoading() throws DSINonFatalException, DSIFatalException;

    public void followLink() throws DSINonFatalException, DSIFatalException;

    public void getPreference(int var1) throws DSINonFatalException, DSIFatalException;

    public void goBack() throws DSINonFatalException, DSIFatalException;

    public void goForward() throws DSINonFatalException, DSIFatalException;

    public void gotoHomeUrl() throws DSINonFatalException, DSIFatalException;

    public void loadUrl(String var1) throws DSINonFatalException, DSIFatalException;

    public void nextFocus(long var1) throws DSINonFatalException, DSIFatalException;

    public void previousFocus(long var1) throws DSINonFatalException, DSIFatalException;

    public void scroll(int var1, long var2) throws DSINonFatalException, DSIFatalException;

    public void reloadUrl() throws DSINonFatalException, DSIFatalException;

    public void setPreference(int var1, int var2, String var3) throws DSINonFatalException, DSIFatalException;

    public void startBrowser(String var1) throws DSINonFatalException, DSIFatalException;

    public void stopBrowser() throws DSINonFatalException, DSIFatalException;

    public void zoom(int var1) throws DSINonFatalException, DSIFatalException;

    public void delHistory() throws DSINonFatalException, DSIFatalException;

    public void suspendBrowser() throws DSINonFatalException, DSIFatalException;

    public void resumeBrowser() throws DSINonFatalException, DSIFatalException;

    public void setLanguage(String var1) throws DSINonFatalException, DSIFatalException;

    public void setMedium(int var1) throws DSINonFatalException, DSIFatalException;
}

