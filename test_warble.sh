#!/usr/bin/env bash
set -euo pipefail
machine="$(cd "$(dirname "$0")" && pwd)"
sdk="$(cd "${1:-.}" && pwd)"
if [[ ! -f "$sdk/sdk.py" ]]; then
    echo "Supply the path to your open-xy SDK checkout." >&2
    exit 1
fi
cd "$sdk"
if [[ -x .venv/bin/python ]]; then py=.venv/bin/python; else py=python3; fi
"$py" sdk.py test --machine "$machine"
