#include "Pages.hpp"
#include "BurgerBot.hpp"
#include "CarMode.hpp"
#include "Categories.hpp"
#include "EngineSound.hpp"
#include "Goop.hpp"
#include "GoopStore.hpp"
#include "Kits.hpp"
#include "MenuUsers.hpp"
#include "Message.hpp"
#include "ModChecker.hpp"
#include "Mods.hpp"
#include "Whitelist.hpp"
#include "Music.hpp"
#include "NameList.hpp"
#include "Online.hpp"
#include "OnlineSounds.hpp"
#include "Plugins.hpp"
#include "RockStudio.hpp"
#include "Room.hpp"
#include "RoomHost.hpp"
#include "Sound.hpp"
#include "Travel.hpp"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <iterator>
#include <map>
#include <unordered_map>

namespace Silly::Pages {
    namespace {
        const std::string kModSettings = "Mod Settings";
        const std::string kConfig = "Config";
        const std::string kCredits = "Credits";
        const std::string kSuffix = " Settings";
        constexpr std::uint32_t kMarks = 999983u;

        std::string Lower(std::string text) {
            for (char& c : text) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            return text;
        }

        bool Contains(const std::string& text, const std::string& wanted) { return Lower(text).find(wanted) != std::string::npos; }

        Row ModRow(Mod& mod) {
            Row row;
            row.label = mod.available.load() ? mod.name : mod.name + " (N/A)";
            row.tooltip = mod.available.load() ? mod.description : mod.missing;
            row.active = mod.enabled.load();
            row.fixed = mod.type == ModType::Fixed;
            row.mod = &mod;
            row.click = [&mod] { Runtime::Press(mod); };
            return row;
        }

        Row SettingRow(Setting& setting) {
            Row row;
            row.label = setting.label;
            row.setting = &setting;
            if (setting.kind == SettingKind::Toggle) {
                row.fixed = false;
                row.active = setting.On();
                row.click = [&setting] { setting.Set(setting.On() ? 0.0f : 1.0f); };
            }
            return row;
        }

        Row ActionRow(std::string label, std::string tooltip, std::function<void()> click) {
            Row row;
            row.label = std::move(label);
            row.tooltip = std::move(tooltip);
            row.click = std::move(click);
            return row;
        }

        Row PlayRow(std::string label, std::string tooltip, std::function<void()> play) {
            return ActionRow(std::move(label), std::move(tooltip), [play = std::move(play)] {
                Runtime::Post([play] {
                    if (Runtime::Paused()) Runtime::Notify("Event", "This is paused until the event is over");
                    else play();
                });
            });
        }

        Row AskRow(std::string label, std::string tooltip, Ask ask) {
            Row row = ActionRow(std::move(label), std::move(tooltip), {});
            row.ask = std::move(ask);
            return row;
        }

        std::string OnlineMark() {
            if (Online::Outdated()) return " (Update!)";
            const int online = Online::Count();
            return online > 0 ? " (" + std::to_string(online) + ")" : "";
        }

        Row LinkRow(const std::string& category, bool arrow) {
            Row row;
            row.label = Label(category) + (category == Category::kOnline ? OnlineMark() : "") + (arrow ? " >" : "");
            row.target = category;
            return row;
        }

        std::vector<Mod*> SortMods() {
            std::unordered_map<std::string, int> places;
            for (const char* name : Category::kOrder) places.emplace(name, static_cast<int>(places.size()));
            const auto place = [&](const Mod* mod) {
                const auto found = places.find(mod->name);
                return found != places.end() ? found->second : static_cast<int>(places.size());
            };
            std::vector<Mod*> mods;
            for (const auto& mod : Registry::Mods()) mods.push_back(mod.get());
            std::stable_sort(mods.begin(), mods.end(), [&](const Mod* left, const Mod* right) { return place(left) < place(right); });
            return mods;
        }

        const std::vector<Mod*>& Sorted() {
            static const std::vector<Mod*> mods = SortMods();
            return mods;
        }

        template <typename Test>
        std::vector<Row> ModsWhere(Test test) {
            std::vector<Row> rows;
            for (Mod* mod : Sorted()) if (mod->Shown() && test(*mod)) rows.push_back(ModRow(*mod));
            return rows;
        }

        void Append(std::vector<Row>& rows, std::vector<Row> more) {
            for (Row& row : more) rows.push_back(std::move(row));
        }

        std::vector<Row> PickRows(Setting& setting, const std::string& tooltip, const std::string& wanted = "") {
            std::vector<Row> rows;
            for (int i = 0; i < static_cast<int>(setting.options.size()); ++i) {
                if (!wanted.empty() && !Contains(setting.options[i], wanted)) continue;
                Row row = ActionRow(setting.options[i], tooltip, [&setting, i] { setting.Set(static_cast<float>(i)); });
                row.fixed = false;
                row.active = setting.Int() == i;
                rows.push_back(std::move(row));
            }
            return rows;
        }

