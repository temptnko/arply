# arply

`arply` is a small Linux command-line tool for discovering devices on a local network using ARP. It can print responding devices’ IP addresses and, optionally, their MAC addresses.

Use it only on networks you own or have permission to scan. ARP discovery is limited to the local network segment.

## Requirements

- Linux
- GCC
- Bash
- Permission to use raw packet sockets (usually run with `sudo`)

## Build

From the repository root:

```bash
mkdir -p scan/bin
cd scan
./install.sh
