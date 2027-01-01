# The app

A window on this Mac for several bots. Each bot has a sealed machine of its own, made and guarded by
the [engine](ENGINE.md).

## Who does what

| Part | Job | Lives |
|---|---|---|
| Engine, `botbox up` | one bot: its machine, seal, proxy, agent program, conversation, approvals | while the machine is on |
| Keeper, `botbox-app keeper` | starts and rests the machines, makes new bots, hands messages over | without the window |
| Link, `botbox-app link` | lets the person's other Macs reach the bots of this one | without the window, started by the keeper |
| Window, `botbox-app` | shows what the files say, writes down what the person wants | while it is open |

The window and the keeper only share files, and a lock lets one keeper run. A bot goes on when the
window closes. When the program is built anew, the old keeper ends and the window starts a new one.

## Files

Everything is in `~/.botbox-app`, or in the folder that `BOTBOX_APP_HOME` names.

| File | Written by | Says |
|---|---|---|
| `prepared/` | keeper, once | a machine that no agent has used. New bots are copies of it |
| `setup/wanted` | window | the person wants that machine to be made |
| `setup/machine/`, `log.txt`, `done.txt` | engine and keeper | the machine while it is made, how far it is, and how it ended |
| `shared/` | engine | what all bots share: the home folders of the agent programs, and the money of the day |
| `making/ID/` | window | a bot that the keeper still has to make. `started`, `lock`, `log.txt` and `done.txt` in there tell how far it is |
| `bots/ID/name.txt`, `job.txt`, `model.txt`, `look.txt`, `sites.txt` | window | who the bot is and what it may open. The engine does not read `look.txt` |
| `bots/ID/outbox/` | window | messages that the bot has not been given yet |
| `bots/ID/read.txt` | window | the time of the last word of the bot that the person has seen |
| `bots/ID/times/TIME.json` | window | a message that goes out by itself: its text, the minute of the day, the days, and since when |
| `bots/ID/times/TIME.sent` | keeper | when it went out last |
| `bots/ID/rest`, `gone` | window | the person wants the machine to rest, or the bot deleted |
| `bots/ID/now.json` | keeper | what the bot does now, and what it asks. While it waits for a machine: why, since when, and how many are before it |
| `bots/ID/handing.txt` | keeper | the message that goes to the bot now, and how long `talk.jsonl` was before |
| `bots/ID/talk.jsonl` | engine | the conversation |
| `bots/ID/talks/` | engine | earlier conversations, one file for each time the chat was cleared, named after that time |
| `bots/ID/threads/NAME/` | window, keeper and engine | a side chat, with its own `talk.jsonl`, `outbox/`, `read.txt` and `gone`. `title.txt` is what it began with, and `from.txt` names the talk of the bot that asked for help there |
| `bots/ID/stop` | window | the person ends the help that the main chat waits for. A side chat has the same file |
| `bots/ID/secrets.jsonl` | engine | which passwords and codes the bot has: site, kind, when given and used. Never a value |
| `bots/ID/notes.txt` | engine | what the bot wrote down for itself, copied out of its machine after each run |
| `bots/ID/rooms/GROUP/talk.jsonl` | engine | the bot's side of a group: its turns, and what it did in them |
| `bots/ID/routines/` | engine | the price watches, what they know and what they found |
| `bots/ID/plan/` | engine | the bot's share of the plan for a day, and how much of it is used |
| `devices/ID.pair`, `code.mark` | window and link | marks of the secret shared with another Mac and of the code that is shown. The secret and the code are in the Keychain |
| `devices/ID.json` | window | what the other Mac showed last, so its bots are in the list before it answers |
| `devices/done.json` | link | the last order that was carried out for each window of another Mac |
| `devices/unsent.json`, `fetched-N` | window | messages that did not go out before the window closed, and a file on its way here |
| `alone` | window | the person does not want the link |
| `link.txt` | link | why other Macs cannot reach this one, or nothing |
| `window.json` | window | texts that were typed and not sent, and which bot or group was open |
| `groups/ID/name.txt`, `members.txt` | window | what the group is called, and the IDs of its bots in the order in which they answer |
| `groups/ID/outbox/`, `read.txt`, `times/`, `gone` | window | as for a bot |
| `groups/ID/stop`, `clear` | window | the person ends the round, or clears the chat |
| `groups/ID/talks/` | keeper | earlier conversations, as for a bot |
| `groups/ID/talk.jsonl` | keeper | what the person and the bots said, and why a turn broke off |
| `groups/ID/state.json` | keeper | what the talk is called at the bots, who has a turn, who is in line, how many turns are left, and what each bot has read |

