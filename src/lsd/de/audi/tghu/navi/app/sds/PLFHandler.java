/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  de.audi.atip.base.SystemOutLogChannel
 */
package de.audi.tghu.navi.app.sds;

import de.audi.atip.base.SystemOutLogChannel;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sds.GCFConst;
import de.audi.atip.sds.GCFList;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.sds.NaviSDSPOIHandler;
import de.audi.tghu.navi.app.sds.PLFEntry;
import de.audi.tghu.navi.app.sds.POIPLFEntry;
import de.audi.tghu.navi.app.util.Util;
import java.io.BufferedReader;
import java.io.FileReader;
import java.io.IOException;
import java.io.Reader;
import java.util.ArrayList;

class PLFHandler {
    static final int LIST_MODE_NAVI = 0;
    static final int LIST_MODE_POI = 1;
    private LogChannel lc;
    private PLFEntry[] plfContent = null;
    private int plfOrthoCol = 0;
    private int plfPOIIDCol = 0;
    private int plfDirectionCol = 0;
    private int plfDistanceCol = 0;
    private int plfGeoPosCol = 0;
    private int plfPoiCategoryCol = 0;
    private int plfIconIndexCol = 0;
    private char plfContentColSep = (char)59;
    private String plfContentType;
    private String plfCurrentSelection;
    private String curLine;
    private NaviSDSPOIHandler poiHandler;

    PLFHandler(LogChannel logChannel, NaviSDSPOIHandler naviSDSPOIHandler) {
        this.lc = logChannel;
        this.poiHandler = naviSDSPOIHandler;
        this.lc.log((int)10000000, (int)263677);
    }

    private String getPickListEntry(final String s, final int n) {
        this.lc.log(10000000, 263678, s, n);
        if (s == null) {
            this.lc.log(10000, 263679);
            return "";
        }
        if (n < 0) {
            this.lc.log(100000, 263680);
            return "";
        }
        int index = -1;
        int n2 = -1;
        if (n == 1) {
            index = 0;
            n2 = s.indexOf(this.plfContentColSep, index);
        }
        else {
            try {
                for (int i = 0; i < n - 1; ++i) {
                    index = s.indexOf(this.plfContentColSep, index + 1);
                    n2 = s.indexOf(this.plfContentColSep, index + 1);
                }
                ++index;
            }
            catch (final Exception ex) {
                this.lc.log(10000, "getPickListEntry: Columnn %1 not found!", n);
                return "";
            }
        }
        if (index == -1) {
            this.lc.log(10000, "getPickListEntry: Columnn %1 not found!", n);
            return "";
        }
        return (n2 == -1) ? s.substring(index) : s.substring(index, n2);
    }

    private String processOrthoEntry(String string) {
        if (string == null) {
            this.lc.log((int)10000, (int)263681);
            return null;
        }
        String string2 = string;
        if (string2.startsWith((String)"\"")) {
            string2 = string2.substring((int)1);
        }
        if (string2.endsWith((String)"\"")) {
            string2 = string2.substring((int)0, (int)(string2.length() - 1));
        }
        return string2 = Util.beautifyRotatingListEntry((String)string2);
    }

    private PLFEntry[] readPLF(String string, int n) {
        this.lc.log((int)10000000, (int)263682, (Object)string, (long)((long)n));
        if (string == null) {
            this.lc.log((int)10000, (int)263683);
            return null;
        }
        ArrayList arrayList = new ArrayList();
        int n2 = 0;
        try {
            BufferedReader bufferedReader = new BufferedReader((Reader)new FileReader((String)string));
            if (!this.parseHeader((BufferedReader)bufferedReader)) {
                this.lc.log((int)10000, (int)263684, (Object)string);
                return null;
            }
            do {
                this.curLine = this.curLine.trim();
                if (this.curLine.startsWith((String)"#") || this.curLine.length() == 0) {
                    this.lc.log((int)10000000, (int)263685, (Object)this.curLine);
                    continue;
                }
                if (++n2 > 60) {
                    this.lc.log((int)100000, (String)"readPLF: Line %1 reached, rest of file ignored AGAIN!", (long)((long)n2));
                    break;
                }
                this.lc.log((int)10000000, (int)263687, (Object)this.curLine);
                String string2 = this.processOrthoEntry((String)this.getPickListEntry((String)this.curLine, (int)this.plfOrthoCol));
                this.lc.log((int)10000000, (int)263688, (Object)string2);
                String string3 = this.extractPOIID((String)this.getPickListEntry((String)this.curLine, (int)this.plfPOIIDCol));
                this.lc.log((int)10000000, (int)263689, (Object)string3);
                if (n == 0) {
                    arrayList.add((Object)new PLFEntry((String)string2, (String)string3));
                    continue;
                }
                arrayList.add((Object)this.createPOIPLFEntry((String)string2, (String)string3));
            } while ((this.curLine = bufferedReader.readLine()) != null);
            bufferedReader.close();
        }
        catch (IOException iOException) {
            this.lc.log((int)10000, (int)263690, (Object)string);
            return null;
        }
        this.lc.log((int)10000000, (int)263691, (Object)string);
        return (PLFEntry[])(Object)arrayList.toArray(new PLFEntry[arrayList.size()]);
    }

