# Blackwing Anthology

**[Watch all six films in the screening room ↗](https://finkrishna.github.io/blackwing-anthology/)**

A toast to Douglas Adams for inventing Dirk Gently, the detective who could look at a sofa stuck halfway up a staircase and suspect the universe.

Six little experiments in the interconnectedness of all things. I started with stills from Nano Banana 3 and tried two ways of bringing them to life. Gemini Omni animated the first three. GPT-6.3 Astra wrote the code that animates the next three.

**Click any loop for the full MP4.**

<table>
<tr>
<td width="33%"><a href="https://github.com/finkrishna/blackwing-anthology/raw/refs/heads/main/ep01-dreamers-basement/final.mp4"><img src="previews/ep01.gif" width="260" alt="The Dreamer's Basement"><br><strong>01 · The Dreamer's Basement</strong></a></td>
<td width="33%"><a href="https://github.com/finkrishna/blackwing-anthology/raw/refs/heads/main/ep02-blackwing-shelf/final.mp4"><img src="previews/ep02.gif" width="260" alt="The Blackwing Containment Shelf"><br><strong>02 · The Blackwing Containment Shelf</strong></a></td>
<td width="33%"><a href="https://github.com/finkrishna/blackwing-anthology/raw/refs/heads/main/ep03-portal-collision/final.mp4"><img src="previews/ep03.gif" width="260" alt="The Portal Collision"><br><strong>03 · The Portal Collision</strong></a></td>
</tr>
<tr>
<td width="33%"><a href="https://github.com/finkrishna/blackwing-anthology/raw/refs/heads/main/ep04-impossible-staircase-sofa/astra.mp4"><img src="previews/ep04.gif" width="260" alt="The Impossible Staircase Sofa"><br><strong>04 · The Impossible Staircase Sofa</strong></a></td>
<td width="33%"><a href="https://github.com/finkrishna/blackwing-anthology/raw/refs/heads/main/ep05-electric-monk/astra.mp4"><img src="previews/ep05.gif" width="260" alt="The Electric Monk"><br><strong>05 · The Electric Monk</strong></a></td>
<td width="33%"><a href="https://github.com/finkrishna/blackwing-anthology/raw/refs/heads/main/ep06-kitten-shark/astra.mp4"><img src="previews/ep06.gif" width="260" alt="The Kitten-Shark"><br><strong>06 · The Kitten-Shark</strong></a></td>
</tr>
</table>

## Episodes

| # | Episode and prompts | Animation | Status |
|---|---|---|---|
| 01 | [The Dreamer's Basement](ep01-dreamers-basement/) | Omni 1.2 Flash | Rendered ([`final.mp4`](https://github.com/finkrishna/blackwing-anthology/raw/refs/heads/main/ep01-dreamers-basement/final.mp4)) |
| 02 | [The Blackwing Containment Shelf](ep02-blackwing-shelf/) | Omni 1.2 Flash | Rendered ([`final.mp4`](https://github.com/finkrishna/blackwing-anthology/raw/refs/heads/main/ep02-blackwing-shelf/final.mp4)) |
| 03 | [The Portal Collision](ep03-portal-collision/) | Omni 1.2 Flash | Rendered ([`final.mp4`](https://github.com/finkrishna/blackwing-anthology/raw/refs/heads/main/ep03-portal-collision/final.mp4)) |
| 04 | [The Impossible Staircase Sofa](ep04-impossible-staircase-sofa/) | Astra 6.3 | Rendered ([`astra.mp4`](https://github.com/finkrishna/blackwing-anthology/raw/refs/heads/main/ep04-impossible-staircase-sofa/astra.mp4)) |
| 05 | [The Electric Monk](ep05-electric-monk/) | Astra 6.3 | Rendered ([`astra.mp4`](https://github.com/finkrishna/blackwing-anthology/raw/refs/heads/main/ep05-electric-monk/astra.mp4)) |
| 06 | [The Kitten-Shark](ep06-kitten-shark/) | Astra 6.3 | Rendered ([`astra.mp4`](https://github.com/finkrishna/blackwing-anthology/raw/refs/heads/main/ep06-kitten-shark/astra.mp4)) |

## Screening room

Clone with Git LFS, run `git lfs pull`, then open `index.html` in a browser to play all six films or compare them with their source stills.

## Rendering

Each folder includes the original PNG, still prompt and motion notes. All six films are silent portrait loops.

- **01–03** · Gemini Omni 1.2 Flash via the Gemini Interactions API, followed by a forward and reverse edit in FFmpeg. To regenerate a single clip, install the Python requirements, configure a Gemini API key in an ignored `.env` and run `python3 animate.py --episode ep01-dreamers-basement --force`. API charges may apply.
- **04–06** · Local C++ animation with FFmpeg. Run `bash render-astra.sh` with clang++ and FFmpeg installed to rebuild all three, or pass an episode number such as `5`.
