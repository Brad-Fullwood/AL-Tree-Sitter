//! Cases shared by the unit tests and `tests/unknown_symbol_fallback.rs`.

/// A source line before the object, the condition that opens the `#if`,
/// and whether the first branch is code: `Some(true)` or `Some(false)`, or
/// `None` when that depends on whether unknown symbols count as true.
pub const SYMBOL_STATE_CASES: &[(&str, &str, Option<bool>)] = &[
    ("#define X", "#if X", Some(true)),
    ("#define X", "#if not X", Some(false)),
    (
        "#define X",
        "#if false\n        Never();\n#elif X",
        Some(true),
    ),
    ("#undef X", "#if X", Some(false)),
    ("#undef X", "#if not X", Some(true)),
    (
        "#undef X",
        "#if false\n        Never();\n#elif X",
        Some(false),
    ),
    ("", "#if X", None),
    ("", "#if not X", None),
    ("", "#if false\n        Never();\n#elif X", None),
];

/// For `None` cases, `#if not X` is the one whose branch is code when
/// unknown symbols are false.
pub fn unknown_case_is_active(condition: &str, unknown_true: bool) -> bool {
    condition.contains("not") != unknown_true
}

pub fn symbol_state_source(directive: &str, condition: &str) -> String {
    format!(
        "{directive}\ncodeunit 50100 T\n{{\n    procedure P()\n    begin\n{condition}\n        Yes();\n#else\n        No();\n#endif\n    end;\n}}\n"
    )
}