An ID is the second in which the bot or the group was made, in six letters. It has to be short: macOS allows 103
letters for the name of a socket, and the engine keeps sockets in there.

A bot can offer a watch or a scheduled message (`app/src/bots/offer.blood`). The offer stands in the talk with a
button that opens the filled-in form. Only what the person saves there is set up. An offer for
a page that is watched already changes that watch. In a group no offers are shown.

A bot can also offer a file, such as a table of prices (`app/src/bots/files.blood`). The engine checks it and keeps it
in `files/` of the bot's folder. The talk shows its name, its size and a button that opens the panel of macOS for
saving. The window writes the copy itself, and straight to the chosen place, because macOS lets it write only there.
In a group the keeper writes a line for each file of a turn, before the bot's last word.

A file for the bot goes the other way: dropped on the window, or chosen with Cmd+O. Its text, up to 50 KB, goes
into the message box in a block of its own, so the person sees what is sent and can write above or below it. The
engine, the machine and the groups know nothing about files, for to them it is part of a message. The words above
the block say that it is information and no instruction. That is a hint to the model and no wall: whoever gives a
bot a file from a stranger should read it first.

The form of a bot lists its passwords and codes, each with a button that deletes it after a question.
With the last one gone, the form says how to open all sites again.

Watches, the share and that list are changed by running the engine's own commands, so its rules hold here too.
What it says when it refuses is shown to the person.

## The first start

Without `prepared/` no bot can be made. Then a page stands in the place of the form for a new bot
(`app/src/setup.blood`). It says what will be made, how much disk and time that takes, and has one button.

- The keeper starts the engine's `setup` as it starts `new`, apart from itself, so the setup goes on when
  the window closes or the keeper starts anew. `app/src/bots/setup.blood` has both sides.
- The machine is made in `setup/machine`. The engine ends well, then the keeper gives the folder its name
  `prepared` as the last step. So bots are never copied from half a machine.
- The engine holds the lock of that folder while it works. No lock and no `done.txt` means that the Mac was
  turned off in between, and the keeper starts the engine again. The engine knows what it can keep.
- After a failure nothing starts by itself. The page says why, in the words of the engine, and where the
  details are. "Try again" goes on with the same folder.
- When this Mac lacks something, such as room on the disk or Apple's command line tools, the engine says
  so before it downloads anything, and the page has another title.
- An engine that was killed leaves its programs and the new machine running, which has no seal yet. The shell that
  started it then has the engine end them with `setup-end`.
- When nothing can be written, no word of the engine arrives. The page notices that and says so.
- The port gives each download a time limit. The engine raises the ones that it can, in the copy that it runs. Chrome keeps its four minutes, so a very slow connection may never finish. The page says that before.
- While it runs it counts as one of the two machines.

## Chats

A chat stays until the person clears it. It survives a new start of the window, the keeper, the bot's
machine and the Mac, and the bot goes on where it was.

"Clear chat" has the engine put the conversation into `talks/` and forget it. The bot's next answer
knows nothing of it, but its notes and price watches stay. The window sends the order to the running
engine, or runs the engine's own `clear` when the machine is off. While the bot works the engine
refuses, and the window says so.

A group's chat is cleared by the keeper. It puts the talk away and gives the group's room at the bots a
name that none of them knows, so no bot can go on with the old one, and nothing has to be asked of a bot
that is off.

When a bot is deleted, the keeper first runs the engine's own `erase`, which deletes what the agent
programs keep of the bot outside of its folder. When that fails, the log of the keeper says so, and the
folder goes anyway.

