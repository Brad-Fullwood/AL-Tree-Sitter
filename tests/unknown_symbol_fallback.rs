//! The scanner reads `AL_TS_UNKNOWN_TRUE` from the environment when a parse
//! starts, so these cases run in their own test process with it set.

#[path = "../bindings/rust/symbol_cases.rs"]
mod symbol_cases;

/// The `#if`, `#if not` and `#elif` forms after `#define X`, after `#undef X`
/// and with no directive, with unknown symbols true. Only an absent symbol
/// takes the fallback: `#undef X` makes `X` false.
#[test]
fn preprocessor_symbol_states_with_unknown_symbols_true() {
    std::env::set_var("AL_TS_UNKNOWN_TRUE", "1");
    let mut parser = tree_sitter::Parser::new();
    parser
        .set_language(&tree_sitter_al_bc::LANGUAGE.into())
        .unwrap();
    for (directive, condition, active) in symbol_cases::SYMBOL_STATE_CASES {
        let source = symbol_cases::symbol_state_source(directive, condition);
        let tree = parser.parse(&source, None).unwrap();
        assert!(!tree.root_node().has_error(), "{source}");
        let sexp = tree.root_node().to_sexp();
        let active =
            active.unwrap_or_else(|| symbol_cases::unknown_case_is_active(condition, true));
        let statements = statement_texts(&tree, &source);
        let expected = if active { "Yes()" } else { "No()" };
        assert_eq!(
            statements,
            [expected],
            "{directive:?} then {condition:?}: {sexp}"
        );
    }
}

fn statement_texts(tree: &tree_sitter::Tree, source: &str) -> Vec<String> {
    let mut calls = Vec::new();
    let mut stack = vec![tree.root_node()];
    while let Some(node) = stack.pop() {
        if node.kind() == "statement" {
            calls.push(node.utf8_text(source.as_bytes()).unwrap().to_string());
            continue;
        }
        let mut cursor = node.walk();
        stack.extend(node.children(&mut cursor));
    }
    calls.sort();
    calls
}
