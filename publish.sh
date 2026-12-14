#!/usr/bin/env bash
set -euo pipefail

REPO="${GITHUB_REPO:-finkrishna/blackwing-anthology}"

if [ ! -d ".git" ]; then
  git init -b main
  git lfs install
  git add .gitattributes
  git commit -m "chore: configure git lfs for anthology media"
fi

if [ ! -d ".venv" ]; then
  python3 -m venv .venv
fi
source .venv/bin/activate
pip install -q -r requirements.txt

python animate.py

if command -v gh >/dev/null 2>&1; then
  if ! git remote get-url origin >/dev/null 2>&1; then
    gh repo view "$REPO" >/dev/null 2>&1 || gh repo create "$REPO" --public --source=. --remote=origin
    git remote get-url origin >/dev/null 2>&1 || git remote add origin "https://github.com/${REPO}.git"
  fi
fi

git add .
if ! git diff --cached --quiet; then
  git commit -m "feat(anthology): update stills and rendered animations"
  git push -u origin main
else
  echo "Nothing new to commit."
fi