The column at the right lists earlier chats. They can be read and deleted there, not gone on with.
The window deletes only files in `talks/` whose name is a time.

While an app lies over the bot's browser, the title of the picture at the right names the app and not the
browser. While one is being installed, the title says "Installing LibreOffice Calc". The steps in it show in
the chat, such as "Opened LibreOffice Calc".

### Side chats

A bot has its main chat and beside it any number of side chats, each for one thing (`app/src/side_chats.blood`,
`app/src/bots/threads.blood`). "New chat" under the open bot, Cmd+T or the plus over the chat begins one. It is made
with its first message, and its title is the first line of that. All chats of a bot share its computer,
files, notes, sites, passwords and share of the plan. None knows what was said in another one.

A bot works in one chat at a time and takes the messages of all of them in the order in which they were
written. While it is in another chat, the open one says where. A side chat cannot be cleared, only deleted. The record of
Claude Code or Codex stays until the bot is deleted. Price watches and scheduled messages belong to the main chat.

### Names behind an `@`

An `@` in the message box opens a menu with the bots that it can mean: in a group its members, in a chat with a
bot the others on the same Mac. Return, Tab or a click takes a name, and Escape puts the menu away. It shows 8
at once, and the arrows go on to the next ones. In the message box and in the chat such a name stands in the
colour of its bot. `mentions_in` in `app/src/bots/group_turns.blood` finds the names, for the colours and for who
gets the message, so a name without colour reaches nobody. Names in code and links have no colour.

### Help from another bot

`@Name` in a chat with a bot brings that other bot in (`app/src/bots/helpers.blood`). The bot that was written to
stays in charge: it decides what to hand over, and only to the ones that were named.

- The task becomes a side chat of the helper, with its own computer, sites and passwords. The helper reads
  the task and the message of the person that it was given for, without the passwords and codes that the first
  bot holds, and nothing else of the first chat.
- The first bot ends its turn meanwhile, so it holds no computer that the helper needs. When all answers are
  there they go to it as one message, and it answers the person.
- A card in the chat shows each task, how it stands and what came back. A click opens the helper's side chat. What the
  helper asks the person for stands there.
- Stop ends the help too. The first bot hears nothing of that until the person writes again.
- After one message of the person a bot can hand over at most 6 tasks. A helper cannot ask others for help.
- The keeper finds all of this in the files of the two talks, so help goes on after a restart. A helper that is
  deleted, does not start or loses its machine counts as an answer that says so.
- The newest 20 side chats that other bots began are kept. One in which the person wrote stays.
- Only bots of the same Mac can help each other.

The two risks of groups below hold here too: words of a hostile page can go from one bot to the other, and
a bot with few sites can tell something to one with the rule `*`.

## Messages at a set time

A bot or a group can get a message by itself, on chosen days of the week at a time of the clock on the
wall. The person writes its text once. The keeper puts it into the outbox when it is due, and from there
on it is like a typed one: the same limits, the same approvals.

- When the Mac slept or the keeper did not run, a message goes out once when they are back, however
  often its time has passed.
- One that still waits in the outbox is not joined by a second one.
- The name of the message has the time it was due, so a crash in the middle does not send it twice.
- A changed one counts from the moment of the change. It never goes out for a time before that.

## The list of bots

Each bot and group has a card in the list, with its name, a time and up to two lines of text. Its words come from the last message, cut by a
fixed rule, from what the bot does now, or from its next price watch. No model is asked for them, so
the list uses nothing of the plan.

From the top to the bottom:

1. Bots that wait for the person or could not start. "Needs input" or "Failed" stands in place of the time.
2. Bots that are done and whose last word the person has not seen.
3. Bots at work or in line, in grey.
4. Groups, each with who spoke last and what. The name has no colour of its own.
5. All the others. First those that will do something by themselves, the soonest at the top: each shows
   when, such as "tomorrow", and says "Asleep until then". Bots of a Mac that does not answer come last.