    private String extractPOIID(final String s) {
        if (s == null) {
            return "";
        }
        final int lastIndex = s.lastIndexOf("#");
        final int lastIndex2 = s.lastIndexOf("\"");
        this.lc.log(10000000, 263692, lastIndex, lastIndex2);
        if (lastIndex == -1 || lastIndex2 == -1 || lastIndex >= lastIndex2) {
            return "";
        }
        return s.substring(lastIndex + 1, lastIndex2);
    }

    private PLFEntry createPOIPLFEntry(String string, String string2) {
        String string3 = this.getPickListEntry((String)this.curLine, (int)this.plfDirectionCol);
        this.lc.log((int)10000000, (int)263693, (Object)string3);
        String string4 = this.getPickListEntry((String)this.curLine, (int)this.plfDistanceCol);
        String string5 = this.getPickListEntry((String)this.curLine, (int)this.plfGeoPosCol);
        String string6 = this.getPickListEntry((String)this.curLine, (int)this.plfPoiCategoryCol);
        String string7 = this.getPickListEntry((String)this.curLine, (int)this.plfIconIndexCol);
        this.lc.log((int)10000000, (int)263694, (Object)string7);
        POIPLFEntry pOIPLFEntry = new POIPLFEntry((String)string, (String)string2, (int)this.retrieveInteger((String)string3), (int)this.retrieveInteger((String)string4), (String)string5, (int)this.retrieveInteger((String)string6), (int)this.retrieveInteger((String)string7));
        this.lc.log((int)10000000, (int)263695, (Object)pOIPLFEntry);
        return pOIPLFEntry;
    }

    private int retrieveInteger(String string) {
        int n = 0;
        try {
            n = Integer.parseInt((String)string);
        }
        catch (NumberFormatException numberFormatException) {
            this.lc.log((int)100000, (int)263696);
        }
        return n;
    }

    private void initColIDs() {
        this.plfOrthoCol = -1;
        this.plfPOIIDCol = -1;
        this.plfDirectionCol = -1;
        this.plfDistanceCol = -1;
        this.plfGeoPosCol = -1;
        this.plfPoiCategoryCol = -1;
        this.plfIconIndexCol = -1;
        this.plfContentColSep = (char)255;
    }

    private void checkColSettings() {
        if (this.plfContentColSep == '\u00ff') {
            this.lc.log((int)100000, (int)263697);
            this.plfContentColSep = (char)59;
        }
    }

