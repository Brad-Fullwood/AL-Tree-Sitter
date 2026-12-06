#!/usr/bin/env bash
set -euo pipefail

script_dir=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
grammar_root=$(cd "$script_dir/.." && pwd)
tmp_dir=$(mktemp -d)
trap 'rm -rf "$tmp_dir"' EXIT

cat > "$tmp_dir/sample.al" <<'EOF'
codeunit 50100 "Café Unit"
{
    procedure Run()
    var
        "CaféName": Text;
    begin
        "CaféName" := @'line one
line two';
    end;
}
EOF

# Run from outside the grammar checkout with a relative path.
color_out=$(cd "$tmp_dir" && python3 "$grammar_root/tools/colorize-al.py" sample.al)

# The token `Text` after multibyte `"CaféName"` must be colored cleanly (no byte-offset shift).
if ! printf '%s\n' "$color_out" | grep -q $'\033\[38;5;44mText\033\[0m'; then
    echo "FAIL: Text type after multibyte identifier was not colored accurately" >&2
    printf '%s\n' "$color_out" >&2
    exit 1
fi

# Both lines of the multiline verbatim string must carry the string color (\033[38;5;173m).
if ! printf '%s\n' "$color_out" | grep -q $'\033\[38;5;173m@\'line one\033\[0m'; then
    echo "FAIL: first line of multiline string was not colored" >&2
    printf '%s\n' "$color_out" >&2
    exit 1
fi
if ! printf '%s\n' "$color_out" | grep -q $'\033\[38;5;173mline two\'\033\[0m'; then
    echo "FAIL: second line of multiline string was not colored" >&2
    printf '%s\n' "$color_out" >&2
    exit 1
fi

# highlight-analyzer.py must resolve relative file and query paths and cover `Text` after `é`.
cp "$grammar_root/queries/highlights.scm" "$tmp_dir/custom-highlights.scm"
analyzer_json=$(cd "$tmp_dir" && python3 "$grammar_root/tools/highlight-analyzer.py" sample.al --query custom-highlights.scm --json --uncovered)
python3 - "$analyzer_json" <<'PY'
import json, sys
data = json.loads(sys.argv[1])
uncovered = data["uncovered"]["tokens"]
assert "Text" not in uncovered, f"Text after multibyte identifier marked uncovered: {uncovered}"
assert data["total_captures"] > 0, "expected captures"
PY

echo "test_highlight_tools: all passed"
