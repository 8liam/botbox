# Botbox app

A window for bots that browse for you, each in a sealed machine of its own. Written in Blood for macOS
on Apple silicon. The engine is [botbox](https://github.com/8liam/botbox). It is expected in the
folder beside this one.

```sh
blood build botbox.main -o botbox-app --release    # the window
bash scripts/bundle-macos.sh                       # build/Botbox.app, with the engine inside
blood test
```

It needs macOS 15 on Apple silicon, Apple's command line tools (`xcode-select --install`), and Claude Code
or Codex, signed in with your own plan. The first start makes a machine that all bots are copies of. That
takes about 15 minutes and 49 GB of free disk, of which about 8 GB stay in use.

- A bot has a name, a character, a job, a model and a list of sites. Write to it as in any chat. Its
  browser is on the right, and you can take the mouse over at any time.
- A step that sends, buys, deletes or publishes waits until you have seen its exact content and allowed it.
- A group is a chat with several bots, on Claude and GPT mixed as you like. They answer one after the
  other and read each other. `@Name` asks only one.
- Clear chat lets a bot forget. The old chat can still be read and deleted at the right.
- Scheduled messages go out at a set time on the days you choose, while this Mac is awake. Price watches
  look at a page every few hours. Ask a bot for either in the chat, and it fills in the form for you.
- Give a bot a file with text, such as a list of things to look for: drop it on the window, or press Cmd+O.
- A bot can hand you a file, such as a table of prices for a spreadsheet. You press Save and choose where.
- Closing the window leaves the app in the Dock, and it tells you when a bot is done or needs you. Quit ends
  the app. The bots go on either way.
- Settings has the switch for a start after a restart, and all keys.

Everything lies in `~/.botbox-app`, which may be a link to a bigger disk. macOS asks once whether Botbox
may read files there.

[docs/DESIGN.md](docs/DESIGN.md) says how it works.