    private boolean parseHeader(BufferedReader bufferedReader) throws IOException {
        if (!this.findHeaderStart((BufferedReader)bufferedReader)) {
            this.lc.log((int)10000, (int)263698);
            return false;
        }
        this.initColIDs();
        while ((this.curLine = bufferedReader.readLine()) != null) {
            this.curLine = this.curLine.trim();
            if (!this.curLine.startsWith((String)"#") && this.curLine.length() > 0) break;
            if (this.curLine.length() == 0) continue;
            int n = PLFHandler.findKeyValueSeparator((String)this.curLine);
            if (n == -1) {
                this.lc.log((int)100000, (int)263699, (Object)this.curLine);
                continue;
            }
            String string = this.curLine.substring((int)1, (int)n);
            String string2 = this.curLine.substring((int)(n + 1));
            if (string.startsWith((String)"Column")) {
                if (string2.indexOf((String)"Ortho") != -1) {
                    this.plfOrthoCol = Integer.parseInt((String)string.substring((int)6).trim());
                    this.lc.log((int)10000000, (int)263700, (long)((long)this.plfOrthoCol));
                } else if (string2.indexOf((String)"POI_ID") != -1) {
                    this.plfPOIIDCol = Integer.parseInt((String)string.substring((int)6).trim());
                    this.lc.log((int)10000000, (int)263701, (long)((long)this.plfPOIIDCol));
                } else if (string2.indexOf((String)"Direction") != -1) {
                    this.plfDirectionCol = Integer.parseInt((String)string.substring((int)6).trim());
                    this.lc.log((int)10000000, (int)263702, (long)((long)this.plfDirectionCol));
                } else if (string2.indexOf((String)"Distance") != -1) {
                    this.plfDistanceCol = Integer.parseInt((String)string.substring((int)6).trim());
                    this.lc.log((int)10000000, (int)263703, (long)((long)this.plfDistanceCol));
                } else if (string2.indexOf((String)"Geopos") != -1) {
                    this.plfGeoPosCol = Integer.parseInt((String)string.substring((int)6).trim());
                    this.lc.log((int)10000000, (int)263704, (long)((long)this.plfGeoPosCol));
                } else if (string2.indexOf((String)"PoiCategory") != -1) {
                    this.plfPoiCategoryCol = Integer.parseInt((String)string.substring((int)6).trim());
                    this.lc.log((int)10000000, (int)263705, (long)((long)this.plfPoiCategoryCol));
                } else if (string2.indexOf((String)"IconIndex") != -1) {
                    this.plfIconIndexCol = Integer.parseInt((String)string.substring((int)6).trim());
                    this.lc.log((int)10000000, (int)263706, (long)((long)this.plfIconIndexCol));
                }
            } else if (string.equalsIgnoreCase((String)"Separator")) {
                this.plfContentColSep = (char)Integer.decode((String)string2.trim()).intValue();
            } else if (string.trim().startsWith((String)"Content")) {
                this.plfContentType = string2;
                this.lc.log((int)10000000, (int)263707, (Object)this.plfContentType);
            } else if (string.trim().startsWith((String)"CurrentSelection")) {
                this.plfCurrentSelection = GCFConst.removeQuotes((String)string2);
                this.lc.log((int)10000000, (int)263708, (Object)this.plfCurrentSelection);
            }
        }
        this.checkColSettings();
        return true;
    }

    private boolean findHeaderStart(final BufferedReader bufferedReader) throws IOException {
        while ((this.curLine = bufferedReader.readLine()) != null) {
            if (this.curLine.startsWith("#PLF") || this.curLine.startsWith("#SML") || this.curLine.startsWith("#TEF")) {
                return true;
            }
        }
        return false;
    }

    private static int findKeyValueSeparator(final String s) {
        final int index = s.indexOf(32);
        final int index2 = s.indexOf(9);
        final int index3 = s.indexOf(61);
        if (index > -1 && index2 > -1) {
            return Math.max(index3, Math.min(index, index2));
        }
        return Math.max(index3, Math.max(index, index2));
    }

    boolean updatePickList(String string, int n) {
        this.lc.log((int)10000000, (int)263709, (Object)string, (long)((long)n));
        this.plfContent = this.readPLF((String)string, (int)n);
        this.lc.log((int)10000000, (int)263710, (Object)GCFList.arrayToGCFListStr(this.plfContent));
        switch (n) {
            case 0: {
                return this.updateNaviPickList();
            }
            case 1: {
                return this.poiHandler.updatePOIPickList((String)string, this.plfContent, (String)this.plfContentType, (String)this.plfCurrentSelection);
            }
        }
        this.lc.log((int)10000, (int)263711, (long)((long)n));
        return false;
    }

    private boolean updateNaviPickList() {
        ListModelApp listModelApp = Navigation.getModelBank().navSDSPopupList;
        listModelApp.clear();
        if (this.plfContent == null) {
            this.lc.log((int)100000, (int)263712);
            return false;
        }
        int n = this.plfContent.length;
        if (listModelApp.getMaxRows() < n) {
            listModelApp.setMaxRows((int)n);
        }
        int n2 = 0;
        while (n2 < n) {
            PLFEntry pLFEntry = this.plfContent[n2];
            listModelApp.addRow(new ListCell[]{new TextListCell((String)pLFEntry.getOrtho())});
            ++n2;
        }
        return true;
    }

    PLFEntry getPLFEntry(int n) {
        this.lc.log((int)10000000, (int)263713, (long)((long)n));
        PLFEntry pLFEntry = null;
        if (0 <= n && n < this.plfContent.length) {
            pLFEntry = this.plfContent[n];
        } else {
            this.lc.log((int)100000, (int)263714, (long)((long)n));
        }
        return pLFEntry;
    }

    String getPlfCurrentSelection() {
        return this.plfCurrentSelection;
    }

    public static void main(String[] stringArray) {
        String string = "C:\\PCSimulation\\ssspss\\temp\\navi_list_0.sml";
        PLFHandler pLFHandler = new PLFHandler((LogChannel)new SystemOutLogChannel(), null);
        Object[] objectArray = pLFHandler.readPLF((String)string, (int)1);
        System.out.println((String)GCFList.arrayToString(objectArray, (boolean)true));
    }
}

