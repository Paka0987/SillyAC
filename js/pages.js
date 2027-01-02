export const kMain = "Main";
export const kThemes = "Themes";
export const kFavourites = "Favorite Mods";
const kSettings = "Settings";
const kEnabled = "Enabled Mods";
const kModSettings = "Mod Settings";
const kConfig = "Config";
const kCredits = "Credits";
const kSuffix = " Settings";
const kMenuName = "Silly.AC";
const kBot = "Silly Bot";
const kMusic = "Music";
const kRock = "Rock Printer";
const kCar = "Car";
const kAircraft = "Aircraft";
const kOnlineSounds = "Online Sounds";
const kOwnEngine = "My Files";
const kText = "Text";
const kSave = "silly-ac";

class Setting {
    constructor(source, changed) {
        Object.assign(this, source);
        this.fallback = source.value;
        this.changed = changed;
        this.streak = 0;
        this.lastStep = 0;
        this.lastWay = 0;
    }

    get on() {
        return this.value > 0.5;
    }

    get text() {
        if (this.kind === "toggle") return this.on ? "On" : "Off";
        if (this.kind === "choice") return this.options[this.value];
        if (this.kind === "integer") return String(this.value);
        return this.value.toFixed(this.step < 0.01 ? 3 : 2);
    }

    set(next) {
        if (!Number.isFinite(next)) return;
        next = Math.min(Math.max(next, this.min), this.max);
        next = this.kind === "decimal" ? Math.round(next * 1e5) / 1e5 : Math.round(next);
        if (next === this.value) return;
        this.value = next;
        this.changed(this);
    }

    move(way) {
        const now = performance.now() / 1000;
        this.streak = this.kind === "integer" && now - this.lastStep < 0.2 && way === this.lastWay ? this.streak + 1 : 0;
        this.lastStep = now;
        this.lastWay = way;
        const fast = (this.max - this.min) / this.step > 100 ? (this.streak > 30 ? 10 : this.streak > 10 ? 5 : 1) : 1;
        const slack = this.step * 0.01;
        let next = this.value + this.step * fast * way;
        if (next > this.max + slack) next = this.value < this.max - slack ? this.max : this.min;
        if (next < this.min - slack) next = this.value > this.min + slack ? this.min : this.max;
        this.set(next);
    }
}

export class Pages {
    constructor(data, hooks) {
        this.data = data;
        this.hooks = hooks;
        this.menuName = kMenuName;
        this.botName = kBot;
        this.song = data.songs[0];
        this.shape = data.shapes[0];
        this.engine = "V8";
        this.words = "";
        this.settings = data.settings.map((source) => new Setting(source, (setting) => this.changed(setting)));
        this.options = Object.fromEntries(this.settings.map((setting) => [setting.key, setting]));
        this.mods = data.mods.map((mod) => ({ clash: [], button: false, ...mod, on: false, favourite: false }));
        this.tree = this.buildTree();
        this.load(kSave);
    }

    buildTree() {
        const tree = [kSettings, kEnabled, kFavourites].map((name) => ({ name, parent: kMain }));
        for (const [name, parent] of this.data.layout) tree.push({ name, parent });
        tree.push({ name: kModSettings, parent: kSettings }, { name: kThemes, parent: kSettings });
        for (const group of this.data.menuGroups) tree.push({ name: group + kSuffix, parent: kSettings });
        tree.push({ name: kConfig, parent: kSettings }, { name: kCredits, parent: kSettings });
        for (const [group, parent] of this.data.modGroups) tree.push({ name: group + kSuffix, parent: parent ? parent + kSuffix : kModSettings });
        return tree;
    }

    changed(setting) {
        this.save(kSave);
        this.hooks.changed(setting);
    }

    save(slot) {
        const values = Object.fromEntries(this.settings.filter((setting) => setting.value !== setting.fallback).map((setting) => [setting.key, setting.value]));
        const names = (test) => this.mods.filter(test).map((mod) => mod.name);
        try {
            localStorage.setItem(slot, JSON.stringify({ values, on: names((mod) => mod.on), favourites: names((mod) => mod.favourite), menuName: this.menuName, botName: this.botName }));
            return true;
        } catch {
            return false;
        }
    }

    load(slot) {
        let saved = null;
        try {
            saved = JSON.parse(localStorage.getItem(slot));
        } catch {
            return false;
        }
        if (!saved) return false;
        for (const setting of this.settings) setting.set(saved.values?.[setting.key] ?? setting.fallback);
        for (const mod of this.mods) {
            mod.on = !mod.button && !mod.missing && !!saved.on?.includes(mod.name);
            mod.favourite = !!saved.favourites?.includes(mod.name);
        }
        this.menuName = saved.menuName || kMenuName;
        this.botName = saved.botName || kBot;
        return true;
    }

