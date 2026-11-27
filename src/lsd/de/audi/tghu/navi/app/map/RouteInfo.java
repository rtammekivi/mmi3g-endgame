// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app.map;

import de.audi.atip.hmi.model.ListRow;
import org.dsi.ifc.tmc.TmcMessageExt;
import de.audi.tghu.navi.app.util.LocationFormatter;
import org.dsi.ifc.navigation.NavPoiInfo;
import de.audi.atip.interapp.icon.ExtRenderingInfo;
import org.dsi.ifc.navigation.ManeuverElement;
import org.dsi.ifc.navigation.TurnListElement;
import de.audi.tghu.navi.app.util.Util;
import de.audi.tghu.navi.app.util.TextUtil;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.model.IconCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.util.AdaptiveDateMetrics;
import java.util.Date;
import de.audi.atip.metrics.DateMetric;
import java.util.ArrayList;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.app.AppNaviTextConstants;
import de.audi.atip.interapp.icon.RenderingInfo;
import de.audi.tghu.navi.app.map.GUIInterface;
import de.audi.tghu.navi.app.map.Map;
import de.audi.tghu.navi.app.map.MapConsts;
import de.audi.tghu.navi.app.map.NaviInterface;

class RouteInfo implements MapConsts, AppNaviTextConstants
{
    private static RouteInfo sInstance;
    private final ListModelApp mMixedList;
    private final LabelModelApp mMixedListLocation;
    private boolean mRGActive;
    private boolean mShowMixedList;
    private int mNoListAnimation;
    private long mDestDistance;
    private int mLastTurnListLength;
    private MixedListRow[] mTurnListLine;
    private MixedListRow[] mPOIListLine;
    private MixedListRow[] mTMCListLine;
    private final MixedListRow mEmptyListRow;
    private ArrayList mMixedListDistance;
    private boolean mDelay;
    private DateMetric mRTTMetric;
    private long mRTT;
    private long[] mPOIRTD;
    private ArrayList mPOIRTDMerged;
    
    static synchronized RouteInfo GetInstance() {
        if (RouteInfo.sInstance == null) {
            RouteInfo.sInstance = new RouteInfo();
        }
        return RouteInfo.sInstance;
    }
    
    private RouteInfo() {
        this.mDestDistance = 0L;
        this.mLastTurnListLength = 4;
        this.mDelay = false;
        final NaviModelBank naviModelBank = NaviInterface.GetInstance().getNaviModelBank();
        this.mMixedList = naviModelBank.navMapMixedList;
        this.mMixedListLocation = naviModelBank.navMapMixedListLocationLabel;
        this.mMixedList.setMaxRows(3);
        this.mMixedListDistance = new ArrayList();
        this.mMixedListDistance.ensureCapacity(3);
        this.mTurnListLine = new MixedListRow[3];
        this.mPOIListLine = new MixedListRow[3];
        this.mTMCListLine = new MixedListRow[3];
        for (int i = 0; i < 3; ++i) {
            this.mTurnListLine[i] = new MixedListRow();
            this.mPOIListLine[i] = new MixedListRow();
            this.mTMCListLine[i] = new MixedListRow();
        }
        this.mEmptyListRow = new MixedListRow();
        this.clearList();
        this.mShowMixedList = false;
        this.mRGActive = false;
        this.mRTTMetric = new AdaptiveDateMetrics(new Date(0L), 5);
        this.mPOIRTD = new long[3];
        this.mPOIRTD[0] = this.mPOIRTD[1] = this.mPOIRTD[2] = 0L;
        this.mPOIRTDMerged = new ArrayList();
        this.mPOIRTDMerged.ensureCapacity(3);
    }
    
    private void clearList() {
        synchronized (this.mMixedList) {
            for (int i = 0; i < 3; ++i) {
                this.mTurnListLine[i].mDistance = 0L;
                ((IntegerListCell)this.mTurnListLine[i].getCell(0)).setValue(-1);
                this.mPOIListLine[i].mDistance = 0L;
                ((IntegerListCell)this.mPOIListLine[i].getCell(0)).setValue(-1);
                this.mTMCListLine[i].mDistance = 0L;
                ((IntegerListCell)this.mTMCListLine[i].getCell(0)).setValue(-1);
            }
        }
        this.mNoListAnimation = 0;
    }
    