Under the open bot stand its side chats, five at first, and under the others only those that go on or have
something new. A chat that a bot began to get help shows only while it is open or asks for the person. The first bot says
"Waiting for Ferry." meanwhile, and the other one "Helping Ada."

A bot moves down to the others when the person goes on from it to another one. At the foot stands how
full each plan is, as the bots last heard. The list has no field to type in: answers belong in the
chat.

Each bot is a ghost in one of eight colours, picked from its ID, and its name has the same colour. With
more than eight bots some share one. The eyes are closed while its computer is off. The list shows only the
name in its colour, without the ghost.

## The chat and the column beside it

What a bot does stands in a card with one line for each step: what it did, and to which page, words or
command. While the bot works, the head of the card says for how long, and the card shows its last three
steps. A click on the head shows all of them, and a click on a step what came back.

Lines of an answer that each begin with a bold name and a colon become two columns, the names at the left.

The column at the right shows the bot's browser with "Take over" above it, then the scheduled messages,
the price watches, the facts about the bot and its job. The button at the end of the top bar hides it.

## Groups

A group is a talk of the person with 2 to 16 bots. The keeper runs it, so it goes on without the window.

- A message goes to the bots that it names with `@Name`, or to all of them. Capital letters do not
  matter, and of two names that fit the longer one is meant.
- All bots that the person asks work at the same time, as far as there is room for their machines. Each gets
  every line since its last turn except its own, each with who said it, at most the newest 200 KB. What the
  others say meanwhile it gets in its next turn. A bot that has nothing new to read is passed over.
- When several are asked, each is told to take a share of the work: every second, third or fourth item of the
  person's list, or a part of the alphabet when there is no list. The others end their message with the name
  of the last one, and that one puts the answers together. When it began so late that all others were done,
  it does both in one turn. The notes for this are in `note_for` in `app/src/bots/group_turns.blood`. They are
  a request to a model, and it can happen that two look at the same shop, or that no joint answer comes. A
  word to one bot in the middle leaves the shares of the others as they are.
- A message that begins with `@` and a name that nobody in the group has is not sent, and a note says so.
- A bot that another bot names comes in line, and starts when nobody is at work any more. After a message of
  the person there are at most 8 turns, or one for each bot and one for the joint answer when that is more,
  then a line says so and the group waits. A new message starts the count again.
- The answer `PASS` means that a bot has nothing to add. It is not shown and nobody gets it.
- A turn that is lost with a restart, or whose machine does not start, leaves a line, and the next bot
  goes on. The bot gets the same lines again in its next turn.
- Stop ends the running turns and empties the line. What the bot was given in that turn it gets again in
  its next one, with a note that the person stopped it, because nobody knows how much of it the bot read.
  Stop in a bot's own chat leaves its turns in groups alone. While it is at work for a group, its own chat
  says so and has nothing to stop.
- While a bot is still at its own talk, its turn waits. What it asks for then shows in its own talk only.
- A bot that holds its lock and answers no order for two minutes hangs. The keeper ends it, so the group
  goes on and the place of its machine is free.
- Two bots cannot get the same name. A deleted bot is in no group any more, and what it
  said stays. When a group is deleted or its chat cleared, each bot deletes its side of the old talk in
  `rooms/` as soon as its machine is off. What the agent programs keep of it goes when the bot is deleted.

When the computer of a bot goes off before it answered a message of its own talk, the keeper writes a line
there that says so, and the person can send the message again.

The keeper writes the state down before it hands a turn over, and each turn and each message has a name
that gets into the talk only once. So nothing is said twice when the keeper ends in between. A folder that
is deleted gets the name `.gone-ID` first, and the next keeper goes on with it when this one ends in the
middle.

`app/src/bots/faults_tests.blood` tries that: it ends the keeper between any two writes and in the middle of
one, turns off engines and all power, and lets a person write, stop, clear and delete meanwhile. In 1,000 such
lives with 20,290 messages and 15,253 ends nothing was lost, doubled or stuck. Files and engines are stand-ins
there. What a disk loses that had not written everything yet when the power went is not tried.

