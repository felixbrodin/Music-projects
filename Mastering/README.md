# Mastering: copying the Swamp Metal 2 mix settings (Cubase Artist 12)

Status as of 2026-12-30. Nothing has been verified as applied yet.

## Ongoing project (updated 2026-12-31)

The owner is finishing this by hand in Cubase. Drums and bass still need to be completed on the other songs.

Next steps:

- [ ] Save FX chain presets and EQ presets from Swamp Metal 2 for the drum and bass channels.
- [ ] Load them in `Sabbra Cadabra SM2.cpr` and save.
- [ ] Load them in `Mike Oldfield SM2.cpr` and save.
- [ ] Set up separate EZdrummer 3 instances for kick and snare (presets do not carry these).
- [ ] Check EZdrummer outputs, sends and master (Stereo Out) by hand.

Do not use Track Presets, since they can change volume and panning.

## Goal

Give these project copies the same default mix settings as `Swamp Metal 2.cpr` on drums, guitars, bass, vocals and master:

| Copy | Made from |
|---|---|
| `Sabbra Cadabra SM2.cpr` | `sabbra cadabra 23cpr.cpr` |
| `Mike Oldfield SM2.cpr` | `mike oldfield.cpr` |
| `Rites of the deep SM2.cpr` | `Swamp Metal 2.cpr` (plain copy of the template) |

All files are in `~/Documents`. The three copies exist. The originals are untouched.

## Rules

- Copy track insert plugins and presets, track EQ, master inserts and master EQ.
- Never touch volume faders or panning.
- Match tracks by role (for example rhythm guitar L and R). If there is no match, leave the track alone.
- Separate EZdrummer kick and snare as in Swamp Metal 2, if possible.
- Get approval for each config before applying it. The bass config is approved.
- Do not edit `.cpr` files directly. Make all changes in Cubase.

## Swamp Metal 2 settings read so far

| Track | Settings |
|---|---|
| 4 Bass Guitar (output "3 Targets") | Inserts: Parallax, DaTube (bypassed), SGA1566, StudioEQ. EQ band 2: -7.5 dB, 369.4 Hz, Q 0.5. Band 3: -2.6 dB, 3344 Hz, Q 0.5. Bands 1 and 4 off. Sends FX1-RoomWorks and FX2-StereoDelay at -oo. |
| 5/6 Guitar Left/Right (output "3 Targets") | No inserts, flat EQ. The sound is probably shaped on the target channels (not checked). |
| 7 effects, 8 vocals, 9 synths, 10 orchestra | No inserts, flat EQ, output Stereo Out. |
| 11 Clean Guitar Right (output "3 Targets") | No inserts, flat EQ. |
| Kick (output Stereo Out) | Insert StudioEQ (low cut, small boost near 100 Hz, small dip near 1 kHz). Channel EQ flat. |

EZdrummer 3 is in VSTi rack slot 1, with a separate "kick" instance in slot 9.

Still to read: snare, EZdrummer outputs, guitar target channels, master (Stereo Out), plugin parameters.

## Bass: manual steps

1. In Swamp Metal 2, on the bass track, save an FX chain preset and an EQ preset named `SM2 Bass` (diamond icons next to "Inserts" and "Equalizer").
2. In each copy, load both presets on the bass track.
3. Check that DaTube is bypassed.
4. Save with Cmd+S. Do not save changes to Swamp Metal 2.

## What did not work

- Full-screen control: clicks kept failing with "The pointer is not where Claude left it".
- Background control: reading channel settings worked, but the preset menus did not open, plugin editor windows did not show, and the mixer view sometimes stopped repainting.
- This Mac has no developer tools. Running `strings` opens an install prompt.