        std::string RoleMark(int role) {
            if (role < 0) return "";
            return role == Online::kOwner ? " [Owner]" : role == Online::kAdmin ? " [Admin]" : " [Menu]";
        }

        std::vector<Row> WhitelistRows() {
            std::vector<Row> rows;
            const std::string current = Whitelist::Target();
            rows.push_back(ActionRow(current.empty() ? "No target picked" : "Target: " + current,
                                     "Pick a player below to make them the target", {}));
            for (const PlayerEntry& entry : Runtime::Players()) {
                char distance[24];
                std::snprintf(distance, sizeof distance, " (%.0f m)", entry.distance);
                Row row = ActionRow(entry.name + distance, "Pick this player as the whitelist target",
                                    [name = entry.name] { Runtime::Post([name] { Whitelist::SetTarget(name); }); });
                row.fixed = false;
                row.active = entry.name == current;
                rows.push_back(std::move(row));
            }
            if (!current.empty()) {
                rows.push_back(ActionRow("Clear Target", "Forget the picked whitelist target",
                                        [] { Runtime::Post([] { Whitelist::SetTarget(""); }); }));
            }
            Append(rows, ModsWhere([](const Mod& mod) { return mod.category == Category::kWhitelist; }));
            return rows;
        }

        std::vector<Row> PlayerRows(bool onlyMenuUsers) {
            std::vector<Row> rows;
            for (const PlayerEntry& entry : Runtime::Players()) {
                if (onlyMenuUsers && entry.menuRole < 0) continue;
                char distance[24];
                std::snprintf(distance, sizeof distance, " (%.0f m)", entry.distance);
                const float x = entry.position[0];
                const float y = entry.position[1];
                const float z = entry.position[2];
                const std::string mark = onlyMenuUsers && entry.menuRole < Online::kAdmin ? "" : RoleMark(entry.menuRole);
                rows.push_back(PlayRow(entry.name + mark + distance, "Teleport yourself to this player", [x, y, z] { Silly::Mods::TeleportTo(x, y, z); }));
            }
            return rows;
        }

        std::vector<Row> WaypointRows() {
            std::vector<Row> rows;
            rows.push_back(ActionRow("Save This Spot", "Adds a waypoint where you stand", [] { Runtime::Post(Travel::SaveHere); }));
            for (const Travel::Waypoint& spot : Travel::Waypoints()) {
                char distance[24];
                std::snprintf(distance, sizeof distance, " (%.0f m)", spot.distance);
                rows.push_back(PlayRow(spot.name + distance, "Teleports you to this waypoint", [spot] { Travel::GoTo(spot); }));
            }
            Append(rows, ModsWhere([](const Mod& mod) { return mod.category == Category::kWaypoints; }));
            rows.push_back(ActionRow("Save Home Here", "Home Trip can bring you here, pick it in Teleport Settings", [] { Runtime::Post(Travel::SaveHome); }));
            rows.push_back(ActionRow("Remove Nearest Waypoint", "Forgets the waypoint closest to you", [] { Runtime::Post(Travel::RemoveNearest); }));
            rows.push_back(ActionRow("Remove All Waypoints", "Forgets every waypoint, your home stays", [] { Runtime::Post(Travel::RemoveAll); }));
            return rows;
        }

        std::vector<Row> KitRows() {
            std::vector<Row> rows;
            rows.push_back(PlayRow("Spawn My Kit", "Spawns every item in your kit in front of you", Kits::Spawn));
            rows.push_back(ActionRow("Add Held Item", "Adds what you hold to your kit, with its size and color", [] { Runtime::Post(Kits::AddHeld); }));
            const std::vector<std::string> names = Kits::Names();
            for (std::size_t i = 0; i < names.size(); ++i) {
                rows.push_back(ActionRow("Remove " + names[i], "Takes this item out of your kit", [i, name = names[i]] { Runtime::Post([i, name] { Kits::Remove(i, name); }); }));
            }
            if (!names.empty()) rows.push_back(ActionRow("Empty Kit", "Takes every item out of your kit", [] { Runtime::Post(Kits::Clear); }));
            return rows;
        }

