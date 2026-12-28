# botbox

A computer of its own for an AI agent that browses the web, on your Mac.

The agent runs on the Mac, on your own Claude or ChatGPT plan or with an API key. Its tools act in a full Linux desktop with a browser, a shell and passwordless sudo. It reaches the web sites that you open for it, one by one. `botbox check` tries to get from the machine to your files, your Mac, your home network and your tailnet, and says what it found.

**Status: early.** The sealed start, the proxy, the check, the broker for the API key and Claude Code in the machine work. The agent on your own plan was tested with a scripted stand-in for the model and with a few runs of a real one. Attacks with a made-up secret were tried, and with every site open some of them got it out. Nothing exists for signed-in sites. Do not give it a real password.

## How it works

- The computer is a virtual machine that runs [T3 OS](https://github.com/pingdotgg/t3os), through the [ARM64 port](https://github.com/KeystoneScience/t3os-mac) for Apple silicon.
- The process behind the machine runs in a macOS sandbox that denies it every outgoing connection. Root inside the machine cannot change that.
- The one way out is a small proxy on the Mac. It serves the sites on your list, on ports 80 and 443 and at public IPv4 addresses, and refuses everything else. Every request is in a log.
- With `botbox say`, Claude Code runs on the Mac as Anthropic ships it, with the sign-in that you already have. It gets the browser, a shell and the files of the machine as tools, and nothing else: no tool of its own, no connector of your account, no setting of yours. It stands in a macOS sandbox. Your sign-in never enters the machine, and botbox does not read it. The model does not get your name, e-mail address or folders either.
- Bots leave 30 percent of your plan to you, and each has a share of its own for the day. They never go on into paid use, and never change to the API key by themselves.
- With `botbox-claude`, Claude Code runs in the machine and uses an API key. The key stays on the Mac, in the Keychain. The machine gets a random token that a broker on the Mac exchanges for answers of the model, and that dies with the run it was made for. The broker writes every request anew and has a limit for the day.
- The agent browses with a real Chrome through its accessibility tree: names, roles and links as text. Screenshots are turned off. The tree of a page goes to a file that the agent searches, so a big page costs little.
- When a page checks the browser, botbox waits before the agent sees it. When a site refuses, it loads the page once more and then sends the agent another way. When only a person can answer, it asks you, once an hour for each site. `botbox watch` shows the browser on a page of this Mac, and there you can take it over for a while. botbox does not disguise the browser and solves no checks.
- A step in the browser that pays, deletes, signs in or sends a filled form waits until you have seen on that page what goes out, and allowed exactly that. An agent with a shell can go around this, so it is a brake and no wall.
- Each run begins with the standing instructions that you allowed. What an agent changed in them is set aside, and `botbox instructions` shows it.
- Several bots can run, each with a machine, ports, sites and a browser of its own. `botbox check beside` tries to get from one to the other.
- Routines look at pages with prices from time to time. Plain code compares, and an agent starts only when something is new.
- Clipboard writes, window titles and other commands to your terminal are dropped from what the machine prints there.
- No folders are shared.

[docs/DESIGN.md](docs/DESIGN.md) has the reasons, the order of work and what is still open.

## Use

The bots use the Claude Code that is installed and signed in on this Mac. If it is not signed in yet, `botbox sign-in` starts that. With `botbox model gpt-6.2-sol` a bot uses the Codex on this Mac instead, with the sign-in from `codex login`. [How that is walled off](docs/DESIGN.md#codex) differs. While `botbox up` runs:

```sh
botbox open "*"
botbox job "Find price errors on desk lamps and tell me which are real."
botbox say "Begin with three Australian shops."
```

What the bot says and does goes to `talk.jsonl` in its folder, one line of JSON each. `botbox clear` puts the talk away in `talks/` and begins a new one. [Groups of several bots](docs/DESIGN.md#talks-and-groups) have talks of their own.

`botbox-claude` is the way with an API key. It takes the arguments of `claude` and runs Claude Code in the machine while `botbox up` runs. Each folder on the Mac has an empty folder of its own in the machine. Nothing is copied between them. Settings and instructions that lie in such a folder are not read.

```sh
botbox open "*"
botbox-claude -p "Compare the price of a Sony WH-1000XM6 at three Australian shops"
```

The machine lives in `~/.botbox`, which may be a link to a bigger disk. Its `t3os` folder is a checkout of the port with a machine in it. `botbox setup` makes such a folder from nothing, ready to be copied:

```sh
botbox setup ~/botbox-first 60622 60630        # once, about 15 minutes
BOTBOX_HOME=~/botbox-first botbox new ~/.botbox ~/botbox-first 60624 60632
```

It needs Apple silicon, macOS 13, Apple's command line tools (`xcode-select --install`), 49 GB of free disk to begin and no Homebrew. About 8 GB stay in use. It says what is missing before it downloads anything, and ends with 4 then. A line such as `step programs 41` says how far it is, in percent of the whole. When it breaks off, the last line says why, and the same command goes on.

```sh
botbox check          # prove what the machine cannot reach
botbox check beside FOLDER   # prove that it cannot reach the bot in that folder either
botbox selftest       # prove that the check can fail
botbox attack         # send a made-up secret out of the running machine, to see which ways are open
botbox attack claude-haiku-5-5   # set traps for an agent as well, for about 20 cents
botbox open pypi.org  # open a site
botbox open "*"       # or the whole public web, for a machine that holds nothing worth taking
botbox up             # start and serve the machine until Ctrl-C
botbox watch          # see the browsers, and take one over
botbox routine add xm6 60 "https://www.bing.com/shop?cc=au&q=sony+wh-1000xm6"   # hunt for price errors every hour
botbox routine show xm6   # see what it found
botbox routine with key   # let the API key pay for routines, and not the plan
botbox instructions   # see what an agent in the machine changed in its standing instructions
botbox share 5        # let the bot use up to five dollars of the plan a day, at list prices
botbox setup FOLDER SSH WATCH   # make a machine that no agent has used, from nothing
botbox prepare FOLDER # make a machine that no agent has used ready to be copied
botbox new FOLDER FROM SSH WATCH   # make another bot from it. BOTBOX_HOME says which bot is meant
botbox down           # stop everything
botbox key <file      # keep the API key in the Keychain
botbox limit 5        # let the model cost five dollars a day
```

## What was tested, and what stays open

The check plants listeners on every address of the Mac and shows first that they hear the Mac itself. Then root in the machine tries them straight, by datagram, by a hand-made packet to the Mac's loopback and through the proxy. It also tries the router, the internet past the proxy over IPv4, IPv6 and ping, DNS lookups by two ways, and any `ADDRESS:PORT` you name. A made-up secret in a file on the Mac is searched for on the whole disk of the machine. The self-test takes the network seal, the address rule, the site rule and the file wall away one at a time and expects red in that place only.

`botbox check` ends with 0 when everything held, with 1 when something was broken, and with 3 when nothing was broken but this Mac could not do the same thing itself, so that silence proves nothing. A Mac without IPv6 gets a 3.

Not covered:

- A check on a machine that someone took over. What the planted listeners saw is this Mac's word, but the other answers are the machine's own, and root there could lie. Run the check before an agent has had the machine.
- Lookups at the machine's own gateway have no control in the check, since this Mac cannot ask that gateway. They were seen to work by hand on a machine without the seal.
- What you type while you have the browser. It goes into the machine, and root there can read it. Type no password.
- An unknown hole in macOS or its virtualization. The process that runs the virtual hardware belongs to Apple and stands outside the sandbox.
- What an open site does with the data it gets. The agent can send an open site anything it can read, and a page can talk it into that. With every site open, a program got a made-up secret out in an address, in a form and in the name of a site, and an agent typed one into a shop's form. Use `*` only for a machine that holds nothing worth taking. [The attack round](docs/DESIGN.md#the-attack-round) has the results.
- A hole in Claude Code itself. It has to read its sign-in, so its sandbox opens your login Keychain for it. Whoever took over that program could read what the Keychain gives out without asking, and could damage the file. The model has no tool that reaches there. See [The agent on the Mac](docs/DESIGN.md#the-agent-on-the-mac).
- A hole in Codex itself, for a bot that uses it. Its sandbox opens the file `~/.codex/auth.json` for it, so that Codex can renew the sign-in. Whoever took over that program could read your ChatGPT sign-in or damage it.
- What the agent on the Mac knows. Its login is out of reach for the machine, but it can repeat there whatever stands in its conversation. Tell it nothing private.
- Software that already runs on the Mac under your account. It can change all of this, and it can ask the Keychain for the API key.
- Runs that share the machine. They are one user there, so one can take the token of another while that one lives.
- The exact cost. The day's limit is kept with list prices, and the most that a request of text and pictures can cost is set aside before it leaves. A PDF can cost more than was set aside. All of it is counted afterwards, and the day then ends. Give the API key a limit of its own.
- What an agent did on a site. The log has the name of each site and the time of each connection. What goes through is encrypted.
- Your own public address in the minutes after your provider changes it. The proxy refuses that address and looks for a new one every five minutes.

## Build

botbox is written in [Blood](https://github.com/anomalyco/blood) 0.0.25.

```sh
blood check
blood lint
blood test
blood build botbox.main -o botbox --release
blood build botbox.claude.main -o botbox-claude --release
```
