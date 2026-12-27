# Design

## The first version

It is done when an agent in the machine can finish a coding task and use its browser, and `botbox check` proves that it cannot reach the Mac, other machines at home, the tailnet or a file on the Mac. Until then no real account goes in. The agent uses an API key of its own with a low spending limit.

## Why the network needs its own wall

The machine runs under [Lima](https://github.com/lima-vm/lima) with user-mode networking. Lima answers each connection of the guest by dialling the same address from the `limactl` process on the Mac (`pkg/services/forwarder/tcp.go` in gvisor-tap-vsock 0.9.1). So the guest reaches whatever the Mac reaches.

`networkOpts.hostLoopback: false` closes the gateway address only. The Mac's own network address, other machines at home, local containers and the tailnet stay open.

The guest has sudo, so a firewall inside it is no wall. The wall has to stand on the Mac:

1. `botbox up` starts `limactl` with `sandbox-exec` and a profile that denies outgoing connections. Allowed are Lima's own Unix sockets and one fixed loopback port, the machine's SSH. A sandbox is inherited by every child, so it also covers the process that Lima leaves running. No admin rights are needed.
2. An SSH reverse tunnel gives the guest `127.0.0.1:3128`, which leads to the proxy on the Mac.
3. The proxy looks the name up itself, refuses the name when any IPv4 answer is not public, and connects to exactly the address it checked. A name that changes its answer later gains nothing.

IPv6 is refused. Machines at home have public IPv6 addresses, and nothing tells them apart from the internet.

## Rules

- **Fail closed.** Without `botbox up` the agent does not start.
- **Prove it, with a control.** `botbox check` opens a listener on every address of the Mac and first connects to it from the Mac. Only then does a failed attempt from the guest mean anything.
- **Treat what comes out of the machine as hostile.**
- **Blood's checker still accepts some unsafe programs**, by its own notes. So the sandbox of macOS is the wall, and Blood code decides only what the proxy lets through.

## Open questions

- Does the machine start under the sandbox profile at all? Nothing has been tried yet.
- Does the sandbox also stop DNS lookups that `limactl` makes for the guest? They would be a way to leak data.
- Which guest settings give the proxy to every program: login shells, services of the user, `apt` under sudo and Chrome?
- A router may answer on its public address from inside the home. The proxy cannot know that address.

## Order of work

1. The proxy, the sealed start and the isolation check.
2. A program that agent clients run in place of `claude`, which starts Claude Code inside the machine.
3. A gate: the API key stays on the Mac, sites are allowed one by one, every request is logged, and one switch stops everything.
4. Planted fake secrets, and attempts to make the agent leak them. No real account before this passes.
5. A second machine for the browser with signed-in sites, a vault that fills passwords the agent never sees, and approval on the phone.
