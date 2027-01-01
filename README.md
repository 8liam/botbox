# Botbox

Bots that browse the web for you, each in a sealed computer of its own on your Mac.

A bot runs on your own Claude or ChatGPT plan. Its browser, shell and files are in a Linux machine that cannot reach your files, your Mac, your home network or your tailnet.

**Status: early.** Do not give a bot the password of an account that matters. It asks for one on a card and never sees it, but a program in its machine can read it and send it to any site that is open. [What stays open](docs/ENGINE.md#what-stays-open) has the rest.

## The app

- A bot has a name, a character, a job, a model and a list of sites. Write to it as in any chat. Its browser is on the right, and you can take the mouse over at any time.
- A bot can install apps from Ubuntu and Flathub in its machine and use them, such as LibreOffice. They show in the same place at the right, and you take over in the same way.
- A step in the browser or in an app that sends, buys, deletes or signs in waits until you have seen its exact content and allowed it. A bot with a shell can go around this, so it is a brake and no wall.
- When a page wants a sign-in, the bot asks for your password on a card. Its model does not get it, and the bot can then open only a short list of sites.
- A group is a chat with several bots, on Claude and GPT mixed as you like. They answer one after the other and read each other. `@Name` asks only one.
- A bot has a main chat and side chats for things you do once. They share its computer, files and notes.
- `@Name` in a chat with one bot brings in another. It gets a task, works on it in its own computer and hands the answer back.
- Chats stay until you clear them. An old chat can still be read and deleted at the right.
- Scheduled messages go out at a set time while this Mac is awake. Price watches look at a page every few hours. Ask a bot for either, and it fills in the form for you.
- Drop a file with text on the window, or press Cmd+O, to give it to a bot. A bot can hand you a table or a text to save.
- Your Macs find each other over Tailscale. Pair two of them once, with a code that one shows and you type on the other. Then each one shows the bots of all of them, and you can chat, watch the browser and take it over from any Mac. The one with the bot has to be awake.
- Closing the window leaves the app in the Dock, and it tells you when a bot is done or needs you. The bots go on after you quit too.
- Bots leave 30 percent of your plan to you and never go on into paid use.

Everything lies in `~/.botbox-app`, which may be a link to a bigger disk. macOS asks once whether Botbox may read files there.

## Build

It needs macOS 15 on Apple silicon, Apple's command line tools (`xcode-select --install`), and Claude Code or Codex, signed in with your own plan. It is written in [Blood](https://github.com/anomalyco/blood) 0.0.26:

```sh
curl -fsSL https://blood-lang.org/install.sh | sh -s -- --version 0.0.26
export PATH="$HOME/.blood/bin:$PATH"
```

Then, in a clone of this repo:

```sh
bash scripts/bundle-macos.sh   # makes build/Botbox.app
open build/Botbox.app
```

The first start makes a machine that all bots are copies of. That takes about 15 minutes and 49 GB of free disk, of which about 8 GB stay in use.

The engine is in `engine/`, the window in `app/`. `bash scripts/check.sh` checks, lints and tests both, as GitHub does for each pull request.

## The engine alone

The app does all of this for you. Without the app, `engine/` builds two programs:

```sh
cd engine
blood build botbox.main -o botbox --release
blood build botbox.claude.main -o botbox-claude --release
bash ../scripts/get-bloodwright.sh .   # the program that steers Chrome, made by a workflow of this repo
export PATH="$PWD:$PATH"             # in each terminal that runs the commands below
```

`botbox setup` makes a machine from nothing, and `botbox new` a bot from it. `BOTBOX_HOME` says which bot is meant, and is `~/.botbox` when it is not set.

```sh
botbox setup ~/botbox-first 60622 60630
BOTBOX_HOME=~/botbox-first botbox new ~/.botbox ~/botbox-first 60624 60632
botbox up             # start and serve the machine until Ctrl-C
```

While it runs:

```sh
botbox open "*"       # the whole public web, for a machine that holds nothing worth taking
botbox open pypi.org  # or one site
botbox job "Find price errors on desk lamps and tell me which are real."
botbox say "Begin with three Australian shops."
botbox watch          # see the browser, and take it over
botbox routine add xm6 60 "https://www.bing.com/shop?cc=au&q=sony+wh-1000xm6"
botbox check          # prove what the machine cannot reach
botbox selftest       # prove that the check can fail
botbox down           # stop everything
```

`botbox help` lists all commands. [docs/ENGINE.md](docs/ENGINE.md) says how the machine is sealed and what was tested, [docs/APP.md](docs/APP.md) how the app works.

The machine runs [T3 OS](https://github.com/pingdotgg/t3os), through its [ARM64 port](https://github.com/KeystoneScience/t3os-mac). [Bloodwright](https://github.com/Thimorrow/bloodwright) steers Chrome there, with [a change](engine/bloodwright/botbox.patch) for the bots. The icons are from [Lucide](https://lucide.dev), and `app/src/icons/LICENSE.md` has their licences.
