#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/csma-module.h"
#include "ns3/netanim-module.h"

using namespace ns3;

int main()
{
    NodeContainer nodes;
    nodes.Create(20);

    CsmaHelper csma;
    csma.SetChannelAttribute("DataRate", StringValue("100Mbps"));
    csma.SetChannelAttribute("Delay", TimeValue(NanoSeconds(6560)));

    NetDeviceContainer devices = csma.Install(nodes);

    InternetStackHelper stack;
    stack.Install(nodes);

    Ipv4AddressHelper address;
    address.SetBase("10.1.2.0", "255.255.255.0");
    address.Assign(devices);

    AnimationInterface anim("bus.xml");

    // ⭐ Force nodes in straight line
    for (int i = 0; i < 20; i++)
    {
        anim.SetConstantPosition(nodes.Get(i), 10 * i, 50);
    }

    Simulator::Stop(Seconds(10));
    Simulator::Run();
    Simulator::Destroy();
}
