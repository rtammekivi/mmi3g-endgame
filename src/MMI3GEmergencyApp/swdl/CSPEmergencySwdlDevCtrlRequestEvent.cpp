#include "swdl/CSPEmergencySwdlDevCtrlEvents.hpp"

CSPEmergencySwdlDevCtrlRequestEvent::CSPEmergencySwdlDevCtrlRequestEvent(IHBIStream const& stream)
    : CHBServiceRequestEvent(stream),
      mData(stream)
{
}