        std::vector<Row> OnlineRows() {
            std::vector<Row> rows;
            if (Online::Outdated()) {
                rows.push_back(ActionRow("Update Available: Build " + Online::Newest(), "You have build " + Online::Mine() + ". Open the Silly Launcher and press Update", {}));
            }
            const int online = Online::Count();
            if (Online::Connected()) rows.push_back(ActionRow("Users Online: " + std::to_string(online), "Everyone who is playing with this menu right now", {}));
            else rows.push_back(ActionRow("Status: " + Online::Status(), "The menu keeps trying by itself", {}));
            if (Online::Role() == Online::kOwner) {
                rows.push_back(ActionRow("You Are The Owner", "Other menu users see a crown over your head. You see it above you too", {}));
                rows.push_back(SettingRow(Options::showMyCrown));
            }
            Append(rows, PlayerRows(true));
            if (!Options::showMenuUser.On()) rows.push_back(ActionRow("You are hidden", "While you are hidden you don't see other menu users either", {}));
            else if (Online::Connected() && rows.back().label.find(" m)") == std::string::npos) rows.push_back(ActionRow("No menu users in your code", "People in your code with this menu show up here", {}));
            Append(rows, ModsWhere([](const Mod& mod) { return mod.category == Category::kOnline; }));
            rows.push_back(AskRow("Change Nametag Name", "Shows above your own head in game, blank to use your Meta name",
                                   {"Nametag", Config::Note("nametag"), [](const std::string& text) { Config::SetNote("nametag", text); }}));
            rows.push_back(SettingRow(Options::showMenuUser));
            rows.push_back(SettingRow(Options::menuOnline));
            rows.push_back(SettingRow(Options::watchEvents));
            rows.push_back(SettingRow(Options::eventMusic));
            return rows;
        }

        std::vector<Row> GoopRows() {
            std::vector<Row> rows = ModsWhere([](const Mod& mod) { return mod.category == Category::kGoop; });
            const auto later = [](void (*task)(const std::string&)) {
                return [task](const std::string& text) { Runtime::Post([task, text] { task(text); }); };
            };
            rows.push_back(AskRow("Save Held Build", "Hold items you stuck together with goop, then type a name", {"Build name", GoopStore::NextName(), later(Goop::SaveHeld)}));
            rows.push_back(AskRow("Add Build By Code", "Type the code of a build somebody shared", {"Build code", "", later(Goop::AddByCode)}));
            const auto picked = GoopStore::Picked();
            for (const GoopStore::Build& build : GoopStore::All()) {
                Row row = ActionRow(build.name + " (" + std::to_string(build.pieces) + " pieces)", "Picks this for Spawn Goop Build", [name = build.name] { GoopStore::Pick(name); });
                row.fixed = false;
                row.active = picked && picked->name == build.name;
                rows.push_back(std::move(row));
            }
            if (!picked) return rows;
            const std::string name = picked->name;
            if (picked->code.empty()) rows.push_back(ActionRow("Get Code For " + name, "Puts the build online so others can add it with a code", [name, later] { later(Goop::GetCode)(name); }));
            else rows.push_back(ActionRow("Code: " + picked->code, "Others type this in Add Build By Code to get " + name, {}));
            rows.push_back(ActionRow("Delete " + name, "Deletes this build and its code", [name, later] { later(Goop::Remove)(name); }));
            return rows;
        }

        std::vector<Row> BurgerBotRows() {
            std::vector<Row> rows = ModsWhere([](const Mod& mod) { return mod.category == Category::kBurgerBot; });
            const std::string name = Config::BotName();
            for (Row& row : rows) {
                if (row.mod->name == "Voice Control" && row.mod->available.load()) row.tooltip = "Say \"" + name + ", turn on Noclip\" to switch mods. Listens only to you, also without " + name;
                if (row.mod->name != Category::kBurgerBot) continue;
                row.label = row.mod->available.load() ? name : name + " (N/A)";
                if (row.mod->available.load()) row.tooltip = "Say \"" + name + ", spawn a banana\" or \"" + name + ", TP to me\"";
            }
            rows.push_back(AskRow("Change Bot Name", "Type any name, the bot answers to it and says it", {"Bot name", name, Config::SetBotName}));
            if (name != Category::kBurgerBot) rows.push_back(ActionRow("Reset Bot Name", "Back to Silly Bot", [] { Config::SetBotName(""); }));
            rows.push_back(ActionRow("Status: " + BurgerBot::Status(), "What the bot is doing", {}));
            const std::string wake = BurgerBot::WakeWords();
            if (!wake.empty()) rows.push_back(ActionRow("Answers To: " + wake, "The words the bot listens for, say its name like this if it misses you", {}));
            const std::string heard = BurgerBot::LastHeard();
            if (!heard.empty()) rows.push_back(ActionRow("Heard: " + heard, "The last request it understood", {}));
            for (Setting* setting : {&Options::botVoice, &Options::botHearMe, &Options::botTeleport, &Options::botBeef, &Options::botMost, &Options::botWait}) rows.push_back(SettingRow(*setting));
            return rows;
        }

