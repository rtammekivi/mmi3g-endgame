// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.iconrenderer;

import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIFatalException;
import java.util.LinkedList;
import org.dsi.ifc.iconrenderer.TextRenderingInfo;
import de.audi.atip.interapp.icon.ExtRenderingInfo;
import de.audi.atip.interapp.icon.RenderingInfo;
import de.audi.atip.base.Framework;
import java.util.HashMap;
import org.dsi.ifc.iconrenderer.DSIIconrenderer;
import de.audi.atip.log.LogChannel;
import de.audi.atip.interapp.icon.RenderingInfoProvider;
import org.dsi.ifc.iconrenderer.DSIIconrendererListener;
import de.audi.tghu.iconrenderer.IconRendererSimulation;

public class IconRenderer implements DSIIconrendererListener, RenderingInfoProvider
{
    private static final long TIME = 5000L;
    private static RenderingInfoProvider renderingInfoProvider;
    private LogChannel logCh;
    private DSIIconrenderer dsiIconrenderer;
    private HashMap eventMap;
    private HashMap poiMap;
    private HashMap roadMap;
    private RequestQueue roadIconQueue;
    private RequestQueue eventIconQueue;
    private RequestQueue poiIconQueue;
    
    IconRenderer(final LogChannel logCh) {
        this.logCh = logCh;
        this.eventMap = new HashMap(50);
        this.poiMap = new HashMap(50);
        this.roadMap = new HashMap(50);
        this.roadIconQueue = new RequestQueue();
        this.eventIconQueue = new RequestQueue();
        this.poiIconQueue = new RequestQueue();
        this.dsiIconrenderer = new IconRendererSimulation(this, logCh);
    }
    
    public static RenderingInfoProvider getInstance() {
        if (IconRenderer.renderingInfoProvider == null) {
            IconRenderer.renderingInfoProvider = new IconRenderer(Framework.getLogChannel("Fw.IconRenderer"));
        }
        return IconRenderer.renderingInfoProvider;
    }
    
    public void setDSIIconrenderer(final DSIIconrenderer dsiIconrenderer) {
        this.logCh.log(10000000, 2032531);
        this.dsiIconrenderer = dsiIconrenderer;
    }
    
    private synchronized RenderingInfo getFromEventIconCache(int n, int n2) {
        this.logCh.log(10000000, 2032532, (long)n, (long)n2);
        Key key = new Key(n, n2);
        RenderingInfo renderingInfo = (RenderingInfo)this.eventMap.get(key);
        return renderingInfo;
    }
    
    private synchronized RenderingInfo getFromPoiIconCache(int n, int n2) {
        this.logCh.log(10000000, 2032533, (long)n, (long)n2);
        Key key = new Key(n, n2);
        RenderingInfo renderingInfo = (RenderingInfo)this.poiMap.get(key);
        return renderingInfo;
    }
    
    private synchronized RenderingInfo getFromRoadIconCache(int n, int n2) {
        this.logCh.log(10000000, 2032534, (long)n, (long)n2);
        Key key = new Key(n, n2);
        RenderingInfo renderingInfo = (RenderingInfo)this.roadMap.get(key);
        return renderingInfo;
    }
    
    private synchronized void putIntoEventIconCache(final int n, final int n2, final RenderingInfo renderingInfo) {
        this.logCh.log(10000000, 2032535, renderingInfo);
        final Key key = new Key(n, n2);
        this.eventMap.put(key, renderingInfo);
    }
    
    private synchronized void putIntoPoiIconCache(final int n, final int n2, final RenderingInfo renderingInfo) {
        this.logCh.log(10000000, 2032536, renderingInfo);
        final Key key = new Key(n, n2);
        this.poiMap.put(key, renderingInfo);
    }
    
    private synchronized void putIntoRoadIconCache(final int n, final int n2, final RenderingInfo renderingInfo) {
        this.logCh.log(10000000, 2032537, renderingInfo);
        final Key key = new Key(n, n2);
        this.roadMap.put(key, renderingInfo);
    }
    
