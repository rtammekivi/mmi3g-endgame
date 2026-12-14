// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app.dsi;

import de.audi.tghu.fwhmi.AndroidAutoLink;
import de.audi.atip.timer.Timer;
import de.audi.atip.interapp.icon.RenderingInfoProvider;
import org.dsi.ifc.navigation.RgRouteCostChangeInformation;
import org.dsi.ifc.navigation.TryBestMatchResultData;
import org.dsi.ifc.navigation.NavTraceListData;
import org.dsi.ifc.navigation.NavTraceMemoryUtilization;
import org.dsi.ifc.navigation.PosPosition;
import org.dsi.ifc.navigation.NavRmRouteListArrayData;
import org.dsi.ifc.navigation.TurnListElement;
import org.dsi.ifc.navigation.NavPoiInfo;
import org.dsi.ifc.navigation.ManeuverElement;
import org.dsi.ifc.navigation.NavLaneData;
import org.dsi.ifc.navigation.NavRouteListData;
import org.dsi.ifc.navigation.RouteOptions;
import org.dsi.ifc.navigation.SegmentID;
import org.dsi.ifc.navigation.CalculatedRouteListElement;
import org.dsi.ifc.navigation.CPNavVersionInfo;
import org.dsi.ifc.navigation.RRListElement;
import org.dsi.ifc.navigation.LDListElement;
import org.dsi.ifc.navigation.LIValuelistelement;
import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.LISpellerData;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.DistanceToNextManeuver;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.Navigation;
import de.audi.atip.log.LogChannel;
import de.audi.atip.thread.ATIPThreadPool;
import de.audi.atip.base.Framework;
import de.audi.tghu.navi.app.command.CommandListQueue;
import de.audi.tghu.navi.app.command.CommandListRunner;
import org.dsi.ifc.navigation.DSINavigationListener;

public class NavigationDSIListener implements DSINavigationListener, NonDSIFunctionality
{
    private static NavigationDSIListener instance;
    private final NavigationDSIListenerHandler defaultHandler;
    private CommandListRunner runner;
    private CommandListQueue queue;
    
    private NavigationDSIListener() {
        final LogChannel logChannel = Framework.getLogChannel("App.Navi.Commandlist");
        this.queue = new CommandListQueue();
        this.runner = new CommandListRunner(logChannel, this.queue);
        ATIPThreadPool.getDefault().execute(this.runner);
        this.defaultHandler = new NavigationDSIListenerDefaultHandler();
    }
    
    public static synchronized NavigationDSIListener getInstance() {
        if (NavigationDSIListener.instance == null) {
            NavigationDSIListener.instance = new NavigationDSIListener();
        }
        return NavigationDSIListener.instance;
    }
    
    public NavigationDSIListenerHandler getDefaultHandler() {
        return this.defaultHandler;
    }
    
    public CommandListQueue getQueue() {
        return this.queue;
    }
    