    private ListCell[] copy(final ListCell[] array) {
        final ListCell[] array2 = new ListCell[23];
        array2[0] = new IntegerListCell(((IntegerListCell)array[0]).getValue());
        array2[1] = new IconCell(((IconCell)array[1]).getResourceId());
        array2[2] = new IconCell(((IconCell)array[2]).getResourceId(), ((IconCell)array[2]).getIconText(), ((IconCell)array[2]).getFontReference(), ((IconCell)array[2]).getFontSize(), ((IconCell)array[2]).getTextColor(), ((IconCell)array[2]).getDeltaX(), ((IconCell)array[2]).getDeltaY());
        array2[3] = new TextListCell(((TextListCell)array[3]).getText());
        array2[4] = new TextListCell(((TextListCell)array[4]).getText());
        array2[5] = new IconCell(((IconCell)array[5]).getResourceId());
        array2[6] = new IconCell(((IconCell)array[6]).getResourceId());
        array2[7] = new IconCell(((IconCell)array[7]).getResourceId());
        array2[8] = new IconCell(((IconCell)array[8]).getResourceId());
        array2[9] = new IconCell(((IconCell)array[9]).getResourceId());
        array2[10] = new TextListCell(((TextListCell)array[10]).getText());
        array2[11] = new TextListCell(((TextListCell)array[11]).getText());
        array2[12] = new TextListCell(((TextListCell)array[12]).getText());
        array2[13] = new IntegerListCell(((IntegerListCell)array[13]).getValue());
        array2[14] = new IntegerListCell(((IntegerListCell)array[14]).getValue());
        array2[15] = new IntegerListCell(((IntegerListCell)array[15]).getValue());
        array2[16] = new IntegerListCell(((IntegerListCell)array[16]).getValue());
        array2[17] = new TextListCell(((TextListCell)array[17]).getText());
        array2[18] = new TextListCell(((TextListCell)array[18]).getText());
        array2[19] = new IntegerListCell(((IntegerListCell)array[19]).getValue());
        array2[20] = new IconCell(((IconCell)array[20]).getResourceId(), ((IconCell)array[20]).getIconText(), ((IconCell)array[20]).getFontReference(), ((IconCell)array[20]).getFontSize(), ((IconCell)array[20]).getTextColor(), ((IconCell)array[20]).getDeltaX(), ((IconCell)array[20]).getDeltaY());
        array2[21] = new TextListCell(((TextListCell)array[21]).getText());
        array2[22] = new TextListCell(((TextListCell)array[22]).getText());
        return array2;
    }
    
    private int determineAnimation(final int n, final long n2, final long n3) {
        if (n2 == n3) {
            return 3 + n;
        }
        if (n2 < n3) {
            return 10 + n;
        }
        return 7 + n;
    }
    