    public RenderingInfo getResourceIdForTMCEventIcon(final int n, final int n2) {
        this.logCh.log(10000000, 2032538, n, n2);
        final RenderingInfo fromEventIconCache = this.getFromEventIconCache(n, n2);
        if (fromEventIconCache != null) {
            this.logCh.log(10000000, 2032539, fromEventIconCache);
            return fromEventIconCache;
        }
        if (this.dsiIconrenderer == null) {
            this.logCh.log(100000, 2032540);
            return null;
        }
        final EventQueueElement eventQueueElement = new EventQueueElement(1000, n, n2);
        this.eventIconQueue.queue(eventQueueElement);
        return eventQueueElement.waitForResponse();
    }
    
    public void getResourceIdForPoiIconAsync(final int n, final int n2, final PoiIconCallback poiIconCallback) {
        this.logCh.log(10000000, 2032541, n, n2);
        final RenderingInfo fromPoiIconCache = this.getFromPoiIconCache(n, n2);
        if (fromPoiIconCache != null) {
            this.logCh.log(10000000, 2032542, fromPoiIconCache);
            poiIconCallback.renderingInfoReceived(n, n2, fromPoiIconCache);
        }
        if (this.dsiIconrenderer == null) {
            this.logCh.log(100000, 2032543);
            return;
        }
        final PoiQueueElement element = new PoiQueueElement(1001, n, n2, poiIconCallback);
        this.poiIconQueue.queue(element);
    }
    
    public RenderingInfo getResourceIdForPOIIcon(final int n, final int n2) {
        this.logCh.log(10000000, 2032544, n, n2);
        final RenderingInfo fromPoiIconCache = this.getFromPoiIconCache(n, n2);
        if (fromPoiIconCache != null) {
            this.logCh.log(10000000, 2032545, fromPoiIconCache);
            return fromPoiIconCache;
        }
        if (this.dsiIconrenderer == null) {
            this.logCh.log(100000, 2032540);
            return null;
        }
        final PoiQueueElement poiQueueElement = new PoiQueueElement(1001, n, n2, null);
        this.poiIconQueue.queue(poiQueueElement);
        return poiQueueElement.waitForResponse();
    }
    
    public ExtRenderingInfo getRenderingInformationForRoadIcon(final int n, final int n2) {
        this.logCh.log(10000000, 2032546, n, n2);
        final ExtRenderingInfo extRenderingInfo = (ExtRenderingInfo)this.getFromRoadIconCache(n, n2);
        if (extRenderingInfo != null) {
            this.logCh.log(10000000, 2032547, extRenderingInfo);
            return extRenderingInfo;
        }
        if (this.dsiIconrenderer == null) {
            this.logCh.log(100000, 2032540);
            return null;
        }
        final RoadQueueElement roadQueueElement = new RoadQueueElement(1002, n, n2);
        this.roadIconQueue.queue(roadQueueElement);
        return (ExtRenderingInfo)roadQueueElement.waitForResponse();
    }
    
    public void renderingInformationForRoadIcon(final int n, final TextRenderingInfo textRenderingInfo) {
        this.logCh.log(10000000, 2032548, textRenderingInfo, n);
        final ExtRenderingInfo info = new ExtRenderingInfo(n, textRenderingInfo.fontreference, textRenderingInfo.fontSize, textRenderingInfo.fontColor, textRenderingInfo.deltaX, textRenderingInfo.deltaY);
        this.roadIconQueue.dequeue(info);
    }
    
    public void resourceIdForPOIIcon(final int n) {
        this.logCh.log(10000000, 2032549, n);
        final RenderingInfo info = new RenderingInfo(n);
        this.poiIconQueue.dequeue(info);
    }
    
    public void resourceIdForTMCEventIcon(final int n) {
        this.logCh.log(10000000, 2032550, n);
        final RenderingInfo info = new RenderingInfo(n);
        this.eventIconQueue.dequeue(info);
    }
    
    public void asyncException(final int n, final String s, final int n2) {
        this.logCh.log(10000, 2032551, new Integer(n), s, new Integer(n2));
    }
    
    public void fileForPOIIcon(final String s) {
    }
    
    public void fileForRoadClassIcon(final String s) {
    }
    
    public void fileForRoadIcon(final String s, final TextRenderingInfo textRenderingInfo) {
    }
    
    public void fileForTMCEventIcon(final String s) {
    }
    
    public void fileForTargetIcon(final String s) {
    }
    
    public void fileForTrafficRegulationIcon(final String s) {
    }
    
