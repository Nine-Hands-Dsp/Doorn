# Doorn – VST GUI assets (v030)

Native resolution **1235 × 1800 px** (origin = top-left). `manifest.json` lists every sprite (position, size, pivot, state files).
`preview.html` is an interactive demo: open it from inside this folder (drag knobs, click switches, click the two footswitches).
`Doorn_Reference_Full_v029.png` is the target look with everything at rest (arrows up, left switch down, right switch mid, LED off, boost off).

## Draw order
1. `Doorn_Background.png` – case, plate, labels, logos, jacks, preset-screen frame + its two arrows, the two footswitches, plus the **baked** cast shadows/occlusion of the knobs and LED and the frosted blur under the boost knob.
2. `sprites/boost_glow_on.png` – only when boost is ON (under the boost knob, never rotated).
3. Knob layers (see below).
4. Switch sprite (current position only – the cast shadow is included).
5. LED sprite.

## Standard knobs (gain, level, treble, mids, bass) – 201×201, knob diameter 190, pivot = sprite centre (100.5, 100.5)
| layer | file | behaviour |
|---|---|---|
| centre disc | `knob_center_fixed_190px.png` | fixed |
| crown + arrow | `knob_rotating_crown_and_arrow_190px.png` | **rotates** around the pivot |
| reflet | `knob_reflect_static_190px.png` | static, drawn on top (never rotated) |
(`knob_crown_only_190px.png` and `knob_arrow_only_190px.png` are provided separately if you prefer to rotate them independently.)
Rotation: value 0 → −135°, 0.5 → 0° (arrow up), 1 → +135° (clockwise positive). Full-resolution sources: `sources_800/` (canvas 800, pivot 400,400).

## Boost knob (frosted white glass) – 109×109, diameter 100, pivot = centre (54.5, 54.5), top-left (563, 210)
OFF: `boost_center_off_100px` (fixed) + `boost_rotating_baked_off_100px` (crown + white line, **rotates**, **opaque / baked**) + `boost_reflect_static_100px` (static, on top).
ON (boost footswitch): `boost_center_on_100px` + `boost_rotating_baked_on_100px` + same reflect + `boost_glow_on.png` (280×280, top-left (478, 125)) drawn behind.
Do not add opacity to the baked rotating layer: the translucent look is frozen into its pixels (what is seen through the crown turns with it – accepted). Translucent originals (for engines that keep partial alpha while rotating): `sprites/alt_translucent/`.

## Pivots
Rotate each rotating sprite about its exact centre: (w/2, h/2) in continuous pixel-edge coordinates (JUCE / Qt / Canvas), i.e. (100.5, 100.5) for the 201×201 knobs and (54.5, 54.5) for the 109×109 boost; use (w−1)/2 if your API addresses pixel centres. Every layer is centred on that point and drawn at the same integer top-left.

## Switches (both 3 positions)
`sprites/switch_<left|right>_<up|mid|down>.png` – same crop for the 3 states of a switch, drawn at the x/y in the manifest.
left: up = label "off", down = label "on". right: up = "sdt-2", mid = "laerm", down = "sdt-1".

## LEDs / footswitches / screen
* Bottom LED (618, 1325): `led_off.png` → `led_on.png` (vivid white diode, halo) when the **bypass footswitch** (right) engages the effect.
* Boost light: the **boost footswitch** (left) switches the boost knob and its glow to the ON layers.
* Footswitch hit zones: boost (355, 1565) r=120, bypass (880, 1565) r=120. Footswitches are static in the background (no pressed state).
* Preset screen: x=308.75, y=1170.5, 617.5×65, radius 32.5 (arrow centres (343, 1203) and (892, 1203)). Draw the preset name at runtime on top.

## JUCE sketch
```cpp
void drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h, float pos, float, float, juce::Slider&) override
{
    const float angle = juce::degreesToRadians (-135.0f + 270.0f * pos);
    g.drawImageAt (centre, x, y);
    g.drawImageTransformed (rotating, juce::AffineTransform::rotation (angle, rotating.getWidth() * 0.5f, rotating.getHeight() * 0.5f).translated ((float) x, (float) y));
    g.drawImageAt (reflet, x, y);
}
```

## Changes in v030
* **Labels re-aligned** (background only): IN/OUT centred on their jacks; gain/boost/level on one baseline (the g of "gain" hangs below); treble/mids/bass at the same distance from their knobs as "level" (baseline-to-knob-bottom 49 px); every knob label centred on its knob axis; boost/bypass footswitch labels centred on their footswitches on the same baseline; off/sdt-2, eq/laerm and on/sdt-1 each on one line, centred on their switch axes; DOORN raised to the footswitch-centre height and centred. Sizes and rules of the labels are unchanged.
* All sprites are identical to v028 (glow −25 %, centred knobs, baked boost crown, aligned switch bases). Only `Doorn_Background.png` and the reference image changed.

## Changes in v028
* **Switches**: the round base of each 3-position switch is now locked at exactly the same position in the up/mid/down sprites (measured spread of the base centre between states: ≤ 0.4 px, it was about 3.5 px). Only the lever moves. The washer centre is now measured from each source image instead of being estimated from its bounding box.
* The Full reference image is regenerated (`Doorn_Reference_Full_v029.png`) because the left switch base moved by ~1.4 px with this fix. Everything else is identical to v027 (glow −25 %, centred knobs, baked boost crown).

## Changes in v027
* Glow of the two LED lights made 25 % smaller than in v024 (halo extent beyond the element x0.75: boost halo 38 px, bottom LED halo 24 px), **opacity unchanged**, same gaussian profile.
* Everything else identical to v024 (reference image still `Doorn_Reference_Full_v029.png`: off state is unchanged).

## Changes in v024
* Halo size of the two LED lights reduced by 20 % (boost halo and bottom LED halo: distance beyond the element x0.8), **opacity unchanged**.
* Everything else identical to v023 (the reference image is still `Doorn_Reference_Full_v029.png`: off state is unchanged).

## Changes in v023
* New case mockup (v005, larger corner radii) and the V1 artwork.
* Rotation axes fixed for all knobs: 1 px transparent margin on top/left (pixels untouched). Measured orbit of the crown centre while rotating: ≈ 0.005 px (was 0.7 px).
* Boost crown re-baked on the new background; boost centre (617.5, 264.5).
* Glow of the two LEDs (boost halo and bottom LED halo) reduced by 50 %.

Made without access to the Doorn repository – adapt file names / positions to your engine as needed.