    private void mergeList() {
        int i;
        int n4;
        int n2;
        int n;
        boolean b = false;
        final long[] array = new long[3];
        final int[] array2 = new int[4];
        n4 = this.mMixedListDistance.size();
        for (i = 0; i < 3; ++i) {
            array[i] = (n4 > i) ? ((Long)this.mMixedListDistance.get(i)).longValue() : Long.MAX_VALUE;
            array2[i] = 6;
        }
        synchronized (this.mMixedList) {
            this.mMixedList.beginTransaction();
            this.mMixedList.clear();
            this.mMixedListDistance.clear();
            this.mPOIRTDMerged.clear();
            for (i = n4 = n2 = n = 2; i >= 0; --i) {
                final int value = ((IntegerListCell)this.mTurnListLine[n4].getCell(0)).getValue();
                final int value2 = ((IntegerListCell)this.mPOIListLine[n2].getCell(0)).getValue();
                final int value3 = ((IntegerListCell)this.mTMCListLine[n].getCell(0)).getValue();
                if ((value == 0 || value == 3) && (value2 == -1 || this.mTurnListLine[n4].mDistance > this.mPOIListLine[n2].mDistance) && (value3 == -1 || this.mTurnListLine[n4].mDistance > this.mTMCListLine[n].mDistance)) {
                    if (value == 3) {
                        Map.GetInstance().getActiveContext().getLogChannel().log(10000000, "RouteInfo#mergeList(): CALC");
                    }
                    else {
                        Map.GetInstance().getActiveContext().getLogChannel().log(10000000, "RouteInfo#mergeList(): TURN: %1 %2", ((TextListCell)this.mTurnListLine[n4].getCells()[17]).getText(), ((TextListCell)this.mTurnListLine[n4].getCells()[18]).getText());
                    }
                    this.mMixedList.insertRow(0, this.copy(this.mTurnListLine[n4].getCells()));
                    this.mMixedListDistance.add(0, new Long(this.mTurnListLine[n4--].mDistance));
                    this.mPOIRTDMerged.add(0, new Long(0L));
                    if (value == 3) {
                        b = true;
                    }
                    else {
                        array2[i] = this.determineAnimation(i, array[i], this.mTurnListLine[n4 + 1].mDistance);
                    }
                }
                else if (value2 == 1 && (value3 == -1 || this.mPOIListLine[n2].mDistance > this.mTMCListLine[n].mDistance)) {
                    Map.GetInstance().getActiveContext().getLogChannel().log(10000000, "RouteInfo#mergeList(): POI: %1 %2", ((TextListCell)this.mPOIListLine[n2].getCells()[10]).getText(), ((TextListCell)this.mPOIListLine[n2].getCells()[11]).getText());
                    this.mMixedList.insertRow(0, this.copy(this.mPOIListLine[n2].getCells()));
                    this.mMixedListDistance.add(0, new Long(this.mPOIListLine[n2].mDistance));
                    this.mPOIRTDMerged.add(0, new Long(this.mPOIRTD[n2--]));
                    if (b) {
                        ((IntegerListCell)this.mMixedList.getCell(0, 0)).setValue(3);
                    }
                    else {
                        array2[i] = this.determineAnimation(i, array[i], this.mPOIListLine[n2 + 1].mDistance);
                    }
                }
                else if (value3 == 2) {
                    Map.GetInstance().getActiveContext().getLogChannel().log(10000000, "RouteInfo#mergeList(): TMC: %1 %2", ((TextListCell)this.mTMCListLine[n].getCells()[3]).getText(), ((TextListCell)this.mTMCListLine[n].getCells()[4]).getText());
                    this.mMixedList.insertRow(0, this.copy(this.mTMCListLine[n].getCells()));
                    this.mMixedListDistance.add(0, new Long(this.mTMCListLine[n--].mDistance));
                    this.mPOIRTDMerged.add(0, new Long(0L));
                    if (b) {
                        ((IntegerListCell)this.mMixedList.getCell(0, 0)).setValue(3);
                    }
                    else {
                        array2[i] = this.determineAnimation(i, array[i], this.mTMCListLine[n + 1].mDistance);
                    }
                }
                else {
                    Map.GetInstance().getActiveContext().getLogChannel().log(10000000, "RouteInfo#mergeList(): EMPTY");
                    this.mMixedList.insertRow(0, this.mEmptyListRow.getCells());
                    this.mMixedListDistance.add(0, new Long(0L));
                    this.mPOIRTDMerged.add(0, new Long(0L));
                }
                if (b) {
                    this.mNoListAnimation = 2;
                }
            }
            this.mMixedList.endTransaction();
        }
        array2[3] = 6;
        for (i = 0; i < 3; ++i) {
            switch (array2[i]) {
                case 7: {
                    array2[3] = 7;
                    break;
                }
                case 8: {
                    array2[3] = 8;
                    break;
                }
                case 9: {
                    array2[3] = 9;
                    break;
                }
                case 10: {
                    array2[3] = 10;
                    break;
                }
                case 11: {
                    array2[3] = 11;
                    break;
                }
                case 12: {
                    array2[3] = 12;
                    break;
                }
                case 3: 
                case 4: 
                case 5: 
                case 6: 
            }
        }
        if (this.mShowMixedList) {
            if (this.mNoListAnimation > 0) {
                --this.mNoListAnimation;
                array2[3] = 6;
            }
            GUIInterface.GetInstance().controlMixedList(array2[3]);
            Map.GetInstance().getActiveContext().getLogChannel().log(1000000, 263162, array2[3]);
        }
    }
    
    boolean isMixedListShown() {
        return this.mShowMixedList;
    }
    
    void show() {
        final int setupAdditionalInfos = Map.GetInstance().getActiveContext().getSetupAdditionalInfos();
        final int activeContextIndex = Map.GetInstance().getActiveContextIndex();
        boolean b = false;
        if (activeContextIndex != 13 && activeContextIndex != 14 && activeContextIndex != 3 && activeContextIndex != 4 && activeContextIndex != 18 && (setupAdditionalInfos == 1 || setupAdditionalInfos == 0)) {
            b = true;
        }
        if (this.mDelay) {
            b = false;
        }
        this.showMixedList(b);
    }
    
    void hide() {
        this.showMixedList(false);
    }
    