    public void resourceIdForRoadClassIcon(final int n) {
    }
    
    public void resourceIdForTargetIcon(final int n) {
    }
    
    public void resourceIdForTrafficRegulationIcon(final int n) {
    }
    
    class Key
    {
        private int firstIndex;
        private int secondIndex;
        
        public Key(final int firstIndex, final int secondIndex) {
            this.firstIndex = firstIndex;
            this.secondIndex = secondIndex;
        }
        
        public int getFirstIndex() {
            return this.firstIndex;
        }
        
        public int getSecondIndex() {
            return this.secondIndex;
        }
        
        public int hashCode() {
            int n = 17;
            n = 37 * n + this.firstIndex;
            n = 37 * n + this.secondIndex;
            return n;
        }
        
        public boolean equals(final Object o) {
            if (this == o) {
                return true;
            }
            if (!(o instanceof Key)) {
                return false;
            }
            final Key key = (Key)o;
            return this.secondIndex == key.secondIndex && this.firstIndex == key.firstIndex;
        }
    }
    
    class RequestQueue
    {
        private LinkedList queue;
        
        RequestQueue() {
            this.queue = new LinkedList();
        }
        
        void queue(final QueueElement queueElement) {
            synchronized (this) {
                IconRenderer.this.logCh.log(10000000, 2032552, queueElement);
                if (this.queue.isEmpty()) {
                    IconRenderer.this.logCh.log(10000000, 2032553);
                    this.queue.add(queueElement);
                    this.callDsi(queueElement);
                }
                else {
                    this.queue.add(queueElement);
                }
                IconRenderer.this.logCh.log(10000000, 2032554, this.queue.size());
            }
        }
        
        private void callDsi(final QueueElement queueElement) {
            try {
                switch (queueElement.getRequestType()) {
                    case 1002:
                        IconRenderer.this.logCh.log(10000000, 2032555);
                        final RoadQueueElement roadQueueElement = (RoadQueueElement)queueElement;
                        IconRenderer.this.dsiIconrenderer.renderingInformationForRoadIcon(roadQueueElement.getIconReference(), roadQueueElement.getTextLength());
                        break;
                    case 1001:
                        IconRenderer.this.logCh.log(10000000, 2032556);
                        final PoiQueueElement poiQueueElement = (PoiQueueElement)queueElement;
                        IconRenderer.this.dsiIconrenderer.resourceIdForPOIIcon(poiQueueElement.getCatNumber(), poiQueueElement.getSubIndex());
                        break;
                    case 1000:
                        IconRenderer.this.logCh.log(10000000, 2032557);
                        final EventQueueElement eventQueueElement = (EventQueueElement)queueElement;
                        IconRenderer.this.dsiIconrenderer.resourceIdForTMCEventIcon(eventQueueElement.getIconId(), eventQueueElement.getSubIndex());
                        break;
                    default:
                }
            }
            catch (final DSIFatalException ex) {
                IconRenderer.this.logCh.log(10000, 2032558, ex);
            }
            catch (final DSINonFatalException ex2) {
                IconRenderer.this.logCh.log(10000, 2032558, ex2);
            }
        }
        
        synchronized void dequeue(final RenderingInfo renderingInfo) {
            IconRenderer.this.logCh.log(10000000, 2032559, renderingInfo, this.queue.size());
            if (this.queue.isEmpty()) {
                IconRenderer.this.logCh.log(100000, 2032560, renderingInfo);
            }
            else {
                QueueElement queueElement = (QueueElement)this.queue.removeFirst();
                queueElement.setRenderingInfo(renderingInfo);
                if (!this.queue.isEmpty()) {
                    queueElement = (QueueElement)this.queue.getFirst();
                    this.callDsi(queueElement);
                }
            }
        }
    }
    
    class EventQueueElement extends QueueElement
    {
        private int iconId;
        private int subIndex;
        
        public EventQueueElement(final int n, final int iconId, final int subIndex) {
            super(n);
            this.iconId = iconId;
            this.subIndex = subIndex;
        }
        
        int getIconId() {
            return this.iconId;
        }
        
        int getSubIndex() {
            return this.subIndex;
        }
        
        protected void putIntoCache(final RenderingInfo renderingInfo) {
            IconRenderer.this.putIntoEventIconCache(this.iconId, this.subIndex, renderingInfo);
        }
        