    parent(name) {
        return this.tree.find((page) => page.name === name)?.parent ?? kMain;
    }

    label(name) {
        if (name === kBot) return this.botName;
        return name === kBot + kSuffix ? this.botName + kSuffix : name;
    }

    slug(name) {
        return name.toLowerCase().replace(/[^a-z0-9]+/g, "-");
    }

    bySlug(slug) {
        return this.tree.find((page) => this.slug(page.name) === slug)?.name;
    }

    setOn(mod, on) {
        if (mod.button || mod.missing || mod.on === on) return;
        if (on) {
            for (const other of this.mods) {
                if (other !== mod && other.on && (mod.clash.includes(other.name) || other.clash.includes(mod.name))) this.setOn(other, false);
            }
        }
        mod.on = on;
        this.save(kSave);
        this.hooks.notify(on ? "Enabled" : "Disabled", this.label(mod.name), on ? this.about(mod) : "");
        this.hooks.switched();
    }

    press(mod) {
        if (mod.missing) return this.hooks.notify(mod.name, "", mod.missing);
        if (!mod.button) return this.setOn(mod, !mod.on);
        this.hooks.notify("Pressed", mod.name, this.about(mod));
        if (mod.name === "Test Voice") this.hooks.speak();
    }

    favourite(mod) {
        mod.favourite = !mod.favourite;
        this.save(kSave);
        this.hooks.notify(mod.favourite ? "Added to favorites" : "Removed from favorites", this.label(mod.name), "");
    }

    about(mod) {
        if (mod.missing) return mod.missing;
        return mod.name === kBot || mod.name === "Voice Control" ? mod.about.replaceAll(kBot, this.botName) : mod.about;
    }

    modRow(mod) {
        return { label: this.label(mod.name) + (mod.missing ? " (N/A)" : ""), about: this.about(mod), on: mod.on, fixed: mod.button, mod, click: () => this.press(mod) };
    }

    settingRow(setting) {
        if (setting.kind !== "toggle") return { label: setting.label, setting, steps: true, fixed: true, about: "" };
        return {
            label: setting.label,
            about: "",
            on: setting.on,
            fixed: false,
            click: () => {
                setting.set(setting.on ? 0 : 1);
                this.hooks.notify(setting.on ? "On" : "Off", setting.label, "");
            },
        };
    }

    action(label, about, click) {
        return { label, about, fixed: true, click: click ?? (() => this.hooks.notify("Pressed", label, about)) };
    }

    say(label, about) {
        return this.action(label, about, () => this.hooks.notify(label, "", about));
    }

    link(name, arrow) {
        return { label: this.label(name) + (arrow ? " >" : ""), about: "", target: name, fixed: true };
    }

    where(test) {
        return this.mods.filter(test).map((mod) => this.modRow(mod));
    }

    picks(setting, about, title, wanted = "") {
        return setting.options
            .map((label, index) => ({
                label,
                about,
                fixed: false,
                on: setting.value === index,
                click: () => {
                    setting.set(index);
                    this.hooks.notify(title, label, "");
                },
            }))
            .filter((row) => row.label.toLowerCase().includes(wanted));
    }

    pickPage(name, wanted) {
        if (name === "Item List") return this.picks(this.options.item, "Picks this for Spawn Item", "Picked item", wanted);
        if (name === "Prefab List") return this.picks(this.options.prefab, "Picks this for the prefab mods", "Picked prefab", wanted);
        return name === kThemes ? this.picks(this.options.look, "Uses this theme", "Theme", wanted) : null;
    }

    waypoints() {
        return [
            this.action("Save This Spot", "Adds a waypoint where you stand"),
            ...this.where((mod) => mod.page === "Waypoints"),
            this.action("Save Home Here", "Home Trip can bring you here, pick it in Teleport Settings"),
            this.action("Remove Nearest Waypoint", "Forgets the waypoint closest to you"),
            this.action("Remove All Waypoints", "Forgets every waypoint, your home stays"),
        ];
    }

    bot() {
        const rows = this.where((mod) => mod.page === kBot);
        rows.push({ label: "Change Bot Name", about: "Type any name, the bot answers to it and says it", fixed: true, ask: (name) => this.rename("botName", name) });
        if (this.botName !== kBot) rows.push(this.action("Reset Bot Name", "Back to Silly Bot", () => this.rename("botName", kBot)));
        rows.push(this.say("Status: Off", "What the bot is doing"));
        for (const key of ["bot_voice", "bot_hear_me", "bot_teleport", "bot_beef", "bot_most", "bot_wait"]) rows.push(this.settingRow(this.options[key]));
        return rows;
    }

    rename(what, name) {
        this[what] = name.trim() || (what === "botName" ? kBot : kMenuName);
        this.save(kSave);
        this.hooks.notify(what === "botName" ? "Bot name" : "Menu name", this[what], "");
    }

