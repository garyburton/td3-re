// Dummy handlers. Replace these bodies to wire the panel to the emulator; panel.js only calls TD3Handlers.
// Button `key` numbers are the firmware key ids from the board model (emu/td3emu.mjs).
window.TD3Handlers = {
  onButtonDown(id, key) { console.log("button down", id, key); },
  onButtonUp(id, key)   { console.log("button up", id, key); },
  onKnob(id, value)     { console.log("knob", id, value.toFixed(3)); },    // 0..1
  onSelector(id, index, label) { console.log("selector", id, index, label); },
  onSwitch(id, index, label)   { console.log("switch", id, index, label); },
  onJack(id)            { console.log("jack", id); },
};
