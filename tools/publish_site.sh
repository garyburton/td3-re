#!/bin/sh
# Assemble the GitHub Pages site into build/site and force-push it to the gh-pages branch.
# Usage: tools/publish_site.sh
set -eu
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
REPO="garyburton/td3-re"
REMOTE="https://github.com/$REPO.git"
OUT="$ROOT/build/site"

rm -rf "$OUT"
mkdir -p "$OUT/emu" "$OUT/notes"
cp "$ROOT/site/index.html" "$OUT/index.html"
cp "$ROOT/site/notes/index.html" "$OUT/notes/index.html"
TD3BASE="$(cd "$ROOT/../td3-base" && pwd)"
cp "$TD3BASE/web/ui/index.html" "$OUT/emu/index.html"
SHA="$(git -C "$ROOT" rev-parse --short HEAD 2>/dev/null || echo dev)"
python3 - "$OUT/emu/index.html" "$SHA" <<'PY'
import sys
p, v = sys.argv[1], sys.argv[2]
s = open(p).read()
for f in ("panel.css", "handlers.js", "panel.js"):
    s = s.replace(f'"{f}"', f'"{f}?v={v}"')
open(p, "w").write(s)
PY
cp "$TD3BASE/web/ui/panel.css" "$TD3BASE/web/ui/panel.js" "$TD3BASE/web/ui/handlers.js" "$OUT/emu/"
python3 - "$OUT/emu/handlers.js" <<'PY'
import sys
p=sys.argv[1]; s=open(p).read()
s=s.replace('const useStock = qs.has("stock") || (window.TD3_DEFAULT_STOCK && !qs.has("base"));', 'const useStock = true; // stock-only site: no engine switching')
open(p,'w').write(s)
PY
cp -R "$TD3BASE/web/ui/fonts" "$OUT/emu/fonts"
cp "$ROOT/web/td3emu.js" "$ROOT/web/snapshot.json" "$ROOT/web/stock.bin" "$ROOT/web/unicorn_arm.js" "$OUT/emu/"
mkdir -p "$OUT/emu/audio"
cp "$TD3BASE/web/audio/td3-voice.js" "$TD3BASE/web/audio/td3-audio-worklet.js" "$TD3BASE/web/audio/td3-audio-engine.js" "$OUT/emu/audio/"
touch "$OUT/.nojekyll"

SHA="$(git -C "$ROOT" rev-parse --short HEAD 2>/dev/null || echo dev)"
cd "$OUT"
git init -q -b gh-pages
git config user.name "Gary Burton"
git config user.email "garyburton@protonmail.com"
git add -A
git commit -q -m "Publish site from main@$SHA"
git push -q -f "$REMOTE" gh-pages
rm -rf "$OUT/.git"
echo "pushed gh-pages ($SHA) to $REPO"