    config() {
        const rows = [{ label: "Set Menu Name", about: "Type your own menu title", fixed: true, ask: (name) => this.rename("menuName", name) }];
        for (const preset of [1, 2, 3]) {
            const slot = `${kSave}-${preset}`;
            rows.push(this.action(`Save Preset ${preset}`, "Stores every mod and setting", () => this.hooks.notify("Config", this.save(slot) ? `Saved preset ${preset}` : "Could not save", "")));
            rows.push(this.action(`Load Preset ${preset}`, "Restores every mod and setting", () => this.hooks.notify("Config", this.loadPreset(slot) ? `Loaded preset ${preset}` : `Preset ${preset} is empty`, "")));
        }
        rows.push(this.action("Reset Look", "Theme, menu and animation back to default", () => this.resetLook()));
        rows.push(this.action("Disable All Mods", "Turns every mod off", () => this.disableAll()));
        rows.push(this.action("Save Game Names", "Writes the names of the game's classes to names.txt, for making mods"));
        return rows;
    }

    loadPreset(slot) {
        const loaded = this.load(slot);
        if (loaded) this.hooks.switched();
        return loaded;
    }

    resetLook() {
        const groups = ["Color", "Menu", "Animation", "Laser Panel"];
        for (const setting of this.settings) if (setting.key === "look" || groups.includes(setting.group)) setting.set(setting.fallback);
        this.menuName = kMenuName;
        this.save(kSave);
        this.hooks.notify("Config", "Look is back to default", "");
    }

    disableAll() {
        for (const mod of this.mods) mod.on = false;
        this.save(kSave);
        this.hooks.notify("Disabled", "All mods", "");
        this.hooks.switched();
    }

    sounds() {
        return [
            this.say("No sounds yet", "In the game, sound files from your Sounds folder show up here"),
            this.action("Stop Sound", "Stops the sound that is playing"),
            this.action("Reload Sounds", "Looks for new files in the Sounds folder"),
            ...["board_mic", "board_hear", "board_volume"].map((key) => this.settingRow(this.options[key])),
        ];
    }

    onlineSounds() {
        return [
            { label: "Search Sounds", about: "Type a word to find sounds on myinstants.com", fixed: true, ask: (words) => this.hooks.notify(kOnlineSounds, "In the game this looks for " + words, "") },
            this.action("Popular Sounds", "In the game, press a sound and it downloads and plays. Here it opens the website", () => window.open("https://www.myinstants.com/en/index/us/", "_blank", "noopener")),
            this.action("More Sounds", "Loads the next 36 sounds"),
        ];
    }

    music() {
        const player = this.mods.find((mod) => mod.name === "Song Player");
        const songs = this.data.songs.map((song) => ({
            label: song,
            about: "Plays this song on the instruments, press it again to stop",
            fixed: false,
            on: player.on && this.song === song,
            click: () => this.play(player, song),
        }));
        return [...this.where((mod) => mod.page === kMusic), ...songs, this.action("Reload Songs", "Looks for new .mid files in your Songs folder")];
    }

    play(player, song) {
        const on = !player.on || this.song !== song;
        this.song = song;
        if (player.on === on) this.hooks.notify("Now playing", song, "");
        else this.setOn(player, on);
        this.hooks.switched();
    }

    rock() {
        const names = this.words ? [kText, ...this.data.shapes] : this.data.shapes;
        const shapes = names.map((name) => ({
            label: name === kText ? `Text: ${this.words}` : name,
            about: "Picks what the Rock Printer prints",
            fixed: false,
            on: this.shape === name,
            click: () => this.pickShape(name),
        }));
        const type = { label: "Type Text", about: "Prints words in rock, short words get the biggest letters", fixed: true, ask: (words) => this.typeWords(words) };
        return [...this.where((mod) => mod.page === kRock), type, ...shapes, this.action("Reload Models", "Looks for .obj and .stl files in your Models folder")];
    }

    pickShape(name) {
        this.shape = name;
        this.hooks.notify("Picked shape", name === kText ? this.words : name, "");
        this.hooks.switched();
    }

    typeWords(words) {
        this.words = words.trim();
        if (this.words) this.pickShape(kText);
        else if (this.shape === kText) this.pickShape(this.data.shapes[0]);
    }

    engineRows(engines) {
        return engines.map((engine) => ({
            label: engine.name,
            about: engine.about,
            fixed: false,
            on: this.engine === engine.name,
            click: () => this.pickEngine(engine.name),
        }));
    }

    aircraft() {
        return [...this.where((mod) => mod.page === kCar), ...this.engineRows(this.data.crafts)];
    }

