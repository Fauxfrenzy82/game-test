# ECLIPSE — Game Bible (Working Title)

**Status:** Concept / pre-production  
**IP:** Original universe  
**Target:** Android first, offline-capable web PWA second  
**Engine:** Godot 4.5.1  
**Visual form:** Experimental cinematic 2D / 2.5D  
**Design rule:** The game must feel animated, not assembled.

## High concept

ECLIPSE is a cinematic action-adventure set in a world where reality exists in overlapping layers. Rare people called **Listeners** can perceive the seams between those layers. The protagonist discovers that the world is not breaking randomly: something is deliberately editing its physical laws.

The player explores a connected world, learns to read environmental distortions, fights entities that slip between layers, and gradually gains the ability to alter space, momentum, light and memory.

This is an original setting. It may share broad production influences with high-end anime, but it must not reproduce another series' characters, designs, story, terminology, shots, logos or music.

## Player fantasy

- Feel small inside enormous, authored environments.
- Read the world visually before the game explains it.
- Move with weight, acceleration and intention.
- Experience combat as choreography, not button-mashing.
- Use reality-layer abilities to solve traversal and combat problems.
- Discover story through composition, environmental changes and character performance.

## Genre and camera

A side-on 2.5D action-adventure with multi-plane traversal. Gameplay is primarily on a readable 2D movement plane. Depth lanes, parallax and selective camera movement create the illusion of a larger 3D world. The camera can shift into authored cinematic compositions for story beats, boss reveals and major abilities.

## Core loop

1. Enter a hand-authored region.
2. Observe environmental clues and layer disturbances.
3. Traverse, investigate and solve a spatial interaction.
4. Encounter an enemy or environmental threat.
5. Learn its rhythm, use movement and layer abilities, then counter.
6. Gain a fragment, ability insight or world-state change.
7. Return to a hub or open a new route.

## Signature mechanic: Layer Shift

The player can briefly shift perception or physical alignment between two overlapping versions of a location.

- **Still layer:** stable geometry, readable paths, quieter ambience.
- **Echo layer:** altered platforms, hidden traces, hostile entities and distorted sound.
- Shifts should be readable through silhouette, palette, edge treatment, particles and audio—not only colour.
- The first playable slice uses one simple, deterministic layer interaction. More layers are a later expansion.

## Movement and combat pillars

- Ground movement with acceleration, deceleration, coyote time and responsive jump buffering.
- Dash with a deliberate recovery window; no unlimited invulnerability.
- One light attack, one heavy/charged action and one layer ability in the first slice.
- Enemies telegraph attacks through pose, silhouette, timing and environmental cues.
- Hit-stop, camera impulse and impact effects are short and restrained; preserve player readability.
- Avoid a large combo system until the basic movement and hit feedback feel excellent.

## Narrative tone

Mysterious, intimate and emotionally grounded against immense, strange environments. Quiet character moments matter as much as spectacle. Dialogue is sparse; visual storytelling carries much of the atmosphere.

## First playable vertical slice

**Slice name:** The Quiet Meridian

A 5–8 minute self-contained opening:
- A short cinematic establishing shot.
- One playable character in a richly layered environment.
- A safe traversal section.
- One layer-shift puzzle.
- One basic enemy encounter.
- One mini-boss or environmental set-piece.
- A short narrative reveal and a save point.

The slice is not a promise of full-game scope. It is the quality gate for art direction, controls, performance and export reliability.

## Visual identity rules

1. No pixel art.
2. No generic stock sprite packs as final art.
3. No flat-colour placeholder geometry in a presentation build.
4. Characters use designed silhouettes, expressive faces and controlled shape language.
5. Environments are painted as coherent compositions with foreground, gameplay plane, midground and distant atmosphere.
6. Colour is not the only carrier of gameplay information; use shape, motion, value and sound too.
7. Effects must reinforce scale and impact without hiding the player or hazards.
8. Camera choreography is authored and gameplay-safe. Never take control away during a critical input without clear framing and timing.

## Art direction vocabulary

- Painterly environmental depth.
- Graphic, deliberate character silhouettes.
- Fine linework reserved for focal details.
- Atmospheric perspective and volumetric-looking 2D layers.
- Selective hand-drawn effects for impact frames.
- Controlled chromatic aberration, distortion and bloom only as accents.
- Strong value hierarchy: player and threats remain readable on small Android screens.

## Originality and asset provenance

Every production asset must be original, properly licensed, or explicitly approved for use. Keep a simple asset register with source, author/tool, license, generation/edit notes and intended use. Do not use copyrighted anime frames, extracted character art, logos, soundtrack recordings or traced designs.

## Success criteria for the first slice

- A player can understand where they can move and what is dangerous without a tutorial wall.
- Character movement feels responsive on a touchscreen.
- The layer-shift mechanic is understandable within one encounter.
- Every major scene has a clear focal point.
- The game sustains stable frame pacing on a low-end Android target.
- The same slice runs offline after the PWA has been installed and its first online load has completed.
- APK and PWA builds come from the same Godot project and commit.
