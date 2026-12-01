# Risco

<p align="center"><img src="resources/RiscoPixelLogo.svg" width="212" alt="Risco"></p>

Risco is a musical instrument for composing with text, drawings, formulas and
generative forms. It combines a live Bytebeat and Floatbeat player, an editable
arrangement, five independent stems for melody, harmony, bass, rhythm and
texture, historical AY/YM synthesis, effects,
project recovery and WAV export. Generated tracks can be reviewed before they
are saved. Album projects and WAV renders use resumable checkpoints.

## Seed-led variation

Each application launch starts with a fresh 64-bit seed. It generates the
opening formula and chooses a bounded starting set for tonic, scale, bit depth,
tempo, meter, waveform shaping and the basic timbre. These values stay visible
and editable; opening the app does not start playback. The same seed and its
derived choices are reproducible for that session.

Every full-track proposal starts with a fresh seed, including when text or
drawing supplies the motif. The inscription fingerprint remains a separate,
stable source for that motif, so a new seed can make a different arrangement
without losing the material's identity. Form, surprise, duration, pulse,
palette and arrangement also receive seed-derived defaults, which can all be
changed manually before generating.

Each album plan starts with a fresh root seed and seed-derived defaults for
track count, center tempo, tempo contour, musical profile and arrangement.
Text/drawing fingerprints remain attached as source material. The reviewed
plan records its seed and chosen parameters in the manifest, so generating the
same plan again remains deterministic; editing the seed or parameters makes a
new plan.

Generator V3 broadens that seed-led grammar for new full tracks and albums.
It varies meter (including 6/8), a 27-scale palette and tonic, bit depth,
timbre, waveform shaping and drive, while developing phrases, contours,
rhythmic patterns, section lengths, channel entrances and dynamics from the
track seed. Album tracks derive their own musical choices from independent
seeds, so a shared album profile does not force a repeating sequence of the
same few arrangements. The reviews show the selected musical color before
files are created. The seed and versioned recipe preserve reproducibility;
users can still edit the available composition parameters before generation.
Generator V4 additionally guarantees that a text or drawing motif's chosen
return voice is present in the return section, while V3 recipes keep their
previous arrangement masks for exact regeneration.
Generator V5 gives each track a home scale: lower surprise keeps it stable,
and higher surprise can move through related scales in development and the
break before returning home. This keeps seed variation connected to the track's
tonal center.
Generator V6 adds the historical AY-3-8910 and YM2149 synthesis models to
the automatic timbre palette alongside the Risco, Trio chip and AY study
sounds. The review names the selected engine before saving.
Album generator V7 adds a shared tonal arc: the album seed chooses its home
tonic and scale family, the opening and closing tracks use that home scale, and
middle tracks explore related scales with common notes. Each track still gets
its own rhythm, arrangement, timbre and seed-led development.
Full-track generator V8 introduced seed-derived tempos for the five parts.
V9 chooses among six stronger contours—arch, valley, accelerando, ritardando,
elastic and cross-current—with the surprise level shaping their range and
seeded deviations adding local movement. **Edit parts** can keep the generated
choice with BPM `0` or pin a part to a chosen BPM. The main BPM control shifts
the contour together while preserving relative choices. Playback, playhead,
preview and WAV rendering use the same beat-positioned tempo map. V8 recipes
retain their earlier contour exactly; projects without a map keep constant
BPM. `.risco` V79 stores the tempo map; V1–V78 projects remain readable.
Full-track event cells have a dedicated persisted kind in `.risco` V78,
separating generated track events from ordinary formula-event cells. Projects
V1–V77 remain readable and their cell kinds are inferred from their saved
payloads.
Full-track generator V10 expands the linked composition grammar: eight
rhythmic profiles with additional syncopated events, more melodic contour
choices, related-scale excursions at medium/high surprise, five texture
behaviors, more channel combinations, seed-distributed delay/reverb/grain, and
within-part dynamic arcs. A full-track proposal folds the current audio output,
formula/audio settings, cell bank, local and loaded formula catalogs, and
reindexed project library into its effective seed. It can also take up to two
motifs from that repertoire, recombine them across sections, transform their
returns, and preserve source credits. A bounded comparison favors proposals
whose opening motif differs from material already in the bank. The effective
seed, material and provenance are saved; V1–V9 track recipes retain their
previous behavior.

Open **Tasks** to follow generation while you play. When a track is ready,
**Play** starts playback and **Review** opens the proposal for editing or saving.
For an album, **Play track** lets you choose a generated project before
exporting WAVs. Completed WAV exports can be opened from the same panel.
Single-track WAV, stem and stem-batch exports also appear there with progress
and a cancel action, and can run alongside track or album generation.
When the arrangement is stopped, **Esc** closes the panel and returns focus
to **Tasks**. Press **Enter** to reopen it. The timbre selector displays
the AY-3-8910 or YM2149 model name on its own when space is limited.

## Generative albums