    private void showMixedList(final boolean b) {
        final NaviModelBank naviModelBank = NaviInterface.GetInstance().getNaviModelBank();
        if (b && this.mRGActive && !Map.GetInstance().getActiveContext().maneuvreViewActive() && Map.GetInstance().getActiveContextIndex() != 13) {
            if (!this.mShowMixedList) {
                this.mNoListAnimation = 0;
                Map.GetInstance().getActiveContext().getLogChannel().log(1000000, 263163);
                GUIInterface.GetInstance().controlMixedList(1);
                naviModelBank.navMapMixedListControllerChoice.setStatus(1);
                this.mShowMixedList = true;
            }
        }
        else if (this.mShowMixedList) {
            Map.GetInstance().getActiveContext().getLogChannel().log(1000000, 263164);
            GUIInterface.GetInstance().controlMixedList(2);
            naviModelBank.navMapMixedListControllerChoice.setStatus(0);
            this.mShowMixedList = false;
        }
    }
    
    void setCurrentStreet(final String text) {
        if (text.length() == 0) {
            this.mMixedListLocation.setText("---");
        }
        else {
            this.mMixedListLocation.setText(text);
        }
    }
    
    private String formatDistString(final long n) {
        StringBuffer sb;
        final int n2 = (int)(this.mDestDistance - n);
        if (n2 > 30) {
            sb = new StringBuffer(TextUtil.getText(47005, "in") + " " + Util.formatDistance(n2, 5));
        }
        else {
            sb = new StringBuffer("");
        }
        return sb.toString();
    }
    
    private String updateCell(final TextListCell textListCell, final long n) {
        final String text = textListCell.getText();
        final String formatDistString = this.formatDistString(n);
        if (!text.equals(formatDistString)) {
            textListCell.setText(formatDistString);
            return formatDistString;
        }
        return null;
    }
    
    void setDestDistanceNoUpdate(final long mDestDistance) {
        this.mDestDistance = mDestDistance;
        String updateCell;
        int n = 0;
        Map.GetInstance().getActiveContext().getLogChannel().log(100000000, 263165, mDestDistance);
        synchronized (this.mMixedList) {
            for (int i = 0; i < 3; ++i) {
                if (((IntegerListCell)this.mTurnListLine[i].getCell(0)).getValue() == 0) {
                    updateCell = this.updateCell((TextListCell)this.mTurnListLine[i].getCell(18), this.mTurnListLine[i].mDistance);
                }
                if (((IntegerListCell)this.mPOIListLine[i].getCell(0)).getValue() == 1) {
                    updateCell = this.updateCell((TextListCell)this.mPOIListLine[i].getCell(11), this.mPOIListLine[i].mDistance);
                }
                if (((IntegerListCell)this.mTMCListLine[i].getCell(0)).getValue() == 2) {
                    updateCell = this.updateCell((TextListCell)this.mTMCListLine[i].getCell(4), this.mTMCListLine[i].mDistance);
                }
            }
            if (this.mMixedList.getLength() < 3) {
                return;
            }
            this.mMixedList.beginTransaction();
            for (int j = 0; j < 3; ++j) {
                if (((IntegerListCell)this.mMixedList.getCell(j, 0)).getValue() == 0) {
                    updateCell = this.updateCell((TextListCell)this.mMixedList.getCell(j, 18), ((Long)this.mMixedListDistance.get(j)).longValue());
                    Map.GetInstance().getActiveContext().getLogChannel().log(100000000, 263166, updateCell, j);
                    if (updateCell != null) {
                        n = 6;
                    }
                }
                if (((IntegerListCell)this.mMixedList.getCell(j, 0)).getValue() == 1) {
                    updateCell = this.updateCell((TextListCell)this.mMixedList.getCell(j, 11), ((Long)this.mMixedListDistance.get(j)).longValue());
                    Map.GetInstance().getActiveContext().getLogChannel().log(100000000, 263167, updateCell, j);
                    if (updateCell != null) {
                        n = 6;
                    }
                }
                if (((IntegerListCell)this.mMixedList.getCell(j, 0)).getValue() == 2) {
                    updateCell = this.updateCell((TextListCell)this.mMixedList.getCell(j, 4), ((Long)this.mMixedListDistance.get(j)).longValue());
                    Map.GetInstance().getActiveContext().getLogChannel().log(100000000, 263168, updateCell, j);
                    if (updateCell != null) {
                        n = 6;
                    }
                }
            }
            this.mMixedList.endTransaction();
        }
        if (this.mShowMixedList && n != 0) {
            GUIInterface.GetInstance().controlMixedListNoUpdate(n);
        }
    }
    
