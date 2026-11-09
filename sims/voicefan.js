// voicefan.ino: "on", "off", or "on for 30 minutes".
import { clamp } from '../kit.js';
import { fanPicture } from './gpufan.js';
const MAX_TIMER_MIN = 720;

/** Returns [state, minutes]. state is null when neither "on" nor "off" was said. */
export function parsePhrase(text) {
  let on = null, minutes = 0;
  for (const word of text.toLowerCase().split(/[ *#]+/).filter(Boolean)) {
    if (word === 'on') on = true;
    else if (word === 'off') on = false;
    else if (/^\d/.test(word)) minutes = parseInt(word, 10);
  }
  return [on, clamp(minutes, 0, MAX_TIMER_MIN)];
}

export default {
  speed: 60,
  note: 'Time runs 60 times faster here, so 30 minutes take 30 seconds.',
  controls: [{ type: 'text', id: 'say', label: 'Say something', value: 'on for 30 minutes', button: 'Send', examples: ['fan on', 'on for 30 minutes', 'turn it off', 'hello'] }],
  create: () => ({ on: false, endsAt: null, turn: 0, log: [], now: 0 }),
  step(s, c, dt, now) {
    s.now = now;
    if (s.on) s.turn = (s.turn + dt / 60 * 1.6) % 1;
    if (s.endsAt !== null && now >= s.endsAt) setFan(s, false, 0);
  },
  act: {
    say(s, c, text) {
      if (!text.trim()) return;
      s.log.push(`> ${text.trim()}`);
      const [on, minutes] = parsePhrase(text);
      if (on === null) s.log.push('Say on, off, or on for 30 minutes');
      else setFan(s, on, minutes);
    },
  },
  outputs: (s) => [['Fan relay', s.on], ['Timer', s.endsAt === null ? 'none' : `${Math.ceil((s.endsAt - s.now) / 60000)} min left`]],
  mount(stage, { serial, el }, s) {
    const fan = fanPicture(el);
    stage.append(fan);
    const print = serial(stage, { title: 'Bluetooth, as your phone shows it' });
    return () => {
      fan.firstChild.style.rotate = `${s.turn}turn`;
      fan.setAttribute('aria-label', s.on ? 'The fan is running' : 'The fan is off');
      while (s.log.length) print(s.log.shift());
    };
  },
};

function setFan(s, on, minutes) {
  s.on = on;
  s.endsAt = on && minutes ? s.now + minutes * 60000 : null;
  s.log.push(on && minutes ? `Fan on for ${minutes} minutes` : on ? 'Fan on' : 'Fan off');
}