The full track and album dialogs offer **By parts** and **Continuous** arrangements.
By parts alternates groups of channels through an opening, development, break,
return and ending. The full track review lists each part's bars and channels.
**Edit parts** changes channels, length, repetition, dynamics and section BPM,
including **Arch**, which rises to the center and falls away. BPM `0` keeps
the seed-derived tempo; a value from 40 to 240 pins that part. Saved arrangements can
reopen this editor through the menu **Salvar → Reeditar partes da faixa salva**
when the project still matches its recorded recipe. The text source can prompt a pause
before the return and the drawing can shape the development's dynamics. A
motif from the source starts in one channel and returns in another. Use **New
seed** and **Swap A/B** in the review to compare two proposals with the same
motif. When saving with a comparison available, **Save A/B** stores both
proposals as named versions in the same `.risco` project. Reopen the project
and use its version tree to switch between A and B. In generation V2, medium
surprise mirrors the motif's intervals on its return; high surprise also
reverses the attack order. The opening remains the original motif. The
**Retorno do motivo** choice defaults to Automatic, or can
be set manually to Literal, Mirror, or Mirror + retrograde independently of
surprise. Generator V3 applies the expanded seed-led grammar to new tracks;
V4 guarantees the motif's return voice; V5 adds a seed-led harmonic arc; V6
also chooses from the historical AY/YM engines. Album generator V7 adds a
tonal arc across tracks. Older V1–V6 recipes retain their original behavior.

The album planner creates up to 12 independent `.risco` projects from a
numeric root seed, the current text or the current drawing. A text or drawing
supplies a stable source fingerprint and a short motif that moves between melody,
bass and texture across the album. Set an album-wide musical profile, then optionally override it
per track with a comma-separated sequence starting at track 1: `O` for
Original, `R` for Related, `C` for Contrasting, and `-` to use the album-wide
profile for that track. For example, `C,R,-,O` overrides the first four
tracks; later tracks use the album-wide profile. The plan review lists each
track's effective profile, form, BPM and duration. V3+ also lists each track's
tonic, scale, meter, bit depth, timbre, shape and drive. For non-original
profiles, it lists the generated pulse, palette and surprise level before files
are created. Generator V9 also previews the derived BPM contour for each part
when a track uses the **By parts** arrangement.

The `album.risco-manifest` records the plan and project/render checkpoints.
Manifest V13 records V9 section-tempo contours and the album-wide tonal arc;
V12 records V8, V11 records V7, V10 records V6, V9 records V5, V8 records V4
and V7 records V3. Manifests V6 and earlier retain their previous behavior.
V7–V13 work with
numeric, text and drawing seeds. Manifest V6 marks earlier text- and
drawing-based albums whose returns develop by surprise level; V5 preserves the
earlier literal motif return. Numeric albums made by earlier versions use V1
to V4.
Choose **Resume
projects** in the Album menu and open the album folder to continue generation
from its manifest. WAV rendering can be resumed from the same folder.

Risco is written in C++17 with JUCE 9.0.3. Its own code is licensed under
AGPL-3.0-or-later. The audited Ayumi core remains under its MIT license in
`third_party/ayumi`. See [credits and licenses](CREDITOS_E_LICENCAS.md).

## Playing with Maestruc

Open Maestruc first and launch **Risco** from its instrument list. The session
can open a `.risco` project, set the decimal seed for the next formula
generation, play or stop the arrangement, change BPM and adjust the MASTER
and five stem faders. The sound bridge carries Risco's stereo mix. Mute
and solo apply to the individual stems.
Maestruc recordings keep the original take and produce a separate streaming
master with its usual loudness, true peak and dynamics limits.

The equivalent launch arguments are `--maestruc`, `--seed N` and
`--abrir /absolute/path/song.risco`. The control channel and sound bridge
are enabled by `--maestruc`. This requires a build that includes the link.

## Build

Install CMake 3.22 or newer, a C++17 compiler, Ninja or Make, ALSA, X11,
FreeType, fontconfig and OpenGL development packages. Obtain JUCE 9.0.3 from
the official JUCE distribution and pass its source directory to CMake.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
  -DRISCO_JUCE_SOURCE_DIR=/path/to/JUCE-9.0.3
cmake --build build --parallel 1
ctest --test-dir build --output-on-failure
```

For the framework-independent core and offline renderer, set
`-DRISCO_BUILD_JUCE_APP=OFF`. On Linux, `./run` configures a local Release
build and launches the application. Its default build directory is
`/tmp/risco-juce-release-build`.

## Use and limits

Open Tutorial and Learn in the application for guided exercises. The sample
project is in `examples/primeira_musica.risco`. Imported formulas retain their
provenance and rights status. A formula library may contain third-party or
user-created work and is not included here.

Version 0.1.0 is available for Linux x86_64, Windows x86_64 and macOS arm64
on the [Risco website](https://lucioaraujo.github.io/risco/#versoes) and
[GitHub Releases](https://github.com/lucioaraujo/risco/releases/latest).
The full GitHub Actions matrix compiled all three targets and passed 12/12
automated tests per platform in run
[45734641224](https://github.com/lucioaraujo/risco/actions/runs/45734641224).
The Linux `.deb`, AppImage and user-local `.tar.gz` opened on Debian 12,
Ubuntu 24.04, Fedora and Arch in that run. Windows and macOS builds passed
CI but have not been manually opened on personal devices. The Windows and
macOS archives are portable ZIPs, not installers; macOS is Apple Silicon only,
unsigned and not notarized. Audio hardware and interface behavior still need
evaluation on personal computers; some advanced menus and messages remain in
Portuguese. The historical AY/YM engine documents its fidelity limits in
[the AY/YM research notes](PESQUISA_NUCLEO_AY_FIEL.md). Additional research
and design documents are included in this repository.

## Credits

Created by Lúcio de Araújo. Risco's original code is AGPL-3.0-or-later. Ayumi
is by Peter Sovietov and is MIT-licensed. Bundled DejaVu fonts retain their
upstream notices in `resources/fonts/`. See
[CREDITOS_E_LICENCAS.md](CREDITOS_E_LICENCAS.md) and
[third_party/ayumi/README-RISCO.md](third_party/ayumi/README-RISCO.md).
