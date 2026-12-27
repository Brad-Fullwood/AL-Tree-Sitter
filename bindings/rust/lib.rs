//! This crate provides AL (Microsoft Dynamics 365 Business Central) language
//! support for the [tree-sitter] parsing library.
//!
//! Typical usage builds a [`tree_sitter::Parser`] with the [`LANGUAGE`] constant:
//!
//! ```
//! let mut parser = tree_sitter::Parser::new();
//! parser
//!     .set_language(&tree_sitter_al_bc::LANGUAGE.into())
//!     .expect("Error loading AL parser");
//! ```
//!
//! [tree-sitter]: https://tree-sitter.github.io/

use tree_sitter_language::LanguageFn;

extern "C" {
    fn tree_sitter_al() -> *const ();
    fn tree_sitter_al_set_preprocessor_symbols(symbols: *const std::ffi::c_char) -> bool;
}

/// Run `parse` with `symbols` as the defined preprocessor symbols.
///
/// The scanner reads the symbols when a parse starts, from a list kept per
/// thread, so call the parser inside `parse` on the same thread. The list is
/// cleared when `parse` returns or panics, so calls do not nest. Symbols are matched
/// case-insensitively, and an in-source `#define` or `#undef` overrides them for
/// the rest of the file. Symbols that contain a separator (whitespace, `,` or
/// `;`) or a NUL byte are skipped.
///
/// The scanner keeps the first 128 symbols and ignores the rest. An in-source
/// `#define` or `#undef` of a name over 31 characters, or of a 25th distinct
/// name in one file, has no effect.
pub fn with_preprocessor_symbols<S: AsRef<str>, R>(symbols: &[S], parse: impl FnOnce() -> R) -> R {
    struct Clear;
    impl Drop for Clear {
        fn drop(&mut self) {
            // SAFETY: a null pointer clears the thread's list.
            unsafe { tree_sitter_al_set_preprocessor_symbols(std::ptr::null()) };
        }
    }

    let list = symbols
        .iter()
        .map(AsRef::as_ref)
        .filter(|symbol| {
            !symbol.is_empty()
                && !symbol
                    .chars()
                    .any(|c| c.is_whitespace() || c == ',' || c == ';' || c == '\0')
        })
        .collect::<Vec<_>>()
        .join(",");
    let list = std::ffi::CString::new(list).expect("NUL bytes were filtered out");
    let _clear = Clear;
    // SAFETY: `list` is a valid C string. The scanner copies it, and an empty
    // string clears the list.
    unsafe { tree_sitter_al_set_preprocessor_symbols(list.as_ptr()) };
    parse()
}

/// The tree-sitter [`LanguageFn`] for this grammar.
///
/// Convert to a [`tree_sitter::Language`] with `.into()`.
pub const LANGUAGE: LanguageFn = unsafe { LanguageFn::from_raw(tree_sitter_al) };

/// The content of this grammar's `node-types.json` file.
pub const NODE_TYPES: &str = include_str!("../../src/node-types.json");

/// The syntax-highlighting query for this grammar.
pub const HIGHLIGHTS_QUERY: &str = include_str!("../../queries/highlights.scm");

/// The outline/symbol query for this grammar.
pub const OUTLINE_QUERY: &str = include_str!("../../queries/outline.scm");

/// The local scope and variable resolution query for this grammar.
pub const LOCALS_QUERY: &str = include_str!("../../queries/locals.scm");

/// The code-folding query for this grammar.
pub const FOLDS_QUERY: &str = include_str!("../../queries/folds.scm");

/// The indentation query for this grammar.
pub const INDENTS_QUERY: &str = include_str!("../../queries/indents.scm");

/// The bracket-matching query for this grammar.
pub const BRACKETS_QUERY: &str = include_str!("../../queries/brackets.scm");

/// The text-object query for this grammar.
pub const TEXTOBJECTS_QUERY: &str = include_str!("../../queries/textobjects.scm");

/// Generated AL language-data tables embedded for downstream consumers.
pub mod data {
    pub const KEYWORDS: &str = include_str!("../../data/keywords.json");
    pub const BUILTIN_FUNCTIONS: &str = include_str!("../../data/builtin_functions.json");
    pub const OBJECT_TYPES: &str = include_str!("../../data/object_types.json");
    pub const IMPLICIT_VARIABLES: &str = include_str!("../../data/implicit_variables.json");
    pub const PAGE_CONTROLS: &str = include_str!("../../data/page_controls.json");
    pub const SINGLE_STMT_OPENERS: &str = include_str!("../../data/single_stmt_openers.json");
    pub const RUNTIME_ENUMS: &str = include_str!("../../data/runtime_enums.json");
    pub const NAV_TYPE_KINDS: &str = include_str!("../../data/nav_type_kinds.json");
    pub const SYSTEM_OBJECTS: &str = include_str!("../../data/system_objects.json");
    pub const TOKEN_CLASSIFICATION: &str = include_str!("../../data/token_classification.json");
}

#[cfg(doctest)]
#[doc = include_str!("../../README.md")]
mod readme_doctests {}

#[cfg(test)]
mod corpus_queries;

#[cfg(test)]
mod symbol_cases;

#[cfg(test)]
mod tests {
    #[test]
    fn preprocessor_symbols_apply_to_the_parse_inside_the_call() {
        let source = "codeunit 50100 C\n{\n#if CLEAN24\n    procedure NewApi()\n    begin\n    end;\n#endif\n}\n";
        let mut parser = tree_sitter::Parser::new();
        parser.set_language(&super::LANGUAGE.into()).unwrap();
        let has_procedure = |parser: &mut tree_sitter::Parser| {
            let tree = parser.parse(source, None).unwrap();
            tree.root_node().to_sexp().contains("procedure_declaration")
        };

        assert!(super::with_preprocessor_symbols(&["clean24"], || {
            has_procedure(&mut parser)
        }));
        assert!(
            !has_procedure(&mut parser),
            "the list is cleared after the call"
        );
        assert!(!super::with_preprocessor_symbols(&["CLEAN25"], || {
            has_procedure(&mut parser)
        }));
    }

    /// `#if` levels past the 64 tracked frames are counted. Their `#else` and
    /// `#endif` leave the tracked frames alone. 66 levels: 63 active, an
    /// inactive 64th, two past the limit.
    #[test]
    fn if_nesting_past_64_levels_keeps_the_tracked_frames() {
        let mut source =
            String::from("#define ACTIVE\ncodeunit 50100 T\n{\n    procedure P()\n    begin\n");
        source.push_str(&"#if ACTIVE\n".repeat(63));
        source.push_str(
            "#if MISSING\n#if OTHER\n#if DEEP\n        Deep();\n#endif\n        InOverflow();\n\
             #else\n        InOverflowElse();\n#endif\n        Hidden();\n#endif\n        Shown63();\n",
        );
        source.push_str(&"#endif\n".repeat(63));
        source.push_str("        Shown();\n    end;\n}\n");

        let mut parser = tree_sitter::Parser::new();
        parser.set_language(&super::LANGUAGE.into()).unwrap();
        let tree = parser.parse(&source, None).unwrap();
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
        assert_eq!(calls, ["Shown()", "Shown63()"]);
    }

