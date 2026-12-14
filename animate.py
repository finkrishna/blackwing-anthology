#!/usr/bin/env python3
import argparse
import base64
import httpx
import os
import subprocess
import sys
from pathlib import Path
from typing import Optional
from dotenv import load_dotenv
from google import genai

load_dotenv()


def pick_video_model(client: genai.Client, override: Optional[str]) -> str:
    if override:
        return override
    for m in client.models.list():
        name = getattr(m, "name", "") or ""
        short = name.replace("models/", "")
        if short == "gemini-omni-1.2-flash":
            return short
    raise RuntimeError(
        "gemini-omni-1.2-flash is not listed for this API key. "
        "Gemini Developer API video generation uses this model through "
        "the Interactions API. Check the project's API model access and billing tier."
    )


def make_ping_pong_loop(raw_mp4: Path, final_mp4: Path) -> None:
    cmd = [
        "ffmpeg",
        "-y",
        "-i",
        str(raw_mp4),
        "-filter_complex",
        "[0:v]reverse[r];[0:v][r]concat=n=2:v=1[out]",
        "-map",
        "[out]",
        "-c:v",
        "libx264",
        "-pix_fmt",
        "yuv420p",
        str(final_mp4),
    ]
    subprocess.run(cmd, check=True)


def animate_episode(api_key: str, model: str, ep_dir: Path, force: bool = False) -> bool:
    still_path = ep_dir / "still-master.png"
    motion_path = ep_dir / "motion.txt"
    raw_mp4 = ep_dir / "raw.mp4"
    final_mp4 = ep_dir / "final.mp4"

    if not still_path.exists():
        print(f"[skip] {ep_dir.name}: missing still-master.png")
        return False
    if final_mp4.exists() and not force:
        print(f"[ok]   {ep_dir.name}: final.mp4 already exists (use --force to regenerate)")
        return False
    if not motion_path.exists():
        print(f"[skip] {ep_dir.name}: missing motion.txt")
        return False

    prompt = motion_path.read_text(encoding="utf-8").strip()
    print(f"[run]  {ep_dir.name}: animating with {model}...")

    request = {
        "model": model,
        "input": [
            {
                "type": "image",
                "data": base64.b64encode(still_path.read_bytes()).decode("ascii"),
                "mime_type": "image/png",
            },
            {"type": "text", "text": prompt},
        ],
        "response_format": {
            "type": "video",
            "duration": "6s",
            "resolution": "720p",
            "aspect_ratio": "9:16",
        },
    }
    response = httpx.post(
        "https://generativelanguage.googleapis.com/v1beta/interactions",
        headers={"x-goog-api-key": api_key},
        json=request,
        timeout=600.0,
    )
    if response.is_error:
        raise RuntimeError(
            f"{ep_dir.name}: video generation API returned "
            f"HTTP {response.status_code}: {response.text}"
        )
    result = response.json()
    video_data = next(
        (
            item.get("data")
            for step in result.get("steps", [])
            if step.get("type") == "model_output"
            for item in step.get("content", [])
            if item.get("type") == "video" and item.get("data")
        ),
        None,
    )
    if not video_data:
        raise RuntimeError(f"{ep_dir.name}: response did not contain inline video data")
    raw_mp4.write_bytes(base64.b64decode(video_data))
    print(f"[loop] {ep_dir.name}: building seamless ping-pong loop -> final.mp4")
    make_ping_pong_loop(raw_mp4, final_mp4)
    print(f"[done] {ep_dir.name}: {final_mp4}")
    return True


def main() -> None:
    parser = argparse.ArgumentParser(description="Animate Blackwing Anthology stills.")
    parser.add_argument("--episode", help="Specific episode folder name (default: all ep* folders)")
    parser.add_argument("--force", action="store_true", help="Re-render even if final.mp4 exists")
    args = parser.parse_args()

    api_key = os.getenv("GEMINI_API_KEY")
    if not api_key:
        sys.exit("Error: GEMINI_API_KEY not set. Copy .env.example to .env and add your key.")

    root = Path(__file__).parent
    if args.episode:
        targets = [root / args.episode]
    else:
        targets = sorted(p for p in root.iterdir() if p.is_dir() and p.name.startswith("ep")
                         and not (p / "astra.mp4").exists())

    if not args.force and all((p / "final.mp4").exists() for p in targets):
        print("All Omni episodes are rendered.")
        return
    client = genai.Client(api_key=api_key)
    model = pick_video_model(client, os.getenv("VIDEO_MODEL"))
    print(f"[info] Using video model: {model}")
    for ep in targets:
        animate_episode(api_key, model, ep, force=args.force)


if __name__ == "__main__":
    main()
