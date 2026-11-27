/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.IconCell;
import de.audi.atip.interapp.NaviService;
import de.audi.atip.interapp.icon.ExtRenderingInfo;
import de.audi.atip.interapp.icon.RenderingInfo;
import de.audi.atip.interapp.icon.RenderingInfoProvider;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.info.app.tmc.AppTMC;
import de.audi.tghu.info.app.tmc.TMCConst;
import de.audi.tghu.info.app.tmc.TMCDetailMessageRow;
import de.audi.tghu.info.app.tmc.TMCDirectionRow;
import de.audi.tghu.info.app.tmc.TMCEventRow;
import org.dsi.ifc.tmc.TmcMessageExt;

public class TMCListRowBuilder {
    private static LogChannel logCh;
    private AppTMC appTmc;

    public TMCListRowBuilder(AppTMC appTMC, LogChannel logChannel) {
        this.appTmc = appTMC;
        logCh = logChannel;
    }

    public TMCDirectionRow buildDirectionRow(TmcMessageExt tmcMessageExt, boolean bl) {
        logCh.log(10000000, 327927);
        if (tmcMessageExt == null) {
            logCh.log(10000, "[TMCListRowBuilder#buildDirectionRow] Message received from DSI is null, should not happen.");
        }
        NaviService naviService = this.appTmc.getNaviService();
        int n = 0;
        int n2 = 0;
        if (naviService != null) {
            n = naviService.computeRelativeAirDistance((int)tmcMessageExt.geoPosLongitude, (int)tmcMessageExt.geoPosLatitude);
            n2 = naviService.computeRelativeDirection((int)tmcMessageExt.geoPosLongitude, (int)tmcMessageExt.geoPosLatitude);
        } else {
            logCh.log(1000000, "[TMCListRowBuilder#buildDirectionRow] Navi service is null.");
        }
        logCh.log(10000000, 327928, (long)n, (long)n2);
        long l = this.appTmc.getDistanceToDestination();
        ExtRenderingInfo extRenderingInfo = null;
        RenderingInfoProvider renderingInfoProvider = this.appTmc.getIconHandler();
        if (tmcMessageExt.getStreetSignId() != 0L) {
            logCh.log(10000000, 327929);
            if (renderingInfoProvider != null && tmcMessageExt.getRoadNumber() != null) {
                extRenderingInfo = renderingInfoProvider.getRenderingInformationForRoadIcon((int)tmcMessageExt.getStreetSignId(), tmcMessageExt.getRoadNumber().length());
            } else {
                logCh.log(10000000, "[TMCListRowBuilder#buildDirectionRow] Icon renderer is not started yet (=null) or road number is null: %1, %2", (Object)renderingInfoProvider, (Object)tmcMessageExt.getRoadNumber());
            }
            return new TMCDirectionRow(tmcMessageExt.getMessageID(), l, n, n2, extRenderingInfo, tmcMessageExt, bl);
        }
        logCh.log(10000000, 327930);
        return new TMCDirectionRow(tmcMessageExt.getMessageID(), l, n, n2, null, tmcMessageExt, bl);
    }

    private String getEventTextForEventRow(TmcMessageExt tmcMessageExt) {
        logCh.log(10000000, "[TMCListRowBuilder#getEventTextForEventRow] Called, msg: %1", (Object)tmcMessageExt);
        String string = null;
        if (TMCConst.isNarVariant()) {
            logCh.log(10000000, "[TMCListRowBuilder#getEventTextForEventRow] NAR variant.");
            if (tmcMessageExt.getEventCode() != null && tmcMessageExt.getEventCode().length > 0) {
                int n = tmcMessageExt.getEventCode()[0];
                logCh.log(10000000, "[TMCListRowBuilder#getEventTextForEventRow] DSI provides event code: %1", (long)n);
                if (n >= 70 && n <= 72) {
                    logCh.log(10000000, "[TMCListRowBuilder#getEventTextForEventRow] Stop&Go Traffic recognized.");
                    string = this.getTextFromHMIService(47012, "Stop&Go Traffic");
                } else if (n >= 73 && n <= 76) {
                    logCh.log(10000000, "[TMCListRowBuilder#getEventTextForEventRow] Slow Traffic recognized.");
                    string = this.getTextFromHMIService(47011, "Slow Traffic");
                } else {
                    logCh.log(10000000, "[TMCListRowBuilder#getEventTextForEventRow] No special event code, get DSI provided event text.");
                    string = this.getDSIProvidedEventText(tmcMessageExt);
                }
            } else {
                logCh.log(10000000, "[TMCListRowBuilder#getEventTextForEventRow] DSI provides no event code, get DSI provided event text.");
                string = this.getDSIProvidedEventText(tmcMessageExt);
            }
        } else {
            logCh.log(10000000, "[TMCListRowBuilder#getEventTextForEventRow] No NAR variant, return DSI provided event text.");
            string = this.getDSIProvidedEventText(tmcMessageExt);
        }
        return string;
    }

