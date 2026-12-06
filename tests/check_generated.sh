#!/usr/bin/env bash
set -euo pipefail

# Regenerates every output that the committed inputs determine into a copy of
# this checkout and compares it with the committed files:
#   grammar.js, src/scanner.c and src/keywords.c from the templates under
#   generator/tools/al-gen/templates and data/keywords.json,
#   src/parser.c, src/grammar.json, src/node-types.json and src/tree_sitter/
#   from grammar.js with the pinned tree-sitter CLI,
#   queries/folds.scm, queries/locals.scm and queries/textobjects.scm from
#   src/node-types.json.
# The highlight query, the data files and the Zed assets need Microsoft's AL
# extension. The parent project's full regeneration check covers those.

cd "$(dirname "$0")/.."

tests/check_cli_version.sh

work="$(mktemp -d "${TMPDIR:-/tmp}/tree-sitter-al-generated.XXXXXX")"
trap 'rm -rf -- "${work}"' EXIT

git ls-files -z | tar --null -T - -cf - | tar -xf - -C "${work}"

cargo run --quiet --manifest-path generator/Cargo.toml -- --sources-only --root "${work}"

drift=0
for path in grammar.js src queries; do
    if ! diff -r -q "${path}" "${work}/${path}"; then
        drift=1
    fi
done

if [ "${drift}" -ne 0 ]; then
    echo "ERROR: the committed generated files above differ from their inputs." >&2
    echo "Run: cargo run --manifest-path generator/Cargo.toml -- --sources-only" >&2
    echo "and commit the regenerated files with their inputs." >&2
    exit 1
fi

echo "OK: generated grammar sources match their committed inputs"
