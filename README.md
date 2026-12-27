# botbox

A computer of its own for a coding agent, on your Mac.

The agent gets a full Linux desktop with a browser, a shell and passwordless sudo. It reaches the web sites that you open for it, one by one. `botbox check` tries to get from the machine to your files, your Mac, your home network and your tailnet, and says what it found.

**Status: early.** The sealed start, the proxy, the check, the broker for the API key and Claude Code in the machine work. Attacks by an agent that was misled have not been tried yet, and nothing exists for signed-in sites. Do not give it a real password.

## How it works

- The computer is a virtual machine that runs [T3 OS](https://github.com/pingdotgg/t3os), through the [ARM64 port](https://github.com/KeystoneScience/t3os-mac-legacy) for Apple silicon.
- The process behind the machine runs in a macOS sandbox that denies it every outgoing connection. Root inside the machine cannot change that.
- The one way out is a small proxy on the Mac. It serves the sites on your list, on ports 80 and 443 and at public IPv4 addresses, and refuses everything else. Every request is in a log.
- The API key stays on the Mac, in the Keychain. The machine gets a random token that a broker on the Mac exchanges for answers of the model, and that dies with the run it was made for. The broker writes every request anew and has a limit for the day.
- No folders are shared.

[docs/DESIGN.md](docs/DESIGN.md) has the reasons, the order of work and what is still open.

## Use

`botbox-claude` takes the arguments of `claude` and runs Claude Code in the machine while `botbox up` runs. Each folder on the Mac has an empty folder of its own in the machine. Nothing is copied between them.

The machine lives in `~/.botbox`, which may be a link to a bigger disk. Its `t3os` folder is a checkout of the port with a machine that its own `./dev/guest bootstrap` has set up.

```sh
botbox check          # prove what the machine cannot reach
botbox selftest       # prove that the check can fail
botbox open pypi.org  # open a site
botbox open "*"       # or the whole public web, for a machine that holds nothing worth taking
botbox up             # start and serve the machine until Ctrl-C
botbox down           # stop everything
botbox key <file      # keep the API key in the Keychain
botbox limit 5        # let the model cost five dollars a day
```

## What was tested, and what stays open

The check plants listeners on every address of the Mac and shows first that they hear the Mac itself. Then root in the machine tries them straight, by datagram, by a hand-made packet to the Mac's loopback and through the proxy. It also tries the router, the internet past the proxy over IPv4, IPv6 and ping, DNS lookups by two ways, and any `ADDRESS:PORT` you name. A made-up secret in a file on the Mac is searched for on the whole disk of the machine. The self-test takes the network seal, the address rule, the site rule and the file wall away one at a time and expects red in that place only.

Not covered:

- An unknown hole in macOS or its virtualization. The process that runs the virtual hardware belongs to Apple and stands outside the sandbox.
- What an open site does with the data it gets. The agent can send an open site anything it can read.
- Software that already runs on the Mac under your account. It can change all of this, and it can ask the Keychain for the API key.
- Runs that share the machine. They are one user there, so one can take the token of another while that one lives.
- The exact cost. The day's limit is kept with list prices and with money set aside before each request, and one request can pass it by a little. Give the API key a limit of its own.

## Build

botbox is written in [Blood](https://github.com/anomalyco/blood) 0.0.22.

```sh
blood check
blood lint
blood test
blood build botbox.main -o botbox --release
blood build botbox.claude.main -o botbox-claude --release
```
