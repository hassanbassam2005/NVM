# NVM — Network Visibility Monitor

NVM (Network Visibility Monitor) is a native Windows network monitoring tool written in **modern C++ (C++17)** using **Qt** for the interface and **Npcap (libpcap)** for packet capture.

It focuses on **overall network visibility**: total traffic, protocol distribution, and top remote endpoints — with a clean architecture that separates capture, decoding, statistics, and presentation.

---

## Why NVM

Most beginner projects either:
- freeze the UI,
- mix capture logic with widgets,
- or rely on high-level APIs that cannot see real traffic.

NVM is built the way **real tools** are built:

- low-level packet capture (pcap)
- background capture threads
- lock-safe statistics aggregation
- UI updated on a timer, not per packet

---

## Features

- Live packet capture using **Npcap**
- Adapter discovery (Wi-Fi / Ethernet)
- Start / Stop capture safely
- BPF filter support (e.g. `tcp port 443`)
- Real-time totals:
  - packets
  - bytes in / out
- Protocol breakdown:
  - TCP / UDP / ICMP / Other
- Top remote IPs by traffic usage
- Responsive Qt Widgets UI
- Clean separation between core logic and UI

---

## Architecture Overview

The project follows a layered design:

