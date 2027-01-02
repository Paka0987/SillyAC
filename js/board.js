import { kMain, kThemes, kFavourites } from "./pages.js";

const kSearch = "Search";
const kSettings = "Settings";
const kEnabled = "Enabled Mods";
const kRows = 7;
const kTabs = 9;
const kLongest = 30;
const kLetters = ["1234567890", "qwertyuiop", "asdfghjkl'", "zxcvbnm.-_"];

const line = (path) => `<svg viewBox="0 0 24 24" aria-hidden="true"><path d="${path}" fill="none" stroke="currentColor" stroke-width="2.800" stroke-linecap="round" stroke-linejoin="round"/></svg>`;
const kIcons = {
    left: line("M15 5l-7 7 7 7"),
    right: line("M9 5l7 7-7 7"),
    up: line("M5 15l7-7 7 7"),
    down: line("M5 9l7 7 7-7"),
    tick: line("M4.500 12.500l5 5L19.500 6.500"),
    glass: line("M10.500 4a6.500 6.500 0 1 0 0 13a6.500 6.500 0 1 0 0-13M15.500 15.500L20.500 20.500"),
    power: line("M12 3v8M7.200 6.500a7.500 7.500 0 1 0 9.600 0"),
    star: '<svg viewBox="0 0 24 24" aria-hidden="true"><path fill="currentColor" d="M12 2.500l2.900 6.300 6.900.8-5.100 4.700 1.400 6.800L12 17.700 5.900 21.100l1.400-6.800L2.200 9.600l6.900-.8z"/></svg>',
    gear: '<svg viewBox="0 0 24 24" aria-hidden="true"><circle cx="12" cy="12" r="7.600" fill="none" stroke="currentColor" stroke-width="4.600" stroke-dasharray="2.985 2.985"/><circle cx="12" cy="12" r="6" fill="currentColor"/><circle cx="12" cy="12" r="2.400" class="hole"/></svg>',
    erase: '<svg viewBox="0 0 24 24" aria-hidden="true"><path fill="currentColor" d="M2 12l6-7h13v14H8z"/><path class="mark" d="M11.500 9l6 6m0-6l-6 6" fill="none" stroke-width="2.200" stroke-linecap="round"/></svg>',
};

const escape = (text) => String(text).replace(/[&<>"]/g, (letter) => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;" })[letter]);

export class Board {
    constructor(root, pages, hooks) {
        this.root = root;
        this.pages = pages;
        this.hooks = hooks;
        this.category = "";
        this.page = 0;
        this.tabPage = 0;
        this.history = [];
        this.memory = new Map();
        this.query = "";
        this.typing = null;
        this.typed = "";
        this.ask = null;
        this.caps = 0;
        this.hint = "";
        this.hintTimer = 0;
        this.leaveUntil = 0;
        this.enter = 1;
        this.flipped = "";
        this.rows = [];
        root.addEventListener("click", (event) => this.clicked(event, false));
        root.addEventListener("contextmenu", (event) => {
            event.preventDefault();
            this.clicked(event, true);
        });
        this.open(this.home());
    }

    tabs() {
        return this.pages.rows(kMain).map((row) => row.target).filter((name) => name && ![kSettings, kEnabled, kFavourites].includes(name));
    }

    home() {
        return this.tabs()[0] ?? kSettings;
    }

    top(name) {
        while (name !== kMain && this.pages.parent(name) !== kMain) name = this.pages.parent(name);
        return name;
    }

    currentRows() {
        return this.category === kSearch ? this.pages.search(this.query) : this.pages.rows(this.category);
    }

    perTabPage() {
        return this.tabs().length > kTabs ? kTabs - 1 : kTabs;
    }

    setCategory(next, remember = true) {
        if (next === kMain) next = this.home();
        this.memory.set(this.category, this.page);
        if (remember) this.history.push(next);
        this.category = next;
        this.page = this.pages.options.remember_category.on ? (this.memory.get(next) ?? 0) : 0;
        if (next !== kSearch) this.query = "";
        this.enter = remember ? 1 : -1;
        const tab = this.tabs().indexOf(this.top(next));
        if (tab >= 0) this.tabPage = Math.floor(tab / this.perTabPage());
        this.hooks.moved(next);
        this.render();
    }

    open(name) {
        this.history = [];
        this.setCategory(name);
    }

    canReturn() {
        return this.history.length >= 2 || this.category === kSearch || this.pages.parent(this.category) !== kMain;
    }

    back() {
        if (this.history.length >= 2) {
            this.history.pop();
            this.setCategory(this.history[this.history.length - 1], false);
            return;
        }
        const parent = this.category === kSearch ? this.home() : this.pages.parent(this.category);
        if (parent === kMain) return;
        this.setCategory(parent, false);
        this.history = [parent];
    }

    say(text, seconds = 6) {
        this.hint = text;
        clearTimeout(this.hintTimer);
        this.hintTimer = setTimeout(() => {
            this.hint = "";
            this.render();
        }, seconds * 1000);
    }