        std::vector<Row> ConfigRows() {
            std::vector<Row> rows;
            rows.push_back(AskRow("Set Menu Name", "Type your own menu title", {"Menu name", Config::MenuName(), Config::SetMenuName}));
            rows.push_back(AskRow("Change Nametag Name", "Shows above your own head in game, blank to clear",
                                   {"Nametag", Config::Note("nametag"), [](const std::string& text) { Config::SetNote("nametag", text); }}));
            for (int preset = 1; preset <= 3; ++preset) {
                const std::string number = std::to_string(preset);
                rows.push_back(ActionRow("Save Preset " + number, "Stores every mod and setting", [preset] { Runtime::Post([preset] { Config::Save(preset); }); }));
                rows.push_back(ActionRow("Load Preset " + number, "Restores every mod and setting", [preset] { Runtime::Post([preset] { Config::Load(preset); }); }));
            }
            rows.push_back(ActionRow("Reset Look", "Theme, menu and animation back to default", [] { Runtime::Post([] { Config::ResetLook(); }); }));
            rows.push_back(ActionRow("Disable All Mods", "Turns every mod off", [] { Runtime::DisableAll(); }));
            rows.push_back(ActionRow("Save Game Names", "Writes the names of the game's classes to names.txt, for making mods", [] { Runtime::Post(NameList::Start); }));
            return rows;
        }

        bool IsSoundFolder(const std::string& category) { return category.rfind(kSoundBoard + "/", 0) == 0; }

        std::vector<Row> SoundRows(const std::string& inside) {
            std::map<std::string, int> folders;
            std::vector<Row> sounds;
            for (const std::string& name : SoundBoard::Names()) {
                if (name.compare(0, inside.size(), inside) != 0) continue;
                const std::size_t slash = name.find('/', inside.size());
                if (slash != std::string::npos) {
                    ++folders[name.substr(inside.size(), slash - inside.size())];
                    continue;
                }
                Row row = PlayRow(name.substr(inside.size()), "Plays this sound", [name] { SoundBoard::Toggle(name); });
                row.fixed = false;
                row.active = SoundBoard::Playing(name);
                sounds.push_back(std::move(row));
            }
            std::vector<Row> rows;
            for (const auto& [folder, count] : folders) {
                Row row;
                row.label = folder + " (" + std::to_string(count) + ") >";
                row.tooltip = "Opens this folder";
                row.target = kSoundBoard + "/" + inside + folder;
                rows.push_back(std::move(row));
            }
            Append(rows, std::move(sounds));
            if (rows.empty()) rows.push_back(ActionRow("No sounds yet", "Copy sound files to the Sounds folder, then reload", [] { SoundBoard::ShowFolder(); }));
            rows.push_back(ActionRow("Stop Sound", "Stops the sound that is playing", [] { SoundBoard::Stop(); }));
            if (!inside.empty()) return rows;
            rows.push_back(ActionRow("Reload Sounds", "Looks for new files in the Sounds folder", [] { SoundBoard::Reload(); }));
            rows.push_back(SettingRow(Options::boardMic));
            rows.push_back(SettingRow(Options::boardHear));
            rows.push_back(SettingRow(Options::boardVolume));
            return rows;
        }

        std::vector<Row> OnlineSoundRows() {
            OnlineSounds::Open();
            const OnlineSounds::View view = OnlineSounds::Look();
            std::vector<Row> rows;
            rows.push_back(AskRow("Search Sounds", "Type a word to find sounds on myinstants.com", {"Search sounds", view.search, OnlineSounds::Search}));
            if (!view.search.empty()) rows.push_back(ActionRow("Popular Sounds", "Leaves the search for \"" + view.search + "\"", [] { OnlineSounds::Search(""); }));
            for (const OnlineSounds::Sound& sound : view.sounds) {
                Row row = PlayRow(sound.loading ? "Loading " + sound.name : sound.name, sound.file.empty() ? "Downloads this sound and plays it" : "Plays this sound, it is in your Online folder", [path = sound.path] { OnlineSounds::Press(path); });
                row.fixed = false;
                row.active = !sound.file.empty() && SoundBoard::Playing(sound.file);
                rows.push_back(std::move(row));
            }
            if (view.loading) rows.push_back(ActionRow("Loading sounds...", "Reading the list from myinstants.com", {}));
            else if (!view.problem.empty()) rows.push_back(ActionRow("Try Again", view.problem, OnlineSounds::More));
            else if (view.more) rows.push_back(ActionRow("More Sounds", "Loads the next 36 sounds", OnlineSounds::More));
            else if (view.sounds.empty()) rows.push_back(ActionRow("No sounds found", "Try another word", {}));
            rows.push_back(ActionRow("Stop Sound", "Stops the sound that is playing", [] { SoundBoard::Stop(); }));
            return rows;
        }

