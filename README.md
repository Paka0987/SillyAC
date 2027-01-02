# Silly.AC

THIS IS THE ORIGINAL MENU IF YOU GOT IT FROM ANYWHERE ELSE IT IS FAKE

A mod menu for **Animal Company** on Quest, written in native ARM64 C++. It has its own touch board that you hold on your hand, 20 themes, a sound board and one place for every setting.

**[Try the menu in 3D](https://paka0987.github.io/SillyAC/)** in your browser: spin it, open its pages, flip its switches and try every theme.

![Menu pages](docs/menu.png)

## Preview

20 themes are included:

![Themes](docs/themes.png)

The emote wheel:

![Emote wheel](docs/emote-wheel.png)

The pictures are rendered on a PC from the menu's own code, not taken in a headset.

## Menu layout

| Category | What is inside |
| --- | --- |
| Settings | Start Tutorial, mod settings, themes, menu, color, animation, sound, notifications, laser panel, presets and credits |
| Enabled Mods / Favorite Mods | Quick access to what you use |
| Movement | Car Mode (with a plane, a jet and a helicopter), Flying, Speed, Climbing, Stick Walk, Jump Button, Glider, Hover, Soft Landing, Web Shooters, Noclip, Gravity Modifier |
| Teleport | Waypoints, Players, Teleport Gun, Ender Pearl, Home Trip, Go Back, Rewind, Unstuck, Void Rescue |
| Yourself | Rig (Ghost Monkey, Invisible and more), RPC Blocker, Size Changer, Voice Changer, Clean Mic, Long Arms, Quick Wheel, Punch Mod, No Monster Grab, money |
| Visual | ESP, Night Vision, Head Lamp, Radar, Wrist Info, Unlock All Cosmetics |
| Visual | ESP (radar, names, boxes, tracers, Breadcrumb Trail), Night Vision, Head Lamp, Wrist Info, Performance Mode |
| Items | Spawn Items, Item Kit, Bags, Item Abilities (Water Shapes, Water Stream, Rain, Flood, Red And Blue, Item Black Hole), Edit Items, Loot, Builder, Goop Builds, Prefabs, Item Lock, Grab Anywhere, Recall Item, Bring My Items, Item Finder |
| Weapons | Held Weapons (ammo, fire rate, recoil), Endless Revolver, Endless Flare Gun, Arena Guns, Powers (Air Strike, Tracking Missiles, Hollow Purple, Item Domain), Jutsus (Rasengan, Chidori, Fireball, Water Dragon, Shadow Clones, Susanoo, Planetary Devastation and more), Dragon Ball (Super Saiyan, Kamehameha, Ki Blasts, Spirit Bomb, Destructo Disc, Instant Transmission), Powers Hurt Players, Projectile Gun |
| Experimental | Giant Water Ball, Bot Movement, Sell From Anywhere, Increase Sell Value, Il2Cpp Dump, Dev Mode |
| Fun | Item Wings, Emotes, Pets (any pet follows you, only on your screen), Sound Board with Online Sounds, Music (theremin, ukulele and songs), Rock Printer, Hand Effects, Effect Gun, Sound Button |
| Silly Bot | A talking bot that listens to voice chat and spawns items or teleports you when asked, and Voice Control for your own mods |
| Room | Join SILLYAC (the room for everyone with this menu), join any code, a random room or your last room, and leave. As the host you can also lock the room so nobody new gets in, or grant the host to someone else. The owner of the menu also has events and messages here |
| Online | How many menu users are online, who in your code uses the menu, and update messages |
| Plugins | Mods made by other people, each plugin with its own page |
| Experimental | Giant Water Ball, Bot Movement, Il2Cpp Dump, Increase Sell Value, Sell From Anywhere, item bags. Not tried in the game yet |

## Controls

- Press **Y** to open the menu. The button can be changed in Settings > Menu Settings.
- Touch a row with a finger of your other hand to press it. Lift your finger before the next press. Sliding over the board presses nothing.
- The tabs on the left open the categories. The arrows under them show more tabs.
- The icons at the top open Favorite Mods (star), Enabled Mods (tick), Settings (gear) and Search (magnifier). The power icon leaves the room when you press it twice.
- A row with a switch turns a mod or setting on and off. A row with two arrows changes a value. Hold an arrow to keep changing it.
- A row with an arrow at its end opens another page. The arrow at the top left goes back one page.
- Pressing a row shows what it does at the bottom of the board.
- Hold the grip on the menu hand while touching a mod to add it to Favorite Mods.
- **Menu Placement** in Settings > Menu Settings: **On Hand** holds the menu on your hand. **In Front** floats it in front of you, so both hands can press it.
- **Settings** at the end of a page opens the settings for the mods on that page. All of them are also in Settings > Mod Settings.
- **Quick Wheel** (in Yourself): hold the left stick in, point at a favorite mod and let go to switch it. Let go in the middle to cancel. The button can be changed in Settings > Menu Settings.
- Mods marked `(N/A)` were not found in your game version.

## Tutorial

The first time you use the menu, Silly Bot asks if you want to learn it. **No Thanks** closes the question and it never comes back. **Yes, Teach Me** takes you to a room with a random code and starts the lesson.

- Silly Bot explains one thing at a time, out loud and in writing. Only you hear it.
- The button you have to touch glows, and the lesson goes on when you have touched it. If you need longer, Silly Bot says it again.
- It takes about 4 minutes. **Skip** goes to the next step and **Stop** ends the lesson.
- At the end you can stay in the room or go to a public one.
- **Start Tutorial** in Settings starts it again whenever you want.

## Online

The **Online** page shows how many people are using the menu right now and who in your code has it too.

- **Menu User Markers** draws a diamond over menu users in your code. The owner of the menu always has a gold crown with "Owner" over it, and other menu users see it without turning anything on. The owner sees their own crown by looking up, and **See My Crown** hides it from them.
- **Mod Checker** has its own page in **Online**. See [Mod Checker](#mod-checker).
- **The menu only works when it is up to date.** When a newer release is out, every mod turns off and the menu only shows how to update: close the game, open the launcher and press **Update**. If the release comes out while you play, you have 5 minutes before that happens. Your settings stay, and the mods you had on come back after the update.
- **Show Others I Use This Menu** hides you when it is off. You also stop seeing others and the owner's events then.
- **Joinable** in Online Settings lets other menu users find your room with **Join Random Menu User**. While it is on, the server also gets your room code, region, game mode and how many players are in it.
- **Watch The Owner's Events** shows the owner's events and messages. Turn it off if you do not want to see them.
- **Event Music Plays Through My Mic** lets your mic play the music of an event for the people around you.
- **Connect To Menu Server** turns all of this off, and nothing is sent anymore.

The menu connects to `astro-online.astro-online.workers.dev`. It sends a random account number, the menu version, and a scrambled code of the room you are in with your player number in it, so menu users in the same room can find each other. While you use Car Mode, it also sends what your car looks like, how its engine runs and which items it is made of, so they can see and hear it. In a battle royale it also sends your name and where you stand, aim and shoot, so the others in the match can see you. Outside of a match it never sends your name, and it never sends your voice or your game account. Goop builds are uploaded when you save one while you are online. The server sees your IP address like every website does and keeps only a scrambled form of it to stop spam.

## Mod Checker

Turn on **Online > Mod Checker** to see which mods the players in your room seem to have. It reads what their games send to everyone anyway. Nothing is sent to them or to the menu's server.

The page lists every player with the mods that were found. Press a player to see how each one was found. You also get a message when something new shows up, and the mods stand over the player's head.

| Shown as | How it is found |
| --- | --- |
| Silly.AC | Their menu is connected to the same server as yours |
| Any other name | A custom property with this name on the player. The game never sets one, so a mod did. Properties that your own player has too are left out |
| Size Changer | A size the game never gives anyone |
| Long Arms | Hands that reach further than the game allows |
| God Mode | Not hurtable for much longer than the 4 seconds after a revive |
| Maybe Fly, Maybe Speed Boost, Maybe Name Changer | It looks like the mod, but a game effect could be the reason |

- Most mods only change something on the player's own headset, and no checker can see those. "Nothing found" does not mean that somebody has no mods.
- What was found stays on the page until the player leaves or you change rooms.

## Events

Shows that everyone with this menu sees at the same moment. Only the owner of the menu can start them in **Room**. Other people do not see the switches, and the server refuses everyone else.

- **Titanic Concert** is a three minute concert on the sea. Everyone floats on a piece of ice in front of the ship, with lyrics and fireworks.
- **Travis Concert** is a three minute show with a 40 meter tall Travis who dances over everyone, with stars, light pillars and a glowing floor.
- **Stickman Fight** is a five minute fight between two stickmen, Boreal with ice and Cinder with lava. Halfway through, each of them opens a world of their own and the two worlds clash.
- **Silly Lore** is the four minute story of Silly and this menu, told by Silly Bot. Silly builds the menu, loses it, builds it again and has to fight Blue Star.
- **Battle Royale** drops everyone onto a giant island in the void, and the last monkey left wins. See [Battle Royale](#battle-royale).

1. **Events Are For** picks who sees it: **This Room** or **Every Menu User** in every room.
2. The owner stands where the crowd should be, looks to where the show should appear and turns the event on. Pick a flat, open place. In other rooms the show appears around the people there.
3. Everybody who will see the show gets a countdown in front of them, 20 seconds for a room and 45 seconds for everyone, with a tick for the last five. The scenery is 5 to 13 MB and is downloaded once, the first time you see the event.
4. The map disappears and the show starts, with low gravity. After it the map comes back.

- People who join during the show join in at the right moment. An event for everyone follows you when you change rooms.
- The music plays through the mics of the menu users, one per group of people who stand together, so players without the menu hear it too. Near the owner it is always the owner's mic. **Event Music Plays Through My Mic** in **Online** turns yours off.
- The songs are not part of this menu. Only mics of people who have the song in their `Sounds` folder play it, and the owner needs it to start the event. Its name has to contain "Juice" and "Titanic", "Travis" and "Concert" or "Stickman" and "Fight". In a room where nobody has the song, the show has no music.
- Silly Lore brings its own sound, because Silly Bot tells the story in it.
- The map is only hidden. You can still bump into its walls, and you stay near the place where you stood.
- Turning the event off stops it for everyone.

### Event protection

So nobody can ruin a show, menu users who are in the same room as the owner cannot use mods while an event plays.

- All their mods turn off for the time of the event, plugins too. Mods cannot be turned on until it is over, and then the same ones come back on.
- They get 10 seconds to put their items away. After that they drop what they hold and cannot grab items until the show ends.
- The menu says so when it starts and when it is over. Leaving the room ends it right away, and the room buttons keep working.
- The owner is not affected. **Protect My Events** in **Room** turns it off or on, also during a show.
- It only reaches people who have this menu, in build 38 or newer, and are connected to the menu server. It does nothing to players without the menu.
- While a protected event plays, the menu asks the server if the owner is in your room. For that it sends the scrambled room code, also when **Show Others I Use This Menu** is off. Nobody else gets to see it.

## Battle Royale

The owner turns on **Battle Royale** in **Room**, for this room or for every menu user, like the other events. You get 30 seconds in a room and 50 seconds for everyone, so put your items away. The map is 13 MB and is downloaded once.

1. You ride the Silly Bus over the island. Walk out the back or squeeze both triggers to jump. Look where you want to go, look down to dive, and steer with your left stick.
2. Touch a chest to open it. Inside are the game's own weapons, shields and food. The color and size of a weapon show how rare it is: **Plain**, **Fresh**, **Shiny**, **Fancy** and **Golden**, from small to big.
3. Trigger shoots. Grip picks up a weapon or reloads, and the trigger of your other hand changes between your two weapons. The map is on that hand too.
4. Stay inside the jelly ring. It gets smaller, and the jelly hurts.
5. The last one left wins. After that everyone goes back to the place they came from.

- A match takes up to 10 minutes, or about 7 with four or fewer players.
- All other mods are off until the match is over. Only the emotes work.
- Nobody really dies and nobody loses items. The weapons look and sound like the game's, but they only hit inside the match.
- When you are out, you watch the rest from above.
- The owner watches from a flying throne, or plays along with **Play In My Battle Royale**.
- **Sit Out** in **Room** keeps you out of the match, or brings you back from it.
- Up to 60 people can play. If only one person plays, five training dummies fill the island.

## Messages from the owner

The owner can send a message to **This Room**, **Every Menu User** or **One Menu User**, picked with **Messages Go To** in **Room**. Your view gets darker, the bot voice reads the message and subtitles show the words. Only you hear it, it does not go through your mic.

- **Type A Message** sends what the owner types. Every `.txt` file in `Messages` gets its own **Send** button, and **Stop The Message** ends it for everyone.
- You can still see and move. Turn off **Watch The Owner's Events** in **Online** if you do not want messages and events.

## Goop builds

**Items > Goop Builds** saves things you stuck together with goop and spawns them again.

1. Stick items together with goop, hold the result and press **Save Held Build**. Type a name for it.
2. Pick a saved build and press **Spawn Goop Build**.

Every build gets a code while you are online. Others type it in **Add Build By Code** to get their own copy. **Delete** removes the build and its code. A build can have up to 40 pieces, and you can keep 100 builds.

## Getting around

- **Waypoints**: save up to 20 spots in Teleport > Waypoints and teleport to them later. **Show Waypoints** draws a tall beam with its name at each one.
- **Home Trip**: click the right stick to go to the selling machine, click it again to return to where you were. Teleport Settings can change the place to the stash, the spawn or your own saved home.
- **Go Back** undoes your last teleport or death. Press it again to go further back.
- **Rewind**: hold the left stick in to fly back the way you came, up to your last teleport.
- **Climb Anywhere**: hold a grip on any wall and pull yourself along.
- **Glider**: stretch both arms out while falling. Look down to dive.
- **Hover**: you float above the ground and the left stick moves you. Set the height and speed in the Movement settings.
- **Breadcrumb Trail** draws your path so you can find the way out of a cave.
- **No Item Weight** (Movement > Speed) stops the items you hold or wear from slowing you down.

## Your body

**Yourself > Rig** changes the body other players see. You keep walking around normally, and thin lines show you where your body is.

- **Ghost Monkey** leaves your body frozen where you are while you walk out of it. Tap **A** to get it back and tap again to freeze it at the new place.
- **Invisible** sends your body far away so nobody can see you. Tap **A** to show or hide yourself. Others probably can't hear you while you are gone, because voices come from the body.
- **Rig Gun** puts your body where you aim. It still copies your head and arms.
- **Grab Rig**: hold the right grip to carry your body in your hand, let go to leave it there.
- **Fake Lag** makes your body move only every now and then.
- **Spin Bot** spins your body. **Head Trick** spins, flips or shakes only your head.
- **Yourself Settings** has the button for Ghost Monkey and Invisible, the lag time, the spin speed and the head trick. Pick another button there if you jump with A.

## Your size

**Size Changer** in **Yourself** makes you small or big, from 0.3 to 3 times your normal size, and other players see it too. Being bigger also gives you more health, that is how the game does it. Hold the left grip and push the left stick up or down to change it, and click the stick for your normal size. **Player Size** in Yourself Settings does the same.

## Your voice

**Voice Changer** in **Yourself** makes others hear you squeaky or muffled. Pick which with **My Voice** in Yourself Settings. You don't hear it yourself, so ask a friend.

**Clean Mic** in **Yourself** makes your own voice clearer for others. It takes out hiss, hum and background noise, evens out how loud you are, and sends your voice in better quality. **Clean Mic Filter** in Yourself Settings sets how strong it is. Pick **Light** if quiet words get lost. The Sound Board, Car Mode and Silly Bot are not filtered.

## Online Sounds

**Fun > Sound Board > Online Sounds** lets you browse the sounds on [myinstants.com](https://www.myinstants.com/en/index/us/).

1. Press a sound. It downloads once and plays right away, and players near you hear it through your mic, like the rest of the Sound Board.
2. **Search Sounds** finds sounds by name. **Popular Sounds** brings the normal list back.
3. **More Sounds** at the end of the list loads the next 36.

- Downloaded sounds are saved in `Sounds/Online`, so the next press plays at once and you find them on the Sound Board too. Delete the file if you don't want it anymore.
- You need internet. The sounds are uploaded by the users of that website. They are not part of this menu, and some can be loud or rude.

## RPC Blocker

**RPC Blocker** in **Yourself** stops other players from pushing, teleporting, killing or stunning you. **Block Kills** in Yourself Settings picks where you can still get hurt. Your own Heart Gun shots always move you. Turn on **Heart Guns Can Push Me** if friends should be able to push and pull you with theirs.

## Looting

- **Loot Names** shows what the loose items around you are, through walls.
- **Send Nearby Loot** moves loose items around you to your Home Trip place, which is the selling machine unless you change it. **Gather Loot** piles them up in front of you, up to 40 at a time.
- **Auto Send Loot** keeps sending what you walk past. It also takes items you put down yourself.
- **Loot Gun** sends the one item you aim at.
- Items that someone is holding, or that are closer to another player than to you, are left alone. Only the gun takes any loose item.
- **Item Lock** stops other players from grabbing what you spawned or picked up. You can still grab it. Giveaway bags and items the bot makes for others stay free. Other mod menus can get around the lock.
- **Grab Anywhere** (in Items) lets you hold an item at the spot where you touch it, not only at its handle. Other players see you hold it that way too.
- **Recall Item** brings back the last item you dropped or lost. Press it again for the one before.
- **Item Kit** saves up to 12 items with their size and color, so you can spawn your whole loadout at once.
- **Wrist Info**: look at your free hand for the time, FPS, players, the closest monster and the closest waypoint. **Radar** shows a small map there, with O for players, X for monsters and * for loose items.

## Spawning items

- Batches, guns and launchers can make up to 250 items. Set it in Settings > Mod Settings. Big amounts come out over a few seconds instead of all at once. The oldest items are deleted past 250, or past **Most Objects At Once** for guns and Item Rain.
- **Giveaway Bags** (Items > Bags) drops big bags in front of you, each filled with up to 30 rare items. **Bag Settings** picks how many bags, how many items in each, and whether they hold rare items, random items or the item you picked.
- **Money Bags** are green bags full of gold bars, gold coins, rubies, gold ore, trophies and one money gun. Sell the bag itself: it is worth 1,000,000 on its own. **Money Bag Worth** in **Bag Settings** goes from 10,000 to 5,000,000. If the machine does not take bags, a gold bar with that worth drops next to it.
- **Bags In Bags** (Items > Bags) lets you drop a closed bag into an open one. It keeps everything inside and comes out full again. A bag that already holds a bag does not fit into another one. If another player pours it out, the small bag only keeps one thing.
- The game does not save a bag inside a bag. When you leave, die or stash the big bag, the small bags in it are gone and their things lie directly in the big one, up to 30 in total. Try it with things you don't mind losing first.
- **No Monster Grab** (Yourself) stops monsters from grabbing, carrying, eating or clinging to you, and stops the kill that comes after it. It works for the Lurkin Tiger, Dactyl, Centipede, Farmer, Giant, Slimey, Puppet, Mimic, Ringmaster, Tube Monster and Gun Blob, and for players who play as a monster. Turn it on while you are held and it frees you. Their normal hits still hurt.

## Item Abilities

**Items > Item Abilities** makes normal items do something new. Everything there is made of real items and real water shots, so players without the menu see it too.

- **Water Shapes** turns the shots of your water gun into water that keeps its shape. Pick **Wall**, **Dome**, **Fountain** or **Ring**, and how long it stays, in the settings. The wall and the fountain start where your shot lands. The dome and the ring stay around you when you walk. **Get Super Soaker** drops a gun for it. The water does not stop or hurt anyone.
- **Water Stream** sprays water out of your hands. Hold a trigger, or both. It washes loose items along, hits monsters and puts out fires. Aim down and it lifts you up. **Push Back** in the settings says how much, 0 turns that off.
- **Rain** lets it rain around you. It puts out fires, and now and then a lightning bolt strikes a monster near you. The dark storm sky is only for you, the drops are for everyone.
- **Flood** makes water rise around you and moves along with you. Loose items float on it, monsters under water get hurt, and you can swim in it. Pick the height, the size and the most floating items in the settings. Only you see the surface of the water. Others see the waves, the blue spray and the floating items.
- **Red And Blue** puts a purple ball over your hands. Hold both triggers and pull your hands apart to split it. Hold the left trigger and Blue pulls loose items in. Press the right trigger and Red blasts them away. Push your hands together and it is purple again. Hold both triggers for a moment and let go to shoot the purple ball.
- **Item Black Hole** throws a black hole made of real items. It pulls in loose items, crushes them into one point and blasts them out.
- They only move loose items. Items in someone's hands stay there, and neither the water nor the items they throw hurt players.

## Jutsus

**Weapons > Jutsus** has ten of them. They are made of real items and the game's own effects, so players without the menu see them too. They hurt monsters and never players.

| Jutsu | How to use it |
| --- | --- |
| Rasengan | Hold the right trigger for a spinning ball in your hand, then push it into a monster or a wall |
| Rasenshuriken | Hold the right trigger until the blade over your hand is big, then let go to throw it where you look |
| Chidori | Hold the right trigger to charge lightning in your hand, let go to dash through monsters |
| Fireball Jutsu | Hold the right trigger to blow up a fireball in front of your mouth, let go to shoot it. It leaves a trail of fire that burns nobody |
| Water Dragon | Press it. A dragon rises, flies where you look and crashes down as a huge splash |
| Shadow Clones | Turn it on. One to four clones copy your moves, hit monsters and poof away when they are touched |
| Substitution | Press it. A wood log is left where you were and you stand somewhere else. **Substitute Near Monsters** does it for you when a monster gets close |
| Almighty Push | Press it to throw away every loose item and hit every monster around you |
| Susanoo | Turn it on. A giant with a sword stands over you, copies your arms and strikes monsters that come close |
| Planetary Devastation | Press it under the open sky. A black ball flies up, tears rocks out of the ground and builds a floating planet. It pulls in loose items and hurts the monsters under it. It falls apart after about 13 seconds, or when you press it again |

- **Jutsus Settings** at the end of the page has the blast size, how hard items fly, the dash speed, the number of clones, the substitution distance, the color of Susanoo and how many rocks the planet gets.
- Only one mod that uses the right trigger can be on at a time. Turning on another one turns the first one off.
- Fire does not start in safe zones or close to players. Big clouds turn into a small puff near someone's face.

## Dragon Ball

**Weapons > Dragon Ball** has six powers. Other players see them without the menu. They hurt monsters and never players, and they stop before they reach somebody. You can have all six on at the same time, because each one has its own pose.

| Power | How to use it |
| --- | --- |
| Super Saiyan | Turn it on. After a second you get golden spiky hair, run faster, jump higher and your ki powers get bigger |
| Kamehameha | Cup your hands together and hold both triggers to charge. Push them forward to fire a beam that follows your eyes |
| Ki Blasts | Press a trigger to shoot an energy ball out of that palm. Hold it to keep shooting |
| Spirit Bomb | Raise both hands over your head and hold both triggers. The ball grows for five seconds. Swing down to throw it |
| Destructo Disc | Raise your right hand and hold the right trigger, let go to throw the disc. It cuts through monsters and flies where you look |
| Instant Transmission | Touch your forehead with your right hand, hold the trigger and look at a spot. Let go to be there |

- **Dragon Ball Settings** has the hair (Super Saiyan, God, Blue, Ultra Instinct or Rose), how strong you get, the color of your ki, the beam length, the teleport distance and the blast size.
- A jutsu or another mod that uses the right trigger turns the ki powers off, and the other way around.
- The names and looks are a fan tribute. This menu has nothing to do with the makers of Dragon Ball.

## Powers Hurt Players

**Weapons > Powers Hurt Players** makes every ability also hurt other players. The jutsus, Dragon Ball powers, Air Strike, Tracking Missiles, Item Black Hole, Hollow Purple, Almighty Push, Fireball, Water Stream, Water Dragon, Rain, Flood, Blast and Rasenshuriken all start hitting players when the toggle is on. Monsters still take hits the same way.

- **Powers Damage To Players** in Weapons Settings sets how much damage one hit does. **Powers One Shot Players** finishes the player in one hit instead. **Player Hit Area %** widens the hit zone around each ability.
- Each player can only be hit three times a second by the same source, so a beam does not deal every frame.
- The game runs on a shared network. Some hits may be ignored by the server if the player's side does not accept them.

## Unlock All Cosmetics

**Visual > Unlock All Cosmetics** treats every avatar item as owned. The menu's loadout and avatar screens let you pick anything, including items you have never bought.

- The game server tracks ownership too. Items it has not seen on your account may still be refused or hidden from other players. The toggle flips the client only.

## Dev Mode

**Experimental > Dev Mode** turns on the game's own developer flag for you. It bypasses item spawn rate limits, purchase cost checks and item ownership checks in the game's menus while it is on, and restores the flag when you turn it off.

- Your save and the room server still see what they see. Dev mode changes only what your client refuses to show or do.

## Endless guns and arena guns

**Endless Revolver** and **Endless Flare Gun** in Weapons drop a gun that never runs out. In your hands it refills right away. In someone else's hands it gets new ammo within a second or two, as long as you are in the room and within 100 m. Other players standing next to them can pick up a bullet too. Put it in a bag and it is a normal gun again.

**Arena Guns** in Weapons keeps the arena pistol and the arena shotgun when you are not in the arena, where the game normally deletes them. **Get Arena Guns** puts one in each of your hands. They disappear when a player without this menu grabs them. The game does not save them, and they do not go into bags.

## Item Wings

**Item Wings** in Fun puts two big wings made of items on your back. They flap slowly while you stand and harder when you move or fly. They are real items, so players without the menu see them too.

![Item Wings](docs/item-wings.png)

In Settings > Mod Settings > Wings Settings you can pick the item, the color, the number of feathers, the span and the flap speed. Items that can hurt somebody are refused. The picture is drawn on a PC from the mod's own code, not taken in the game.

## Car Mode

**Movement > Car** lets you drive a whole car, and other players can see it.

- Other menu users see the same car as you, with its body, wheels and steering wheel, and hear its engine from where the car is.
- Players without the menu see a car built out of game items around you.

![Car bodies](docs/car-bodies.png)

![The steering wheel](docs/car-wheel.png)

![Six of the ten interiors](docs/car-interiors.png)

1. Turn on **Car Mode**. The starter turns the engine over, and you can drive when it runs.
2. Put your hands on the wheel, hold the grips and turn it. One hand works too. When you let go, the wheel turns back to straight.
3. The **right trigger** is gas. The **left trigger** brakes, and reverses when you stand still.
4. Push the middle of the wheel with a free hand for the horn.
5. **Click the left stick** to get out. The car stays where it is. Go back to it and click again to drive on. **Get Out / Get In** on the page does the same.

- **Drift Mode** in Car Settings lets the back slide out in fast turns. Steer into a turn and stay on the gas. **Drift Angle** sets how far it slides.
- **Others See Your Car** and **Show Car Body** in Car Settings turn the item car and the body off.
- Pick one of ten engines on the same page. The gears, the pull and the sound change with it.
- Every engine has its own car around you: a tuner, a sports car, a muscle car, a supercar, a race car, a rally car, a truck, two motorbikes and an electric car. The gear stick and the pedals move while you drive, and the big screen in the electric car shows your speed. **Show Interior** in Car Settings turns it off.
- **Car Settings** has the top speed, how fast you get there, steering, tire grip, gears, and the size and place of the wheel. **Reset Wheel** puts the wheel in front of where you look.
- **Engine Sound Settings** in Car Settings has the start noise, muffler, turbo, pops and bangs, pitch, RPM, tire sounds, horn and more.
- While the menu is open, the car only rolls and the right trigger revs the engine, so you hear every change right away.
- The engine sound comes from the car, and only menu users can hear that. Set **It Comes From** in Engine Sound Settings to **Your Mic** if players without the menu should hear it too. It then goes through the game's voice chat, so that must be on. The engine gets quiet for them while you talk and comes back when you stop. Set **Others Hear It** to **Off** if only you want to hear it.
- For your own sounds, copy files named `start`, `idle`, `drive`, `stop` or `horn` (`.mp3`, `.wav`, `.ogg` or `.m4a`) to `files/SillyAC/CarSounds` in the game's folder, pick **My Files** and press **Reload Car Sounds**. A missing file is replaced by the engine you picked before. Set **My Drive File Is At (RPM)** to the engine speed in your `drive` file.

### Aircraft

**Movement > Car > Aircraft** has a **Propeller Plane**, a **Fighter Jet** and a **Helicopter**. Pick one and turn on **Car Mode**. Each has its own cockpit, its own sound and a screen with your speed, height, power and direction.

![The three cockpits](docs/aircraft.png)

- **Plane and jet:** the right trigger adds power, and it stays when you let go. The left trigger takes power away and brakes on the ground. Get fast, then **pull the wheel toward you** to take off. Push it to go down, turn it to fly a curve. Too slow and it sinks. To land, take power away and come down gently.
- **Jet:** hold the right trigger at full power for the afterburner.
- **Helicopter:** the right trigger goes up, the left goes down, and it hovers when you let go. Push the wheel to fly forward, pull it to fly back, turn it to turn.
- **Aircraft Settings** has the speed, how fast it turns, and **Push The Wheel To Climb** if you like it the other way around.

## Music

**Fun > Music** plays the game's own theremin and ukulele. They are real items, so players near you hear them without the menu.

- **Play Theremin** puts a theremin in front of you. Raise your right hand for higher notes and squeeze the right trigger to play. Squeeze harder to play louder.
- **Play Ukulele** holds a ukulele at your chest. Your left hand picks the note: close to the ukulele is high, far away is low. The right trigger plucks the note and the right grip strums a chord.
- The name of the note is shown above your hand, and the controller buzzes when it changes.
- Press a song to hear it. The theremin plays the melody and the ukulele plays the chords.
- For your own songs, copy `.mid` files to `files/SillyAC/Songs` in the game's folder and press **Reload Songs**.
- **Music Settings** has the notes you can play, the key, octaves, volume, song speed, repeat and which instrument plays the songs. **Easy** only gives you notes that sound good together. **Slide** plays every pitch in between, like a real theremin.

## Rock Printer

**Fun > Rock Printer** turns a shape, your own words or a 3D model into real rock. Players near it see it without the menu, and everybody can climb it and mine it.

![Shapes printed on a big asteroid](docs/rock-printer.png)

1. Go to the asteroids, or to the rock in the mines or the subway maintenance tunnels.
2. Pick a shape, or press **Type Text** and write something.
3. Turn on **Rock Printer** and hold the grip to aim. You see a copy of what you get. Red means you can't print there.
4. Pull the trigger and stay within 30 meters until it is done. A whole asteroid takes about 5 to 15 seconds.

- **Undo Print** puts the old rock back. It also stops a print, and it remembers your last 10 prints in the room.
- Every asteroid has a hard golden core that nobody can remove. The printer hides it inside the shape or puts the shape on a rock island, and words float in front of it. Thin shapes like the sword still show some of it.
- **Rock Printer Settings** has the size, letter thickness, print speed and which way the shape looks. Turn **Replace Whole Asteroid** off to stick the shape on where you aim. In caves it always does that, on floors, walls and ceilings.
- Blocks next to a player wait until that player steps back, so nobody gets stuck in rock.
- For your own 3D models, copy `.obj` or `.stl` files to `files/SillyAC/Models` in the game's folder and press **Reload Models**. In Blender use **File > Export > Wavefront (.obj)** with the normal settings. Chunky models look best. Colors and textures are not printed.
- In caves, ore that was hidden inside the rock can become visible.

## Plugins

The **Plugins** tab runs mods that other people made for this menu. A plugin is one `.so` file.

![The Plugins tab and a plugin page](docs/plugins.png)

1. Copy it to `Android/data/woosterGames.animalCompany/files/SillyAC/Plugins` on the headset.
2. Start the game, open **Plugins** and press **Use (plugin)**. Press it again to say that you trust it.
3. Restart the game. The plugin gets its own page in the tab.

**Only use plugins from people you trust.** A plugin is a real program and can do anything the game can. New plugins and changed files stay off until you turn them on. If a plugin closes the game, the menu turns it off the next time you start.

**To make your own**, download `SillyPluginTemplate.zip` from the [newest release](https://github.com/Paka0987/SillyAC/releases/latest). It has a starter plugin, three examples and a workflow that builds it on GitHub, so you don't have to install anything. The same files are in [`plugin-template`](plugin-template).

## Experimental

The **Experimental** tab has things that should work but have not been tried in the game yet.

- **Giant Water Ball** grows a ball of water over your right hand while you hold the trigger, up to 2 meters wide. That is about 8 times as wide as the biggest shot of a water gun. Let go to throw it where you look. It bursts into a big splash that throws items around, hits monsters and puts out fires. It stays smaller next to other players.
- **Bot Movement** makes you walk and jump like a robot. The left stick walks in 8 directions at one speed and stops dead, **A** crouches and jumps, and low boxes are hopped over. Your arms walk on the floor by themselves. Hold a grip to use that hand yourself. Both hands are free while the menu is open. **Walk Speed** and **Jump Strength** are in Movement Settings. The mod pauses while the menu is open and goes on when you close it.
- **Il2Cpp Dump** saves every class, field, offset, method and address of the running game to `dump.cs` in the menu's folder. The game keeps running and a message tells you when it is done. If a class closes the game, press it again and that class is skipped.
- **Increase Sell Value** multiplies the money you get when items are sold, 10 times unless you change **Sell Value** in **Experimental Settings**. The price shown on the machine stays the same. It writes the game names it found to `sell-names.txt` in the menu's folder.
- **Sell From Anywhere** sends the loose items around you to the selling machine and presses its button. Items closer to another player are left alone.
- **Bag Of Held Item** drops a bag full of copies of what you hold, with the same color and size.
- **Item Kit Bag** drops one bag with everything from your **Item Kit** in it.

## Spawning a lot

The game's server watches how fast every player spawns and gives a strike above 50 items in a second. The whole menu stays at 20 a second or less, so big batches come out one after another. If a room still removes what Silly Bot makes, he waits, goes slower and tries those items once more. If that does not help he stops and tells you.

To get more items into a room, put them in bags: **Giveaway Bags** hold up to 30 items each.

## Silly Bot

Turn on **Silly Bot** and people near you can ask it for things by voice. He is a robot who insists he is a very real monkey.

- "Silly Bot, spawn a banana" or "spawn three big red pistols"
- "Silly Bot, spawn something random"
- "Silly Bot, spawn two hundred and fifty bananas". You can ask for up to 250. **Most Items For Others** limits what other players get, 5 unless you change it. Big orders take a while, about 30 seconds for 250.
- "Silly Bot, do a giveaway", "spawn three giveaway bags" or "giveaway bags for everyone"
- "Silly Bot, spawn a money bag", "five bags of money" or "give Bob a money bag"
- "Silly Bot, TP to me" or "TP to" and a player name. This moves only you.
- "Silly Bot, spawn a banana and two red pistols, then TP to Bob" does several things at once
- "Give Bob a pizza" or "give everyone an apple". Explosives and monsters are never sent to other players.
- "Give me something to eat", "a random sword" or "do you have a jetpack"
- "Where is Bob", "who is here", "what time is it", "what is two plus three", "flip a coin", "tell me a joke"
- "What's your GitHub" or "what's your Discord" says where to get the menu and who to contact
- "Roast Blue Star" or "do you like Blue Star". He has beef with that bot and also butts in when he hears the name, at most once every 25 seconds. Turn off **Bot Hates Blue Star** to stop that.
- "Delete that", "clean up", "go back", "be quiet"
- Company coins and research points are not physically possible, and he says so

For about 14 seconds after an answer you can follow up without saying his name: "another one", "make it bigger", "two more", "same but blue". If he is not sure he asks, and you can answer "yes" or "no". Requests made while he is busy wait in line.

**Change Bot Name** gives him any name you type. He answers to it, says it and shows it in the menu. **Answers To** on the same page shows the words he listens for: a name that is not a normal word is matched by how it sounds, so say it that way if he misses it.

He talks through your mic with the voice of Flite, which runs on the headset. The first start unpacks about 80 MB of speech files. Speech is recognized on the headset. Audio is never saved or sent anywhere.

Player names that are not normal words are matched by how they sound, so some names will not work.

## Voice Control

Turn on **Voice Control** in **Silly Bot** and switch your mods by talking. It listens only to you and does not need Silly Bot. With Silly Bot on it works too, and other players can't use it.

- "Silly Bot, turn on Noclip" or "turn Noclip off"
- "Silly Bot, turn on Speed Boost and Night Vision"
- "Silly Bot, press Unstuck" for buttons
- "Silly Bot, turn off all mods" turns off everything except Voice Control
- A few jutsus have names the recognizer does not know. Say "rasen gun" for Rasengan, "rasen sure kin" for Rasenshuriken, "chi dori" for Chidori, "sue sano" for Susanoo, "super cyan" for Super Saiyan and "destruct disc" for Destructo Disc.

You can talk normally or quietly, and it is fine to pause for a moment after his name. If other people talk close to your mic, he may miss a word, so say it again.

If you changed the bot's name, use that name. After the first command you can leave the name out for a few seconds. **Answers To** on the Silly Bot page shows how to say the name.

## Installing with the launcher

You need a rooted Quest and Animal Company installed.

1. Download `SillyLauncher.apk` from the [newest release](https://github.com/Paka0987/SillyAC/releases/latest), install it on the headset and open it. It is under Unknown Sources.
2. Allow **Silly.AC** in your root app, then press **Refresh**.
3. Press **Patch**. The launcher finds Animal Company, downloads the newest `libSillyAC.so` from the releases of this repository, checks it and puts it in the game's library folder.
4. Press **Import** next to **Emote sounds** if you want music with the emotes. It downloads the sounds in the `Emote-Sounds` folder of this repository and puts them in the menu's `EmoteSounds` folder.
5. Press **Play**, then open the menu with **Y**.

The menu tells you when a newer release is out. Press **Update** then. A game update removes the patch, so press **Patch** again after one. **Unpatch** puts the game's own file back and keeps your menu settings. Other mods in the game's `nativemods` folder are left alone.

**Import** only downloads sounds you don't have yet. Your own sounds stay, but a file with the same name as one in `Emote-Sounds` and a different size is replaced. New sounds play the next time you open the emote wheel.

Not every emote has a sound there. An emote without one is silent until you add your own.

To use your own sound for an emote, name the file after the emote, like `floss.mp3`, and put it in `EmoteSounds`. Emotes look there first, then in `Sounds`. Emote sounds that an older version put in `Sounds` are moved to `EmoteSounds` for you.

## Compatibility

Made for Animal Company 1.104.5.4377 and checked against the files of 1.105.0.4393 (ARM64, Unity 6). Other versions may be missing methods or fields, which turns the affected mods off.

## Building

You need Windows, PowerShell, CMake 3.18 or newer, Ninja and Android NDK 27 (made with 27.0.12077973).

```powershell
.\build.ps1
```

A library you build yourself has no release number, so it never asks for an update. If the NDK is not found, pass its folder:

```powershell
.\build.ps1 -Ndk 'C:\path\to\ndk\27.0.12077973'
```

The result is `libSillyAC.so` in this folder. It starts from `JNI_OnLoad`, so something has to load it when the game starts. The launcher takes care of that.

The launcher has its own script. It needs a JDK (17 or newer), the Android SDK with a platform and build tools, and the same NDK:

```powershell
.\launcher\build.ps1 -Sdk 'C:\path\to\Android\Sdk'
```

The result is `launcher\SillyLauncher.apk`, which releases attach as it is, so commit it after changing the launcher. The first build makes a signing key at `launcher\launcher.jks`. Keep that file and never upload it: updates only install over an older launcher when they use the same key.

### Releases

Every push to `main` that changes the menu builds it on GitHub and posts a new release with `libSillyAC.so` and `SillyLauncher.apk`, named after the first line of the commit message. See `.github/workflows/release.yml`. To build one by hand, open **Actions > Release > Run workflow**.

If you post a release yourself, its file must be named exactly `libSillyAC.so`, or the launcher skips it.

## Files on the headset

Everything is saved in `/sdcard/Android/data/<game package>/files/SillyAC/`.

| File or folder | Use |
| --- | --- |
| `config.json` | Your settings, enabled mods and favorites |
| `preset1.json` to `preset3.json` | Saved presets |
| `Sounds/` | Sound files for the Sound Board. A folder in here opens as a folder in the menu. Online Sounds saves to `Online` |
| `EmoteSounds/` | Sound files for the emotes, named after them. The launcher can fill it |
| `Songs/` | Your own songs for Music, `.mid` |
| `CarSounds/` | Your own engine sounds for Car Mode |
| `Models/` | 3D models for the Rock Printer, `.obj` or `.stl` |
| `Plugins/` | Plugins made by other people |
| `plugins.json` | Which plugins you trust |
| `builds/` | Saved builds from Builder Mode |
| `goop/` | Saved goop builds |
| `Events/` | Scenery and music of the owner's events, downloaded when one starts |
| `Messages/` | The owner's saved messages, `.txt` |
| `waypoints.json` | Your waypoints and home |
| `kit.json` | Your item kit |
| `account.json` | Your random account for the menu server. Do not share it |
| `online.txt` | Why the last connection to the menu server failed |
| `dump.cs` | Full Il2Cpp dump of the game, written by Experimental > Il2Cpp Dump |
| `names.txt` | Class, method and field names of the game, written by Settings > Config > Save Game Names |

## Source layout

| Folder | Contents |
| --- | --- |
| `src/Main.cpp` | Library entry point and update loop |
| `src/Core` | Mod and setting registry, config, item and monster names |
| `src/Event` | Events and messages: download, scenery, lyrics, subtitles, hiding the map and event protection |
| `src/Game` | Game and Unity bindings, input, gun pointer, spawn safety |
| `src/Menu` | Touch board, pages, tutorial, drawing code and themes |
| `src/Mods` | The mods |
| `src/Net` | Connection to the menu server |
| `src/Overlay` | OpenXR laser panel |
| `src/Plugins` | Loads plugins and gives them their functions |
| `plugin-template` | The template for making plugins |
| `dump` | Class, field and method list of the game, for modders |
| `assets` | Font atlas, menu sounds, emotes and the speech recognizer |
| `tools` | The script that makes the font atlas and the menu sounds |
| `launcher` | The launcher app and the loader that starts the menu with the game |
| `extern` | Third-party libraries |

### Adding a mod

1. Add a function in a file under `src/Mods`.
2. Register it with `Registry::AddToggle` or `Registry::AddButton` and a category from `src/Menu/Categories.hpp`.
3. New `.cpp` files also go in `CMakeLists.txt`.

To add or move a category, change `kLayout` in `src/Menu/Categories.hpp`.

## Credits and license

Silly.AC is under the [Sillys-Source-Available-License](LICENSE). In short: you can use it, change it and share it for free, if you give credit to SillyStudios, keep the license and do not sell it.

Some parts belong to other people and are not covered by that license. See [CREDITS.md](CREDITS.md).

This project is not affiliated with the makers of Animal Company. Use it at your own risk.
