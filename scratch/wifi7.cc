#include "ns3/applications-module.h"
#include "ns3/core-module.h"
#include "ns3/internet-module.h"
#include "ns3/mobility-module.h"
#include "ns3/network-module.h"
#include "ns3/wifi-module.h"
#include "ns3/yans-wifi-helper.h"

#include <iomanip>
#include <iostream>

using namespace ns3;

static uint64_t g_lastTotalPackets = 0;
static uint32_t g_payloadSize = 1472;
static const double g_intervalSeconds = 0.1;

static void
ReportThroughput(Ptr<UdpServer> server)
{
  uint64_t totalPackets = server->GetReceived();
  uint64_t intervalPackets = totalPackets - g_lastTotalPackets;
  g_lastTotalPackets = totalPackets;

  uint64_t bytes = intervalPackets * g_payloadSize;
  double throughputMbps = (bytes * 8.0) / 1e6 / g_intervalSeconds;

  std::cout << std::fixed << std::setprecision(2)
            << Simulator::Now().GetSeconds() << ", " << throughputMbps << std::endl;

  Simulator::Schedule(Seconds(g_intervalSeconds), &ReportThroughput, server);
}

int
main(int argc, char* argv[])
{
  std::string wifiManager = "Thompson";
  double velocity = 20.0;
  double apDistanceY = 10.0;
  uint32_t payloadSize = 1472;
  uint32_t runNumber = 1;
  uint32_t scenario = 2;
  double dataRateBps = 5e9;
  double simTime = 0.0;

  CommandLine cmd(__FILE__);
  cmd.AddValue("wifiManager", "Rate adaptation manager: Minstrel or Thompson", wifiManager);
  cmd.AddValue("velocity", "STA velocity in m/s", velocity);
  cmd.AddValue("apDistanceY", "AP Y-coordinate in meters", apDistanceY);
  cmd.AddValue("payloadSize", "UDP payload size in bytes", payloadSize);
  cmd.AddValue("runNumber", "RNG run number", runNumber);
  cmd.AddValue("scenario", "Scenario: 1=Escape, 2=Drive-by, 3=Chaotic", scenario);
  cmd.Parse(argc, argv);

  RngSeedManager::SetRun(runNumber);
  g_payloadSize = payloadSize;

  NodeContainer apNode;
  apNode.Create(1);
  NodeContainer staNode;
  staNode.Create(1);

  MobilityHelper apMob;
  MobilityHelper staMob;

  if (scenario == 1)
  {
    // Escape: AP at origin, STA moves away along X
    simTime = 100.0 / velocity;

    Ptr<ListPositionAllocator> apPos = CreateObject<ListPositionAllocator>();
    apPos->Add(Vector(0.0, 0.0, 0.0));
    apMob.SetPositionAllocator(apPos);
    apMob.SetMobilityModel("ns3::ConstantPositionMobilityModel");
    apMob.Install(apNode);

    Ptr<ListPositionAllocator> staPos = CreateObject<ListPositionAllocator>();
    staPos->Add(Vector(1.0, 0.0, 0.0));
    staMob.SetPositionAllocator(staPos);
    staMob.SetMobilityModel("ns3::ConstantVelocityMobilityModel");
    staMob.Install(staNode);

    Ptr<ConstantVelocityMobilityModel> staCvm =
        staNode.Get(0)->GetObject<ConstantVelocityMobilityModel>();
    staCvm->SetVelocity(Vector(velocity, 0.0, 0.0));
  }
  else if (scenario == 2)
  {
    // Drive-by: AP offset in Y, STA passes by along X
    simTime = 100.0 / velocity;

    Ptr<ListPositionAllocator> apPos = CreateObject<ListPositionAllocator>();
    apPos->Add(Vector(50.0, apDistanceY, 0.0));
    apMob.SetPositionAllocator(apPos);
    apMob.SetMobilityModel("ns3::ConstantPositionMobilityModel");
    apMob.Install(apNode);

    Ptr<ListPositionAllocator> staPos = CreateObject<ListPositionAllocator>();
    staPos->Add(Vector(0.0, 0.0, 0.0));
    staMob.SetPositionAllocator(staPos);
    staMob.SetMobilityModel("ns3::ConstantVelocityMobilityModel");
    staMob.Install(staNode);

    Ptr<ConstantVelocityMobilityModel> staCvm =
        staNode.Get(0)->GetObject<ConstantVelocityMobilityModel>();
    staCvm->SetVelocity(Vector(velocity, 0.0, 0.0));
  }
  else if (scenario == 3)
  {
    // Chaotic: STA random-walks inside a 100x100 m square
    simTime = 20.0;

    Ptr<ListPositionAllocator> apPos = CreateObject<ListPositionAllocator>();
    apPos->Add(Vector(50.0, 50.0, 0.0));
    apMob.SetPositionAllocator(apPos);
    apMob.SetMobilityModel("ns3::ConstantPositionMobilityModel");
    apMob.Install(apNode);

    Ptr<ListPositionAllocator> staPos = CreateObject<ListPositionAllocator>();
    staPos->Add(Vector(0.0, 0.0, 0.0));
    staMob.SetPositionAllocator(staPos);
    staMob.SetMobilityModel("ns3::RandomWalk2dMobilityModel",
                            "Mode",
                            StringValue("Time"),
                            "Time",
                            TimeValue(Seconds(1.0)),
                            "Speed",
                            StringValue("ns3::ConstantRandomVariable[Constant=" +
                                        std::to_string(velocity) + "]"),
                            "Bounds",
                            RectangleValue(Rectangle(0.0, 100.0, 0.0, 100.0)));
    staMob.Install(staNode);
  }
  else
  {
    NS_LOG_UNCOND("Unknown scenario; defaulting to Drive-by (2)");
    simTime = 100.0 / velocity;

    Ptr<ListPositionAllocator> apPos = CreateObject<ListPositionAllocator>();
    apPos->Add(Vector(50.0, apDistanceY, 0.0));
    apMob.SetPositionAllocator(apPos);
    apMob.SetMobilityModel("ns3::ConstantPositionMobilityModel");
    apMob.Install(apNode);

    Ptr<ListPositionAllocator> staPos = CreateObject<ListPositionAllocator>();
    staPos->Add(Vector(0.0, 0.0, 0.0));
    staMob.SetPositionAllocator(staPos);
    staMob.SetMobilityModel("ns3::ConstantVelocityMobilityModel");
    staMob.Install(staNode);

    Ptr<ConstantVelocityMobilityModel> staCvm =
        staNode.Get(0)->GetObject<ConstantVelocityMobilityModel>();
    staCvm->SetVelocity(Vector(velocity, 0.0, 0.0));
  }

  WifiHelper wifi;
  wifi.SetStandard(WIFI_STANDARD_80211be);

  if (wifiManager == "Minstrel")
  {
    wifi.SetRemoteStationManager("ns3::MinstrelHtWifiManager");
  }
  else if (wifiManager == "Thompson")
  {
    wifi.SetRemoteStationManager("ns3::ThompsonSamplingWifiManager");
  }
  else
  {
    NS_LOG_UNCOND("Unknown wifiManager value; using ThompsonSamplingWifiManager");
    wifi.SetRemoteStationManager("ns3::ThompsonSamplingWifiManager");
  }

  YansWifiChannelHelper channel = YansWifiChannelHelper::Default();
  YansWifiPhyHelper phy;
  phy.SetChannel(channel.Create());

  // 6 GHz band with 160 MHz channel width (EHT)
  phy.Set("ChannelSettings", StringValue("{0, 160, BAND_6GHZ, 0}"));

  Ssid ssid = Ssid("driveby-eht");

  WifiMacHelper mac;
  mac.SetType("ns3::StaWifiMac", "Ssid", SsidValue(ssid), "ActiveProbing", BooleanValue(false));
  NetDeviceContainer staDevices = wifi.Install(phy, mac, staNode);

  mac.SetType("ns3::ApWifiMac", "Ssid", SsidValue(ssid));
  NetDeviceContainer apDevices = wifi.Install(phy, mac, apNode);

  InternetStackHelper internet;
  internet.Install(apNode);
  internet.Install(staNode);

  Ipv4AddressHelper address;
  address.SetBase("10.1.1.0", "255.255.255.0");
  Ipv4InterfaceContainer staIf = address.Assign(staDevices);
  address.Assign(apDevices);

  uint16_t port = 9;
  UdpServerHelper server(port);
  ApplicationContainer serverApps = server.Install(staNode.Get(0));
  serverApps.Start(Seconds(0.0));
  serverApps.Stop(Seconds(simTime));

  UdpClientHelper client(staIf.GetAddress(0), port);
  client.SetAttribute("MaxPackets", UintegerValue(0xFFFFFFFF));
  client.SetAttribute("PacketSize", UintegerValue(g_payloadSize));

  double intervalSec = (g_payloadSize * 8.0) / dataRateBps;
  client.SetAttribute("Interval", TimeValue(Seconds(intervalSec)));

  ApplicationContainer clientApps = client.Install(apNode.Get(0));
  clientApps.Start(Seconds(0.5));
  clientApps.Stop(Seconds(simTime));

  std::cout << "Time(s), Throughput(Mbps)" << std::endl;
  Ptr<UdpServer> serverApp = serverApps.Get(0)->GetObject<UdpServer>();
  Simulator::Schedule(Seconds(g_intervalSeconds), &ReportThroughput, serverApp);

  Simulator::Stop(Seconds(simTime));
  Simulator::Run();
  Simulator::Destroy();

  return 0;
}