        std::vector<Row> MusicRows() {
            std::vector<Row> rows = ModsWhere([](const Mod& mod) { return mod.category == Category::kMusic; });
            for (const std::string& name : Music::Songs()) {
                Row row = ActionRow(name, "Plays this song on the instruments, press it again to stop", [name] { Music::Toggle(name); });
                row.fixed = false;
                row.active = Music::Playing(name);
                rows.push_back(std::move(row));
            }
            rows.push_back(ActionRow("Reload Songs", "Looks for new .mid files in files/SillyAC/Songs in the game's folder", [] { Runtime::Post(Music::Reload); }));
            return rows;
        }

        std::vector<Row> RockRows() {
            std::vector<Row> rows = ModsWhere([](const Mod& mod) { return mod.category == Category::kRock; });
            const std::string text = RockStudio::Text();
            const std::string picked = RockStudio::Picked();
            rows.push_back(AskRow("Type Text", "Prints words in rock, short words get the biggest letters", {"Rock text", text, RockStudio::SetText}));
            for (const std::string& name : RockStudio::Names()) {
                if (name == RockStudio::kText && text.empty()) continue;
                Row row = ActionRow(name == RockStudio::kText ? "Text: " + text : name, "Picks what the Rock Printer prints", [name] { RockStudio::Pick(name); });
                row.fixed = false;
                row.active = picked == name;
                rows.push_back(std::move(row));
            }
            rows.push_back(ActionRow("Reload Models", "Looks for .obj and .stl files in files/SillyAC/Models in the game's folder", [] { Runtime::Post(RockStudio::Reload); }));
            return rows;
        }

        std::vector<Row> OwnerRows() {
            std::vector<Row> rows{SettingRow(Options::eventScope), SettingRow(Options::protectEvents), SettingRow(Options::royalePlay), SettingRow(Options::messageScope)};
            if (Options::messageScope.Int() == Message::kUser) {
                for (const auto& [id, name] : MenuUsers::InRoom()) {
                    Row row = ActionRow("Message " + name, "Your messages go to this menu user", [id = id] { Message::Pick(id); });
                    row.fixed = false;
                    row.active = Message::Picked() == id;
                    rows.push_back(std::move(row));
                }
            }
            const auto send = [](const std::string& text) { Runtime::Post([text] { Message::Send(text); }); };
            rows.push_back(AskRow("Type A Message", "Dims their view, the bot voice reads it and subtitles show it", {"Message", "", send}));
            for (const std::string& name : Message::Names()) {
                rows.push_back(ActionRow("Send " + name, "Sends this text from SillyAC/Messages. Add your own txt files there", [name] { Runtime::Post([name] { Message::SendSaved(name); }); }));
            }
            rows.push_back(ActionRow("Stop The Message", "Ends your message for everyone who sees it", [] { Runtime::Post(Message::StopAll); }));
            return rows;
        }

        std::vector<Row> RoomRows() {
            std::vector<Row> rows = ModsWhere([](const Mod& mod) { return mod.category == Category::kRoom; });
            for (Row& row : rows) {
                if (row.mod->name == "Join Menu Code") row.label = std::string("Join ") + Room::kMenuCode;
                if (row.mod->name == "Go To Last Room" && !Room::Last().empty()) row.label = "Go Back To " + Room::Last();
                if (row.mod->name == "Lock Room" && row.mod->available.load() && !RoomHost::Now().open) row.label = "Unlock Room";
            }
            const auto join = [](const std::string& text) { Runtime::Post([text] { Room::Join(text); }); };
            rows.insert(rows.begin() + std::min<std::ptrdiff_t>(1, static_cast<std::ptrdiff_t>(rows.size())), AskRow("Join A Code", "Type the code of any room", {"Room code", "", join}));
            if (Online::Role() == Online::kOwner) Append(rows, OwnerRows());
            const std::string code = Room::Code();
            const std::size_t players = Runtime::Players().size() + 1;
            rows.push_back(ActionRow(code.empty() ? "You are not in a room" : "You are in " + code + " with " + std::to_string(players) + (players == 1 ? " player" : " players"), "The code of the room you are in", {}));
            return rows;
        }

        std::vector<Row> HostRows() {
            const RoomHost::Status room = RoomHost::Now();
            std::vector<Row> rows;
            rows.push_back(ActionRow(room.code.empty() ? "You are not in a room" : room.Who(), "Only the host can lock the room or pick the next host", {}));
            if (!room.mine) return rows;
            for (const PlayerEntry& entry : Runtime::Players()) {
                if (entry.number == 0) continue;
                const std::string label = RoomHost::Asking(entry.number) ? "Press again for " + entry.name : "Make " + entry.name + " Host";
                rows.push_back(ActionRow(label, "Hands your host role to this player, only they can give it back", [number = entry.number, name = entry.name] {
                    Runtime::Post([number, name] { RoomHost::Give(number, name); });
                }));
            }
            if (rows.size() == 1) rows.push_back(ActionRow("Nobody else is here", "Players in your room show up here", {}));
            return rows;
        }