    void updateRgActive(final boolean mrgActive) {
        this.mRGActive = mrgActive;
        if (!this.mRGActive) {
            this.mLastTurnListLength = 4;
        }
        this.show();
    }
    
    void setRTT(final long mrtt) {
        this.mRTT = mrtt;
        int n = 0;
        synchronized (this.mMixedList) {
            for (int i = 0; i < 3; ++i) {
                if (((IntegerListCell)this.mPOIListLine[i].getCell(0)).getValue() == 1) {
                    final long l = 1000L * this.mRTT - this.mPOIRTD[i];
                    this.mRTTMetric.setDate(l);
                    final TextListCell textListCell = (TextListCell)this.mPOIListLine[i].getCell(12);
                    final String text = textListCell.getText();
                    final String format = this.mRTTMetric.format();
                    if (!text.equals(format)) {
                        textListCell.setText(format);
                    }
                }
            }
            if (this.mMixedList.getLength() < 3) {
                return;
            }
            this.mMixedList.beginTransaction();
            for (int j = 0; j < 3; ++j) {
                if (((IntegerListCell)this.mMixedList.getCell(j, 0)).getValue() == 1) {
                    Map.GetInstance().getActiveContext().getLogChannel().log(100000000, 263169, ((TextListCell)this.mMixedList.getCell(j, 10)).getText(), new Float(this.mRTT / 60.0).toString(), new Float(((Long)this.mPOIRTDMerged.get(j)).longValue() / 60000.0).toString(), new Float((1000L * this.mRTT - ((Long)this.mPOIRTDMerged.get(j)).longValue()) / 60000.0).toString());
                    this.mRTTMetric.setDate(1000L * this.mRTT - ((Long)this.mPOIRTDMerged.get(j)).longValue());
                    final TextListCell textListCell2 = (TextListCell)this.mMixedList.getCell(j, 12);
                    final String text2 = textListCell2.getText();
                    final String format2 = this.mRTTMetric.format();
                    if (!text2.equals(format2)) {
                        textListCell2.setText(format2);
                        n = 6;
                    }
                }
            }
            this.mMixedList.endTransaction();
        }
        if (this.mShowMixedList && n != 0) {
            GUIInterface.GetInstance().controlMixedListNoUpdate(n);
        }
    }
    