    private String getTextFromHMIService(int n, String string) {
        logCh.log(10000000, "[TMCListRowBuilder#getTextFromHMIService] Called, textID: %2, default text: %1", (Object)string, (long)n);
        HMIService hMIService = Framework.getHMIService();
        if (hMIService == null) {
            logCh.log(100000, "[TMCListRowBuilder#getTextFromHMIService] No HMIService available, return default text.");
            return string;
        }
        String string2 = hMIService.getText(n);
        logCh.log(10000000, "[TMCListRowBuilder#getTextFromHMIService] Event text provided by HMIService: %1", (Object)string2);
        if (string2 == null) {
            logCh.log(100000, "[TMCListRowBuilder#getTextFromHMIService] HMIService is not able to provide event text, return default text.");
            string2 = string;
        }
        return string2;
    }

    private String getDSIProvidedEventText(TmcMessageExt tmcMessageExt) {
        String string = null;
        if (tmcMessageExt.getEventText() != null && tmcMessageExt.getEventText().length > 0) {
            string = tmcMessageExt.getEventText()[0];
            logCh.log(10000000, "[TMCListRowBuilder#getDSIProvidedEventText] Return DSI provided event text: %1", (Object)string);
        } else {
            logCh.log(10000000, "No DSI provided event text available, return 'null'");
            string = "null";
        }
        return string;
    }

    public TMCEventRow buildEventRow(TmcMessageExt tmcMessageExt, boolean bl) {
        logCh.log(10000000, 327931);
        if (tmcMessageExt == null) {
            logCh.log(10000, "[TMCListRowBuilder#buildDirectionRow] Message received from DSI is null, should not happen.");
        }
        String string = this.getEventTextForEventRow(tmcMessageExt);
        RenderingInfo renderingInfo = null;
        RenderingInfoProvider renderingInfoProvider = this.appTmc.getIconHandler();
        if (TMCConst.containsValidEventIconIds(tmcMessageExt)) {
            if (renderingInfoProvider != null) {
                logCh.log(10000000, 327932);
                if (tmcMessageExt.isOnRoute()) {
                    logCh.log(10000000, 327933);
                    renderingInfo = renderingInfoProvider.getResourceIdForTMCEventIcon(tmcMessageExt.iconListId[0], 0);
                } else if (this.appTmc.isRgActive()) {
                    logCh.log(10000000, 327934);
                    renderingInfo = renderingInfoProvider.getResourceIdForTMCEventIcon(tmcMessageExt.iconListId[0], 1);
                } else {
                    logCh.log(10000000, 327935);
                    renderingInfo = renderingInfoProvider.getResourceIdForTMCEventIcon(tmcMessageExt.getIconListId()[0], 0);
                }
                return new TMCEventRow(tmcMessageExt.getMessageID(), renderingInfo, string, bl);
            }
            logCh.log(1000000, "[TMCListRowBuilder#buildEventRow] Icon renderer is null, build event row without icon.");
            return new TMCEventRow(tmcMessageExt.getMessageID(), null, string, bl);
        }
        logCh.log(10000000, 327936);
        return new TMCEventRow(tmcMessageExt.getMessageID(), null, string, bl);
    }

