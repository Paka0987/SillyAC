import { Board } from "./board.js";
import { Pages } from "./pages.js";
import { Sounds } from "./sound.js";

const part = (id) => document.getElementById(id);
const scene = part("scene");
const rig = part("rig");
const root = document.documentElement;
const kStart = { turn: -16, tilt: 7 };

let pages = null;
let board = null;
let sounds = null;
let view = { ...kStart };
let rainbow = 0;

const mix = (from, to, amount) => from.map((value, index) => value + (to[index] - value) * amount);
const hex = (colour) => "#" + colour.map((value) => Math.round(Math.min(Math.max(value, 0), 1) * 255).toString(16).padStart(2, "0")).join("");
const parse = (text) => [1, 3, 5].map((at) => parseInt(text.slice(at, at + 2), 16) / 255);
const readable = (behind) => (behind[0] * 0.299 + behind[1] * 0.587 + behind[2] * 0.114 > 0.58 ? [0.06, 0.06, 0.08] : [0.98, 0.98, 1]);

function hue(amount) {
    const channel = (shift) => {
        const k = (shift + amount * 6) % 6;
        return 0.95 - 0.6 * Math.min(Math.max(Math.min(k, 4 - k), 0), 1);
    };
    return [channel(5), channel(3), channel(1)];
}

function applyLook() {
    const options = pages.options;
    const theme = pages.data.themes[options.look.value] ?? pages.data.themes[0];
    let accent = parse(theme.accent);
    let back = parse(theme.back);
    let panel = parse(theme.panel);
    let text = parse(theme.text);
    if (options.custom_colours.on) {
        accent = [options.accent_r.value, options.accent_g.value, options.accent_b.value];
        back = [options.back_r.value, options.back_g.value, options.back_b.value];
        text = readable(back);
        panel = mix(back, text, 0.1);
    }
    if (options.rainbow.on) accent = hue((performance.now() / 1000) * options.rainbow_speed.value);
    const style = root.style;
    style.setProperty("--back", hex(back));
    style.setProperty("--panel", hex(panel));
    style.setProperty("--row", hex(mix(panel, text, 0.07)));
    style.setProperty("--accent", hex(accent));
    style.setProperty("--on-accent", hex(readable(accent)));
    style.setProperty("--text", hex(text));
    style.setProperty("--dim", hex(mix(text, back, 0.42)));
    style.setProperty("--size", String(Math.min(options.menu_size.value, 1.3)));
    part("theme").textContent = options.custom_colours.on ? "Custom" : theme.name;
    document.body.classList.toggle("still", !options.animations.on);
    cancelAnimationFrame(rainbow);
    if (options.rainbow.on) rainbow = requestAnimationFrame(applyLook);
}

function notify(title, message, about) {
    if (!pages.options.notifications.on) return;
    const toast = document.createElement("div");
    toast.className = "toast";
    const head = document.createElement("b");
    head.textContent = message ? `${title}: ${message}` : title;
    toast.append(head);
    if (about) {
        const more = document.createElement("span");
        more.textContent = about;
        toast.append(more);
    }
    const list = part("toasts");
    list.append(toast);
    while (list.children.length > 4) list.firstChild.remove();
    setTimeout(() => toast.remove(), pages.options.notification_time.value * 1000);
}

function showEnabled() {
    const names = pages.options.array_list.on ? pages.mods.filter((mod) => mod.on).map((mod) => pages.label(mod.name)) : [];
    part("enabled").replaceChildren(
        ...names.slice(0, 14).map((name) => {
            const item = document.createElement("li");
            item.textContent = name;
            return item;
        }),
    );
}

function changed() {
    if (!pages) return;
    applyLook();
    showEnabled();
    board?.render();
}

function turn() {
    root.style.setProperty("--turn", String(view.turn));
    root.style.setProperty("--tilt", String(view.tilt));
}

function watchDrag() {
    let from = null;
    let moved = false;
    scene.addEventListener("pointerdown", (event) => {
        from = { x: event.clientX, y: event.clientY, turn: view.turn, tilt: view.tilt };
        moved = false;
        sounds.wake();
    });
    window.addEventListener("pointermove", (event) => {
        if (!from) return;
        const x = event.clientX - from.x;
        const y = event.clientY - from.y;
        if (!moved && Math.hypot(x, y) < 6) return;
        moved = true;
        scene.classList.add("dragging");
        view.turn = from.turn + x * 0.35;
        view.tilt = Math.min(Math.max(from.tilt - y * 0.3, -70), 70);
        turn();
    });
    window.addEventListener("pointerup", () => {
        from = null;
        scene.classList.remove("dragging");
    });
    scene.addEventListener(
        "click",
        (event) => {
            if (!moved) return;
            event.stopPropagation();
            event.preventDefault();
            moved = false;
        },
        true,
    );
    part("reset").addEventListener("click", () => {
        view = { ...kStart };
        turn();
    });
}

async function start() {
    const response = await fetch(new URL("../data.json", import.meta.url));
    if (!response.ok) throw new Error("The menu data did not load");
    pages = new Pages(await response.json(), { notify, changed, switched: changed, speak: () => sounds.speak(pages.botName) });
    sounds = new Sounds(pages.options);
    applyLook();
    const wanted = pages.bySlug(location.hash.slice(1));
    board = new Board(rig, pages, {
        pressed: () => {
            sounds.wake();
            sounds.pressed();
        },
        moved: (category) => {
            const slug = pages.slug(category);
            if (slug && location.hash.slice(1) !== slug) history.replaceState(null, "", "#" + slug);
        },
        typing: (on) => document.body.classList.toggle("typing", on),
        leave: () => notify("Left the room", "", "In the game this disconnects you"),
    });
    if (wanted) board.open(wanted);
    showEnabled();
    watchDrag();
    window.addEventListener("keydown", (event) => {
        if (board.keyDown(event)) event.preventDefault();
    });
    part("before").addEventListener("click", () => pages.options.look.move(-1));
    part("after").addEventListener("click", () => pages.options.look.move(1));
    part("sound").addEventListener("click", (event) => {
        sounds.muted = !sounds.muted;
        event.currentTarget.textContent = sounds.muted ? "Sound off" : "Sound on";
        event.currentTarget.setAttribute("aria-pressed", String(!sounds.muted));
    });
}

start().catch((error) => {
    part("loading").textContent = "The menu could not load here. You can still download it from GitHub.";
    console.error(error);
});