        std::vector<Row> CheckerRows() {
            std::vector<Row> rows = ModsWhere([](const Mod& mod) { return mod.category == Category::kChecker; });
            if (!ModChecker::Running()) {
                rows.push_back(ActionRow("Turn it on to check everyone", "Other players can't tell that you are checking", {}));
                return rows;
            }
            const std::vector<ModChecker::Person> people = ModChecker::People();
            for (const ModChecker::Person& person : people) {
                const char* about = person.signs.empty() ? "No signs so far, but many mods can't be seen from outside" : "Press to see how each mod was found";
                Row row = ActionRow(person.name + ": " + person.Summary(), about, [id = person.id] { ModChecker::Open(id); });
                row.fixed = false;
                row.active = ModChecker::Opened() == person.id;
                const bool open = row.active;
                rows.push_back(std::move(row));
                if (!open) continue;
                for (const ModChecker::Sign& sign : person.signs) rows.push_back(ActionRow(sign.Label(), sign.proof, {}));
            }
            if (people.empty()) rows.push_back(ActionRow("Nobody else is here", "Players in your room show up here", {}));
            return rows;
        }

        std::vector<Row> PluginRows() {
            std::vector<Row> rows;
            const auto plugins = Plugins::All();
            for (const Plugins::Entry& plugin : plugins) {
                const std::string version = plugin.version.empty() ? "" : " " + plugin.version;
                const std::string by = plugin.author.empty() ? "" : " by " + plugin.author;
                const std::string about = !plugin.status.empty() ? plugin.status : plugin.on ? plugin.name + version + by : plugin.file + " is off. Only turn on plugins from people you trust";
                Row row = ActionRow(plugin.asking ? "Press again to trust " + plugin.name : "Use " + plugin.name, about, [file = plugin.file] { Plugins::Switch(file); });
                row.fixed = false;
                row.active = plugin.on;
                rows.push_back(std::move(row));
            }
            if (Plugins::NeedsRestart()) rows.push_back(ActionRow("Restart the game to apply", "Plugins only start or stop when the game starts", {}));
            if (plugins.empty()) rows.push_back(ActionRow("No plugins yet", "Copy .so plugins to files/SillyAC/Plugins in the game's folder, then restart the game", {}));
            rows.push_back(ActionRow("Make your own plugin", "Get SillyPluginTemplate.zip from the newest release at github.com/Paka0987/SillyAC", {}));
            return rows;
        }

        std::vector<Row> CreditRows() {
            return {
                    ActionRow("Menu by Silly", "Made Silly.AC and its look", {}),
                    ActionRow("Mods by Rain.lol", "Made the mods", {}),
            };
        }

        std::vector<Row> CarRows() {
            std::vector<Row> rows = ModsWhere([](const Mod& mod) { return mod.category == Category::kCar; });
            rows.push_back(ActionRow("Reset Wheel", "Puts the steering wheel in front of where you look", [] { Runtime::Post(CarMode::ResetWheel); }));
            rows.push_back(ActionRow("Get Out / Get In", "Leaves the car where it is, press it again next to the car to drive on", [] { Runtime::Post(CarMode::Door); }));
            std::vector<Row> engines = PickRows(Options::carEngine, "Your own files from files/SillyAC/CarSounds in the game's folder");
            for (std::size_t i = 0; i < EngineSound::kCars; ++i) engines[i].tooltip = EngineSound::Kinds()[i].about;
            engines.resize(EngineSound::kCars + 1);
            Append(rows, std::move(engines));
            rows.push_back(ActionRow("Reload Car Sounds", "Looks for start, idle, drive, stop and horn files in SillyAC/CarSounds", [] { Runtime::Post(CarMode::ReloadSounds); }));
            return rows;
        }

        std::vector<Row> AircraftRows() {
            std::vector<Row> rows = ModsWhere([](const Mod& mod) { return mod.category == Category::kCar; });
            std::vector<Row> crafts = PickRows(Options::carEngine, "");
            for (std::size_t i = EngineSound::kCars; i < EngineSound::Kinds().size(); ++i) {
                crafts[i + 1].tooltip = EngineSound::Kinds()[i].about;
                rows.push_back(std::move(crafts[i + 1]));
            }
            return rows;
        }

        bool IsPage(const std::string& name) {
            for (const char* page : {Category::kItemList, Category::kPrefabList, Category::kWaypoints, Category::kKit, Category::kPlayers, Category::kSoundBoard, Category::kOnlineSounds, Category::kMusic, Category::kBurgerBot, Category::kOnline, Category::kGoop, Category::kPlugins, Category::kRoom, Category::kHost, Category::kChecker, Category::kRock, Category::kCar, Category::kAircraft, Category::kWhitelist}) {
                if (name == page) return true;
            }
            return false;
        }

