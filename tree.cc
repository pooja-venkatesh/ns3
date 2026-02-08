#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/netanim-module.h"

using namespace ns3;

int main()
{
    NodeContainer nodes;
    nodes.Create(15);

    PointToPointHelper p2p;
    p2p.SetDeviceAttribute("DataRate", StringValue("5Mbps"));
    p2p.SetChannelAttribute("Delay", StringValue("2ms"));

    AnimationInterface anim("tree.xml");

    // Root connections
    p2p.Install(nodes.Get(0), nodes.Get(1));
    p2p.Install(nodes.Get(0), nodes.Get(2));

    // Level 2
    p2p.Install(nodes.Get(1), nodes.Get(3));
    p2p.Install(nodes.Get(1), nodes.Get(4));
    p2p.Install(nodes.Get(2), nodes.Get(5));
    p2p.Install(nodes.Get(2), nodes.Get(6));

    // Level 3
    p2p.Install(nodes.Get(3), nodes.Get(7));
    p2p.Install(nodes.Get(3), nodes.Get(8));
    p2p.Install(nodes.Get(4), nodes.Get(9));
    p2p.Install(nodes.Get(4), nodes.Get(10));
    p2p.Install(nodes.Get(5), nodes.Get(11));
    p2p.Install(nodes.Get(5), nodes.Get(12));
    p2p.Install(nodes.Get(6), nodes.Get(13));
    p2p.Install(nodes.Get(6), nodes.Get(14));

    // ⭐ Node positions
    anim.SetConstantPosition(nodes.Get(0), 60, 0);

    anim.SetConstantPosition(nodes.Get(1), 30, 30);
    anim.SetConstantPosition(nodes.Get(2), 90, 30);

    anim.SetConstantPosition(nodes.Get(3), 15, 60);
    anim.SetConstantPosition(nodes.Get(4), 45, 60);
    anim.SetConstantPosition(nodes.Get(5), 75, 60);
    anim.SetConstantPosition(nodes.Get(6), 105, 60);

    int x = 0;
    for (int i = 7; i < 15; i++)
    {
        anim.SetConstantPosition(nodes.Get(i), x, 90);
        x += 20;
    }

    Simulator::Stop(Seconds(5));
    Simulator::Run();
    Simulator::Destroy();
}
