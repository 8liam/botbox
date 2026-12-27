# botbox

A computer of its own for a coding agent, on your Mac.

The agent gets a full Linux desktop with a browser, a shell and passwordless sudo. It can reach the public web. It cannot reach your files, your Mac, your home network or your tailnet.

**Status: early.** The address rules and the request parser of the proxy are written and tested. The proxy itself, the sealed start and the isolation check are not. Do not trust it with a real password yet.

## How it works

- The computer is a virtual machine that runs [T3 OS](https://github.com/pingdotgg/t3os), through the [ARM64 port](https://github.com/KeystoneScience/t3os-mac-legacy) for Apple silicon.
- The process behind the machine runs in a macOS sandbox that denies it every outgoing connection. Root inside the machine cannot change that.
- The one way out is a small proxy on the Mac. It allows ports 80 and 443 on public IPv4 addresses and refuses everything else.
- No folders are shared.

[docs/DESIGN.md](docs/DESIGN.md) has the reasons, the order of work and what is still open.

## Build

botbox is written in [Blood](https://github.com/anomalyco/blood) 0.0.22.

```sh
blood check
blood lint
blood test
```