    car() {
        const own = { name: kOwnEngine, about: "Your own files from files/SillyAC/CarSounds in the game's folder" };
        return [
            ...this.where((mod) => mod.page === kCar),
            this.action("Reset Wheel", "Puts the steering wheel in front of where you look"),
            this.action("Get Out / Get In", "Leaves the car where it is, press it again next to the car to drive on"),
            ...this.engineRows([...this.data.engines, own]),
            this.action("Reload Car Sounds", "Looks for start, idle, drive, stop and horn files in SillyAC/CarSounds"),
        ];
    }

    pickEngine(name) {
        this.engine = name;
        this.hooks.notify("Picked engine", name, "");
        this.hooks.switched();
    }

    content(name) {
        if (name === kFavourites) return this.where((mod) => mod.favourite);
        if (name === kEnabled) return this.where((mod) => mod.on);
        if (name === "Waypoints") return this.waypoints();
        if (name === "Item Kit") return [this.action("Spawn My Kit", "Spawns every item in your kit in front of you"), this.action("Add Held Item", "Adds what you hold to your kit, with its size and color")];
        if (name === "Players") return [this.say("Nobody is here", "In the game, press a player to teleport to them")];
        if (name === "Online") {
            const markers = this.where((mod) => mod.page === name);
            return [this.say("Users Online: 0", "In the game this counts everyone who is playing with this menu right now"), this.say("No menu users in your code", "People in your code with this menu show up here"), ...markers, this.settingRow(this.options.show_menu_user), this.settingRow(this.options.menu_online)];
        }
        if (name === "Goop Builds") {
            return [...this.where((mod) => mod.page === name), this.action("Save Held Build", "Hold items you stuck together with goop, then type a name"), this.action("Add Build By Code", "Type the code of a build somebody shared")];
        }
        if (name === kBot) return this.bot();
        if (name === "Sound Board") return this.sounds();
        if (name === kMusic) return this.music();
        if (name === kRock) return this.rock();
        if (name === kCar) return this.car();
        if (name === kAircraft) return this.aircraft();
        if (name === kOnlineSounds) return this.onlineSounds();
        if (name === "Room") {
            const rows = this.where((mod) => mod.page === name).map((row) => (row.mod.name === "Join Menu Code" ? { ...row, label: "Join SILLYAC" } : row));
            rows.splice(1, 0, { label: "Join A Code", about: "Type the code of any room", fixed: true, ask: (code) => this.hooks.notify("Room", "In the game this joins " + code.toUpperCase(), "") });
            return [...rows, this.say("You are not in a room", "In the game this shows the code of your room")];
        }
        if (name === "Grant Host") return [this.say("You are not in a room", "In the game the host picks who gets the host role here")];
        if (name === "Mod Checker") return [...this.where((mod) => mod.page === name), this.say("Nobody else is here", "In the game every player shows up here with the mods that were found")];
        if (name === "Plugins") {
            return [
                this.say("No plugins yet", "In the game, plugins you copied to the Plugins folder show up here, each with its own page"),
                this.action("Get The Plugin Template", "A starter plugin, three examples and a guide", () => window.open("https://github.com/Paka0987/SillyAC/tree/main/plugin-template", "_blank", "noopener")),
            ];
        }
        if (name === kConfig) return this.config();
        if (name === kCredits) {
            return [
                this.say("Menu by Silly", "Made Silly.AC and its look"),
                this.say("Mods by Rain.lol", "Made the mods"),
            ];
        }
        const picks = this.pickPage(name);
        if (picks) return picks;
        const settings = this.settings.filter((setting) => setting.group && setting.group + kSuffix === name);
        return settings.length ? settings.map((setting) => this.settingRow(setting)) : this.where((mod) => mod.page === name);
    }

    rows(name) {
        const arrows = ![kMain, kSettings, kModSettings].includes(name);
        const favourites = this.mods.some((mod) => mod.favourite);
        const children = this.tree.filter((page) => page.parent === name && (favourites || page.name !== kFavourites));
        const links = children.map((page) => this.link(page.name, arrows));
        const content = this.content(name);
        const rows = name === kSettings ? [...content, ...links] : [...links, ...content];
        for (const [page, group] of this.data.settingsOf) if (page === name) rows.push({ ...this.link(group + kSuffix, true), label: "Settings >" });
        return rows;
    }

    search(query) {
        const wanted = query.toLowerCase();
        const rows = this.where((mod) => mod.name.toLowerCase().includes(wanted) || mod.about.toLowerCase().includes(wanted));
        for (const setting of this.settings) if (setting.group && setting.label.toLowerCase().includes(wanted)) rows.push(this.settingRow(setting));
        if (!wanted) return rows;
        for (const name of [kThemes, "Item List", "Prefab List"]) rows.push(...this.pickPage(name, wanted));
        return rows;
    }
}
