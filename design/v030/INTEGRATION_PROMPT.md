# Prompt – integrate the Doorn GUI assets (copy/paste)

**Role:** you are integrating a finished GUI skin into the Doorn pedal plugin of this repository. Read `README.md` and `manifest.json` first; `preview.html` shows the expected behaviour.

**Rules**
1. Canvas 1235x1800 px. Draw `Doorn_Background.png` first, then the layers in the order of `README.md`. All positions/sizes/pivots are in `manifest.json`; draw at integer positions, no resampling (if the UI is scaled, scale everything by the same factor).
2. Knobs (gain, level, treble, mids, bass): fixed centre -> rotating layer (rotate about its exact centre, (w/2,h/2) in pixel-edge coordinates) -> static reflet on top. Angle = -135 deg + 270 deg x value (clockwise positive).
3. Boost knob: same three layers; the rotating layer is OPAQUE (baked) - never apply extra opacity to it. Boost ON (left footswitch) -> `*_on_*` sprites + `boost_glow_on.png` behind the knob; OFF -> `*_off_*` sprites, no glow.
4. Bypass LED (bottom): `led_off` / `led_on` swapped by the bypass footswitch (right).
5. Switches: three sprites per switch (up/mid/down) matching the parameter value; draw only the current one.
6. Footswitches are part of the background (hit zones in the manifest). The preset screen is the frame in the background; draw the preset name on top at runtime.
7. Keep the existing parameter IDs and attachments; only visuals/behaviour change. Do not modify DSP code.

**Checklist**
- [ ] Layer order and positions match `Doorn_Reference_Full_v029.png` at rest.
- [ ] Crowns turn without wobble (pivot = exact sprite centre) and never turn white.
- [ ] Boost light and bottom LED follow their footswitches; halos disappear when OFF.
- [ ] Switch positions and labels match the manifest.