    public TMCDetailMessageRow buildDetailRow(TmcMessageExt tmcMessageExt) {
        logCh.log(10000000, 327937);
        if (tmcMessageExt == null) {
            logCh.log(10000, "[TMCListRowBuilder#buildDirectionRow] Message received from DSI is null, should not happen.");
        }
        if (tmcMessageExt.getEventText() != null) {
            logCh.log(10000000, 327938, (long)tmcMessageExt.getEventText().length);
        }
        ExtRenderingInfo extRenderingInfo = null;
        RenderingInfo[] renderingInfoArray = null;
        RenderingInfoProvider renderingInfoProvider = this.appTmc.getIconHandler();
        if (tmcMessageExt.getStreetSignId() != 0L) {
            logCh.log(10000000, 327939);
            if (renderingInfoProvider != null) {
                extRenderingInfo = this.appTmc.getIconHandler().getRenderingInformationForRoadIcon((int)tmcMessageExt.getStreetSignId(), tmcMessageExt.getRoadNumber().length());
            } else {
                logCh.log(1000000, "[TMCListRowBuilder#buildDetailRow] Icon renderer is null.");
            }
        }
        if (TMCConst.containsValidEventIconIds(tmcMessageExt)) {
            logCh.log(10000000, 327940);
            int n = tmcMessageExt.getIconListId().length;
            if (n >= 2) {
                logCh.log(10000000, 327941, (long)n);
                renderingInfoArray = new RenderingInfo[n];
                RenderingInfo renderingInfo = null;
                for (int i = 0; i < n; ++i) {
                    if (tmcMessageExt.isOnRoute()) {
                        logCh.log(10000000, 327942);
                        if (renderingInfoProvider != null) {
                            renderingInfo = renderingInfoProvider.getResourceIdForTMCEventIcon(tmcMessageExt.getIconListId()[i], 0);
                        } else {
                            logCh.log(1000000, "[TMCListRowBuilder#buildDetailRow] Icon renderer is null.");
                        }
                    } else if (renderingInfoProvider != null) {
                        if (this.appTmc.isRgActive()) {
                            logCh.log(10000000, 327943);
                            renderingInfo = renderingInfoProvider.getResourceIdForTMCEventIcon(tmcMessageExt.getIconListId()[i], 1);
                        } else {
                            logCh.log(10000000, 327944);
                            renderingInfo = this.appTmc.getIconHandler().getResourceIdForTMCEventIcon(tmcMessageExt.getIconListId()[i], 0);
                        }
                    } else {
                        logCh.log(1000000, "[TMCListRowBuilder#buildDetailRow] Icon renderer is null.");
                    }
                    renderingInfoArray[i] = renderingInfo;
                }
            } else {
                logCh.log(10000000, 327945, (long)n);
            }
        } else {
            logCh.log(10000000, 327946);
        }
        return new TMCDetailMessageRow(tmcMessageExt, extRenderingInfo, renderingInfoArray, this.appTmc.getDistance(tmcMessageExt));
    }

    static String getDirection(TmcMessageExt tmcMessageExt, RenderingInfo renderingInfo) {
        logCh.log(10000000, 327947, (Object)renderingInfo, (Object)tmcMessageExt.roadName, (Object)tmcMessageExt.roadNumber);
        if (renderingInfo == null && tmcMessageExt.roadName != null && !tmcMessageExt.roadName.equals("")) {
            if (tmcMessageExt.directionOfRoad1 != null && !tmcMessageExt.directionOfRoad1.equals("")) {
                return tmcMessageExt.roadName + ", " + tmcMessageExt.directionOfRoad1;
            }
            return tmcMessageExt.roadName;
        }
        return tmcMessageExt.directionOfRoad1;
    }

    static IconCell getRoadIcon(TmcMessageExt tmcMessageExt, ExtRenderingInfo extRenderingInfo) {
        logCh.log(10000000, 327948, (Object)extRenderingInfo);
        if (extRenderingInfo == null) {
            return null;
        }
        String string = tmcMessageExt.getRoadNumber();
        return new IconCell(extRenderingInfo.getResourceId(), string, extRenderingInfo.getFontReference(), extRenderingInfo.getFontSize(), extRenderingInfo.getFontColor(), extRenderingInfo.getDeltaX(), extRenderingInfo.getDeltaY());
    }

    static int getArrowIcon(TmcMessageExt tmcMessageExt) {
        logCh.log(10000000, 327949, (Object)tmcMessageExt);
        if (tmcMessageExt.isBidirectional && tmcMessageExt.directionOfRoad2 != null && !tmcMessageExt.directionOfRoad2.equals("")) {
            logCh.log(10000000, 327950, 1L);
            return 1;
        }
        if (tmcMessageExt.directionOfRoad2 == null || tmcMessageExt.directionOfRoad2.equals("")) {
            logCh.log(10000000, 327951, -1L);
            return -1;
        }
        logCh.log(10000000, 327952, 0L);
        return 0;
    }

    static IconCell getEventIcon(RenderingInfo renderingInfo) {
        logCh.log(10000000, 327953, (Object)renderingInfo);
        if (renderingInfo != null) {
            return new IconCell(renderingInfo.getResourceId());
        }
        return new IconCell(-1);
    }
}

