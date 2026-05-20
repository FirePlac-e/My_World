# MY_WORLD_ &nbsp; `< THE WORLD IS MINE />`

> A terraformer program built in C with CSFML — display, sculpt, and edit a 3D world in real time.

---

## Overview

**MY_WORLD** is an interactive terrain editor inspired by [Tycoon Terrain for Unity3D](https://assetstore.unity.com/). The program renders a wireframed, tile-based map using a 3D projection and lets you sculpt the landscape at runtime — raising, lowering, and tilting tiles with an intuitive toolbar interface.

```
Binary:   my_world
Language: C / CSFML
Build:    Makefile (re, clean, fclean)
```

---

## Features

### ✅ Mandatory
- Window close via events
- Mouse click & keyboard input handling
- Frame-rate independent animations

### 🔷 Must-Have
- 3D projection display (isometric, parallel, or custom)
- Textured map and tiles
- Mouse-based tile selection
- At least **3 terrain effects** selectable from a toolbar:
  - Altitude modification (raise / lower)
  - Tile altitude reinitialization
  - Area-of-effect size control

### 🔶 Should-Have
- Window resolution between **800×600** and **1920×1080**
- Editable textboxes for map size selection
- Hover tooltips on toolbar elements
- Buttons with **3 visual states**: idle, hover, clicked
- Additional map layers (water, lava, etc.)
- Save/load maps in `.legend` file format
- Arrow key navigation across the map
- Zoom with keyboard or mouse scroll wheel

### 💡 Could-Have
- Runtime save/load via buttons and tools
- Custom filename input at runtime
- Camera rotation around any axis
- Animated layers
- Keyboard shortcuts for tool selection
- Sound effects on user actions
- Slope-dependent tile textures
- Placeable map elements (buildings, roads)
- Water / lava area painting

---

## Usage

```bash
./my_world
```

---

## Project Structure

```
my_world/
├── src/
├── include/
├── Makefile
└── README.md
```
---
**Made by**
- Harry Roquier
- Marine Plumecocq