        bool HasContent(const std::string& name) {
            if (IsPage(name)) return true;
            const auto& mods = Registry::Mods();
            if (std::any_of(mods.begin(), mods.end(), [&](const auto& mod) { return mod->category == name; })) return true;
            return std::any_of(std::begin(Category::kLayout), std::end(Category::kLayout),
                               [&](const Category::Place& place) { return name == place.parent && HasContent(place.name); });
        }

        std::vector<Row> UpdateRows() {
            std::vector<Row> rows;
            rows.push_back(ActionRow("Build " + Online::Newest() + " Is Out, You Have " + Online::Mine(), "The menu works again once it is up to date", {}));
            rows.push_back(ActionRow("1. Close Animal Company", "The new version loads when the game starts again", {}));
            rows.push_back(ActionRow("2. Open The Silly Launcher", "It is in your apps under Unknown Sources", {}));
            rows.push_back(ActionRow("3. Press Update", "Then open Animal Company again", {}));
            rows.push_back(ActionRow("Your Settings Are Safe", "The mods you had on come back after the update", {}));
            rows.push_back(ActionRow("No Launcher? Get It On GitHub", "github.com/Paka0987/SillyAC, it is in the newest release", {}));
            return rows;
        }

        struct Page {
            std::string name;
            std::string parent;
        };

        std::vector<Page> BuildTree() {
            std::vector<Page> tree{{kSettings, kMain}, {kEnabled, kMain}, {kFavourites, kMain}};
            const auto listed = [&](const std::string& name) {
                return std::any_of(tree.begin(), tree.end(), [&](const Page& page) { return page.name == name; });
            };
            for (const Category::Place& place : Category::kLayout) {
                if (HasContent(place.name)) tree.push_back({place.name, place.parent});
            }
            for (const std::string& page : Plugins::LoadedPages()) tree.push_back({page, Category::kPlugins});
            for (const std::string& category : Registry::Categories()) {
                if (!listed(category)) tree.push_back({category, kMain});
            }
            tree.push_back({kModSettings, kSettings});
            tree.push_back({kThemes, kSettings});
            for (const char* group : Category::kMenuSettingGroups) tree.push_back({group + kSuffix, kSettings});
            tree.push_back({kConfig, kSettings});
            tree.push_back({kCredits, kSettings});
            for (const Category::Place& group : Category::kModSettingGroups) {
                tree.push_back({group.name + kSuffix, *group.parent ? group.parent + kSuffix : kModSettings});
            }
            for (const std::string& group : Registry::SettingGroups()) {
                if (!listed(group + kSuffix) && !Plugins::IsPage(group)) tree.push_back({group + kSuffix, kModSettings});
            }
            return tree;
        }

        const std::vector<Page>& Tree() {
            static const std::vector<Page> tree = BuildTree();
            return tree;
        }

        bool Listed(const std::string& name) {
            const auto& tree = Tree();
            return std::any_of(tree.begin(), tree.end(), [&](const Page& page) { return page.name == name; });
        }

        int MarkOf(const std::string& name) {
            std::uint32_t mark = 2166136261u;
            for (const unsigned char letter : name) mark = (mark ^ letter) * 16777619u;
            return static_cast<int>(mark % kMarks);
        }

        std::vector<std::string> Children(const std::string& parent) {
            const auto& mods = Registry::Mods();
            const bool favourites = std::any_of(mods.begin(), mods.end(), [](const auto& mod) { return mod->favourite.load(); });
            std::vector<std::string> names;
            for (const Page& page : Tree()) {
                if (page.parent != parent) continue;
                if (page.name == kFavourites && !favourites) continue;
                names.push_back(page.name);
            }
            return names;
        }