        public String toString() {
            final StringBuffer sb = new StringBuffer(80);
            sb.append("[");
            sb.append("request type: ");
            sb.append(super.requestType);
            sb.append("icon id: ");
            sb.append(this.iconId);
            sb.append("sub index: ");
            sb.append(this.subIndex);
            sb.append("]");
            return sb.toString();
        }
    }
    
    class RoadQueueElement extends QueueElement
    {
        private int iconReference;
        private int textLength;
        
        public RoadQueueElement(final int n, final int iconReference, final int textLength) {
            super(n);
            this.iconReference = iconReference;
            this.textLength = textLength;
        }
        
        int getIconReference() {
            return this.iconReference;
        }
        
        int getTextLength() {
            return this.textLength;
        }
        
        protected void putIntoCache(final RenderingInfo renderingInfo) {
            IconRenderer.this.putIntoRoadIconCache(this.iconReference, this.textLength, renderingInfo);
        }
        
        public String toString() {
            final StringBuffer sb = new StringBuffer(80);
            sb.append("[");
            sb.append("request type: ");
            sb.append(super.requestType);
            sb.append("icon reference: ");
            sb.append(this.iconReference);
            sb.append("text length: ");
            sb.append(this.textLength);
            sb.append("]");
            return sb.toString();
        }
    }
    
    class PoiQueueElement extends QueueElement
    {
        private int catNumber;
        private int subIndex;
        private PoiIconCallback callback;
        
        public PoiQueueElement(final int n, final int catNumber, final int subIndex, final PoiIconCallback callback) {
            super(n);
            this.catNumber = catNumber;
            this.subIndex = subIndex;
            this.callback = callback;
        }
        
        int getCatNumber() {
            return this.catNumber;
        }
        
        int getSubIndex() {
            return this.subIndex;
        }
        
        protected void putIntoCache(final RenderingInfo renderingInfo) {
            IconRenderer.this.putIntoPoiIconCache(this.catNumber, this.subIndex, renderingInfo);
        }
        
        synchronized void setRenderingInfo(final RenderingInfo renderingInfo) {
            IconRenderer.this.logCh.log(10000000, 2032561);
            if (this.callback != null) {
                this.callback.renderingInfoReceived(this.catNumber, this.subIndex, renderingInfo);
            }
            else {
                super.setRenderingInfo(renderingInfo);
            }
        }
        
        public String toString() {
            final StringBuffer sb = new StringBuffer(80);
            sb.append("[");
            sb.append("request type: ");
            sb.append(super.requestType);
            sb.append("icon id: ");
            sb.append(this.catNumber);
            sb.append("sub index: ");
            sb.append(this.subIndex);
            sb.append("]");
            return sb.toString();
        }
    }
    
    abstract class QueueElement
    {
        protected int requestType;
        private boolean responseReceived;
        private RenderingInfo renderingInfo;
        
        public QueueElement(final int requestType) {
            this.responseReceived = false;
            this.requestType = requestType;
        }
        
        int getRequestType() {
            return this.requestType;
        }
        
        synchronized RenderingInfo waitForResponse() {
            IconRenderer.this.logCh.log(10000000, 2032562);
            while (!this.responseReceived) {
                try {
                    IconRenderer.this.logCh.log(10000000, 2032563);
                    final long currentTimeMillis = System.currentTimeMillis();
                    this.wait(5000L);
                    final long currentTimeMillis2 = System.currentTimeMillis();
                    if (!this.responseReceived) {
                        IconRenderer.this.logCh.log(10000000, 2032564, currentTimeMillis2 - currentTimeMillis);
                        break;
                    }
                    continue;
                }
                catch (final InterruptedException ex) {
                    ex.printStackTrace();
                }
            }
            if (this.renderingInfo != null) {
                this.putIntoCache(this.renderingInfo);
            }
            return this.renderingInfo;
        }
        
        protected abstract void putIntoCache(final RenderingInfo p0);
        
        synchronized void setRenderingInfo(final RenderingInfo renderingInfo) {
            IconRenderer.this.logCh.log(10000000, 2032565);
            this.renderingInfo = renderingInfo;
            this.responseReceived = true;
            this.notifyAll();
            IconRenderer.this.logCh.log(10000000, 2032566);
        }
    }
}
