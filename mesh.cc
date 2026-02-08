#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/applications-module.h"
#include "ns3/netanim-module.h"

using namespace ns3;

int main()
{
    NodeContainer nodes;
    nodes.Create(15);

    PointToPointHelper p2p;
    p2p.SetDeviceAttribute("DataRate", StringValue("5Mbps"));
    p2p.SetChannelAttribute("Delay", StringValue("2ms"));

    InternetStackHelper stack;
    stack.Install(nodes);

    AnimationInterface anim("mesh.xml");

    NetDeviceContainer devices[105];
    Ipv4AddressHelper address;
    int index = 0;

    for (int i = 0; i < 15; i++)
    {
        for (int j = i + 1; j < 15; j++)
        {
            NodeContainer pair(nodes.Get(i), nodes.Get(j));
            devices[index] = p2p.Install(pair);

            std::ostringstream subnet;
            subnet << "10.1." << index << ".0";

            address.SetBase(subnet.str().c_str(), "255.255.255.0");
            address.Assign(devices[index]);

            index++;
        }
    }

    int x = 0, y = 0;
    for (int i = 0; i < 15; i++)
    {
        anim.SetConstantPosition(nodes.Get(i), x, y);

        x += 30;
        if (x > 120)
        {
            x = 0;
            y += 30;
        }
    }
UdpEchoServerHelper server(9);
ApplicationContainer serverApp = server.Install(nodes.Get(14));
serverApp.Start(Seconds(1));
serverApp.Stop(Seconds(10));

UdpEchoClientHelper client(Ipv4Address("10.1.13.2"), 9);
client.SetAttribute("MaxPackets", UintegerValue(10));
client.SetAttribute("Interval", TimeValue(Seconds(1)));
client.SetAttribute("PacketSize", UintegerValue(1024));

ApplicationContainer clientApp = client.Install(nodes.Get(0));
clientApp.Start(Seconds(2));
clientApp.Stop(Seconds(10));

    Simulator::Stop(Seconds(10));
    Simulator::Run();
    Simulator::Destroy();
}