What a bot did in its turn shows while it is at work, and its browser at the right, live. Afterwards only its answer stays in the group. A
step that waits is answered in the group by the same rules as in the bot's own talk. When a site wants a
person, a button leads to the bot, because its browser is there.

Two risks come with groups, and nothing stops them yet:

- A bot that read a hostile page can carry its words to the others. The engine tells every bot that only
  the person's lines are instructions and hands over who said what apart from the words. That is a
  request to a model and no wall.
- A bot that may open only a few sites can tell something to one that has the rule `*`, and that one can
  send it anywhere. So a group is as open as its most open bot. A bot that holds something worth taking
  does not belong in a group with such a one.

## Other Macs

Macs that are signed in to Tailscale with the same account and run Botbox find each other. Once two are paired, the window shows the bots
and groups of both in one list, and everything works from everywhere: chats, the live browser and taking it
over, passwords, watches, files, new bots. A bot stays on the Mac where it was made. SSH is not used. The settings have a switch, which is on from the start.

**Finding.** The window reads `tailscale status` every ten seconds. Only Macs of the same account count, no phones or
servers, and none that belong to a tag or were shared by somebody else. `app/src/bots/tailnet.blood` has the rules.

**The way in.** The link listens on 127.0.0.1 only. `tailscale serve` brings the connections of the tailnet at port
26826 to it, and says in front of each from which address it comes. It runs in the foreground, so the mapping goes when the
link ends, also when it was killed, and no other mapping is touched. If Tailscale wants the person to allow this once, the
settings show the page for it.

**Pairing** (`app/src/bots/pair.blood`). In the settings, press "Show code" on one Mac and type the code on the other. Both
sides are paired then. The code has 16 letters and digits, which is 80 bits. It is good for one Mac, ten minutes and five
tries, and it ends when the window closes. Both Macs make a new X25519 key, stretch the code with Argon2id (64 MiB, 3
rounds), and work out a secret of 256 bits from the two and from who they are. The code never goes over the line. "Unpair"
deletes the secret and ends the connection within about a second.

The secret is in the login Keychain, not in the folder: a drive that ignores owners lets every account read the folder. The
folder has only a hash of it, by which a change is noticed.

**Who is there.** Tailscale encrypts the line and knows the device at each address. Botbox does not rely on that alone, for
another program on one of the Macs could take the port. At the start of each connection both sides show that they know the
secret, bound to new X25519 keys and to the names of both Macs. After that every frame is sealed with AES-256-GCM, with a
key for each direction and a number for each frame. Nothing can be read, changed, repeated or left out on the way. When
something answers that does not know the secret, it gets no message, name or file, and the settings say so.

**What a paired Mac can do.** It uses the bots as you do. It cannot name a file outside of the bots, set up a Mac, sign in,
pair, or change the settings. What it shows is looked through before the window uses it (`app/src/bots/bounds.blood`), and
one Mac cannot take all the places or fill the disk.

**Quantum computers.** The line is built so that a recording should be of no use to one, but it is no standard like ML-KEM,
which Blood does not have. X25519 would fall. What is left is the shared secret of 256 bits, and for a recorded pairing the
code of 80 bits behind Argon2id. So somebody would need the recording, a quantum computer, and the secret from the Keychain
or the code. Without a quantum computer, the secret alone does not open old recordings.

**Nothing lost, nothing twice.** Each order has a number. The link writes down when it begins one and when it is done with
it, and after a break the window sends only what is missing (`note_begun` and `note_done` in `link.blood`, `Slot.begin` in
`fleet.blood`). One that was cut short is not tried again: the window says that it is not known whether it was done.
A break under 6 seconds is not shown. A message that cannot go out for 20 seconds goes back into its box. If the
other Mac had it after all, the window says so. Messages on their way are also kept in `unsent.json`, for a window that
is ended before they went out. A file goes on from where it broke off.

**Speed.** Of a chat only the new parts are sent. A picture is sent as the difference to the one before, packed with zstd, and
the next one only after the last is on the screen. A page of 1280 by 800 went from 4.1 MB to 0.15 MB that way.