    void updateRgTurnList(final TurnListElement[] array) {
        Map.GetInstance().getActiveContext().getLogChannel().log(1000000, 263170, array.length);
        for (int i = 0; i < array.length; ++i) {
            Map.GetInstance().getActiveContext().getLogChannel().log(1000000, 263171, array[i].getTurnToStreet(), new Double((this.mDestDistance - array[i].getDistance()) / 1000.0), i);
        }
        final byte[] array2 = { 0, -1, 1, -1, 2, -1, 3, -1, -1, -1, 4, -1, 5, -1, 6, -1 };
        final byte[] array3 = { 0, -1, 1, 1, 1, -1, -1, -1, -1, -1, -1, -1, 1, -1, -1, -1 };
        final byte[] array4 = { 0, 1, 1, 1, 2, 3, 3, 3, 4, 5, 5, 5, 6, 7, 7, 7 };
        final byte[] array5 = { 0, 0, 1, 2, 2, 2, 3, 3, -1, 4, 4, 5, 5, 5, 6, 0 };
        final byte[] array6 = { -1, -1, -1, -1, 0, -1, -1, -1, -1, -1, -1, -1, 1, -1, -1, -1 };
        String text;
        String s;
        int value;
        for (int j = 0; j < 3; ++j) {
            text = null;
            s = new String("");
            if (this.mLastTurnListLength > j && array.length == 0) {
                value = 3;
            }
            else {
                value = -1;
            }
            if (array.length > j && array[j].getManeuver().length > 0) {
                this.mTurnListLine[2 - j].mDistance = array[j].getDistance();
                text = array[j].getTurnToStreet();
                if (text.length() == 0) {
                    text = "---";
                }
                s = this.formatDistString(this.mTurnListLine[2 - j].mDistance);
                value = 0;
                int value2;
                final ManeuverElement maneuverElement = array[j].getManeuver()[0];
                final int element = maneuverElement.getElement();
                final int n = maneuverElement.getDirection() >> 4;
                value2 = -1;
                switch (element) {
                    case 3: {
                        text = this.getDestName();
                        value2 = 47;
                        break;
                    }
                    case 13:
                    case 20: {
                        value2 = array2[n];
                        break;
                    }
                    case 16: {
                        value2 = array3[n] + 7;
                        break;
                    }
                    case 15: {
                        value2 = array3[n] + 9;
                        break;
                    }
                    case 17: {
                        value2 = 11;
                        break;
                    }
                    case 18: {
                        value2 = 12;
                        break;
                    }
                    case 21: {
                        value2 = array4[n] + 13;
                        break;
                    }
                    case 22: {
                        value2 = array4[n] + 21;
                        break;
                    }
                    case 24: {
                        value2 = array5[n] + 29;
                        if (n == 8) {
                            value2 = 48;
                            break;
                        }
                        break;
                    }
                    case 23: {
                        value2 = array5[n] + 36;
                        if (n == 8) {
                            value2 = 48;
                            break;
                        }
                        break;
                    }
                    case 25: {
                        value2 = array6[n] + 43;
                        break;
                    }
                    case 14: {
                        value2 = array6[n] + 45;
                        break;
                    }
                    case 19: {
                        value2 = ((n == 4) ? 1 : 6);
                        break;
                    }
                    default:
                }
                if (value2 == -1) {
                    Map.GetInstance().getActiveContext().getLogChannel().log(10000, "RouteInfo#updateRgTurnList() - unknown manoeuvre element/direction = %1/%2", element, n);
                }
                ((IntegerListCell)this.mTurnListLine[2 - j].getCell(19)).setValue(value2);
                ExtRenderingInfo resolveStreetIconRessourceID = null;
                if (array[j].getStreetIconId() != 0) {
                    if (array[j].getStreetIconText() != null && array[j].getStreetIconText().length() > 0) {
                        resolveStreetIconRessourceID = Util.resolveStreetIconRessourceID(array[j].getStreetIconId(), array[j].getStreetIconText().length());
                    }
                    else {
                        Map.GetInstance().getActiveContext().getLogChannel().log(10000, "RouteInfo#updateRgTurnList() - Street icon available but no street name");
                    }
                }
                if (resolveStreetIconRessourceID != null) {
                    this.mTurnListLine[2 - j].getCells()[20] = new IconCell(resolveStreetIconRessourceID.getResourceId(), array[j].getStreetIconText(), resolveStreetIconRessourceID.getFontReference(), resolveStreetIconRessourceID.getFontSize(), resolveStreetIconRessourceID.getFontColor(), resolveStreetIconRessourceID.getDeltaX(), resolveStreetIconRessourceID.getDeltaY());
                }
                else {
                    this.mTurnListLine[2 - j].getCells()[20] = new IconCell(-1);
                }
                ((TextListCell)this.mTurnListLine[2 - j].getCell(17)).setText(text);
                ((TextListCell)this.mTurnListLine[2 - j].getCell(18)).setText(s);
            }
            ((IntegerListCell)this.mTurnListLine[2 - j].getCell(0)).setValue(value);
        }
        this.mLastTurnListLength = array.length;
        this.mergeList();
        if (this.mDelay && array.length > 0) {
            this.mDelay = false;
            this.show();
        }
    }
    
