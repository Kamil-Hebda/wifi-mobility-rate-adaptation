# ns-3 Wi-Fi 7 Rate Adaptation PoC (ns-3.47)

## Overview
This project provides a Proof of Concept simulation for Wi-Fi 7 (IEEE 802.11be) rate adaptation. It evaluates adaptation lag for Minstrel vs. Thompson Sampling using a simple 1 AP / 1 STA topology, UDP CBR traffic, and configurable mobility scenarios (drive-by, escape, and chaotic movement).

## Setup & Installation (CRITICAL)
The simulation source file (e.g., `wifi7.cc`) MUST be copied or moved directly into the `scratch/` directory of your ns-3 root installation folder before compiling or running. Example:

```
home/user/ns-3.47/scratch/wifi7.cc
```

Then build and run from the ns-3 root directory.

## Usage / How to Run
Run the script from the ns-3 root directory using `./ns3 run`:

```
./ns3 run "scratch/wifi7.cc"
```

## Command-Line Arguments
- `--scenario`: Mobility scenario (1 = Escape, 2 = Drive-by, 3 = Chaotic Crowd). Default: 2.
- `--wifiManager`: Rate control algorithm (`Minstrel` or `Thompson`). Default: `Thompson`.
- `--velocity`: STA speed in m/s. Default: 20.0.
- `--apDistanceY`: AP distance from the road in meters (used only in Scenario 2). Default: 10.0.

## Examples
Drive-by with Thompson sampling at 35 m/s:
```
./ns3 run "scratch/wifi7 --scenario=2 --wifiManager=Thompson --velocity=35"
```

Escape scenario with Minstrel at 15 m/s:
```
./ns3 run "scratch/wifi7 --scenario=1 --wifiManager=Minstrel --velocity=15"
```

Chaotic crowd scenario at 8 m/s:
```
./ns3 run "scratch/wifi7 --scenario=3 --velocity=8"
```
