# botbox

A computer of its own for a coding agent, on your Mac.

The agent gets a full Linux desktop with a browser, a shell and passwordless sudo. It reaches the web sites that you open for it, one by one. `botbox check` tries to get from the machine to your files, your Mac, your home network and your tailnet, and says what it found.

**Status: early.** The sealed start, the proxy and the check work. Running an agent, the broker for its API key and everything about signed-in sites do not exist yet. Do not give it a real password.

## How it works

- The computer is a virtual machine that runs [T3 OS](https://github.com/pingdotgg/t3os), through the [ARM64 port](https://github.com/KeystoneScience/t3os-mac-legacy) for Apple silicon.
- The process behind the machine runs in a macOS sandbox that denies it every outgoing connection. Root inside the machine cannot change that.
- The one way out is a small proxy on the Mac. It serves the sites on your list, on ports 80 and 443 and at public IPv4 addresses, and refuses everything else. Every request is in a log.
- No folders are shared.

[docs/DESIGN.md](docs/DESIGN.md) has the reasons, the order of work and what is still open.

## Use

The machine lives in `~/.botbox`, which may be a link to a bigger disk. Its `t3os` folder is a checkout of the port with a machine that its own `./dev/guest bootstrap` has set up.

```sh
botbox check          # prove what the machine cannot reach
botbox selftest       # prove that the check can fail
botbox open pypi.org  # open a site
botbox up             # start and serve the machine until Ctrl-C
botbox down           # stop everything
```

## What was tested, and what stays open

The check plants listeners on every address of the Mac and shows first that they hear the Mac itself. Then root in the machine tries them straight, by datagram, by a hand-made packet to the Mac's loopback and through the proxy. It also tries the router, the internet past the proxy over IPv4, IPv6 and ping, DNS lookups by two ways, and any `ADDRESS:PORT` you name. A made-up secret in a file on the Mac is searched for on the whole disk of the machine. The self-test takes the network seal, the address rule, the site rule and the file wall away one at a time and expects red in that place only.

Not covered:

- An unknown hole in macOS or its virtualization. The process that runs the virtual hardware belongs to Apple and stands outside the sandbox.
- What an open site does with the data it gets. The agent can send an open site anything it can read.
- Software that already runs on the Mac under your account. It can change all of this.

## Build

botbox is written in [Blood](https://github.com/anomalyco/blood) 0.0.22.

```sh
blood check
blood lint
blood test
blood build botbox.main -o botbox --release
```
