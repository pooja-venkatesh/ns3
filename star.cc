#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/netanim-module.h"

using namespace ns3;

int main()
{
    NodeContainer centralNode;
    centralNode.Create(1);

    NodeContainer leafNodes;
    leafNodes.Create(14);   // total 15 nodes

    PointToPointHelper p2p;
    p2p.SetDeviceAttribute("DataRate", StringValue("5Mbps"));
    p2p.SetChannelAttribute("Delay", StringValue("2ms"));

    InternetStackHelper stack;
    stack.Install(centralNode);
    stack.Install(leafNodes);

    Ipv4AddressHelper address;

    for (int i = 0; i < 14; i++)
    {
        NodeContainer pair(centralNode.Get(0), leafNodes.Get(i));
        NetDeviceContainer devices = p2p.Install(pair);

        std::ostringstream subnet;
        subnet << "10.1." << i+1 << ".0";

        address.SetBase(subnet.str().c_str(), "255.255.255.0");
        address.Assign(devices);
    }

    AnimationInterface anim("star.xml");

    Simulator::Run();
    Simulator::Destroy();
    return 0;
}
