const kOpen = [[520, 780], [660, 1320], [240, 900], [1568, 2349], [392, 784], [700, 1100], null];
const kPress = [1900, 520, 3200, 700, 988, 150, 1250, 1400, 0];

export class Sounds {
    constructor(options) {
        this.options = options;
        this.muted = false;
        this.context = null;
    }

    wake() {
        if (!this.context) this.context = new AudioContext();
        if (this.context.state !== "running") this.context.resume();
    }

    tone(pitch, start, seconds, level, slide = pitch) {
        if (this.muted || !this.context || this.context.state !== "running" || pitch <= 0) return;
        const volume = this.options.sound_volume.value * level;
        if (volume <= 0) return;
        const at = this.context.currentTime + start;
        const wave = this.context.createOscillator();
        const gain = this.context.createGain();
        wave.frequency.setValueAtTime(pitch, at);
        wave.frequency.exponentialRampToValueAtTime(slide, at + seconds);
        gain.gain.setValueAtTime(0, at);
        gain.gain.linearRampToValueAtTime(volume, at + 0.004);
        gain.gain.exponentialRampToValueAtTime(0.0001, at + seconds);
        wave.connect(gain).connect(this.context.destination);
        wave.start(at);
        wave.stop(at + seconds + 0.02);
    }

    opened() {
        const notes = kOpen[this.options.open_sound.value];
        if (!notes) return;
        this.tone(notes[0], 0, 0.1, 0.35);
        this.tone(notes[1], 0.08, 0.18, 0.35);
    }

    closed() {
        const notes = kOpen[this.options.open_sound.value];
        if (!notes) return;
        this.tone(notes[1], 0, 0.1, 0.35);
        this.tone(notes[0], 0.08, 0.16, 0.35);
    }

    pressed() {
        const pitch = kPress[this.options.touch_sound.value];
        this.tone(pitch, 0, 0.045, 0.3, pitch * 0.7);
    }

    speak(name) {
        if (this.muted || !window.speechSynthesis) return;
        window.speechSynthesis.cancel();
        window.speechSynthesis.speak(new SpeechSynthesisUtterance(`Hello, I am ${name}. Say ${name}, and then what you want.`));
    }
}
