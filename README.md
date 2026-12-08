# arply

`arply` is a small Linux command-line tool for discovering devices on a local network using ARP. It can print responding devices’ IP addresses and, optionally, their MAC addresses.

Use it only on networks you own or have permission to scan. ARP discovery is limited to the local network segment.

## Requirements

- Linux
- GCC
- Bash
- Permission to use raw packet sockets (usually run with `sudo`)

## Build
First cone project: 
```git clone https://github.com/temptnko/arply```

From the repository root:

```bash
cd scan/
./install.sh
```
## How to run
run: ``` sudo arply [flags]  ``` to list flags

## Options
```  
Flags:

    -h, --help — Show help
    -r, --recursive — Show each sent request
    -m, --mac — Get each device’s MAC address
    -Q, --quick — Perform a quick but loud scan; automatically enables the ARP protocol
    -I <interface name>, --interface — Specify the interface to scan
    -o <file>, --output — Specify an output file
    --start <IPv4 address> — IPv4 address to start from
    --end <IPv4 address> — IPv4 address to end at

```

## Example
For default scan run: ```sudo arply -arm  ```
This slowly scans active interface and reports back into stdout listing each reply (showing IP and MAC address of each device).

**Note:** This program must be run with root privileges (ignoring -h flag).