    void updateRgPoiInfo(final NavPoiInfo[] array) {
        Map.GetInstance().getActiveContext().getLogChannel().log(1000000, 263172, array.length);
        for (int i = 0; i < array.length; ++i) {
            Map.GetInstance().getActiveContext().getLogChannel().log(1000000, 263173, array[i].getPoiLocations()[0].getPoiName(), i);
        }
        String formatPOIName;
        String formatDistString;
        int value;
        synchronized (this.mMixedList) {
            for (int j = 0; j < 3; ++j) {
                formatPOIName = null;
                value = -1;
                if (array.length > j) {
                    this.mPOIListLine[2 - j].mDistance = array[j].getDistance();
                    formatPOIName = LocationFormatter.formatPOIName(array[j].getPoiLocations()[0]);
                    formatDistString = this.formatDistString(this.mPOIListLine[2 - j].mDistance);
                    this.mPOIRTD[2 - j] = array[j].getRemainingTime();
                    Map.GetInstance().getActiveContext().getLogChannel().log(100000000, 263174, ((TextListCell)this.mPOIListLine[2 - j].getCell(10)).getText(), new Float(this.mRTT / 60.0).toString(), new Float(this.mPOIRTD[2 - j] / 60000.0).toString(), new Float((1000L * this.mRTT - this.mPOIRTD[2 - j]) / 60000.0).toString());
                    this.mRTTMetric.setDate(1000L * this.mRTT - this.mPOIRTD[2 - j]);
                    value = 1;
                    final int length = array[j].getPoiLocations().length;
                    final int[] array2 = new int[5];
                    int n = 0;
                    for (int k = 0; k < length; ++k) {
                        int iconRessourceID = LocationFormatter.getIconRessourceID(array[j].getPoiLocations()[k]);
                        for (int l = 0; l < n; ++l) {
                            if (array2[l] == iconRessourceID) {
                                iconRessourceID = -1;
                                break;
                            }
                        }
                        if (iconRessourceID != -1) {
                            array2[n] = iconRessourceID;
                            this.mPOIListLine[2 - j].getCells()[5 + n++] = new IconCell(iconRessourceID);
                            if (n > 5) {
                                break;
                            }
                        }
                    }
                    for (int n2 = n; n2 < 5; ++n2) {
                        this.mPOIListLine[2 - j].getCells()[5 + n2] = new IconCell(-1);
                    }
                    ((TextListCell)this.mPOIListLine[2 - j].getCell(10)).setText(formatPOIName);
                    ((TextListCell)this.mPOIListLine[2 - j].getCell(11)).setText(formatDistString);
                    ((TextListCell)this.mPOIListLine[2 - j].getCell(12)).setText(this.mRTTMetric.format());
                }
                ((IntegerListCell)this.mPOIListLine[2 - j].getCell(0)).setValue(value);
            }
        }
        this.mergeList();
    }
    
    void updateTmcMessagesAhead(final TmcMessageExt[] array) {
        String text;
        String formatDistString;
        int value;
        Map.GetInstance().getActiveContext().getLogChannel().log(1000000, 263175, array.length);
        for (int i = 0; i < array.length; ++i) {
            Map.GetInstance().getActiveContext().getLogChannel().log(1000000, 263171, array[i].getRoadName(), new Double((this.mDestDistance - array[i].getDistanceToEvent()) / 1000.0), i);
        }
        synchronized (this.mMixedList) {
            for (int j = 0; j < 3; ++j) {
                text = null;
                formatDistString = new String("");
                value = -1;
                Map.GetInstance().getActiveContext().getLogChannel().log(1000000, 263176, j);
                if (array.length > j) {
                    Map.GetInstance().getActiveContext().getLogChannel().log(1000000, 263177, array[j].getRoadName(), array[j].getDistanceToEvent(), j);
                    this.mTMCListLine[2 - j].mDistance = array[j].getDistanceToEvent();
                    text = array[j].getEventText()[0];
                    formatDistString = this.formatDistString(this.mTMCListLine[2 - j].mDistance);
                    value = 2;
                    ExtRenderingInfo resolveStreetIconRessourceID = null;
                    if (array[j].getStreetSignId() != 0L) {
                        resolveStreetIconRessourceID = Util.resolveStreetIconRessourceID(array[j].getStreetSignId(), array[j].getRoadNumber().length());
                    }
                    if (resolveStreetIconRessourceID != null) {
                        Map.GetInstance().getActiveContext().getLogChannel().log(1000000, 263178, j);
                        this.mTMCListLine[2 - j].getCells()[2] = new IconCell(resolveStreetIconRessourceID.getResourceId(), array[j].getRoadNumber(), resolveStreetIconRessourceID.getFontReference(), resolveStreetIconRessourceID.getFontSize(), resolveStreetIconRessourceID.getFontColor(), resolveStreetIconRessourceID.getDeltaX(), resolveStreetIconRessourceID.getDeltaY());
                    }
                    else {
                        Map.GetInstance().getActiveContext().getLogChannel().log(1000000, 263179, j);
                    }
                    final int[] iconListId = array[j].getIconListId();
                    if (iconListId != null) {
                        Map.GetInstance().getActiveContext().getLogChannel().log(1000000, 263180, j, iconListId.length);
                        for (int k = 0; k < 1; ++k) {
                            final int icon = Util.resolveTMCIconRessourceID(iconListId[k], 0);
                            this.mTMCListLine[2 - j].getCells()[1 + k] = new IconCell(icon);
                        }
                    }
                    final int n = array[j].getEventCode()[0];
                    if (n >= 70 && n <= 72) {
                        text = TextUtil.getText(47012, "Stop&Go Traffic");
                    }
                    else if (n >= 73 && n <= 76) {
                        text = TextUtil.getText(47011, "Slow Traffic");
                    }
                    ((TextListCell)this.mTMCListLine[2 - j].getCell(3)).setText(text);
                    ((TextListCell)this.mTMCListLine[2 - j].getCell(4)).setText(formatDistString);
                }
                else {
                    Map.GetInstance().getActiveContext().getLogChannel().log(1000000, 263181, j);
                }
                ((IntegerListCell)this.mTMCListLine[2 - j].getCell(0)).setValue(value);
            }
        }
        this.mergeList();
    }
    