    startTyping(purpose, ask = null, text = "") {
        this.typing = purpose;
        this.ask = ask;
        this.typed = text.slice(0, kLongest);
        this.caps = 0;
        if (purpose === "search") this.setCategory(kSearch);
        else this.render();
        this.hooks.typing(true);
    }

    stopTyping(keep) {
        const was = this.typing;
        this.typing = null;
        if (was === "name" && keep && this.typed && this.ask) this.ask(this.typed);
        if (was === "search" && !keep) this.back();
        else this.render();
        this.hooks.typing(false);
    }

    type(key) {
        if (key === "erase") this.typed = this.typed.slice(0, -1);
        else if (this.typed.length < kLongest) {
            this.typed += this.caps && key.length === 1 ? key.toUpperCase() : key;
            if (this.caps === 1) this.caps = 0;
        }
        if (this.typing === "search") {
            this.query = this.typed;
            this.page = 0;
        }
        this.render();
    }

    keyDown(event) {
        if (!this.typing) return false;
        if (event.key === "Enter") this.stopTyping(true);
        else if (event.key === "Escape") this.stopTyping(false);
        else if (event.key === "Backspace") this.type("erase");
        else if (event.key.length === 1 && !event.ctrlKey && !event.metaKey) this.type(event.key);
        else return false;
        return true;
    }

    clicked(event, alternate) {
        const target = event.target.closest("[data-do]");
        if (!target || target.disabled) return;
        const [what, value] = target.dataset.do.split(":");
        const index = Number(value);
        this.hooks.pressed();
        if (what === "row") {
            const row = this.rows[this.page * kRows + index];
            if (!row) return;
            if ((alternate || event.shiftKey) && row.mod) {
                this.pages.favourite(row.mod);
                this.render();
                return;
            }
            if (row.about) this.say(row.about);
            if (row.target) this.setCategory(row.target);
            else if (row.ask) this.startTyping("name", row.ask, "");
            else if (row.click) {
                this.flipped = row.label;
                row.click();
                this.render();
            }
        } else if (what === "less" || what === "more") {
            const row = this.rows[this.page * kRows + index];
            row?.setting?.move(what === "less" ? -1 : 1);
            this.render();
        } else if (what === "tab") this.open(this.tabs()[index]);
        else if (what === "tabs") {
            const count = Math.ceil(this.tabs().length / this.perTabPage());
            this.tabPage = (this.tabPage + index + count) % count;
            this.render();
        } else if (what === "page") {
            const count = Math.max(1, Math.ceil(this.rows.length / kRows));
            this.page = (this.page + index + count) % count;
            this.enter = index;
            this.render();
        } else if (what === "back") this.back();
        else if (what === "star") {
            if (this.pages.rows(kFavourites).length) this.open(kFavourites);
            else {
                this.say("No favorites yet. Right-click a mod to add it. In the game, hold your grip and press it");
                this.render();
            }
        } else if (what === "enabled") this.open(kEnabled);
        else if (what === "settings") this.open(kSettings);
        else if (what === "find") this.startTyping("search");
        else if (what === "leave") {
            if (Date.now() < this.leaveUntil) {
                this.leaveUntil = 0;
                this.hooks.leave();
            } else {
                this.leaveUntil = Date.now() + 3000;
                this.say("Press again to leave the room", 3);
            }
            this.render();
        } else if (what === "key") this.type(value === "space" ? " " : value);
        else if (what === "shift") {
            this.caps = (this.caps + 1) % 3;
            this.render();
        } else if (what === "cancel") this.stopTyping(false);
        else if (what === "done") this.stopTyping(true);
    }

    icon(what, name, chosen, tip, usable = true) {
        return `<button type="button" class="icon${chosen ? " chosen" : ""}" data-do="${what}" title="${tip}" aria-label="${tip}"${usable ? "" : " disabled"}>${kIcons[name]}</button>`;
    }

    rowHtml(row, slot) {
        const toggle = !row.steps && !row.fixed;
        const link = !!row.target;
        const plain = !row.steps && !toggle && !link && !row.ask && !row.click;
        const label = link && row.label.endsWith(" >") ? row.label.slice(0, -2) : row.label;
        const star = row.mod?.favourite ? `<span class="fav">${kIcons.star}</span>` : "";
        if (row.steps) {
            return `<div class="row steps" style="--i:${slot}"><span class="name">${escape(label)}</span><button type="button" class="arrow" data-do="less:${slot}" aria-label="Lower ${escape(label)}">${kIcons.left}</button><span class="value">${escape(row.setting.text)}</span><button type="button" class="arrow" data-do="more:${slot}" aria-label="Raise ${escape(label)}">${kIcons.right}</button></div>`;
        }
        let end = "";
        if (toggle) {
            const theme = this.category === kThemes || this.category === kSearch ? this.pages.data.themes.find((entry) => entry.name === row.label) : null;
            const swatch = theme ? `<span class="swatch" style="--a:${theme.accent};--b:${theme.back}"></span>` : "";
            end = `${swatch}<span class="switch${row.on ? " on" : ""}${this.flipped === row.label ? " flip" : ""}"><i></i></span>`;
        } else if (link) end = '<span class="go"></span>';
        else if (row.ask) end = '<span class="abc">Abc</span>';
        const kind = plain ? " plain" : toggle && row.on ? " on" : "";
        return `<button type="button" class="row${kind}" style="--i:${slot}" data-do="row:${slot}"${plain && !row.about ? " disabled" : ""}>${star}<span class="name">${escape(label)}</span>${end}</button>`;
    }

