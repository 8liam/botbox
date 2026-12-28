# Botbox app

A window for bots that browse for you, each in a sealed machine of its own. Written in Blood for macOS
on Apple silicon. The engine is [botbox](https://github.com/8liam/botbox). It is expected in the
folder beside this one.

```sh
blood build botbox.main -o botbox-app --release    # the window
bash scripts/bundle-macos.sh                       # build/Botbox.app, with the engine inside
blood test
```

[docs/DESIGN.md](docs/DESIGN.md) says how it works.
