# Blackwing Anthology (`@finkrishna`)

Surreal vertical (`9:16`) cinemagraph & animation anthology loosely inspired by *Dirk Gently's Holistic Detective Agency* and *Project Blackwing*.

## What Is Included
- **All 3 full-resolution (`1530×2720`) master stills** (`still-master.png`) for Episodes 01–03.
- **Locked motion cues** (`motion.txt`) and master prompts (`prompt.md`) per episode.
- **`animate.py`**: Uses `gemini-omni-1.2-flash` through the Gemini Interactions API to animate each `still-master.png`, then builds a seamless ping-pong loop (`final.mp4`) via `ffmpeg`. Video generation may require a paid Gemini API billing tier.
- **`publish.sh`**: Initializes Git LFS, renders any missing `final.mp4` clips, creates `finkrishna/blackwing-anthology` via `gh` if needed, and pushes to GitHub.

## Episodes

| # | Slug | Title | Bundled Assets |
|---|---|---|---|
| 01 | `ep01-dreamers-basement` | The Dreamer's Basement (Project Moloch / Wendimoor) | `still-master.png`, `motion.txt`, `prompt.md` |
| 02 | `ep02-blackwing-shelf` | The Blackwing Containment Shelf | `still-master.png`, `motion.txt`, `prompt.md` |
| 03 | `ep03-portal-collision` | The Portal Collision (Rowdy 3 / Dirk / Bart) | `still-master.png`, `motion.txt`, `prompt.md` |

## One-Command Run

```bash
cp .env.example .env   # add GEMINI_API_KEY
./publish.sh
```
