# Credits

- **Silly** (SillyStudios): the menu, its look and the port of the mods to Animal Company
- **Rain.lol**: mods

Emotes are based on [Colossal Emotes](https://github.com/gorillatagcheater/Colossal-Emotes) and the [Fortnite Emote Wheel](https://tianjo.cc/goldentrophy/FortniteEmoteWheel) for Gorilla Tag.

# License

Silly.AC is under the [Sillys-Source-Available-License](LICENSE), version 1.0. It covers what SillyStudios owns: the menu code, the touch board and its design, the themes, the menu sounds, the launcher and the website.

These parts belong to others and stay under their own terms:

- **Emote motions** in `assets/emotes.pack` come from the emote projects above. No license was found for them, and some of the material may belong to other companies.
- **Emote sounds** in the `Emote-Sounds` folder belong to their own makers.
- **Titanic Concert** is an unofficial fan tribute. It is not affiliated with or endorsed by Another Axiom, Epic Games, or Juice WRLD's estate or labels. The Juice WRLD model and textures are by Epic Games (Fortnite). The gorilla model and textures are from the Gorilla Tag IK Rig by NachoEngine (Another Axiom's Gorilla Tag). The scenery is not in this repository, the menu downloads it when the owner starts the event. The song is not part of the menu.
- **Travis Concert** is an unofficial fan tribute. It is not affiliated with or endorsed by Travis Scott, his labels or Epic Games. The figure and its dance belong to their owners. The scenery is not in this repository, the menu downloads it when the owner starts the event. Its music is an original track made for this menu, no Travis Scott song is part of it.
- **Stickman Fight**: Boreal, Cinder, their worlds, the animation and the music are original and were made for this menu. The scenery is not in this repository, the menu downloads it when the owner starts the event.
- **Online Sounds** shows sounds from [myinstants.com](https://www.myinstants.com). They belong to the people who made them and are not part of this repository.
- **Dragon Ball** and **Naruto** power names belong to their owners. The menu only uses the names, with its own effects made of game items. It is not affiliated with them.
- **The game dump** in `dump` lists names from Animal Company, which belongs to its makers.
- **Mods** are based on work by Rain.lol.
- **Libraries and the font** in the table below.

# Third-party libraries

| Library | License |
| --- | --- |
| [BNM-Android](https://github.com/ByNameModding/BNM-Android) | [`extern/BNM-Android/LICENSE`](extern/BNM-Android/LICENSE) |
| [Dobby](https://github.com/LSPosed/Dobby) (commit `c1da031`) | [`extern/Dobby/LICENSE`](extern/Dobby/LICENSE) |
| [Dear ImGui](https://github.com/ocornut/imgui) 1.93.0 | [`extern/imgui/LICENSE.txt`](extern/imgui/LICENSE.txt) |
| [Vosk](https://github.com/alphacep/vosk-api) library and small English model, inside `assets/voice.pack`. One instruction in the library was changed: every memory block it asks for is 16 bytes bigger, because the original could read past the end of a list and crash | [Apache-2.0](https://www.apache.org/licenses/LICENSE-2.0) |
| [Flite](https://github.com/festvox/flite) 2.2 with the `cmu_us_rms` voice, by Carnegie Mellon University and others. Unused parts were left out, the rest is unchanged | [`extern/flite/COPYING`](extern/flite/COPYING) |
| [OpenXR headers](https://github.com/KhronosGroup/OpenXR-SDK) | Apache-2.0 or MIT, stated in each header |
| [JSON for Modern C++](https://github.com/nlohmann/json) | MIT, stated in the header |
| [Roboto](https://github.com/googlefonts/roboto) Medium, baked into the font atlas in `assets/ui.pack` | [Apache-2.0](https://www.apache.org/licenses/LICENSE-2.0) |