    void setLanguage(final String s) {
        Map.GetInstance().getActiveContext().getLogChannel().log(1000000, "RouteInfo#setLanguage(%1)", s);
        synchronized (this.mMixedList) {
            for (int i = 0; i < 3; ++i) {
                Map.GetInstance().getActiveContext().getLogChannel().log(1000000, "RouteInfo#setLanguage(): Calculating translated to: %1", TextUtil.getText(47000, "Berechne... (FALLBACK)"));
                ((TextListCell)this.mTurnListLine[i].getCell(21)).setText(TextUtil.getText(47000, "Berechne..."));
                ((TextListCell)this.mPOIListLine[i].getCell(21)).setText(TextUtil.getText(47000, "Berechne..."));
                ((TextListCell)this.mTMCListLine[i].getCell(21)).setText(TextUtil.getText(47000, "Berechne..."));
                if (((IntegerListCell)this.mTurnListLine[i].getCell(0)).getValue() == 0) {
                    this.updateCell((TextListCell)this.mTurnListLine[i].getCell(18), this.mTurnListLine[i].mDistance);
                    if (((IntegerListCell)this.mTurnListLine[i].getCell(19)).getValue() == 47) {
                        ((TextListCell)this.mTurnListLine[i].getCell(17)).setText(this.getDestName());
                    }
                }
                if (((IntegerListCell)this.mPOIListLine[i].getCell(0)).getValue() == 1) {
                    this.updateCell((TextListCell)this.mPOIListLine[i].getCell(11), this.mPOIListLine[i].mDistance);
                }
                if (((IntegerListCell)this.mTMCListLine[i].getCell(0)).getValue() == 2) {
                    this.updateCell((TextListCell)this.mTMCListLine[i].getCell(4), this.mTMCListLine[i].mDistance);
                }
            }
        }
        this.mergeList();
    }
    
    private String getDestName() {
        String string;
        int n = Map.GetInstance().getActiveContext().getNumberOfDestinations();
        long l = NaviInterface.GetInstance().stopover();
        Map.GetInstance().getActiveContext().getLogChannel().log(1000000, 263182, l, (long)n);
        if (l + 1L < (long)n) {
            string = TextUtil.getText(47010, "Zwischenziel");
            Map.GetInstance().getActiveContext().getLogChannel().log(1000000, 263183);
        } else {
            string = TextUtil.getText(47003, "Ziel");
            Map.GetInstance().getActiveContext().getLogChannel().log(1000000, 263184);
        }
        return string;
    }
    
    void delayRouteInfo() {
        this.mDelay = true;
    }
    
    static {
        RouteInfo.sInstance = null;
    }
    
    private class MixedListRow extends ListRow
    {
        long mDistance;
        
        private MixedListRow() {
            ListCell[] listCellArray = new ListCell[23];
            listCellArray[0] = new IntegerListCell(-1);
            listCellArray[1] = new IconCell(-1);
            listCellArray[2] = new IconCell(-1);
            listCellArray[3] = new TextListCell("");
            listCellArray[4] = new TextListCell("");
            listCellArray[5] = new IconCell(-1);
            listCellArray[6] = new IconCell(-1);
            listCellArray[7] = new IconCell(-1);
            listCellArray[8] = new IconCell(-1);
            listCellArray[9] = new IconCell(-1);
            listCellArray[10] = new TextListCell("");
            listCellArray[11] = new TextListCell("");
            listCellArray[12] = new TextListCell("");
            listCellArray[13] = new IntegerListCell(52);
            listCellArray[14] = new IntegerListCell(53);
            listCellArray[15] = new IntegerListCell(54);
            listCellArray[16] = new IntegerListCell(55);
            listCellArray[17] = new TextListCell("");
            listCellArray[18] = new TextListCell("");
            listCellArray[19] = new IntegerListCell(51);
            listCellArray[20] = new IconCell(-1);
            listCellArray[21] = new TextListCell(TextUtil.getText(47000, "Berechne..."));
            listCellArray[22] = new TextListCell("");
            this.setCells(listCellArray);
        }
        
        public boolean equals(final Object o) {
            return this == o;
        }
    }
}