    #[test]
    fn the_128th_project_symbol_is_defined() {
        let source = "codeunit 50100 C\n{\n#if SYM127\n    procedure NewApi()\n    begin\n    end;\n#endif\n}\n";
        let mut parser = tree_sitter::Parser::new();
        parser.set_language(&super::LANGUAGE.into()).unwrap();
        let parse_with = |symbols: &[String], parser: &mut tree_sitter::Parser| {
            super::with_preprocessor_symbols(symbols, || {
                let tree = parser.parse(source, None).unwrap();
                tree.root_node().to_sexp().contains("procedure_declaration")
            })
        };

        let full: Vec<String> = (0..130).map(|i| format!("SYM{i}")).collect();
        assert!(
            parse_with(&full, &mut parser),
            "the 128th symbol ends at its separator"
        );
        let first_127: Vec<String> = full[..127].to_vec();
        assert!(
            !parse_with(&first_127, &mut parser),
            "SYM127 is the 128th symbol"
        );
    }

    use tree_sitter::{Node, Parser, Query, QueryCursor, StreamingIterator, Tree};

    /// One representative declaration per AL object kind, in the single-object
    /// form real `.al` files use. The last object in a file used to be the case
    /// that lost its `name:` field, so each of these is parsed on its own.
    const OBJECT_SOURCES: &[(&str, &str)] = &[
        ("table", "table 50100 MyName\n{\n}\n"),
        ("table quoted", "table 50100 \"My Name\"\n{\n}\n"),
        ("page", "page 50101 MyName\n{\n}\n"),
        ("report", "report 50102 MyName\n{\n}\n"),
        ("query", "query 50103 MyName\n{\n}\n"),
        ("xmlport", "xmlport 50104 MyName\n{\n}\n"),
        ("codeunit", "codeunit 50105 MyName\n{\n}\n"),
        ("enum", "enum 50106 MyName\n{\n}\n"),
        ("interface", "interface MyName\n{\n}\n"),
        ("permissionset", "permissionset 50107 MyName\n{\n}\n"),
        ("entitlement", "entitlement 50108 MyName\n{\n}\n"),
        ("controladdin", "controladdin MyName\n{\n}\n"),
        ("profile", "profile \"My Name\"\n{\n}\n"),
        (
            "tableextension",
            "tableextension 50109 MyName extends Customer\n{\n}\n",
        ),
        (
            "pageextension",
            "pageextension 50110 MyName extends \"Customer Card\"\n{\n}\n",
        ),
        (
            "reportextension",
            "reportextension 50111 MyName extends MyReport\n{\n}\n",
        ),
        (
            "enumextension",
            "enumextension 50112 MyName extends MyEnum\n{\n}\n",
        ),
        (
            "permissionsetextension",
            "permissionsetextension 50113 MyName extends MyPerm\n{\n}\n",
        ),
        (
            "profileextension",
            "profileextension MyName extends \"Base Profile\"\n{\n}\n",
        ),
        (
            "pagecustomization",
            "pagecustomization MyName customizes \"Customer Card\"\n{\n}\n",
        ),
    ];

    fn parse(source: &str) -> Tree {
        let mut parser = Parser::new();
        parser
            .set_language(&super::LANGUAGE.into())
            .expect("Error loading AL parser");
        let tree = parser.parse(source, None).expect("parse tree");
        assert!(
            !tree.root_node().has_error(),
            "unexpected parse error in:\n{source}"
        );
        tree
    }

    fn query(source: &str) -> Query {
        Query::new(&super::LANGUAGE.into(), source).expect("query compiles")
    }