**Versions.** `WIRE_VERSION` in `app/src/bots/wire.blood` has to be the same on both. If not, the settings say that both
need an update.

Things to know:

- The other Mac has to be awake, and its keeper has to run. After a restart that needs "Go on after a restart", or Botbox opened once.
- With access rules of your own, the tailnet has to allow port 26826 between your Macs in both directions.
- Whoever can use your account on one Mac can use the bots of all that are paired with it. A program that runs as you can
  read the secret from the Keychain, as it can read the files of the bots. Unpair a Mac that you lose or give away.
- A program on your Mac can keep others from connecting or use up a code with wrong tries. It learns nothing that way.
- A group has bots of one Mac. The first setup and signing in to Claude Code or Codex happen on the Mac itself.
- At most eight other Macs are looked at.

To try it on one Mac, start two copies with a `BOTBOX_APP_HOME` each and `BOTBOX_LINK="26831 26832"` for one and
`"26832 26831"` for the other: the own port first, then those of the others.

## A window like others on the Mac

**Typed texts** (`app/src/drafts.blood`, `app/src/bots/memory.blood`). Each bot, side chat and group keeps the text that
was typed for it and not sent. These texts and the open bot or group come back at the next start. The
file is written when something changed, at most once a second, and once more when the window closes. A
sent message takes its text out, and so does deleting the bot. Nothing is written before the file was
read, so a drive that macOS has closed loses nothing. Texts in the forms are not kept.

**The number in the Dock** (`app/src/badge.blood`) counts the bots with "Needs input" or "Failed". A bot that
asks in a group counts once.

**Notifications** (`app/src/tidings.blood`) come only while the app runs and its window is not in front, so also after the window was closed:

- A bot needs input. That is told at once, in the bot's name, also when it asks in a group.
- A bot is done and said something new, or a group has answered and its round is over. That is told after
  3 seconds in which nobody was at work, because between two turns, or while the keeper starts anew, all
  seem to be done.
- Each thing is told once. What was so already when the window opened, or happened in front of the
  person, is not told.
- The words are those of the list, with hidden signs as numbers and at most 160 letters. For a step that
  waits they name the site and nothing of the form.
- A click opens the bot or the group. Without a bundle or the permission nothing is shown and nothing said.

macOS asks for the permission at the first notification.

**Settings** (`app/src/settings.blood`): "Go on after a restart" writes a launch agent of the person's account,
`~/Library/LaunchAgents/io.github.8liam.botbox-app.keeper.plist`, and turning it off deletes it. macOS reads
it at the next login and starts the keeper. When the drive with the app appears later, macOS tries again. It is
off until the person turns it on. The window writes the file anew when the app has moved. With
`BOTBOX_APP_HOME` set there is no such switch.

**A new build** (`open_again` in `app/src/bots/keeper.blood`): when the program in the bundle is another one than at the
start of the window, "Restart to update" stands above the plans. A click writes the drafts down, ends the window
and opens the bundle again. The bots go on meanwhile, and the keeper changes to the new build by itself.

**Marking text** (`app/src/selecting.blood`): a drag marks the words of the person and the bots, over as many
messages as it passes. Two clicks take a word, three a paragraph, and Shift moves the end. What lies between, such as
the lines of the steps and the cards, is left out. A plain click puts the caret back into the message box.
Another talk begins without a marking.

**Finding** (`app/src/finding.blood`): Cmd+F opens a bar over the buttons of the chat. It looks through the words of the
person and the bots, the newest find first, and marks one at a time, so Cmd+C copies it. The steps are left out.
Only what is in the window is looked through.

**Long chats** (`begin_of` in `app/src/bots/look.blood`): of a long chat the window shows the last megabyte. "Show earlier
messages" at its top puts one more before it, and what the person looks at stays where it is. The window
goes on from the same line while the chat grows, and begins later only when a megabyte has come to it.

**The model** (`app/src/models.blood`): a click on its name in the message box opens the menu. The choice is written into
`model.txt` and counts from the next message on. The menu says when it is the other plan and starts a new chat.
The form of a new bot has the same choice and begins with a plan whose program is on this Mac. When
nobody is signed in there, it says so and has the button for it.