    keysHtml() {
        const prompt = this.typing === "search" ? "Search" : "Type here";
        const letters = kLetters
            .map((band) => [...band].map((key) => `<button type="button" class="key" data-do="key:${escape(key)}">${escape(this.caps ? key.toUpperCase() : key)}</button>`).join(""))
            .join("");
        return `<div class="field"><small>${prompt}</small><b>${escape(this.typed)}</b><i class="caret"></i></div><div class="letters">${letters}</div><div class="bottom"><button type="button" class="key wide${this.caps ? " strong" : ""}" data-do="shift">${this.caps === 2 ? "CAPS" : "Shift"}</button><button type="button" class="key space" data-do="key:space">Space</button><button type="button" class="key wide" data-do="key:erase" aria-label="Delete">${kIcons.erase}</button><button type="button" class="key wide" data-do="cancel">Cancel</button><button type="button" class="key wide strong" data-do="done">Done</button></div>`;
    }

    render() {
        const pages = this.pages;
        this.rows = this.currentRows();
        if (this.category === kFavourites && !this.rows.length) {
            this.category = this.home();
            this.history = [this.category];
            this.page = 0;
            this.rows = this.currentRows();
        }
        const count = Math.max(1, Math.ceil(this.rows.length / kRows));
        this.page = Math.min(Math.max(this.page, 0), count - 1);
        const top = this.top(this.category);
        const tabs = this.tabs();
        const per = this.perTabPage();
        this.tabPage = Math.min(this.tabPage, Math.max(Math.ceil(tabs.length / per) - 1, 0));
        let path = "";
        if (this.category !== kSearch) for (let at = pages.parent(this.category); at !== kMain; at = pages.parent(at)) path = pages.label(at) + (path ? " / " + path : "");
        const title = this.category === kSearch ? (this.query ? "Search: " + this.query : "Search") : pages.label(this.category);
        const sure = Date.now() < this.leaveUntil;
        const head = `<div class="head">${this.icon("back", "left", false, "Back", this.canReturn())}<div class="titles"><small>${escape(pages.menuName + (path ? " / " + path : ""))}</small><b>${escape(title)}</b></div><span class="chip">v3.0.0</span>${this.icon("star", "star", top === kFavourites, "Favorite mods")}${this.icon("enabled", "tick", top === kEnabled, "Mods that are on")}${this.icon("settings", "gear", top === kSettings, "Settings")}${this.icon("find", "glass", this.category === kSearch, "Search")}${this.icon("leave", "power", sure, "Leave the room")}</div>`;
        let side = tabs
            .slice(this.tabPage * per, this.tabPage * per + per)
            .map((name, index) => `<button type="button" class="tab${name === top ? " chosen" : ""}" data-do="tab:${this.tabPage * per + index}">${escape(pages.label(name))}</button>`)
            .join("");
        if (per !== kTabs) side += `<div class="pager"><button type="button" class="tab" data-do="tabs:-1" aria-label="Earlier categories">${kIcons.up}</button><button type="button" class="tab" data-do="tabs:1" aria-label="More categories">${kIcons.down}</button></div>`;
        const shown = this.rows.slice(this.page * kRows, this.page * kRows + kRows);
        const empty = this.category !== kSearch ? "Nothing here yet" : this.query ? `Nothing matches "${escape(this.query)}"` : "Type to search every mod and setting";
        const list = shown.length ? shown.map((row, slot) => this.rowHtml(row, slot)).join("") : `<p class="empty">${empty}</p>`;
        const many = count > 1;
        const foot = `<div class="foot"><span class="hint">${escape(this.hint)}</span><button type="button" class="arrow" data-do="page:-1" aria-label="Page before"${many ? "" : " disabled"}>${kIcons.left}</button><span class="count">${this.page + 1} / ${count}</span><button type="button" class="arrow" data-do="page:1" aria-label="Next page"${many ? "" : " disabled"}>${kIcons.right}</button></div>`;
        const keys = this.typing ? `<div class="keys">${this.keysHtml()}</div>` : "";
        this.root.innerHTML = `<div class="board">${head}<div class="tabs">${side}</div><div class="list${this.enter ? (this.enter > 0 ? " enter" : " enter backward") : ""}">${list}</div>${foot}</div>${keys}`;
        this.enter = 0;
        this.flipped = "";
    }
}