        std::vector<Row> Content(const std::string& category) {
            if (category == kFavourites) return ModsWhere([](const Mod& mod) { return mod.favourite.load(); });
            if (category == kEnabled) return ModsWhere([](const Mod& mod) { return mod.enabled.load(); });
            if (category == Category::kItemList) {
                std::vector<Row> rows = PickRows(Options::item, "Picks this for Spawn Item");
                std::stable_sort(rows.begin(), rows.end(), [](const Row& left, const Row& right) { return left.label < right.label; });
                return rows;
            }
            if (category == Category::kPrefabList) return PickRows(Options::prefab, "Picks this for the prefab mods");
            if (category == kThemes) return PickRows(Options::theme, "Uses this theme");
            if (category == Category::kWaypoints) return WaypointRows();
            if (category == Category::kKit) return KitRows();
            if (category == Category::kPlayers) return PlayerRows(false);
            if (category == Category::kOnline) return OnlineRows();
            if (category == Category::kGoop) return GoopRows();
            if (category == Category::kPlugins) return PluginRows();
            if (category == Category::kRoom) return RoomRows();
            if (category == Category::kHost) return HostRows();
            if (category == Category::kChecker) return CheckerRows();
            if (category == Category::kBurgerBot) return BurgerBotRows();
            if (category == Category::kSoundBoard) return SoundRows("");
            if (IsSoundFolder(category)) return SoundRows(category.substr(kSoundBoard.size() + 1) + "/");
            if (category == Category::kOnlineSounds) return OnlineSoundRows();
            if (category == Category::kMusic) return MusicRows();
            if (category == Category::kRock) return RockRows();
            if (category == Category::kCar) return CarRows();
            if (category == Category::kAircraft) return AircraftRows();
            if (category == Category::kWhitelist) return WhitelistRows();
            if (category == kConfig) return ConfigRows();
            if (category == kCredits) return CreditRows();
            std::vector<Row> rows;
            if (Plugins::IsPage(category)) {
                rows = ModsWhere([&](const Mod& mod) { return mod.category == category; });
                for (const auto& setting : Registry::Settings()) {
                    if (setting->group == category) rows.push_back(SettingRow(*setting));
                }
                return rows;
            }
            for (const auto& setting : Registry::Settings()) {
                if (!setting->group.empty() && setting->group + kSuffix == category) rows.push_back(SettingRow(*setting));
            }
            return rows.empty() ? ModsWhere([&](const Mod& mod) { return mod.category == category; }) : rows;
        }
    }

    std::vector<std::string> Categories() { return Runtime::Locked() ? std::vector<std::string>{kUpdate} : Children(kMain); }

    std::vector<Row> Rows(const std::string& category) {
        if (Runtime::Locked()) return UpdateRows();
        std::vector<Row> rows;
        const bool mixed = category != kMain && category != kSettings && category != kModSettings;
        if (category == kSettings) Append(rows, Content(category));
        for (const std::string& name : Children(category)) rows.push_back(LinkRow(name, mixed));
        if (category != kSettings) Append(rows, Content(category));
        for (const Category::Place& page : Category::kSettingsOf) {
            if (category != page.name) continue;
            Row row = LinkRow(page.parent + kSuffix, true);
            row.label = "Settings >";
            rows.push_back(std::move(row));
        }
        return rows;
    }

    std::string Label(const std::string& category) {
        if (Runtime::Locked()) return kUpdate;
        if (category == Category::kBurgerBot) return Config::BotName();
        if (IsSoundFolder(category)) return category.substr(category.rfind('/') + 1);
        return category == Category::kBurgerBot + kSuffix ? Config::BotName() + kSuffix : category;
    }

    std::vector<Row> Search(const std::string& query) {
        if (Runtime::Locked()) return UpdateRows();
        const std::string wanted = Lower(query);
        std::vector<Row> rows = ModsWhere([&](const Mod& mod) { return Contains(mod.name, wanted) || Contains(mod.description, wanted); });
        for (const auto& setting : Registry::Settings()) {
            if (!setting->group.empty() && Contains(setting->label, wanted)) rows.push_back(SettingRow(*setting));
        }
        if (wanted.empty()) return rows;
        for (Row& row : PickRows(Options::theme, "Uses this theme", wanted)) rows.push_back(std::move(row));
        for (Row& row : PickRows(Options::item, "Picks this for Spawn Item", wanted)) rows.push_back(std::move(row));
        for (Row& row : PickRows(Options::prefab, "Picks this for the prefab mods", wanted)) rows.push_back(std::move(row));
        for (Row& row : PickRows(Options::carEngine, "Car Mode uses this", wanted)) rows.push_back(std::move(row));
        return rows;
    }

    std::string Parent(const std::string& category) {
        if (Runtime::Locked()) return kMain;
        for (const Page& page : Tree()) if (page.name == category) return page.parent;
        return IsSoundFolder(category) ? category.substr(0, category.rfind('/')) : kMain;
    }

    std::string Top(std::string category) {
        if (Runtime::Locked()) return kUpdate;
        while (category != kMain && Parent(category) != kMain) category = Parent(category);
        return category;
    }

    void Remember(const std::string& category) {
        if (Runtime::Locked()) return;
        std::string page = category;
        while (page != kMain && !Listed(page)) page = Parent(page);
        Options::lastPage.Set(static_cast<float>(MarkOf(page)));
    }

    std::string Remembered() {
        if (!Options::rememberCategory.On()) return kMain;
        const auto& tree = Tree();
        const auto found = std::find_if(tree.begin(), tree.end(), [](const Page& page) { return MarkOf(page.name) == Options::lastPage.Int(); });
        return found == tree.end() ? kMain : found->name;
    }
}