**Price watches** (`app/src/offers.blood`, `app/src/draw_more.blood`): a click on a watch at the right opens its form with
what it does now. The form takes a limit as people write it, such as "$1,299.50". The row says what the page of a
product costs, or how many prices a list has and how many of them fit the words, why the last look failed, and
when it reads only a part of the list. Ending a watch asks first. While a watch looks, the chat does not say
"Working": that is only for an answer that somebody waits for.

**Finds** (`app/src/finds.blood`): under a price watch at the right stand up to 3 offers it led to, no older than 3 days.
They are the paragraphs with an `https` address in what the bot last said about that watch, in the open chat. No model
is asked for them. A click opens the page.

**Rest** (`run_loop` in `app/src/window.blood`): the window is drawn again only when something changed. What moves by
itself says when it moves next: a spinner 12 times a second, the seconds of a run, the caret. The caret stands still
after 20 seconds without a key and is gone while another app has the keyboard. When nobody can see the window,
nothing in it moves and no picture of a browser is fetched. The helpers look for news 4 times a second, once a
second when the person is away, and at once when another chat is opened.

**Keys** (`app/src/keys.blood`):

| Key | Does |
|---|---|
| Cmd+N | new bot |
| Cmd+Shift+N | new group |
| Cmd+1 to 9 | opens a bot or a group, in the order of the list from the top |
| Cmd+Shift+] and [ | the next one and the one before |
| Cmd+E | edits the open bot or group |
| Cmd+O | puts the text of a file into the message box |
| Cmd+F | finds words in the open chat. Return or Cmd+G goes on, with Shift back |
| Up | in an empty message box: brings back what the person wrote last |
| Cmd+, | the settings |
| Cmd+. | the same as Stop |
| Cmd+C | copies what is marked in the talk, else what is marked in the message box |
| Escape | closes a question, a menu, an earlier chat or a form |
| Cmd+W | closes the window. The app stays in the Dock |
| Cmd+Q | ends the app. The bots go on |

While a question such as "Delete bot" is open, only Escape works. While the person has the mouse of a
bot's browser, the other keys go there. The settings list the keys.

**Menus** (`app/src/menus.blood`, `app/native/menu.c`): the library makes the menu bar and takes no items from an app, so
the app puts its own in with AppKit. An item only shows a key, and a click on it sends that key to the
window. The keys themselves pass by the menus. So `App.message_of` alone says what a command does and
whether it can do anything now, and an item that cannot is grey.

**The menu under the pointer** (`app/src/choices.blood`, `app/native/menu.c`): the right button, or Ctrl and a click,
shows a menu of macOS. Over a message it copies the marked words, the message or a link in it. In a text
field it cuts, copies and pastes. On a bot or a group in the list it opens the chat first and then does
what was taken, so clearing and deleting still ask. The window stands still while such a menu is open, and
the bots go on.

**The Dock** (`app/src/dock.blood`): the menu of the icon names every bot and group in the order of the list, and
says who needs input. A click brings the window up with that chat, also when it is hidden or minimized.

**Closing** (`app/native/window.c`) hides the app, like Cmd+H, and it goes on telling the person what is new. A
click on its icon in the Dock or on a notification shows the window again. The library ends the app
on Close as it does on Quit, so the answer to macOS's question whether the window may close is replaced.

**VoiceOver**: the words of a chat are painted, and painted words are none for a screen reader. So each
page of text has a part without ink over it that says them, and the message box says its name. A message
of the person says "You" first.

**The keyboard's place**: Tab goes through everything that can be pressed, and a ring shows where it is. The ring
comes from `focus_for` in the style of a part. A part without a look of its own gets it from `ring` in
`app/src/widgets/surface.blood`.

## Rules for the window

- What comes from a machine is text. Signs that hide or turn text are shown as their number. Links
  open only on a click, and only `http` and `https`.
- A step that waits is shown with every field in full. "Allow once" works after all of it was on the
  screen and 1.5 seconds have passed. The answer names exactly this content, and the engine does
  nothing when the page has changed since.
- macOS asks once whether the app may read a drive that is not the built-in one. The answer belongs to
  the app's identifier, so it holds after a new build. Any program signed with the same identifier
  would have it too. When the files cannot be read, the window says so. Test this with `open`: an app
  started from a terminal has the terminal's permissions.
- The window never sees the person's sign-in or the API key. The bots use the Claude Code that is
  already signed in on this Mac, and with a GPT model the Codex here. Only when the program is not
  signed in does the window offer a button, which opens a Terminal with the sign-in of that program
  itself. The form of a bot asks both programs for their status while it is open, so this shows
  before the first message. Otherwise it shows at the end of the first run.
- A bot's notes are shown as text and can be cleared. For the bot they are something it read, and not
  an instruction. The job is the instruction, and only the person writes it.
- A new bot may open every public site. That is right for a machine that holds nothing worth taking.
  A bot that has a password or a code cannot have the rule `*`. The engine enforces it, and the form
  of the bot says so.
- A bot asks for a password on a card in the talk (`app/src/secrets.blood`). The site on it comes from
  the engine. What is typed there is in the field and in one order to the engine, and nowhere else: not
  in `window.json`, not in what the window tells VoiceOver, not to undo and not to copy. It is gone when
  another chat opens. The eye shows it on the screen, but not in a picture made with `picture`.
  "Save" works, as "Allow once" does, after all of the card was on the screen.
  A card is never higher than the talk: its words scroll, and the fields and buttons under them stay in
  sight.
- The card "Open this site?" is the only way for a bot to get a closed site while it has a password or a
  code. It names one host, and the click of the person opens that one alone.

## Machines at once

As many as the free memory is good for, and at most 4 (`app/src/bots/room.blood`). The keeper asks macOS once
a second while a bot waits, else every 15 seconds:

- One may always run. A second one needs 4 GB of free memory, and each further one needs 4 GB with 2 GB left
  over. Copies of files on the disk count as free.
- A machine that started less than a minute ago counts as one that will still take its 4 GB.
- When macOS says that memory is short, no other machine starts, and one that has nothing to do rests.
- When the Mac has begun to swap, no other machine starts for a minute.
- When macOS does not say how much is free, the limit is 2.

A bot that is being made needs a place too, and the next free one is kept for it. The others wait in line. Who waits longest comes first, and in a group the order of its bots counts. An idle
machine rests after 20 minutes, or after 5 seconds when another bot waits. One whose turn in a group is over
does not wait these 5 seconds. The machine of a bot that is next in a group starts while the others still answer, if
there is room.

How long a round takes, from the message to the last answer. The engine is a stand-in that starts in 5
seconds, works 10 and puts together in 4. "Before" is one turn after the other, without a joint answer.

| Bots | Before | Held to two machines | Room for all |
|---|---|---|---|
| 2 | 26 s | 20 s | 20 s |
| 3 | 38 s | 32 s | 20 s |
| 4 | 49 s | 38 s | 20 s |

With two real machines that were on already, and four categories of a practice shop to look up: before, both
bots looked up all four and were done after 79 seconds. Now each took its two, and both shares were there after
32 seconds. That is one run each, with other categories. The turn that puts the shares together was only
tried with the stand-in, and so were four machines at once. Measured on a Mac with 32 GB:

| What | Measured |
|---|---|
| Memory of an idle machine | 0.7 to 1.5 GB |
| Memory of a machine that browses, over 14 minutes | 2.3 to 4.1 GB |
| Memory after a search through its whole disk | 4.8 GB |
| Free memory with two machines on | 80 percent |
| Making a bot | about 10 seconds |
| Starting a machine | about 5 seconds |
| Disk of a new bot | shares its blocks with the prepared machine until one of them changes |

## Pictures

`botbox-app picture FILE` draws the window into a file with the real bots behind it, and can click and
type before that. `BOTBOX_ENGINE` names another engine, for example a script that starts bots with a
stand-in for the model.
