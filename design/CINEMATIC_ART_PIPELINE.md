# ECLIPSE — Cinematic 2D / 2.5D Art Pipeline

## 1. Production philosophy

Build a small number of highly art-directed assets and make them perform well. Do not attempt feature-film frame counts for every action. Use a hybrid animation system: hand-drawn key poses and effects for expressive moments, skeletal/mesh deformation for repeatable motion, and layered parallax for environmental depth.

The result should feel authored and cinematic while remaining feasible for a small, cloud-built mobile game.

## 2. Asset families

### Character package
Each character receives:
- Front, side and 3/4 design views.
- Proportion and silhouette sheet.
- Expression sheet (neutral, focus, pain, surprise, exertion).
- Palette and material callouts.
- Animation state list.
- Hitbox/hurtbox guide.
- Exported sprite/texture set and source file.

First playable character animation states:
- Idle (breathing, eye/head micro-motion).
- Walk/run.
- Start/stop transitions.
- Jump rise, apex and fall.
- Landing and recovery.
- Dash.
- Light attack, heavy attack.
- Hit reaction, knockdown and recovery.
- Layer-shift start, loop and exit.
- Interaction and short cinematic pose.

### Environment package
Build each location from independently art-directed planes:
1. Foreground framing elements.
2. Gameplay plane and collision geometry.
3. Near-midground structures.
4. Far-midground silhouettes.
5. Distant skyline/mountains.
6. Sky, clouds and atmospheric gradients.
7. Ambient particles and animated details.

Keep collision geometry separate from painted backgrounds. Do not make the painted image responsible for gameplay collision.

### Effects package
Create reusable effects with a defined scale and timing:
- Dust kick-up and foot contact.
- Wind ribbons and cloth accents.
- Slash/impact shapes.
- Layer-shift edge fracture.
- Echo silhouettes.
- Light shafts and localized glow.
- Environmental debris.
- Boss telegraphs.

Each effect must have a short timing sheet, anchor point, blend mode, screen-space/world-space declaration and performance budget.

## 3. Animation strategy

Use three tiers:

**Tier A — Hero animation:** Hand-drawn frame sequences for attacks, reactions, signature moves and important story acting. Use intentional holds and strong key poses. Animate at a controlled cadence (e.g. 12–24 unique drawings per second depending on action); do not assume every scene needs 24 fps full animation.

**Tier B — Reusable character motion:** Godot AnimationPlayer / AnimationTree and 2D skeletal or mesh deformation for idle, locomotion transitions, breathing, cloth accents and repeatable loops. Avoid rubbery deformation that damages anatomy or line quality.

**Tier C — Cinematic environment motion:** Parallax, shader-driven drift, animated masks, particles, light sweeps, subtle camera movement and a few hand-animated focal elements.

Use animation events for footfalls, attack windows, hitbox activation, sound, particles and camera cues. Gameplay timing must be deterministic and independent of cosmetic frame rate.

## 4. Camera and depth language

- Keep gameplay in a stable 2D plane for collision and combat readability.
- Use Parallax2D / layered Node2D groups for depth.
- Use camera easing, look-ahead, bounded shake and authored framing.
- Use camera zoom only for intentional reveals or impact accents.
- Keep touch controls and HUD in a separate CanvasLayer.
- Use foreground occluders sparingly; never obscure hazards or the player for long.
- Use selective 3D only when it clearly improves a shot. A 3D asset must match the painted art direction through lighting, palette, outline/edge treatment and compositing.

## 5. Rendering and shaders

Target Godot 4.5.1 with Compatibility renderer as the baseline for broad Android support. Prefer CanvasItem shaders and lightweight compositing:
- Palette/value grading.
- Soft gradients and localized glow.
- Distortion/noise for layer transitions.
- Masked light sweeps.
- Parallax fog.
- Selective outline or rim-light treatment.

Avoid full-screen multi-pass effects as the default. Provide quality tiers and disable expensive effects on low-end devices. Do not require HDR, compute shaders or Forward+ features for core gameplay.

## 6. Resolution and texture discipline

- Design a 16:9 landscape gameplay composition first; use responsive safe framing for different aspect ratios.
- Establish a consistent art canvas and scale policy before producing final art.
- Export textures at the smallest resolution that preserves line quality on target devices.
- Use lossless formats for line art/UI where necessary and compressed formats for large painted backgrounds.
- Atlas related small effects/UI assets where it improves draw-call and memory behavior.
- Avoid enormous single textures; split wide scenes into coherent chunks.
- Test memory and loading on the actual low-end Android target early.

## 7. Art review gates

Every asset passes:
1. **Silhouette gate:** readable at phone size and in grayscale.
2. **Value gate:** player, interactables and hazards separate from background.
3. **Motion gate:** animation timing and arcs feel intentional.
4. **Continuity gate:** proportions, costume, palette and lighting remain consistent across views.
5. **Compression gate:** exported texture retains acceptable linework.
6. **Performance gate:** import size, memory and frame cost are measured.
7. **Provenance gate:** source and usage rights are recorded.

## 8. Asset naming and folder structure

Use stable, machine-friendly names:
- `res://art/characters/player/`
- `res://art/environments/quiet_meridian/`
- `res://art/effects/layer_shift/`
- `res://art/ui/`
- `res://audio/music/`
- `res://audio/sfx/`
- `res://cinematics/`

Examples:
- `player_idle_01.png`
- `player_attack_light_impact.png`
- `quiet_meridian_far_sky.png`
- `layer_shift_edge_fracture.png`

Never overwrite a source asset without preserving its editable original and updating the asset register.

## 9. Audio as animation

Sound is part of the visual timing system:
- Distinct ambience beds per layer.
- Material-specific footfalls.
- Short transient cues for successful hits and layer shifts.
- Low-frequency restraint on mobile speakers.
- Music stems that can thin out during exploration and intensify during combat.
- All audio must be original or properly licensed.

## 10. First slice art budget

Do not produce a huge world before proving the pipeline. First slice should contain:
- One playable character with the complete core state set.
- One environment kit with 5–7 depth planes.
- One small enemy with 3–5 readable states.
- One mini-boss or one authored set-piece.
- One layer-shift effect package.
- One UI kit.
- One ambience loop and a compact SFX set.

The art director reviews a playable scene, not only isolated concept art. Final approval requires the art to work in motion on an Android device.