    public void asyncException(final int n, final String s, final int n2) {
        Navigation.getDSILogChannel().log(10000000, 262703);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.asyncException(n, s, n2);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.asyncException(n, s, n2);
        }
        Navigation.getDSILogChannel().log(10000000, 262704);
    }
    
    public void updateDistanceToNextManeuver(final DistanceToNextManeuver distanceToNextManeuver, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262705);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateDistanceToNextManeuver(distanceToNextManeuver);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateDistanceToNextManeuver(distanceToNextManeuver);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262706);
    }
    
    public void dmLastDestinationsGetResult(final long n, final Location location) {
        Navigation.getDSILogChannel().log(10000000, 262707);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.dmLastDestinationsGetResult(n, location);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.dmLastDestinationsGetResult(n, location);
        }
        Navigation.getDSILogChannel().log(10000000, 262708);
    }
    
    public void dmRecentRoutesGetResult(final long n, final Route route) {
        Navigation.getDSILogChannel().log(10000000, 262709);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.dmRecentRoutesGetResult(n, route);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.dmRecentRoutesGetResult(n, route);
        }
        Navigation.getDSILogChannel().log(10000000, 262710);
    }
    
    public void dmResult(final long n, final long n2) {
        Navigation.getDSILogChannel().log(10000000, 262711);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.dmResult(n, n2);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.dmResult(n, n2);
        }
        Navigation.getDSILogChannel().log(10000000, 262712);
    }
    
    public void liCurrentState(final boolean b, final Location location, final boolean b2, final boolean b3, final boolean b4, final int[] array, final long n) {
        Navigation.getDSILogChannel().log(10000000, 262713);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        Label_0143: {
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler navigationDSIListenerHandler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    try {
                        navigationDSIListenerHandler.liCurrentState(b, location, b2, b3, b4, array, n);
                    }
                    catch (final Exception ex) {
                        peekActiveCommandList.commandAborted(ex);
                    }
                    finally {
                        peekActiveCommandList.notifyAll();
                    }
                    break Label_0143;
                }
            }
            this.defaultHandler.liCurrentState(b, location, b2, b3, b4, array, n);
        }
        Navigation.getDSILogChannel().log(10000000, 262714);
    }
    
    public void liGetLocationDescriptionTransformResult(final Location location) {
        Navigation.getDSILogChannel().log(10000000, 262715);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.liGetLocationDescriptionTransformResult(location);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.liGetLocationDescriptionTransformResult(location);
        }
        Navigation.getDSILogChannel().log(10000000, 262716);
    }
    
    public void liGetStateResult(final LISpellerData liSpellerData) {
        Navigation.getDSILogChannel().log(10000000, 262717);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.liGetStateResult(liSpellerData);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.liGetStateResult(liSpellerData);
        }
        Navigation.getDSILogChannel().log(10000000, 262718);
    }
    
    public void liResult(final long n) {
        Navigation.getDSILogChannel().log(10000000, 262719);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.liResult(n);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.liResult(n);
        }
        Navigation.getDSILogChannel().log(10000000, 262720);
    }
    
    public void liValueList(final LIValuelist liValuelist, final long n) {
        Navigation.getDSILogChannel().log(10000000, 262721);
        LIValuelist liValuelist2 = liValuelist;
        if (n < liValuelist.getList().length) {
            final LIValuelistelement[] array = new LIValuelistelement[(int)n];
            System.arraycopy(liValuelist.getList(), 0, (Object)array, 0, (int)n);
            liValuelist2 = new LIValuelist(array, liValuelist.isHasNextPage(), liValuelist.isHasPrevPage());
        }
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        Label_0180: {
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler navigationDSIListenerHandler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    try {
                        navigationDSIListenerHandler.liValueList(liValuelist2, n);
                    }
                    catch (final Exception ex) {
                        peekActiveCommandList.commandAborted(ex);
                    }
                    finally {
                        peekActiveCommandList.notifyAll();
                    }
                    break Label_0180;
                }
            }
            this.defaultHandler.liValueList(liValuelist2, n);
        }
        Navigation.getDSILogChannel().log(10000000, 262722);
    }
    
    public void lispUpdateSpellerResult(final String s, final int n, final boolean b, final boolean b2, final String s2, final int n2, final int n3, final boolean b3, final boolean b4, final long n4) {
        Navigation.getDSILogChannel().log(10000000, 262723);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        Label_0155: {
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler navigationDSIListenerHandler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    try {
                        navigationDSIListenerHandler.lispUpdateSpellerResult(s, n, b, b2, s2, n2, n3, b3, b4, n4);
                    }
                    catch (final Exception ex) {
                        peekActiveCommandList.commandAborted(ex);
                    }
                    finally {
                        peekActiveCommandList.notifyAll();
                    }
                    break Label_0155;
                }
            }
            this.defaultHandler.lispUpdateSpellerResult(s, n, b, b2, s2, n2, n3, b3, b4, n4);
        }
        Navigation.getDSILogChannel().log(10000000, 262724);
    }
    
    public void poiGetDetailsResult(final Location location) {
        Navigation.getDSILogChannel().log(10000000, 262725);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.poiGetDetailsResult(location);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.poiGetDetailsResult(location);
        }
        Navigation.getDSILogChannel().log(10000000, 262726);
    }
    
    public void poiValueList(final LIValuelist liValuelist, final long n) {
        Navigation.getDSILogChannel().log(10000000, 262727);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.poiValueList(liValuelist, n);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.poiValueList(liValuelist, n);
        }
        Navigation.getDSILogChannel().log(10000000, 262728);
    }
    
    public void sdsFileFromDBIDGetResult(final String s, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262729);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.sdsFileFromDBIDGetResult(s, n);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.sdsFileFromDBIDGetResult(s, n);
        }
        Navigation.getDSILogChannel().log(10000000, 262730);
    }
    
    public void rmRouteAddResult(final int n, final long n2) {
        Navigation.getDSILogChannel().log(10000000, 262731);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.rmRouteAddResult(n, n2);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.rmRouteAddResult(n, n2);
        }
        Navigation.getDSILogChannel().log(10000000, 262732);
    }
    
    public void rmRouteDeleteAllResult(final int n) {
        Navigation.getDSILogChannel().log(10000000, 262733);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.rmRouteDeleteAllResult(n);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.rmRouteDeleteAllResult(n);
        }
        Navigation.getDSILogChannel().log(10000000, 262734);
    }
    
    public void rmRouteDeleteResult(final int n) {
        Navigation.getDSILogChannel().log(10000000, 262735);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.rmRouteDeleteResult(n);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.rmRouteDeleteResult(n);
        }
        Navigation.getDSILogChannel().log(10000000, 262736);
    }
    
    public void rmRouteGetResult(final int n, final Route route) {
        Navigation.getDSILogChannel().log(10000000, 262737);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.rmRouteGetResult(n, route);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.rmRouteGetResult(n, route);
        }
        Navigation.getDSILogChannel().log(10000000, 262738);
    }
    
    public void rmRouteRenameResult(final int n) {
        Navigation.getDSILogChannel().log(10000000, 262739);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.rmRouteRenameResult(n);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.rmRouteRenameResult(n);
        }
        Navigation.getDSILogChannel().log(10000000, 262740);
    }
    
    public void sdsDestinationGetResult(final int n, final int n2, final String s, final String s2) {
        Navigation.getDSILogChannel().log(10000000, 262741);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.sdsDestinationGetResult(n, n2, s, s2);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.sdsDestinationGetResult(n, n2, s, s2);
        }
        Navigation.getDSILogChannel().log(10000000, 262742);
    }
    
    public void sdsFileInfoResult(final String[] array, final String[] array2, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262743);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.sdsFileInfoResult(array, array2, n);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.sdsFileInfoResult(array, array2, n);
        }
        Navigation.getDSILogChannel().log(10000000, 262744);
    }
    
    public void sdsFileStatusResult(final String s, final int n, final int n2, final int n3) {
        Navigation.getDSILogChannel().log(10000000, 262745);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.sdsFileStatusResult(s, n, n2, n3);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.sdsFileStatusResult(s, n, n2, n3);
        }
        Navigation.getDSILogChannel().log(10000000, 262746);
    }
    
    public void sdsPoiShortcutSetResult(final int n, final int n2) {
        Navigation.getDSILogChannel().log(10000000, 262747);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.sdsPoiShortcutSetResult(n, n2);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.sdsPoiShortcutSetResult(n, n2);
        }
        Navigation.getDSILogChannel().log(10000000, 262748);
    }
    
    public void sdsSetDestinationResult(final String s, final int n, final int n2) {
        Navigation.getDSILogChannel().log(10000000, 262749);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.sdsSetDestinationResult(s, n, n2);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.sdsSetDestinationResult(s, n, n2);
        }
        Navigation.getDSILogChannel().log(10000000, 262750);
    }
    
    public void sdsSetPoiAttributeResult(final int n) {
        Navigation.getDSILogChannel().log(10000000, 262751);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.sdsSetPoiAttributeResult(n);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.sdsSetPoiAttributeResult(n);
        }
        Navigation.getDSILogChannel().log(10000000, 262752);
    }
    
    public void sdsSetPoiModeResult() {
        Navigation.getDSILogChannel().log(10000000, 262753);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.sdsSetPoiModeResult();
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.sdsSetPoiModeResult();
        }
        Navigation.getDSILogChannel().log(10000000, 262754);
    }
    
    public void sdsScriptFileGetResult(final int n, final String s) {
        Navigation.getDSILogChannel().log(10000000, 262755);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.sdsScriptFileGetResult(n, s);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.sdsScriptFileGetResult(n, s);
        }
        Navigation.getDSILogChannel().log(10000000, 262756);
    }
    
    public void soSatellites(final long n, final long n2) {
        Navigation.getDSILogChannel().log(10000000, 262757);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.soSatellites(n, n2);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.soSatellites(n, n2);
        }
        Navigation.getDSILogChannel().log(10000000, 262758);
    }
    
    public void trDeleteAllTracesResult(final int n, final int n2) {
        Navigation.getDSILogChannel().log(10000000, 262759);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.trDeleteAllTracesResult(n, n2);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.trDeleteAllTracesResult(n, n2);
        }
        Navigation.getDSILogChannel().log(10000000, 262760);
    }
    
    public void trDeleteTraceResult(final int n, final int n2) {
        Navigation.getDSILogChannel().log(10000000, 262761);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.trDeleteTraceResult(n, n2);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.trDeleteTraceResult(n, n2);
        }
        Navigation.getDSILogChannel().log(10000000, 262762);
    }
    
    public void trRenameTraceResult(final int n, final int n2) {
        Navigation.getDSILogChannel().log(10000000, 262763);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.trRenameTraceResult(n, n2);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.trRenameTraceResult(n, n2);
        }
        Navigation.getDSILogChannel().log(10000000, 262764);
    }
    
    public void trRestartGuidanceAfterRebootResult(final int n) {
        Navigation.getDSILogChannel().log(10000000, 262765);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.trRestartGuidanceAfterRebootResult(n);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.trRestartGuidanceAfterRebootResult(n);
        }
        Navigation.getDSILogChannel().log(10000000, 262766);
    }
    
    public void trStartTraceRecordingResult(final int n, final long n2, final int n3) {
        Navigation.getDSILogChannel().log(10000000, 262767);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.trStartTraceRecordingResult(n, n2, n3);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.trStartTraceRecordingResult(n, n2, n3);
        }
        Navigation.getDSILogChannel().log(10000000, 262768);
    }
    
    public void trStopTraceRecordingResult(final int n, final long n2, final int n3) {
        Navigation.getDSILogChannel().log(10000000, 262769);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.trStopTraceRecordingResult(n, n2, n3);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.trStopTraceRecordingResult(n, n2, n3);
        }
        Navigation.getDSILogChannel().log(10000000, 262770);
    }
    
    public void trStoreTraceResult(final int n, final long n2, final int n3) {
        Navigation.getDSILogChannel().log(10000000, 262771);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.trStoreTraceResult(n, n2, n3);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.trStoreTraceResult(n, n2, n3);
        }
        Navigation.getDSILogChannel().log(10000000, 262772);
    }
    
    public void rgSetRouteGuidanceModeResult() {
        Navigation.getDSILogChannel().log(10000000, 262773);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.rgSetRouteGuidanceModeResult();
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.rgSetRouteGuidanceModeResult();
        }
        Navigation.getDSILogChannel().log(10000000, 262774);
    }
    
    public void updateAfaMode(final int n, final int n2) {
        Navigation.getDSILogChannel().log(10000000, 262775);
        if (n2 == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateAfaMode(n);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateAfaMode(n);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262776);
    }
    
    public void updateAfaSpeaking(final boolean b, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262777);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateAfaSpeaking(b);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateAfaSpeaking(b);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262778);
    }
    
    public void updateDiskDatabaseAccess(final boolean b, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262779);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateDiskDatabaseAccess(b);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateDiskDatabaseAccess(b);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262780);
    }
    
    public void updateDmLastDestinationsList(final LDListElement[] array, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262781);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateDmLastDestinationsList(array);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateDmLastDestinationsList(array);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262782);
    }
    
    public void updateDmRecentRoutesList(final RRListElement[] array, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262783);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateDmRecentRoutesList(array);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateDmRecentRoutesList(array);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262784);
    }
    
    public void updateEtcDemoModeState(final boolean b, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262785);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateEtcDemoModeState(b);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateEtcDemoModeState(b);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262786);
    }
    
    public void updateEtcMetricSystem(final int n, final int n2) {
        Navigation.getDSILogChannel().log(10000000, 262787);
        if (n2 == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateEtcMetricSystem(n);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateEtcMetricSystem(n);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262788);
    }
    
    public void updateEtcSensorDataReplayRoute(final Route route, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262789);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateEtcSensorDataReplayRoute(route);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateEtcSensorDataReplayRoute(route);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262790);
    }
    
    public void updateEtcSensorDataReplayGuidance(final boolean b, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262791);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateEtcSensorDataReplayGuidance(b);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateEtcSensorDataReplayGuidance(b);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262792);
    }
    
    public void updateEtcVersionInfo(final CPNavVersionInfo cpNavVersionInfo, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262793);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateEtcVersionInfo(cpNavVersionInfo);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateEtcVersionInfo(cpNavVersionInfo);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262794);
    }
    
    public void updateEtcConfigBase(final String s, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262795);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateEtcConfigBase(s);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateEtcConfigBase(s);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262796);
    }
    
    public void updateLispIsSpellerActive(final boolean b, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262797);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateLispIsSpellerActive(b);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateLispIsSpellerActive(b);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262798);
    }
    
    public void updateLiIsStreetNameInCityAvailable(final boolean b, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262799);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateLiIsStreetNameInCityAvailable(b);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateLiIsStreetNameInCityAvailable(b);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262800);
    }
    
    public void rgNotPossible() {
        Navigation.getDSILogChannel().log(10000000, 262801);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.rgNotPossible();
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.rgNotPossible();
        }
        Navigation.getDSILogChannel().log(10000000, 262802);
    }
    
    public void updateRgActive(final boolean b, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262803);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgActive(b);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgActive(b);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262804);
    }
    
    public void updateRgAirDistanceToNextDestination(final long n, final int n2) {
        Navigation.getDSILogChannel().log(10000000, 262805);
        if (n2 == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgAirDistanceToNextDestination(n);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgAirDistanceToNextDestination(n);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262806);
    }
    
    public void updateRgBlockActive(final boolean b, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262807);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgBlockActive(b);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgBlockActive(b);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262808);
    }
    
    public void updateRgCalculatedRoutes(final CalculatedRouteListElement[] array, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262809);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgCalculatedRoutes(array);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgCalculatedRoutes(array);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262810);
    }
    
    public void updateCurrentSegmentIdList(final SegmentID[] array, final int n) {
        Navigation.getDSILogChannel().log(10000000, "NavigationDSIListener#updateCurrentSegmentIdList() - entry");
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateCurrentSegmentIdList(array);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateCurrentSegmentIdList(array);
            }
        }
        Navigation.getDSILogChannel().log(10000000, "NavigationDSIListener#updateCurrentSegmentIdList() - exit");
    }
    
    public void updateRgCurrentRoute(final Route route, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262811);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgCurrentRoute(route);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgCurrentRoute(route);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262812);
    }
    
    public void updateRgCurrentRouteOptions(final RouteOptions routeOptions, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262813);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgCurrentRouteOptions(routeOptions);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgCurrentRouteOptions(routeOptions);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262814);
    }
    
    public void updateRgCurrentStreet(final String s, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262815);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgCurrentStreet(s);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgCurrentStreet(s);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262816);
    }
    
    public void updateRgDestinationInfo(final NavRouteListData[] array, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262817);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgDestinationInfo(array);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgDestinationInfo(array);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262818);
    }
    
    public void updateRgDirectionToNextDestination(final short n, final int n2) {
        Navigation.getDSILogChannel().log(10000000, 262819);
        if (n2 == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgDirectionToNextDestination(n);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgDirectionToNextDestination(n);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262820);
    }
    
    public void updateRgDistanceToNextDestination(final long n, final int n2) {
        Navigation.getDSILogChannel().log(10000000, 262821);
        if (n2 == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgDistanceToNextDestination(n);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgDistanceToNextDestination(n);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262822);
    }
    
    public void updateRgLaneRecommendation(final NavLaneData[] array, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262823);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgLaneRecommendation(array);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgLaneRecommendation(array);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262824);
    }
    
    public void updateRgNextManeuver(final ManeuverElement[] array, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262825);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgNextManeuver(array);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgNextManeuver(array);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262826);
    }
    
    public void updateRgPoiInfo(final NavPoiInfo[] array, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262827);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgPoiInfo(array);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgPoiInfo(array);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262828);
    }
    
    public void updateRgStopped(final boolean b, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262829);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgStopped(b);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgStopped(b);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262830);
    }
    
    public void updateRgStreetList(final NavRouteListData[] array, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262831);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgStreetList(array);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgStreetList(array);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262832);
    }
    
    public void updateRgTimeAfaToDestination(final long n, final int n2) {
        Navigation.getDSILogChannel().log(10000000, 262833);
        if (n2 == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgTimeAfaToDestination(n);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgTimeAfaToDestination(n);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262834);
    }
    
    public void updateRgTimeToNextDestination(final long n, final int n2) {
        Navigation.getDSILogChannel().log(10000000, 262835);
        if (n2 == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgTimeToNextDestination(n);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgTimeToNextDestination(n);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262836);
    }
    
    public void updateRgTurnList(final TurnListElement[] array, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262837);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgTurnList(array);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgTurnList(array);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262838);
    }
    
    public void updateRgTurnToStreet(final String s, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262839);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgTurnToStreet(s);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgTurnToStreet(s);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262840);
    }
    
    public void updateRgUnfulfilledRouteOptions(final RouteOptions routeOptions, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262841);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgUnfulfilledRouteOptions(routeOptions);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgUnfulfilledRouteOptions(routeOptions);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262842);
    }
    
    public void updateRgiString(final short[] array, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262843);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgiString(array);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgiString(array);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262844);
    }
    
    public void updateRmRouteList(final NavRmRouteListArrayData[] array, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262845);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRmRouteList(array);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRmRouteList(array);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262846);
    }
    
    public void updateRrdActive(final boolean b, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262847);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRrdActive(b);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRrdActive(b);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262848);
    }
    
    public void updateRrdCalculationInfo(final int[] array, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262849);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRrdCalculationInfo(array);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRrdCalculationInfo(array);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262850);
    }
    
    public void updateSdsCallStatus(final int n, final int n2) {
        Navigation.getDSILogChannel().log(10000000, 262851);
        if (n2 == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateSdsCallStatus(n);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateSdsCallStatus(n);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262852);
    }
    
    public void updateSoHeight(final int n, final int n2) {
        Navigation.getDSILogChannel().log(10000000, 262853);
        if (n2 == 1) {
            AndroidAutoLink.height(n);
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateSoHeight(n);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateSoHeight(n);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262854);
    }
    
    public void updateSoPosPosition(final PosPosition posPosition, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262855);
        if (n == 1) {
            AndroidAutoLink.position(posPosition.latitude, posPosition.longitude, posPosition.heading, posPosition.speed, posPosition.reliability);
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateSoPosPosition(posPosition);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateSoPosPosition(posPosition);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262856);
    }
    
    public void updateSoPosPositionDescription(final Location location, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262857);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateSoPosPositionDescription(location);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateSoPosPositionDescription(location);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262858);
    }
    
    public void updateSoPosPositionCountryAbbreviation(final String s, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262859);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateSoPosPositionCountryAbbreviation(s);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateSoPosPositionCountryAbbreviation(s);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262859);
    }
    
    public void updateTrMemoryUtilization(final NavTraceMemoryUtilization navTraceMemoryUtilization, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262860);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateTrMemoryUtilization(navTraceMemoryUtilization);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateTrMemoryUtilization(navTraceMemoryUtilization);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262861);
    }
    
    public void updateTrOperatingMode(final int n, final int n2) {
        Navigation.getDSILogChannel().log(10000000, 262862);
        if (n2 == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateTrOperatingMode(n);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateTrOperatingMode(n);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262863);
    }
    
    public void updateTrTraceList(final NavTraceListData[] array, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262864);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateTrTraceList(array);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateTrTraceList(array);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262865);
    }
    
    public void rmMakeRoutePersistentResult(final long n) {
        Navigation.getDSILogChannel().log(10000000, 262866);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.rmMakeRoutePersistentResult(n);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.rmMakeRoutePersistentResult(n);
        }
        Navigation.getDSILogChannel().log(10000000, 262867);
    }
    
    public void updateAfaRequestAudio(final boolean b, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262868);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateAfaRequestAudio(b);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateAfaRequestAudio(b);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262869);
    }
    
    public void updateRgDetailedStreetList(final NavRouteListData[] array, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262870);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgDetailedStreetList(array);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgDetailedStreetList(array);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262871);
    }
    
    public void updateRmPersistentRoute(final Route route, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262872);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRmPersistentRoute(route);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRmPersistentRoute(route);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262873);
    }
    
    public void liTryBestMatchResult(final short n, final TryBestMatchResultData tryBestMatchResultData) {
        Navigation.getDSILogChannel().log(10000000, 262874);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.liTryBestMatchResult(n, tryBestMatchResultData);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.liTryBestMatchResult(n, tryBestMatchResultData);
        }
        Navigation.getDSILogChannel().log(10000000, 262875);
    }
    
    public void updateRgRouteCostChangeInformation(final RgRouteCostChangeInformation rgRouteCostChangeInformation, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262876);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgRouteCostChangeInformation(rgRouteCostChangeInformation);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgRouteCostChangeInformation(rgRouteCostChangeInformation);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262877);
    }
    
    public void sdsNaviDestinationDataTypeGetResult(final int n) {
        Navigation.getDSILogChannel().log(10000000, 262878);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.sdsNaviDestinationDataTypeGetResult(n);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.sdsNaviDestinationDataTypeGetResult(n);
        }
        Navigation.getDSILogChannel().log(10000000, 262879);
    }
    
    public void updateRgRouteCalculationState(final int n, final int n2) {
        Navigation.getDSILogChannel().log(10000000, 262880);
        if (n2 == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateRgRouteCalculationState(n);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateRgRouteCalculationState(n);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262881);
    }
    
    public void updateNavstateOfOperation(final int n, final int n2) {
        Navigation.getDSILogChannel().log(10000000, 262882);
        if (n2 == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateNavstateOfOperation(n);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateNavstateOfOperation(n);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262883);
    }
    
    public void updateNavMedia(final String[] array, final int n) {
        Navigation.getDSILogChannel().log(10000000, "NavigationDSIListener#updateNavMedia() - entry");
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateNavMedia(array);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateNavMedia(array);
            }
        }
        Navigation.getDSILogChannel().log(10000000, "NavigationDSIListener#updateNavMedia() - exit");
    }
    
    public void updateAvailableLanguages(final String[] array, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262884);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateAvailableLanguages(array);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateAvailableLanguages(array);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262885);
    }
    
    public void updateLanguage(final String s, final int n) {
        Navigation.getDSILogChannel().log(10000000, 262886);
        if (n == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateLanguage(s);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateLanguage(s);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262887);
    }
    
    public void updateEtcLanguage_LoadProgress(final long n, final int n2) {
        Navigation.getDSILogChannel().log(10000000, 262888);
        if (n2 == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateEtcLanguage_LoadProgress(n);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateEtcLanguage_LoadProgress(n);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262889);
    }
    
    public void updateEtcLanguage_LoadStatus(final int n, final int n2) {
        Navigation.getDSILogChannel().log(10000000, 262890);
        if (n2 == 1) {
            final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
            if (peekActiveCommandList != null) {
                synchronized (peekActiveCommandList) {
                    final Command activeCommand = peekActiveCommandList.getActiveCommand();
                    final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                    handler.updateEtcLanguage_LoadStatus(n);
                    peekActiveCommandList.notifyAll();
                }
            } else {
                this.defaultHandler.updateEtcLanguage_LoadStatus(n);
            }
        }
        Navigation.getDSILogChannel().log(10000000, 262891);
    }
    
    public void updateRenderingInfoProvider(final RenderingInfoProvider renderingInfoProvider) {
        Navigation.getDSILogChannel().log(10000000, 262892);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.updateRenderingInfoProvider(renderingInfoProvider);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.updateRenderingInfoProvider(renderingInfoProvider);
        }
        Navigation.getDSILogChannel().log(10000000, 262893);
    }
    
    public void updateMapReady(final boolean b) {
        Navigation.getDSILogChannel().log(10000000, 262894);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.updateMapReady(b);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.updateMapReady(b);
        }
        Navigation.getDSILogChannel().log(10000000, 262895);
    }
    
    public void refreshMapFreeze() {
        Navigation.getDSILogChannel().log(10000000, "NavigationDSIListener#refreshMapFreeze() - enqueue refreshMapFreeze");
        ATIPThreadPool.getDefault().execute(new Runnable() {
            public void run() {
                Navigation.getDSILogChannel().log(10000000, "NavigationDSIListener#refreshMapFreeze() - entry");
                final CommandList peekActiveCommandList = NavigationDSIListener.this.queue.peekActiveCommandList();
                if (peekActiveCommandList != null) {
                    synchronized (peekActiveCommandList) {
                        final Command activeCommand = peekActiveCommandList.getActiveCommand();
                        final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : NavigationDSIListener.this.defaultHandler;
                        handler.refreshMapFreeze();
                        peekActiveCommandList.notifyAll();
                    }
                } else {
                    NavigationDSIListener.this.defaultHandler.refreshMapFreeze();
                }
                Navigation.getDSILogChannel().log(10000000, "NavigationDSIListener#refreshMapFreeze() - exit");
            }
        });
    }
    
    public void updateClockAdjusted(final boolean b) {
        Navigation.getDSILogChannel().log(10000000, 262898);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.updateClockAdjusted(b);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.updateClockAdjusted(b);
        }
        Navigation.getDSILogChannel().log(10000000, 262899);
    }
    
    public void fireTimer(final Timer timer) {
        Navigation.getDSILogChannel().log(10000000, 262900);
        final CommandList peekActiveCommandList = this.queue.peekActiveCommandList();
        if (peekActiveCommandList != null) {
            synchronized (peekActiveCommandList) {
                final Command activeCommand = peekActiveCommandList.getActiveCommand();
                final NavigationDSIListenerHandler handler = (activeCommand != null) ? activeCommand : this.defaultHandler;
                handler.fireTimer(timer);
                peekActiveCommandList.notifyAll();
            }
        } else {
            this.defaultHandler.fireTimer(timer);
        }
        Navigation.getDSILogChannel().log(10000000, 262901);
    }
    
    public void cancelTimer(final Timer timer) {
    }
    
    public void etcGetCountryAbbreviationResult(final String s, final long n) {
    }
    
    public void updateLiIsStreetNameFirstAvailable(final boolean b, final int n) {
    }
    
    public void languageSpellableCharactersResult(final String s) {
    }
    
    public void updateCreateExportFile(final int n, final boolean b) {
    }
    
    public void updateImportFile(final int n, final boolean b) {
    }
}
