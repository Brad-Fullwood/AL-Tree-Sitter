# tree-sitter-al-bc

A [tree-sitter](https://tree-sitter.github.io/tree-sitter/) grammar for the AL
language used by Microsoft Dynamics 365 Business Central.

The repository contains the generated parser, highlighting and editor queries,
a Rust binding, and the generator used to update them from Microsoft's AL
extension. Generated parser files are committed so consumers do not need the
generator or the AL extension.

## Build and test

The Rust binding requires a stable Rust toolchain:

```sh
cargo test
```

`cargo test` runs the binding tests and the shipped queries over every entry in
`test/corpus/`. Each entry must parse without an error, except those whose
expected tree holds an `ERROR` or `MISSING` node, which the tests list by name.
These tests use the tree-sitter runtime 0.25, the version the parent AL
language server embeds, so they check the parser in the runtime that loads it
natively. The corpus step below uses the 0.26 CLI.

Fixture and repository validation also require the
[`tree-sitter` CLI](https://tree-sitter.github.io/tree-sitter/cli/installation.html)
at the exact version recorded in `.tree-sitter-cli-version`. The exact pin is
part of the generated-parser contract. Older releases lack the prebuilt-library
JSON-summary interface used by the corpus runner.

```sh
cargo install tree-sitter-cli \
  --version "$(cat .tree-sitter-cli-version)" --locked
```

The generator runs the fixture suite after regeneration:

```sh
cd generator
cargo run --release
```

Pass `--test` to additionally clone and parse the repositories configured in
`tests/test_repos.toml`:

```sh
cargo run --release -- --test
```

To validate the committed generated parser without locating or regenerating
from Microsoft's AL extension, use the repository runner:

```bash
tests/run_repo_tests.sh
```

It builds the committed parser, runs the focused valid/invalid fixtures, and
parses every pinned external corpus revision. Internally it uses
`--repo-tests-only`. That mode deliberately performs no generator-owned source
rewrite.

## Regenerating the grammar

The generator reads `syntaxes/alsyntax.tmlanguage` from the
`ms-dynamics-smb.al-*` extension with the highest version among
`~/.cursor/extensions` and `~/.vscode/extensions` together, and prints the one
it selected. Set `AL_EXTENSION_PATH` to the unpacked root of a pinned
extension to use that one instead, as the parent repository's
`--full-regenerate` check does. It updates:

- `grammar.js` and the generated files under `src/`
- queries under `queries/`
- language metadata under `data/`
- the AL language package files and themes consumed by the parent Zed extension

The Zed files go to the folder above this checkout only when that folder is the
AL Zed extension: an `extension.toml` with a `[grammars.al]` table and a
`languages/al` folder. Otherwise the generator stops before writing anything.
Pass `--zed-root <dir>` to write the Zed files into another folder, or
`--no-zed-assets` to regenerate the grammar alone.

Edit the sources under `generator/tools/al-gen/templates/` rather than generated
grammar, scanner, or query files. Run the generator and commit the corresponding
generated changes.

`grammar.js`, `src/scanner.c`, `src/keywords.c`, the parser files under `src/`,
and the structural queries `queries/folds.scm`, `queries/locals.scm` and
`queries/textobjects.scm` depend only on committed files: the templates,
`data/keywords.json` and `grammar.js`. Regenerate them without the AL extension:

```sh
cargo run --manifest-path generator/Cargo.toml -- --sources-only
```

### Which check runs where

- This repository's CI runs `tests/check_generated.sh`, which regenerates the
  files above into a temporary copy with the pinned tree-sitter CLI and fails
  when a committed file differs. `tests/run_repo_tests.sh` runs it as well.
- The highlight query, the files under `data/` and the Zed language files need
  Microsoft's AL extension. The parent project checks them against a pinned
  extension with `scripts/check-release-hygiene.sh --full-regenerate` and its
  manual `verify-generated-assets` workflow. This repository's CI does not read
  the AL extension.

`queries/brackets.scm`, `queries/indents.scm`, and `queries/outline.scm` are
hand-maintained here and copied verbatim into the parent extension's
`languages/al` directory. Edit them in `queries/`, not the copies.

## Validation fixtures

Files under `tests/fixtures/valid` must parse without errors. Files under
`tests/fixtures/invalid` must produce parse errors. The optional repository suite
validates the grammar against larger AL codebases. It reports parse results but
does not replace focused fixtures for grammar changes.

`test/corpus/` holds tree-sitter corpus tests, which pin the exact tree shape
(including field names) rather than just "parses / does not parse":

```sh
tree-sitter test
```

## Preprocessor symbols

`#define` and `#undef` in the source update the scanner's symbol table, so a
later `#if` sees them. The project's symbols (`preprocessorSymbols` in
`app.json`) are passed per parse. From Rust, wrap the parse call in
`tree_sitter_al_bc::with_preprocessor_symbols(&symbols, || parser.parse(..))`.
From C, call `tree_sitter_al_set_preprocessor_symbols("A,B")` on the parsing
thread before `ts_parser_parse` and `tree_sitter_al_set_preprocessor_symbols(NULL)`
after it. The repository ships no C header, so declare
`bool tree_sitter_al_set_preprocessor_symbols(const char *symbols);` and
`const TSLanguage *tree_sitter_al(void);` yourself. The list is separated by whitespace, commas or semicolons. An
in-source `#define`/`#undef` overrides a project symbol for the rest of the file.
`AL_TS_UNKNOWN_TRUE` controls whether a symbol that is not a project symbol and
not named by an earlier `#define` or `#undef` evaluates to true (default:
false). A symbol switched off with `#undef` is false with either setting. The
wasm build has no project symbols.

The scanner keeps the first 128 project symbols and ignores the rest. It holds
24 distinct in-source names of up to 31 characters. A `#define` or `#undef` of a
longer name, or of a 25th distinct name, has no effect. The first 64 levels of
`#if` nesting keep their own branch state. Deeper levels are counted and take
the state of the 64th level, so their `#elif`, `#else` and `#endif` close them
without touching the outer levels.

## Rust binding

```rust
let mut parser = tree_sitter::Parser::new();
parser.set_language(&tree_sitter_al_bc::LANGUAGE.into())?;
# Ok::<(), tree_sitter::LanguageError>(())
```

The binding also embeds the generated node types, highlighting query, and AL
language-data JSON files.

## License

MIT. See [LICENSE](LICENSE).