    /// Texts captured by `capture` when `query` runs over `source`.
    fn captured_texts<'a>(query_source: &str, capture: &str, source: &'a str) -> Vec<&'a str> {
        let tree = parse(source);
        let query = query(query_source);
        let index = query
            .capture_index_for_name(capture)
            .unwrap_or_else(|| panic!("query has no @{capture} capture"));

        let mut cursor = QueryCursor::new();
        let mut matches = cursor.matches(&query, tree.root_node(), source.as_bytes());
        let mut out = Vec::new();
        while let Some(m) = matches.next() {
            for c in m.captures.iter().filter(|c| c.index == index) {
                out.push(&source[c.node.byte_range()]);
            }
        }
        out
    }

    fn find_kind<'tree>(node: Node<'tree>, kind: &str) -> Option<Node<'tree>> {
        if node.kind() == kind {
            return Some(node);
        }
        let mut cursor = node.walk();
        let found = node
            .children(&mut cursor)
            .find_map(|child| find_kind(child, kind));
        found
    }

    #[test]
    fn can_load_grammar() {
        let mut parser = Parser::new();
        parser
            .set_language(&super::LANGUAGE.into())
            .expect("Error loading AL parser");
    }

    #[test]
    fn every_object_kind_exposes_its_name_field() {
        for (label, source) in OBJECT_SOURCES {
            let tree = parse(source);
            let object = find_kind(tree.root_node(), "object_declaration")
                .unwrap_or_else(|| panic!("{label}: no object_declaration"));

            let name = object
                .child_by_field_name("name")
                .unwrap_or_else(|| panic!("{label}: object_declaration has no name field"));

            assert_eq!(name.kind(), "name_or_keyword", "{label}");
            let text = &source[name.byte_range()];
            assert!(
                text == "MyName" || text == "\"My Name\"",
                "{label}: name field covers {text:?}"
            );
            assert!(
                object.child_by_field_name("kind").is_some(),
                "{label}: object_declaration has no kind field"
            );
        }
    }

    #[test]
    fn outline_query_names_every_object_kind() {
        for (label, source) in OBJECT_SOURCES {
            let names = captured_texts(super::OUTLINE_QUERY, "name", source);
            assert!(
                names.iter().any(|n| *n == "MyName" || *n == "\"My Name\""),
                "{label}: outline captured {names:?}"
            );
        }
    }

    #[test]
    fn outline_query_covers_nested_declarations() {
        let source = r#"
codeunit 50100 MyCodeunit
{
    event procedure OnFoo(Value: Integer);

    procedure Ordinary()
    begin
    end;

    trigger OnRun()
    begin
    end;

    event OnLegacy(Value: Integer)
    begin
    end;
}

enum 50101 MyEnum
{
    value(0; Draft)
    {
    }
}
"#;
        let names = captured_texts(super::OUTLINE_QUERY, "name", source);
        for expected in [
            "MyCodeunit",
            "OnFoo",
            "Ordinary",
            "OnRun",
            "OnLegacy",
            "MyEnum",
            "Draft",
        ] {
            assert!(
                names.contains(&expected),
                "outline missing {expected}: {names:?}"
            );
        }
    }

    /// The capture an editor draws for the text at each captured range: Zed
    /// takes the capture of the last pattern that matched the node.
    fn winning_highlights(source: &str) -> std::collections::HashMap<String, String> {
        let tree = parse(source);
        let query = query(super::HIGHLIGHTS_QUERY);
        let mut cursor = QueryCursor::new();
        let mut matches = cursor.matches(&query, tree.root_node(), source.as_bytes());
        let mut best: std::collections::HashMap<std::ops::Range<usize>, (usize, String)> =
            std::collections::HashMap::new();
        while let Some(m) = matches.next() {
            for c in m.captures {
                let name = query.capture_names()[c.index as usize];
                if name.starts_with('_') {
                    continue;
                }
                let entry = best
                    .entry(c.node.byte_range())
                    .or_insert((m.pattern_index, name.to_string()));
                if m.pattern_index >= entry.0 {
                    *entry = (m.pattern_index, name.to_string());
                }
            }
        }
        best.into_iter()
            .map(|(range, (_, name))| (format!("{}@{}", &source[range.clone()], range.start), name))
            .collect()
    }

    fn highlight_of(
        highlights: &std::collections::HashMap<String, String>,
        source: &str,
        text: &str,
    ) -> String {
        let start = source
            .find(text)
            .unwrap_or_else(|| panic!("{text} is in the source"));
        highlights
            .get(&format!("{text}@{start}"))
            .cloned()
            .unwrap_or_else(|| panic!("{text} has no capture"))
    }

    /// Microsoft's BC themes draw these as keyword, keyword, type and property.
    /// `tabledata` was a property, the object kind `codeunit` a builtin type and
    /// namespace names variables.
    #[test]
    fn highlights_match_the_bc_theme_for_declarations_and_properties() {
        let source = "namespace AdvaniaUK.Pallets;\n\nusing Microsoft.Inventory;\n\ncodeunit 50010 X\n{\n    Permissions = tabledata \"Item Ledger Entry\" = r;\n}\n";
        let highlights = winning_highlights(source);

        assert_eq!(highlight_of(&highlights, source, "codeunit"), "keyword");
        assert_eq!(highlight_of(&highlights, source, "tabledata"), "keyword");
        assert_eq!(highlight_of(&highlights, source, "Permissions"), "property");
        for name in ["AdvaniaUK", "Pallets", "Microsoft", "Inventory"] {
            assert_eq!(highlight_of(&highlights, source, name), "type", "{name}");
        }
    }

    /// Microsoft's AL extension tags a declared object's name as a type
    /// (`class`), so BC themes draw it in the type color.
    #[test]
    fn highlights_query_types_object_names() {
        for (label, source) in OBJECT_SOURCES {
            let types = captured_texts(super::HIGHLIGHTS_QUERY, "type", source);
            assert!(
                types.iter().any(|t| *t == "MyName" || *t == "\"My Name\""),
                "{label}: @type captured {types:?}"
            );
        }
    }

    /// The colors Microsoft's AL extension gives these, through BC themes:
    /// builtin types the keyword color, property values and `::` members the
    /// enum member color, object references the type color, attribute names
    /// and permission letters the foreground.
    #[test]
    fn highlights_match_microsoft_tokens_for_types_values_and_references() {
        let source = "codeunit 50010 X\n{\n    Permissions = tabledata Bin = r, tabledata \"Item\" = rimd;\n    ApplicationArea = All;\n    Editable = false;\n    SourceTable = Customer;\n    [EventSubscriber(ObjectType::Codeunit, Codeunit::\"Sales-Post\", 'OnRun', '', false, false)]\n    procedure P(T: Text)\n    begin\n        R.SetRange(Status, R.Status::Released);\n        x := Database::Vendor;\n    end;\n}\n";
        let highlights = winning_highlights(source);
        let expect = [
            ("X", "type"),
            ("Bin", "type.builtin"),
            ("\"Item\"", "type.builtin"),
            ("All", "constant.enum.al"),
            ("false", "constant.builtin"),
            ("Customer", "type.builtin"),
            ("EventSubscriber", "attribute.al"),
            ("ObjectType", "type.builtin.al"),
            ("Text", "type.builtin.al"),
            ("Released", "constant.enum.al"),
            ("Database", "type.builtin.al"),
            ("Vendor", "type.builtin"),
        ];
        for (text, capture) in expect {
            if capture.is_empty() {
                continue;
            }
            assert_eq!(highlight_of(&highlights, source, text), capture, "{text}");
        }
        assert_eq!(highlight_of(&highlights, source, "rimd"), "permission.al");
        let codeunit_member = source.find("::Codeunit").unwrap() + 2;
        assert_eq!(
            highlights
                .get(&format!("Codeunit@{codeunit_member}"))
                .map(String::as_str),
            Some("constant.enum.al"),
            "an option member after ObjectType::"
        );
    }

    /// Keys, field groups, label options, a TableRelation's table and the
    /// event an EventSubscriber handles are painted with the color their
    /// server token gives.
    #[test]
    fn keys_label_options_table_relations_and_subscribed_events_paint_first() {
        let source = "table 50000 T\n{\n    fields\n    {\n        field(1; \"V\"; Code[20])\n        {\n            TableRelation = Vendor.\"No.\";\n        }\n    }\n    keys\n    {\n        key(Key1; \"V\")\n        {\n        }\n    }\n    fieldgroups\n    {\n        fieldgroup(DropDown; \"V\")\n        {\n        }\n    }\n    var\n        BinErr: Label 'Bin', Comment = 'x';\n\n    [EventSubscriber(ObjectType::Codeunit, Codeunit::\"Sales-Post\", OnAfterRun, '', false, false)]\n    local procedure A()\n    begin\n    end;\n}\n";
        let highlights = winning_highlights(source);
        for (text, capture) in [
            ("Vendor", "type.builtin"),
            ("Key1", "type"),
            ("DropDown", "type"),
            ("Comment", "keyword"),
            ("OnAfterRun", "function"),
        ] {
            assert_eq!(highlight_of(&highlights, source, text), capture, "{text}");
        }
    }

    #[test]
    fn table_fields_highlight_the_enum_reference_as_a_type() {
        let source = r#"table 50100 Parcel
{
    fields
    {
        field(1; "Delivery Status"; Enum "Parcel Status") { }
        field(2; Priority; enum ParcelPriority) { }
    }
}"#;
        let highlights = winning_highlights(source);
        for name in ["\"Parcel Status\"", "ParcelPriority"] {
            assert_eq!(highlight_of(&highlights, source, name), "type.builtin");
        }
        for name in ["\"Delivery Status\"", "Priority"] {
            assert_eq!(highlight_of(&highlights, source, name), "variable");
        }
    }

    /// Microsoft colors a report's data item names as variables and a
    /// query's as types.
    #[test]
    fn report_data_items_are_variables_and_query_data_items_are_types() {
        let source = "report 50000 R\n{\n    dataset\n    {\n        dataitem(Header; \"Sales Header\")\n        {\n            dataitem(Line; \"Sales Line\")\n            {\n            }\n        }\n    }\n}\nquery 50001 Q\n{\n    elements\n    {\n        dataitem(CustomerItem; Customer)\n        {\n        }\n    }\n}\n";
        let highlights = winning_highlights(source);
        assert_eq!(highlight_of(&highlights, source, "Header"), "variable");
        assert_eq!(highlight_of(&highlights, source, "Line"), "variable");
        assert_eq!(highlight_of(&highlights, source, "CustomerItem"), "type");
    }

    /// Names whose final color comes from a server token get that color on
    /// the first paint, so nothing changes color when the tokens arrive.
    #[test]
    fn highlights_paint_built_ins_page_members_and_extended_objects_first() {
        let calls = "codeunit 50000 C\n{\n    Permissions = tabledata Bin = r, tabledata Item = rimd;\n    procedure P()\n    var\n        Txt: Label 'x';\n    begin\n        R.SetRange(Status, 1);\n        Error('No order');\n        Report.Run(50001);\n        MyHelper.DoWork();\n    end;\n}\n";
        let highlights = winning_highlights(calls);
        for (text, capture) in [
            ("Item", "type.builtin"),
            ("Label", "type.builtin.al"),
            ("SetRange", "function.builtin.al"),
            ("Error", "function.builtin.al"),
            ("Run", "function.builtin.al"),
            ("DoWork", "function.method.call"),
        ] {
            assert_eq!(highlight_of(&highlights, calls, text), capture, "{text}");
        }

        let page = "pageextension 50001 \"AUK Item Card\" extends \"Item Card\"\n{\n    layout\n    {\n        addlast(General)\n        {\n            field(\"CoA Check\"; Rec.\"AUK CoA\") { }\n            part(Lines; \"Sub Page\") { }\n        }\n    }\n    actions\n    {\n        addlast(Processing)\n        {\n            action(PostPallet) { }\n        }\n    }\n}\nquery 50002 Q\n{\n    elements\n    {\n        dataitem(Cust; Customer)\n        {\n            column(CustNo; \"No.\") { }\n        }\n    }\n}\ntable 50003 T\n{\n    fields\n    {\n        field(1; Code; Code[20]) { }\n    }\n}\n";
        let highlights = winning_highlights(page);
        for (text, capture) in [
            ("\"Item Card\"", "type"),
            ("General", "type"),
            ("\"CoA Check\"", "type"),
            ("Lines", "type"),
            ("\"Sub Page\"", "type.builtin"),
            ("Processing", "type"),
            ("PostPallet", "type"),
            ("Cust", "type"),
            ("Customer", "type.builtin"),
            ("CustNo", "type"),
        ] {
            assert_eq!(highlight_of(&highlights, page, text), capture, "{text}");
        }
        let scopes = "codeunit 50004 S\n{\n    procedure P()\n    begin\n        x := \"Document Type\"::\"Purchase Receipt\";\n        Codeunit.Run(Codeunit::\"Sales-Post\");\n    end;\n}\nreport 50005 R\n{\n    DefaultRenderingLayout = RDLCLayout;\n}\n";
        let scope_highlights = winning_highlights(scopes);
        for (text, capture) in [
            ("\"Purchase Receipt\"", "constant.enum.al"),
            ("\"Sales-Post\"", "type.builtin"),
            ("RDLCLayout", "type.builtin"),
        ] {
            assert_eq!(
                highlight_of(&scope_highlights, scopes, text),
                capture,
                "{text}"
            );
        }
        assert_ne!(
            highlight_of(&highlights, page, "\"AUK CoA\""),
            "type",
            "a field's source expression is not the control name"
        );
        let table_field = page.find("field(1; Code").unwrap() + "field(1; ".len();
        assert_ne!(
            highlights
                .get(&format!("Code@{table_field}"))
                .map(String::as_str),
            Some("type"),
            "a table field name is not a page control"
        );
    }

    #[test]
    fn locals_query_defines_the_object_type() {
        for (label, source) in OBJECT_SOURCES {
            let defs = captured_texts(super::LOCALS_QUERY, "local.definition.type", source);
            assert!(
                defs.iter().any(|d| *d == "MyName" || *d == "\"My Name\""),
                "{label}: local.definition.type captured {defs:?}"
            );
        }
    }

    /// A `//` comment ends at either line terminator. Stopping only at LF let a
    /// comment in a CR-only file swallow the rest of the file.
    #[test]
    fn line_comments_end_at_any_line_terminator() {
        for (label, newline) in [("lf", "\n"), ("crlf", "\r\n"), ("cr", "\r")] {
            let source = [
                "codeunit 50100 T",
                "{",
                "    // a comment",
                "    procedure P()",
                "    begin",
                "    end;",
                "}",
                "",
            ]
            .join(newline);

            let mut parser = Parser::new();
            parser
                .set_language(&super::LANGUAGE.into())
                .expect("Error loading AL parser");
            let tree = parser.parse(&source, None).expect("parse tree");

            assert!(
                !tree.root_node().has_error(),
                "{label}: unexpected parse error"
            );
            let comment = find_kind(tree.root_node(), "comment").expect("comment node");
            assert_eq!(
                &source[comment.byte_range()],
                "// a comment",
                "{label}: comment must stop at the line terminator"
            );
            assert!(
                find_kind(tree.root_node(), "procedure_declaration").is_some(),
                "{label}: the code after the comment must still parse"
            );
        }
    }

    #[test]
    fn every_shipped_query_compiles() {
        for (name, source) in [
            ("highlights", super::HIGHLIGHTS_QUERY),
            ("outline", super::OUTLINE_QUERY),
            ("locals", super::LOCALS_QUERY),
            ("folds", super::FOLDS_QUERY),
            ("indents", super::INDENTS_QUERY),
            ("brackets", super::BRACKETS_QUERY),
            ("textobjects", super::TEXTOBJECTS_QUERY),
        ] {
            Query::new(&super::LANGUAGE.into(), source)
                .unwrap_or_else(|e| panic!("{name}.scm does not compile: {e}"));
        }
    }

    /// An unterminated single-line literal must not swallow the following
    /// lines. CR-only line endings are covered too: excluding just LF would let
    /// the literal run to the end of a classic-Mac-style file.
    #[test]
    fn an_unterminated_literal_is_confined_to_its_line() {
        for (label, newline) in [("lf", "\n"), ("crlf", "\r\n"), ("cr", "\r")] {
            for broken in ["Message('oops);", "Rec.\"Oops := 1;"] {
                let source = [
                    "codeunit 50100 T",
                    "{",
                    "    procedure Broken()",
                    "    begin",
                    &format!("        {broken}"),
                    "    end;",
                    "",
                    "    procedure StillParses()",
                    "    begin",
                    "        Message('fine');",
                    "    end;",
                    "}",
                    "",
                ]
                .join(newline);

                let mut parser = Parser::new();
                parser
                    .set_language(&super::LANGUAGE.into())
                    .expect("Error loading AL parser");
                let tree = parser.parse(&source, None).expect("parse tree");

                let mut procedures = 0;
                let mut error_lines = 0;
                let mut stack = vec![tree.root_node()];
                while let Some(node) = stack.pop() {
                    if node.kind() == "procedure_declaration" {
                        procedures += 1;
                    }
                    if node.is_error() {
                        error_lines += node.end_position().row - node.start_position().row + 1;
                    }
                    let mut cursor = node.walk();
                    stack.extend(node.children(&mut cursor));
                }

                assert_eq!(
                    procedures, 2,
                    "{label}/{broken}: the following procedure must still parse"
                );
                assert!(
                    error_lines <= 2,
                    "{label}/{broken}: error spans {error_lines} lines"
                );
            }
        }
    }

    /// Attributes on global variables attach to the declaration they precede.
    ///
    /// This is what the scanner's zero-width `_var_attribute_marker` buys: at
    /// the `[` one token of lookahead cannot separate an attributed global from
    /// an attributed member, so the scanner reads past the balanced brackets and
    /// only marks the position when a `name:` declaration follows.
    #[test]
    fn attributes_attach_to_global_variables() {
        let source = r#"
page 50100 MyPage
{
    var
        Plain: Integer;
        [InDataSet]
        Visible: Boolean;
        [InDataSet]
        [Obsolete('gone', '24.0')]
        Multi: Boolean;
        [InDataSet]
        A, B : Boolean;
        [InDataSet]
        "Quoted Var": Boolean;

    [Test]
    procedure AfterSection()
    begin
    end;

    [TryFunction]
    local procedure Another()
    begin
    end;
}
"#;
        let tree = parse(source);
        let section =
            find_kind(tree.root_node(), "object_var_section").expect("global var section");

        let mut cursor = section.walk();
        let declarations: Vec<_> = section
            .children(&mut cursor)
            .filter(|c| c.kind() == "object_variable_declaration")
            .collect();
        assert_eq!(declarations.len(), 5, "every global stays in the section");

        let attribute_counts: Vec<usize> = declarations
            .iter()
            .map(|declaration| {
                let mut walker = declaration.walk();
                declaration
                    .children(&mut walker)
                    .filter(|c| c.kind() == "attribute")
                    .count()
            })
            .collect();
        assert_eq!(
            attribute_counts,
            vec![0, 1, 2, 1, 1],
            "attributes must be children of the declaration they precede"
        );

        // The section still ends at the attributed members that follow it, and
        // their attributes stay with them.
        let mut procedures = 0;
        let mut stack = vec![tree.root_node()];
        while let Some(node) = stack.pop() {
            if node.kind() == "procedure_declaration" {
                procedures += 1;
                assert!(
                    find_kind(node, "attribute").is_some(),
                    "the member kept its own attribute"
                );
            }
            let mut walker = node.walk();
            stack.extend(node.children(&mut walker));
        }
        assert_eq!(procedures, 2);
    }

    /// A table `keys { … }` block produces real `key_section`/`key_declaration`
    /// nodes, so the outline and fold captures for them are reachable.
    #[test]
    fn key_declarations_are_real_nodes() {
        let source = r#"
table 50100 MyTable
{
    fields
    {
        field(1; "No."; Code[20]) { }
    }

    keys
    {
        key(PK; "No.")
        {
            Clustered = true;
        }
        key(Key2; Name, Description)
        {
        }
    }
}
"#;
        let tree = parse(source);
        let section = find_kind(tree.root_node(), "key_section").expect("keys block");
        assert_eq!(
            section
                .child_by_field_name("keyword")
                .expect("keys keyword")
                .kind(),
            "kw_keys"
        );

        let body = section.child_by_field_name("body").expect("keys body");
        let mut cursor = body.walk();
        let keys: Vec<_> = body
            .children(&mut cursor)
            .filter(|c| c.kind() == "key_declaration")
            .collect();
        assert_eq!(keys.len(), 2);

        let names: Vec<&str> = keys
            .iter()
            .map(|k| {
                &source[k
                    .child_by_field_name("name")
                    .expect("key name")
                    .byte_range()]
            })
            .collect();
        assert_eq!(names, vec!["PK", "Key2"]);

        // Single- and multi-field key field lists, and key properties.
        let fields: Vec<&str> = keys
            .iter()
            .map(|k| {
                &source[k
                    .child_by_field_name("fields")
                    .expect("key fields")
                    .byte_range()]
            })
            .collect();
        assert_eq!(fields, vec!["\"No.\"", "Name, Description"]);
        assert!(find_kind(keys[0], "property_assignment").is_some());
    }

    #[test]
    fn outline_and_fold_queries_reach_key_declarations() {
        let source = r#"
table 50100 MyTable
{
    keys
    {
        key(PK; "No.") { }
        key(Key2; Name) { }
    }
}
"#;
        let names = captured_texts(super::OUTLINE_QUERY, "name", source);
        assert!(names.contains(&"PK"), "outline captured {names:?}");
        assert!(names.contains(&"Key2"), "outline captured {names:?}");

        let folds = captured_texts(super::FOLDS_QUERY, "fold", source);
        assert!(
            folds.iter().filter(|f| f.starts_with("key(")).count() == 2,
            "fold captured {folds:?}"
        );
    }

    /// `key`/`keys` only become dedicated tokens in front of `(`/`{`, so their
    /// ordinary metadata-keyword uses are untouched.
    #[test]
    fn key_keyword_is_not_hijacked_elsewhere() {
        let source = r#"
codeunit 50100 T
{
    var
        Keys: List of [Text];

    procedure P()
    var
        Key: Text;
    begin
        Keys := Dict.Keys();
        Key := Keys.Get(1);
    end;
}
"#;
        let tree = parse(source);
        assert!(
            find_kind(tree.root_node(), "key_section").is_none(),
            "no keys block here"
        );
        assert!(
            find_kind(tree.root_node(), "key_declaration").is_none(),
            "no key declaration here"
        );
    }

    /// A global `var` section ends at the next member section as well as at the
    /// next member. Declaration names are `name_or_keyword`, so `layout`,
    /// `actions` and `fields` are all legal variable names and one token of
    /// lookahead cannot tell a continuing declaration from the section that
    /// follows; the section boundary is a declared GLR conflict where error cost
    /// discards the parse that swallows the section keyword.
    #[test]
    fn object_var_section_ends_at_the_next_member_section() {
        // (label, source, declarations the section must hold, kind that follows)
        let cases: &[(&str, &str, usize, &str)] = &[
            (
                "page var -> layout",
                "page 50100 P\n{\n    var\n        A: Integer;\n        B: Integer;\n\n    layout\n    {\n        area(Content) { }\n    }\n}\n",
                2,
                "object_section",
            ),
            (
                "page var -> actions",
                "page 50100 P\n{\n    var\n        A: Integer;\n\n    actions\n    {\n        area(Processing) { }\n    }\n}\n",
                1,
                "object_section",
            ),
            (
                "table var -> fields",
                "table 50100 T\n{\n    var\n        A: Integer;\n\n    fields\n    {\n        field(1; \"No.\"; Code[20]) { }\n    }\n}\n",
                1,
                "object_section",
            ),
            (
                "table var -> keys",
                "table 50100 T\n{\n    var\n        A: Integer;\n\n    keys\n    {\n        key(PK; \"No.\") { }\n    }\n}\n",
                1,
                "key_section",
            ),
            (
                "report var -> dataset",
                "report 50100 R\n{\n    var\n        A: Integer;\n\n    dataset\n    {\n        dataitem(C; Customer) { }\n    }\n}\n",
                1,
                "object_section",
            ),
            (
                "attributed var -> layout",
                "page 50100 P\n{\n    var\n        [InDataSet]\n        V: Boolean;\n\n    layout\n    {\n        area(Content) { }\n    }\n}\n",
                1,
                "object_section",
            ),
            (
                "var -> procedure still closes",
                "codeunit 50100 C\n{\n    var\n        A: Integer;\n        B: Integer;\n\n    procedure P()\n    begin\n    end;\n}\n",
                2,
                "procedure_declaration",
            ),
        ];

        for (label, source, expected_declarations, follower) in cases {
            let tree = parse(source);
            let section = find_kind(tree.root_node(), "object_var_section")
                .unwrap_or_else(|| panic!("{label}: no object_var_section"));

            let mut cursor = section.walk();
            let declarations = section
                .children(&mut cursor)
                .filter(|c| c.kind() == "object_variable_declaration")
                .count();
            assert_eq!(
                declarations, *expected_declarations,
                "{label}: section must keep every declaration and no more"
            );

            let body = section.parent().expect("object_body");
            let mut cursor = body.walk();
            let after: Vec<&str> = body
                .children(&mut cursor)
                .skip_while(|c| c.id() != section.id())
                .skip(1)
                .map(|c| c.kind())
                .collect();
            assert_eq!(
                after.first(),
                Some(follower),
                "{label}: section must be followed by {follower}, got {after:?}"
            );
        }
    }

    /// A `directive` node has to span the whole `#...` line. It used to start
    /// after the directive name, which left region folding and directive
    /// highlighting with a node that omitted `#region`/`#pragma`.
    #[test]
    fn directive_nodes_span_the_whole_line() {
        let source = "#pragma warning disable AA0072\ncodeunit 50100 T\n{\n    #region Helpers\n    #endregion\n}\n";
        let tree = parse(source);

        let mut directives = Vec::new();
        let mut stack = vec![tree.root_node()];
        while let Some(node) = stack.pop() {
            if node.kind() == "directive" {
                directives.push(&source[node.byte_range()]);
            }
            let mut cursor = node.walk();
            stack.extend(node.children(&mut cursor));
        }
        directives.sort();

        assert_eq!(
            directives,
            vec![
                "#endregion",
                "#pragma warning disable AA0072",
                "#region Helpers"
            ]
        );
    }

    #[test]
    fn folds_query_pairs_preprocessor_regions() {
        let source = "codeunit 50100 T\n{\n    #region Helpers\n    procedure P()\n    begin\n    end;\n    #endregion\n}\n";

        let starts = captured_texts(super::FOLDS_QUERY, "fold.region.start", source);
        let ends = captured_texts(super::FOLDS_QUERY, "fold.region.end", source);

        assert_eq!(starts, vec!["#region Helpers"]);
        assert_eq!(ends, vec!["#endregion"]);
    }

    /// The region patterns match on directive text, so they need a name
    /// boundary: `#regional` is not a region and must not open a fold.
    #[test]
    fn folds_query_ignores_directives_that_merely_start_with_region() {
        let source = "codeunit 50100 T\n{\n    #regional Something\n    #endregionExtra\n    #pragma warning disable AA0072\n}\n";

        assert!(captured_texts(super::FOLDS_QUERY, "fold.region.start", source).is_empty());
        assert!(captured_texts(super::FOLDS_QUERY, "fold.region.end", source).is_empty());
    }

    /// A global `var` section keeps every declaration that follows it, the way
    /// a local `var_section` does. It used to close after the first one and
    /// leave the rest as detached `variable_declaration` siblings.
    #[test]
    fn object_var_section_holds_every_global_declaration() {
        let source = r#"
codeunit 50100 T
{
    var
        GlobalRec: Record Customer;
        GlobalInt: Integer;
        GlobalText: Text[100];

    [Test]
    procedure P()
    begin
    end;
}
"#;
        let tree = parse(source);
        let section =
            find_kind(tree.root_node(), "object_var_section").expect("global var section");

        let mut cursor = section.walk();
        let declarations = section
            .children(&mut cursor)
            .filter(|c| c.kind() == "object_variable_declaration")
            .count();

        assert_eq!(
            declarations,
            3,
            "section holds {:?}",
            &source[section.byte_range()]
        );
        // The section must stop at the attributed procedure that follows it.
        assert!(find_kind(tree.root_node(), "procedure_declaration").is_some());
    }

    /// Every bracket pattern must contribute both halves of a pair. The Zed
    /// language package used to ship an `(if_statement (kw_if) @open)` pattern
    /// with no `@close`, and no `{`/`}` pair at all.
    #[test]
    fn bracket_pairs_are_balanced() {
        let source = r#"
codeunit 50100 Brackets
{
    procedure P(Values: List of [Integer])
    var
        Index: Integer;
    begin
        case Index of
            1:
                begin
                    while Index > 0 do
                        Index -= 1;
                    for Index := 1 to 2 do
                        Index += 0;
                    foreach Index in Values do
                        Index += 0;
                    repeat
                        Index += 1;
                    until Index > 3;
                end;
        end;
    end;
}
"#;
        let opens = captured_texts(super::BRACKETS_QUERY, "open", source);
        let closes = captured_texts(super::BRACKETS_QUERY, "close", source);
        assert_eq!(
            opens.len(),
            closes.len(),
            "every @open needs a matching @close\nopen: {opens:?}\nclose: {closes:?}"
        );
        for expected in [
            "{", "(", "[", "begin", "case", "while", "for", "foreach", "repeat",
        ] {
            assert!(
                opens.iter().any(|o| o.eq_ignore_ascii_case(expected)),
                "brackets query never opened {expected}: {opens:?}"
            );
        }
    }

    #[test]
    fn complete_local_procedure_is_not_claimed_by_legacy_recovery() {
        let source = r#"
codeunit 50100 "Procedure Boundary"
{
    local procedure Empty()
    begin
    end;

    local procedure Successor()
    begin
        Message('still a sibling');
    end;
}
"#;
        let mut parser = tree_sitter::Parser::new();
        parser
            .set_language(&super::LANGUAGE.into())
            .expect("Error loading AL parser");
        let tree = parser.parse(source, None).expect("parse tree");
        assert!(!tree.root_node().has_error(), "{:?}", tree.root_node());

        let mut procedures = 0;
        let mut recoveries = 0;
        let mut stack = vec![tree.root_node()];
        while let Some(node) = stack.pop() {
            match node.kind() {
                "procedure_declaration" => procedures += 1,
                "legacy_local_incomplete_procedure_pair" => recoveries += 1,
                _ => {}
            }
            let mut cursor = node.walk();
            stack.extend(node.children(&mut cursor));
        }

        assert_eq!(procedures, 2, "both complete procedures must stay siblings");
        assert_eq!(
            recoveries, 0,
            "bounded recovery must not claim valid begin/end syntax"
        );
    }

    /// The highlight query's global built-in patterns, in code and in a
    /// section's arguments, list exactly the functions in
    /// `data/builtin_functions.json`, which the server classifies with.
    #[test]
    fn the_builtin_function_patterns_list_the_builtin_functions() {
        // A function's own `name` is indented four spaces, a parameter's eight.
        let mut names: Vec<&str> = super::data::BUILTIN_FUNCTIONS
            .lines()
            .filter_map(|line| line.strip_prefix("    \"name\": \""))
            .filter_map(|rest| rest.strip_suffix("\","))
            .collect();
        names.sort_unstable();
        let pattern = format!("@function.builtin.al \"^(?i)({})$\"", names.join("|"));
        assert_eq!(
            super::HIGHLIGHTS_QUERY.matches(&pattern).count(),
            2,
            "expected two patterns matching {pattern}"
        );
    }

    /// Texts of the `statement` nodes, sorted. Inactive branches have none.
    fn statement_texts(tree: &Tree, source: &str) -> Vec<String> {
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

    /// `#if` nesting at `depth`: 63 active levels, an inactive 64th, then
    /// `depth - 64` levels inside it. Only `Shown63()` and `Shown()` are code.
    fn nested_if_source(depth: usize) -> String {
        let mut source =
            String::from("#define ACTIVE\ncodeunit 50100 T\n{\n    procedure P()\n    begin\n");
        source.push_str(&"#if ACTIVE\n".repeat(63));
        source.push_str("#if MISSING\n");
        source.push_str(&"#if ACTIVE\n".repeat(depth - 64));
        source.push_str("        Deep();\n");
        source.push_str(&"#endif\n".repeat(depth - 64));
        source.push_str("        Hidden();\n#endif\n        Shown63();\n");
        source.push_str(&"#endif\n".repeat(63));
        source.push_str("        Shown();\n    end;\n}\n");
        source
    }

    /// Levels past the 64 tracked frames are counted in a type that holds any
    /// depth a source can reach, so each closing directive pops a tracked
    /// frame only when no untracked level is open.
    #[test]
    fn if_nesting_at_any_depth_closes_back_to_the_tracked_frames() {
        for depth in [64, 65, 66, 319, 320, 321, 1000] {
            let source = nested_if_source(depth);
            let tree = parse(&source);
            assert_eq!(
                statement_texts(&tree, &source),
                ["Shown()", "Shown63()"],
                "depth {depth}"
            );
        }
    }

    /// An edit re-lexes from the scanner state saved in the tree, so the
    /// untracked count must survive serialisation.
    #[test]
    fn if_nesting_past_the_tracked_frames_survives_an_edit_inside_the_nest() {
        let source = nested_if_source(1000);
        let mut parser = Parser::new();
        parser.set_language(&super::LANGUAGE.into()).unwrap();
        let mut tree = parser.parse(&source, None).unwrap();

        for (old, new) in [("Deep();", "Deeper();"), ("Hidden();", "Hiddenx();")] {
            let start = source.find(old).unwrap();
            let edited = source.replacen(old, new, 1);
            let position = |offset: usize| {
                let row = source[..offset].matches('\n').count();
                let column = offset - source[..offset].rfind('\n').map_or(0, |i| i + 1);
                tree_sitter::Point { row, column }
            };
            let mut old_tree = tree.clone();
            old_tree.edit(&tree_sitter::InputEdit {
                start_byte: start,
                old_end_byte: start + old.len(),
                new_end_byte: start + new.len(),
                start_position: position(start),
                old_end_position: position(start + old.len()),
                new_end_position: tree_sitter::Point {
                    row: position(start).row,
                    column: position(start).column + new.len(),
                },
            });
            let reparsed = parser.parse(&edited, Some(&old_tree)).unwrap();
            assert!(!reparsed.root_node().has_error(), "edit {old} -> {new}");
            assert_eq!(
                statement_texts(&reparsed, &edited),
                ["Shown()", "Shown63()"],
                "edit {old} -> {new}"
            );
            tree = parser.parse(&source, None).unwrap();
        }
    }

    /// The `#if`, `#if not` and `#elif` forms after `#define X`, after
    /// `#undef X` and with no directive, with unknown symbols false. The cases
    /// with unknown symbols true are in `tests/unknown_symbol_fallback.rs`,
    /// which runs in its own process because the scanner reads that setting
    /// from the environment.
    #[test]
    fn preprocessor_symbol_states_with_unknown_symbols_false() {
        for (directive, condition, active) in super::symbol_cases::SYMBOL_STATE_CASES {
            let source = super::symbol_cases::symbol_state_source(directive, condition);
            let tree = parse(&source);
            let active = active
                .unwrap_or_else(|| super::symbol_cases::unknown_case_is_active(condition, false));
            let expected = if active { "Yes()" } else { "No()" };
            assert_eq!(
                statement_texts(&tree, &source),
                [expected],
                "{directive:?} then {condition:?}"
            );
        }
    }

    /// A documentation attribute value ends at the quote that opened it.
    #[test]
    fn doc_comment_values_close_at_their_own_quote() {
        let source = "/// <see cref=\"O'Brien\"/>\n/// <see cref='say \"x\"'/>\n/// <see cref=\"open\ncodeunit 50100 T\n{\n}\n";
        let tree = parse(source);
        let mut values = Vec::new();
        let mut stack = vec![tree.root_node()];
        while let Some(node) = stack.pop() {
            if node.kind() == "doc_comment_value" {
                values.push(&source[node.byte_range()]);
            }
            let mut cursor = node.walk();
            stack.extend(node.children(&mut cursor));
        }
        values.sort_unstable();
        assert_eq!(values, ["O'Brien", "open", "say \"x\""]);
        let object = find_kind(tree.root_node(), "object_declaration").expect("object");
        assert_eq!(object.parent().unwrap().kind(), "source_file");
    }

    /// A directive line ends at LF, CRLF, a lone CR or the end of the input,
    /// and the directive token does not include the line end.
    #[test]
    fn a_pragma_ends_at_every_line_end() {
        for newline in ["\n", "\r\n", "\r"] {
            let source = format!(
                "#pragma warning disable AA0001{newline}codeunit 50100 T{newline}{{{newline}}}{newline}"
            );
            let tree = parse(&source);
            let directive = find_kind(tree.root_node(), "directive").expect("directive");
            assert_eq!(
                &source[directive.byte_range()],
                "#pragma warning disable AA0001",
                "{newline:?}"
            );
            assert!(
                find_kind(tree.root_node(), "object_declaration").is_some(),
                "{newline:?}"
            );
        }
    }

    /// Every directive kind gives the same tree with LF, CRLF and lone CR
    /// line ends, no directive holds its line end, and the object after the
    /// directives is parsed.
    #[test]
    fn every_directive_kind_ends_at_every_line_end() {
        let sources: &[&[&str]] = &[
            &[
                "#pragma warning disable AA0001",
                "codeunit 50100 T",
                "{",
                "}",
            ],
            &["#define FLAG", "#undef FLAG", "codeunit 50100 T", "{", "}"],
            &[
                "codeunit 50100 T",
                "{",
                "    #region Helpers",
                "    procedure P()",
                "    begin",
                "#if FLAG",
                "        A();",
                "#elif OTHER",
                "        B();",
                "#else",
                "        C();",
                "#endif",
                "    end;",
                "    #endregion",
                "}",
            ],
        ];
        for lines in sources {
            let mut shapes = Vec::new();
            for newline in ["\n", "\r\n", "\r"] {
                let source = lines.join(newline) + newline;
                let tree = parse(&source);
                assert!(
                    find_kind(tree.root_node(), "object_declaration").is_some(),
                    "{source:?}"
                );
                let mut stack = vec![tree.root_node()];
                while let Some(node) = stack.pop() {
                    if matches!(node.kind(), "directive" | "inactive_code") {
                        let text = &source[node.byte_range()];
                        assert!(!text.contains(['\r', '\n']), "{text:?} in {source:?}");
                    }
                    let mut cursor = node.walk();
                    stack.extend(node.children(&mut cursor));
                }
                shapes.push(tree.root_node().to_sexp());
            }
            assert_eq!(shapes[0], shapes[1], "{lines:?} with CRLF");
            assert_eq!(shapes[0], shapes[2], "{lines:?} with a lone CR");
        }
    }

    /// The region patterns of `folds.scm` match the directive text, which
    /// holds no line end, so a bare `#endregion` closes the fold with any line
    /// end.
    #[test]
    fn folds_query_pairs_regions_at_every_line_end() {
        for newline in ["\n", "\r\n", "\r"] {
            let source = [
                "codeunit 50100 T",
                "{",
                "    #region Helpers",
                "    #endregion",
                "}",
                "",
            ]
            .join(newline);
            let starts = captured_texts(super::FOLDS_QUERY, "fold.region.start", &source);
            let ends = captured_texts(super::FOLDS_QUERY, "fold.region.end", &source);
            assert_eq!(starts, ["#region Helpers"], "{newline:?}");
            assert_eq!(ends, ["#endregion"], "{newline:?}");
        }
    }

    /// A name that starts with a keyword and goes on with a letter outside
    /// ASCII is one identifier, as the grammar's `identifier` rule reads it.
    /// `×` is not a letter but is in that rule's range, so it joins the name.
    #[test]
    fn keyword_prefixed_names_with_non_ascii_letters_are_identifiers() {
        let names = ["Textänderung", "beginé", "endÆ", "ifø", "case×"];
        let mut source = String::from("codeunit 50100 T\n{\n    procedure P()\n    var\n");
        for name in names {
            source.push_str(&format!("        {name}: Integer;\n"));
        }
        source.push_str("    begin\n");
        for name in names {
            source.push_str(&format!("        {name} := 1;\n"));
        }
        source.push_str("    end;\n}\n");
        let tree = parse(&source);
        let mut identifiers = Vec::new();
        let mut stack = vec![tree.root_node()];
        while let Some(node) = stack.pop() {
            if node.kind() == "identifier" {
                identifiers.push(&source[node.byte_range()]);
            }
            let mut cursor = node.walk();
            stack.extend(node.children(&mut cursor));
        }
        for name in names {
            assert_eq!(
                identifiers.iter().filter(|text| **text == name).count(),
                2,
                "{name} in {identifiers:?}"
            );
        }
    }

    /// The Wasm scanner has no project symbols, while the native parser passes
    /// `app.json`'s `preprocessorSymbols`. Both views parse the same source
    /// into different trees for `#if SYMBOL`.
    #[test]
    fn wasm_default_view_and_native_symbol_view_differ_for_if_symbol() {
        let source = "codeunit 50100 T\n{\n#if FEATURE\n    procedure FeatureOnly()\n    begin\n    end;\n#endif\n    procedure Always()\n    begin\n    end;\n}\n";
        let default_tree = parse(source);
        let with_symbol_tree = super::with_preprocessor_symbols(&["FEATURE"], || parse(source));

        let default_sexp = default_tree.root_node().to_sexp();
        let with_symbol_sexp = with_symbol_tree.root_node().to_sexp();
        assert!(
            default_sexp.contains("inactive_code"),
            "default/Wasm view should treat #if FEATURE as inactive: {default_sexp}"
        );
        assert_eq!(
            default_sexp.matches("procedure_declaration").count(),
            1,
            "default/Wasm view sees only Always: {default_sexp}"
        );
        assert!(
            !with_symbol_sexp.contains("inactive_code"),
            "native symbol view should activate #if FEATURE: {with_symbol_sexp}"
        );
        assert_eq!(
            with_symbol_sexp.matches("procedure_declaration").count(),
            2,
            "native symbol view sees FeatureOnly and Always: {with_symbol_sexp}"
        );
    }

    /// Every fixture under `tests/fixtures/indent/` parses cleanly and receives
    /// `@indent` captures on its braced section bodies, keys, enum values, case
    /// arms, control statements, and `var` blocks.
    #[test]
    fn indent_query_captures_every_section_body_and_control_construct() {
        use std::collections::BTreeSet;
        use tree_sitter::{Query, QueryCursor, StreamingIterator};

        let language: tree_sitter::Language = super::LANGUAGE.into();
        let query = Query::new(&language, super::INDENTS_QUERY).expect("valid indents.scm");
        let indent_idx = query
            .capture_index_for_name("indent")
            .expect("@indent capture");
        let outdent_idx = query
            .capture_index_for_name("outdent")
            .expect("@outdent capture");
        let start_idx = query
            .capture_index_for_name("start")
            .expect("@start capture");
        let end_idx = query.capture_index_for_name("end").expect("@end capture");

        let fixtures_dir =
            std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("tests/fixtures/indent");
        let mut seen_fixtures = 0usize;
        let mut indent_kinds = BTreeSet::new();
        let mut indent_parents = BTreeSet::new();
        let mut has_if_else_outdent = false;
        let mut has_case_else_start = false;
        let mut has_end_capture = false;

        let mut entries: Vec<_> = std::fs::read_dir(&fixtures_dir)
            .expect("read tests/fixtures/indent")
            .map(|e| e.unwrap().path())
            .filter(|p| p.extension().is_some_and(|e| e == "al"))
            .collect();
        entries.sort();

        for path in entries {
            seen_fixtures += 1;
            let source = std::fs::read_to_string(&path).unwrap();
            let tree = parse(&source);
            assert!(
                !tree.root_node().has_error(),
                "{} must parse cleanly: {}",
                path.display(),
                tree.root_node().to_sexp()
            );
            let mut cursor = QueryCursor::new();
            let mut matches = cursor.matches(&query, tree.root_node(), source.as_bytes());
            while let Some(m) = matches.next() {
                for cap in m.captures {
                    if cap.index == indent_idx {
                        indent_kinds.insert(cap.node.kind().to_string());
                        if let Some(parent) = cap.node.parent() {
                            indent_parents.insert(parent.kind().to_string());
                        }
                    } else if cap.index == outdent_idx && cap.node.kind() == "kw_else" {
                        has_if_else_outdent = true;
                    } else if cap.index == start_idx && cap.node.kind() == "kw_else" {
                        has_case_else_start = true;
                    } else if cap.index == end_idx {
                        has_end_capture = true;
                    }
                }
            }
        }

        assert_eq!(seen_fixtures, 7, "expected 7 indent fixtures");
        for expected_kind in [
            "object_body",
            "begin_end_block",
            "case_statement",
            "case_branch",
            "repeat_statement",
            "if_statement",
            "while_statement",
            "for_statement",
            "foreach_statement",
            "with_statement",
            "asserterror_statement",
            "var_section",
            "object_var_section",
        ] {
            assert!(
                indent_kinds.contains(expected_kind),
                "missing @indent capture for {expected_kind}; got {indent_kinds:?}"
            );
        }
        for expected_parent in [
            "object_declaration",
            "object_section",
            "key_section",
            "key_declaration",
            "enum_value_declaration",
        ] {
            assert!(
                indent_parents.contains(expected_parent),
                "missing @indent object_body inside {expected_parent}; got {indent_parents:?}"
            );
        }
        assert!(has_if_else_outdent, "expected @outdent on if else");
        assert!(has_case_else_start, "expected @start on case else");
        assert!(has_end_capture, "expected @end on closing delimiters");
    }
}
