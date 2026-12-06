// AUTO-GENERATED FILE - DO NOT EDIT MANUALLY
// Generated from generator/tools/al-gen/templates/grammar.js.template by al-gen.

module.exports = grammar({
  name: 'al',

  externals: $ => [
        $.kw_action,
    $.kw_actionref,
    $.kw_analysisview,
    $.kw_analysisviews,
    $.kw_array,
    $.kw_asserterror,
    $.kw_auditcategory,
    $.kw_automation,
    $.kw_begin,
    $.kw_biginteger,
    $.kw_bigtext,
    $.kw_blob,
    $.kw_boolean,
    $.kw_break,
    $.kw_byte,
    $.kw_case,
    $.kw_char,
    $.kw_clienttype,
    $.kw_code,
    $.kw_codeunit,
    $.kw_completiontriggererrorlevel,
    $.kw_connectiontype,
    $.kw_continue,
    $.kw_controladdin,
    $.kw_cookie,
    $.kw_customaction,
    $.kw_database,
    $.kw_dataclassification,
    $.kw_datascope,
    $.kw_datasourcecontext,
    $.kw_datatransfer,
    $.kw_date,
    $.kw_dateformula,
    $.kw_datetime,
    $.kw_decimal,
    $.kw_defaultlayout,
    $.kw_dialog,
    $.kw_dictionary,
    $.kw_do,
    $.kw_dotnet,
    $.kw_dotnetassembly,
    $.kw_dotnettypedeclaration,
    $.kw_downto,
    $.kw_duration,
    $.kw_else,
    $.kw_end,
    $.kw_entitlement,
    $.kw_enum,
    $.kw_enumextension,
    $.kw_errorinfo,
    $.kw_errortype,
    $.kw_event,
    $.kw_executioncontext,
    $.kw_executionmode,
    $.kw_exit,
    $.kw_fieldclass,
    $.kw_fieldref,
    $.kw_fieldtype,
    $.kw_file,
    $.kw_fileupload,
    $.kw_fileuploadaction,
    $.kw_filterpagebuilder,
    $.kw_for,
    $.kw_foreach,
    $.kw_function,
    $.kw_guid,
    $.kw_httpclient,
    $.kw_httpcontent,
    $.kw_httpheaders,
    $.kw_httprequestmessage,
    $.kw_httprequesttype,
    $.kw_httpresponsemessage,
    $.kw_if,
    $.kw_in,
    $.kw_indataset,
    $.kw_instream,
    $.kw_integer,
    $.kw_interface,
    $.kw_internal,
    $.kw_isolationlevel,
    $.kw_joker,
    $.kw_jsonarray,
    $.kw_jsonobject,
    $.kw_jsontoken,
    $.kw_jsonvalue,
    $.kw_keyref,
    $.kw_list,
    $.kw_local,
    $.kw_media,
    $.kw_mediaset,
    $.kw_moduledependencyinfo,
    $.kw_moduleinfo,
    $.kw_none,
    $.kw_notification,
    $.kw_notificationscope,
    $.kw_objecttype,
    $.kw_of,
    $.kw_option,
    $.kw_outstream,
    $.kw_page,
    $.kw_pagebackgroundtaskerrorlevel,
    $.kw_pagecustomization,
    $.kw_pageextension,
    $.kw_pageresult,
    $.kw_pagestyle,
    $.kw_permissionset,
    $.kw_permissionsetextension,
    $.kw_procedure,
    $.kw_profile,
    $.kw_profileextension,
    $.kw_program,
    $.kw_protected,
    $.kw_query,
    $.kw_record,
    $.kw_recordid,
    $.kw_recordref,
    $.kw_repeat,
    $.kw_report,
    $.kw_reportextension,
    $.kw_reportformat,
    $.kw_runonclient,
    $.kw_secrettext,
    $.kw_securityfilter,
    $.kw_securityfiltering,
    $.kw_securityoperationresult,
    $.kw_sessionsettings,
    $.kw_suppressdispose,
    $.kw_systemaction,
    $.kw_table,
    $.kw_tableconnectiontype,
    $.kw_tableextension,
    $.kw_tablefilter,
    $.kw_temporary,
    $.kw_testaction,
    $.kw_testfield,
    $.kw_testfilterfield,
    $.kw_testhttprequestmessage,
    $.kw_testhttpresponsemessage,
    $.kw_testpage,
    $.kw_testpermissions,
    $.kw_testrequestpage,
    $.kw_text,
    $.kw_textbuilder,
    $.kw_textconst,
    $.kw_textencoding,
    $.kw_then,
    $.kw_time,
    $.kw_to,
    $.kw_transactionmodel,
    $.kw_transactiontype,
    $.kw_trigger,
    $.kw_until,
    $.kw_value,
    $.kw_var,
    $.kw_variant,
    $.kw_verbosity,
    $.kw_version,
    $.kw_view,
    $.kw_views,
    $.kw_webserviceactioncontext,
    $.kw_webserviceactionresultcode,
    $.kw_while,
    $.kw_with,
    $.kw_withevents,
    $.kw_xmlattribute,
    $.kw_xmlattributecollection,
    $.kw_xmlcdata,
    $.kw_xmlcomment,
    $.kw_xmldeclaration,
    $.kw_xmldocument,
    $.kw_xmldocumenttype,
    $.kw_xmlelement,
    $.kw_xmlnamespacemanager,
    $.kw_xmlnametable,
    $.kw_xmlnode,
    $.kw_xmlnodelist,
    $.kw_xmlport,
    $.kw_xmlprocessinginstruction,
    $.kw_xmlreadoptions,
    $.kw_xmltext,
    $.kw_xmlwriteoptions,
    $.op_not,
    $.keyword,
    $.control_keyword,
    $.operator_word,
    $.object_keyword,
    $.type_keyword,
    $.metadata_keyword,
    $.property_keyword,
    $.movement_directive,
    $.signed_case_label,
    $.directive,
    $.inactive_code,
    $.kw_key,
    $.kw_keys,
    $._var_attribute_marker,
    $._doc_comment_end,
    $.doc_comment_text,
    $._doc_comment_open,
    $.doc_comment_name,
    $.doc_comment_attribute,
    $._doc_comment_equals,
    $._doc_comment_quote_open_double,
    $._doc_comment_value_double,
    $._doc_comment_quote_close_double,
    $._doc_comment_quote_open_single,
    $._doc_comment_value_single,
    $._doc_comment_quote_close_single,
    $._doc_comment_close,

  ],

  extras: $ => [
    /\s/,
    '\uFEFF',
    $.comment,
    $.directive,
    $.inactive_code,
  ],

  conflicts: $ => [
    [$.name, $._pre_object_body],
    [$.name_or_keyword, $._pre_object_body],
    [$.statement_list, $.case_branch],
    [$.statement_list, $.case_statement],
    [$.break_statement, $.expression_statement],
    [$.continue_statement, $.expression_statement],
    [$.break_statement, $.name],
    [$.continue_statement, $.name],
    // The `_atom` pairings that used to be listed here became unnecessary once
    // key_declaration stopped starting with a generic keyword token.
    [$.member_modifier, $.legacy_local_incomplete_procedure_pair],
    // A global var section and the member section that may follow it both accept
    // a metadata keyword at the boundary (`layout`, `actions`, `fields` are legal
    // variable names), and one token of lookahead cannot separate them. GLR
    // explores both and error cost picks the parse that does not swallow the
    // section keyword.
    [$.object_var_section],
    [$.option_type],
  ],

  word: $ => $.identifier,

  rules: {
  // _atom provides error recovery for unsupported top-level constructs.
  source_file: $ => repeat(choice(
    $.namespace_or_using_declaration,
    $.object_declaration,
    $.directive,
    $._atom,
  )),

  qualified_name: $ => seq(
    $.name,
    repeat1(seq('.', $.name)),
  ),

  // The TextMate grammar classifies namespace and using as metadata keywords.
  namespace_or_using_declaration: $ => prec(1, seq(
    field('keyword', $.metadata_keyword),
    field('name', choice($.qualified_name, $.name)),
    $.semicolon,
  )),

  object_declaration: $ => prec(2, seq(
    field('kind', choice(
      choice(
      $.kw_codeunit,
      $.kw_controladdin,
      $.kw_dotnet,
      $.kw_entitlement,
      $.kw_enum,
      $.kw_enumextension,
      $.kw_interface,
      $.kw_page,
      $.kw_pagecustomization,
      $.kw_pageextension,
      $.kw_permissionset,
      $.kw_permissionsetextension,
      $.kw_profile,
      $.kw_profileextension,
      $.kw_query,
      $.kw_report,
      $.kw_reportextension,
      $.kw_table,
      $.kw_tableextension,
      $.kw_value,
      $.kw_xmlport,
    ),
      $.object_keyword
    )),
    field('id', optional($.integer)),
    // Dynamic precedence is required: the header name is genuinely ambiguous
    // with the _pre_object_body catch-all, and without a runtime preference GLR
    // discards the field-carrying parse (notably for the last object in a file).
    optional(prec.dynamic(1, field('name', $.name_or_keyword))),
    // Conditional compilation can split an object header across branches.
    repeat($._pre_object_body),
    field('body', $.object_body),
  )),

  object_modifier: $ => seq(
    field('modifier', $.metadata_keyword),
    field('target', $.name),
  ),

  implements_clause: $ => prec(2, seq(
    $.metadata_keyword,
    $.name,
  )),

  _pre_object_body: $ => choice(
    $.object_modifier,
    $.implements_clause,
    $.parenthesized_block,
    $.bracketed_block,
    // A bare metadata keyword conflicts with object_modifier and is excluded.
    $.string,
    $.verbatim_string,
    $.quoted_identifier,
    $.integer,
    $.identifier,
    $.control_keyword,
    $.operator_word,
    $.object_keyword,
    $.type_keyword,
    $.property_keyword,
    $.keyword,
    $.operator,
    $.semicolon,
    $.comma,
  ),

  object_body: $ => prec.right(seq(
    '{',
    repeat($._object_body_item),
    '}',
  )),

  _object_body_item: $ => choice(
    $.enum_value_declaration,
    $.key_section,
    $.key_declaration,
    $.object_section,
    $.property_assignment,
    $.object_var_section,
    $.empty_var_section,
    $.variable_declaration,
    $.event_declaration,
    $.legacy_local_incomplete_procedure_pair,
    $.procedure_declaration,
    $.trigger_declaration,
    $.braced_block,
    $.parenthesized_block,
    $.bracketed_block,
    $.semicolon,
  ),

  // Reusing object_body keeps nested declarations structurally parsed.
  object_section: $ => prec(-1, choice(
    seq(
      field('keyword', choice($.metadata_keyword, $.keyword)),
      repeat($._section_header_piece),
      field('body', $.object_body),
    ),
    // Page/action customization movement directives are section-like but do
    // not own a braced body, e.g. `moveafter(Address; County)`.
    seq(
      field('keyword', $.movement_directive),
      repeat1($._section_header_piece),
      optional($.semicolon),
    ),
  )),

  enum_value_declaration: $ => prec.right(seq(
    field('keyword', $.object_keyword),
    '(',
    field('id', $.integer),
    $.semicolon,
    field('name', $.name),
    ')',
    optional($.object_body),
    optional($.semicolon),
  )),

  // `keys { ... }` on a table or tableextension. The external scanner only
  // produces kw_keys when a `{` follows, so `Keys := ...` and a `Keys` property
  // keep their ordinary metadata-keyword classification.
  key_section: $ => seq(
    field('keyword', $.kw_keys),
    field('body', $.object_body),
  ),

  // `key(Name; Field, Field) { properties }`. Reusing object_body keeps the key
  // properties structurally parsed as property_assignment.
  key_declaration: $ => prec.right(seq(
    field('keyword', $.kw_key),
    '(',
    field('name', $.name_or_keyword),
    $.semicolon,
    field('fields', optional($.key_field_list)),
    ')',
    field('body', optional($.object_body)),
    optional($.semicolon),
  )),

  key_field_list: $ => seq(
    choice($.qualified_name, $.name_or_keyword, $.string),
    repeat(seq($.comma, choice($.qualified_name, $.name_or_keyword, $.string))),
  ),

  _section_header_piece: $ => choice(
    $.name,
    $.integer,
    $.string,
    $.verbatim_string,
    $.operator,
    $.operator_word,
    $.semicolon,
    $.comma,
    $.parenthesized_block,
    $.bracketed_block,
  ),

  property_assignment: $ => prec(1, seq(
    field('name', choice($.name, $.property_keyword, $.metadata_keyword, $.keyword)),
    field('op', '='),
    // The platform sources use an explicit empty Permissions property
    // (`Permissions =;`) to clear inherited permissions.
    field('value', repeat(choice(
      $.name,
      $.qualified_name,
      $.string,
      $.verbatim_string,
      $.date_literal,
      $.time_literal,
      $.datetime_literal,
      $.integer,
      $.operator,
      $.operator_word,
      $.control_keyword,
      $.object_keyword,
      $.type_keyword,
      $.metadata_keyword,
      $.property_keyword,
      $.keyword,
      $.comma,
      $.parenthesized_block,
      $.bracketed_block,
    ))),
    $.semicolon,
  )),

  // Deliberately carries neither associativity nor a numeric precedence, so the
  // section boundary stays a real conflict that GLR resolves. Any static
  // resolution is wrong in one direction or the other: preferring the reduce
  // closes the section after its first declaration, and preferring the shift
  // swallows the `layout`/`actions`/`fields` keyword of the section that follows
  // (declaration names are `name_or_keyword`, so those are all legal names).
  // GLR compares error cost first, which discards the swallowing parse, and the
  // dynamic precedence on object_variable_declaration then prefers the longest
  // run of declarations when both parses are error free.
  object_var_section: $ => seq(
    repeat($.member_modifier),
    $.kw_var,
    repeat1($.object_variable_declaration),
  ),

  // An attributed declaration is gated on the scanner's zero-width marker. An
  // object body puts attributed procedures right after the global var section,
  // and at the `[` one token of lookahead cannot tell `[InDataSet] X: Boolean`
  // from `[Test]` in front of the next procedure; the marker is only emitted
  // for the former, so the section never swallows a member's attribute.
  object_variable_declaration: $ => prec.dynamic(1, prec(2, choice(
    seq($._var_attribute_marker, repeat1($.attribute), $.regular_variable_declaration),
    seq($._var_attribute_marker, repeat1($.attribute), $.label_declaration),
    $.regular_variable_declaration,
    $.label_declaration,
  ))),

  var_section: $ => prec.right(3, seq(
    $.kw_var,
    $.variable_declaration,
    repeat($.variable_declaration),
  )),

  // Below object_var_section's declarations: a `var` that is followed by a
  // declaration must open a real section, not an empty one.
  empty_var_section: $ => prec(-1, seq(
    repeat($.member_modifier),
    $.kw_var,
  )),

  variable_declaration: $ => prec(1, choice(
    seq(repeat1($.attribute), $.regular_variable_declaration),
    seq(repeat1($.attribute), $.label_declaration),
    $.regular_variable_declaration,
    $.label_declaration,
  )),

  label_declaration: $ => prec(2, choice(
    seq(
      field('name', $.name_or_keyword),
      field('sep', $.operator),
      field('type', choice($.type_keyword, $.identifier, $.metadata_keyword, $.keyword)),
      field('value', $.string),
      repeat($.label_property),
      optional($.comma),
      $.semicolon,
    ),
    // Legacy AL label declarations can infer Label from a string assignment.
    seq(
      field('name', $.name_or_keyword),
      field('sep', $.operator),
      field('value', $.string),
      repeat($.label_property),
      optional($.comma),
      $.semicolon,
    ),
  )),

  label_property: $ => seq(
    $.comma,
    field('name', $.identifier),
    $.operator,
    field('value', choice($.string, $.identifier, $.integer)),
  ),

  regular_variable_declaration: $ => prec(1, seq(
    field('name', $.name_or_keyword),
    repeat(seq($.comma, field('name', $.name_or_keyword))),
    field('sep', $.operator),
    field('type', $.type_reference),
    optional(seq(field('assign', $.operator), field('value', $.expression))),
    $.semicolon,
  )),

  // AL type references may include object names, dimensions, and modifiers.
  type_reference: $ => prec.right(1, choice(
    prec(4, $.option_type),
    seq(
      choice(
        choice(
      $.kw_action,
      $.kw_actionref,
      $.kw_analysisview,
      $.kw_analysisviews,
      $.kw_array,
      $.kw_auditcategory,
      $.kw_automation,
      $.kw_biginteger,
      $.kw_bigtext,
      $.kw_blob,
      $.kw_boolean,
      $.kw_byte,
      $.kw_char,
      $.kw_clienttype,
      $.kw_code,
      $.kw_codeunit,
      $.kw_completiontriggererrorlevel,
      $.kw_connectiontype,
      $.kw_cookie,
      $.kw_customaction,
      $.kw_database,
      $.kw_dataclassification,
      $.kw_datascope,
      $.kw_datasourcecontext,
      $.kw_datatransfer,
      $.kw_date,
      $.kw_dateformula,
      $.kw_datetime,
      $.kw_decimal,
      $.kw_defaultlayout,
      $.kw_dialog,
      $.kw_dictionary,
      $.kw_dotnet,
      $.kw_dotnetassembly,
      $.kw_dotnettypedeclaration,
      $.kw_duration,
      $.kw_enum,
      $.kw_errorinfo,
      $.kw_errortype,
      $.kw_executioncontext,
      $.kw_executionmode,
      $.kw_fieldclass,
      $.kw_fieldref,
      $.kw_fieldtype,
      $.kw_file,
      $.kw_fileupload,
      $.kw_fileuploadaction,
      $.kw_filterpagebuilder,
      $.kw_guid,
      $.kw_httpclient,
      $.kw_httpcontent,
      $.kw_httpheaders,
      $.kw_httprequestmessage,
      $.kw_httprequesttype,
      $.kw_httpresponsemessage,
      $.kw_instream,
      $.kw_integer,
      $.kw_interface,
      $.kw_isolationlevel,
      $.kw_joker,
      $.kw_jsonarray,
      $.kw_jsonobject,
      $.kw_jsontoken,
      $.kw_jsonvalue,
      $.kw_keyref,
      $.kw_list,
      $.kw_media,
      $.kw_mediaset,
      $.kw_moduledependencyinfo,
      $.kw_moduleinfo,
      $.kw_none,
      $.kw_notification,
      $.kw_notificationscope,
      $.kw_objecttype,
      $.kw_outstream,
      $.kw_page,
      $.kw_pagebackgroundtaskerrorlevel,
      $.kw_pageresult,
      $.kw_pagestyle,
      $.kw_query,
      $.kw_record,
      $.kw_recordid,
      $.kw_recordref,
      $.kw_report,
      $.kw_reportformat,
      $.kw_secrettext,
      $.kw_securityfilter,
      $.kw_securityfiltering,
      $.kw_securityoperationresult,
      $.kw_sessionsettings,
      $.kw_systemaction,
      $.kw_table,
      $.kw_tableconnectiontype,
      $.kw_tablefilter,
      $.kw_testaction,
      $.kw_testfield,
      $.kw_testfilterfield,
      $.kw_testhttprequestmessage,
      $.kw_testhttpresponsemessage,
      $.kw_testpage,
      $.kw_testpermissions,
      $.kw_testrequestpage,
      $.kw_text,
      $.kw_textbuilder,
      $.kw_textconst,
      $.kw_textencoding,
      $.kw_time,
      $.kw_transactionmodel,
      $.kw_transactiontype,
      $.kw_variant,
      $.kw_verbosity,
      $.kw_version,
      $.kw_view,
      $.kw_views,
      $.kw_webserviceactioncontext,
      $.kw_webserviceactionresultcode,
      $.kw_xmlattribute,
      $.kw_xmlattributecollection,
      $.kw_xmlcdata,
      $.kw_xmlcomment,
      $.kw_xmldeclaration,
      $.kw_xmldocument,
      $.kw_xmldocumenttype,
      $.kw_xmlelement,
      $.kw_xmlnamespacemanager,
      $.kw_xmlnametable,
      $.kw_xmlnode,
      $.kw_xmlnodelist,
      $.kw_xmlport,
      $.kw_xmlprocessinginstruction,
      $.kw_xmlreadoptions,
      $.kw_xmltext,
      $.kw_xmlwriteoptions,
    ),
        $.type_keyword,
        $.object_keyword
      ),
      repeat(choice(
        $.qualified_name,
        prec(2, $.name_or_keyword),
        $.integer,
        $.string,
        $.parenthesized_block,
        $.bracketed_block,
        $.of_clause,
        $.kw_temporary,
      )),
    ),
    $.qualified_name,
    $.name_or_keyword,
    $.bracketed_block,
    $.parenthesized_block,
  )),

  option_type: $ => seq(
    $.kw_option,
    repeat(prec(30, choice(
       $.identifier,
       $.quoted_identifier,
       // Option members may coincide with metadata keywords (for example
       // `Column` in legacy chart option sets).
       $.metadata_keyword,
       $.comma,
       $.string
    )))
  ),

  of_clause: $ => prec.right(seq(
    $.kw_of,
    choice(
      $.option_type,
      seq(
        choice($.type_keyword, $.qualified_name, $.name_or_keyword),
        repeat($.bracketed_block),
      ),
      $.bracketed_block,
      $.parenthesized_block,
    ),
  )),

  member_modifier: $ => choice(
    $.kw_local,
    $.kw_internal,
    $.kw_protected,
    $.kw_withevents,
    $.kw_runonclient,
    $.kw_securityfiltering,
    $.kw_suppressdispose,
  ),

  event_procedure_declaration: $ => prec.right(3, seq(
    repeat($.member_modifier),
    $.kw_event,
    repeat($.member_modifier),
    choice($.kw_procedure, $.kw_function),
    field('name', $.name),
    field('parameters', $.parameter_list),
    optional(choice(
      seq(field('return_var', $.return_var_name), field('returns', $.operator), field('return_type', $.type_reference)),
      seq(field('returns', $.operator), field('return_type', $.type_reference)),
    )),
    $.semicolon,
  )),

  event_declaration: $ => prec.left(seq(
    $.kw_event,
    optional(field('name', $.name_or_keyword)),
    field('parameters', $.parameter_list),
    optional(seq(field('returns', $.operator), field('return_type', $.type_reference))),
    optional($.semicolon),
    optional(choice(
      seq($.var_section, $.begin_end_block),
      seq($.empty_var_section, $.begin_end_block),
      $.begin_end_block,
      $.braced_block,
    )),
    optional($.semicolon),
  )),

  procedure_declaration: $ => choice(
    $.event_procedure_declaration,
    prec.right(2, seq(
      repeat($.attribute),
      repeat($.member_modifier),
      choice($.kw_procedure, $.kw_function),
      field('name', $.name),
      field('parameters', $.parameter_list),
      optional(choice(
        seq(
          field('return_var', $.name_or_keyword),
          field('returns', $.operator),
          field('return_type', $.type_reference),
        ),
        seq(
          field('returns', $.operator),
          field('return_type', $.type_reference),
        ),
      )),
      choice(
        prec(1, seq(
          optional($.semicolon),
          choice(
            seq($.var_section, $.begin_end_block),
            seq($.empty_var_section, $.begin_end_block),
            $.begin_end_block,
          ),
          optional($.semicolon),
        )),
        // Interface procedure signatures may omit the terminator.
        prec(-1, optional($.semicolon)),
      ),
    )),
  ),

  // Bounded recovery for one legacy corpus form: a local procedure missing
  // END immediately before a complete successor procedure. It deliberately
  // cannot match a non-local procedure or an object/EOF boundary.
  // Keep this below an ordinary complete procedure whenever both parses are
  // viable. Dynamic precedence is essential here: without it, a valid
  // `begin end;` local procedure can consume its own `end;` as a recovery
  // statement and swallow the following procedure into this pair.
  legacy_local_incomplete_procedure_pair: $ => prec.dynamic(-1, seq(
    $.kw_local,
    choice($.kw_procedure, $.kw_function),
    field('name', $.name),
    field('parameters', $.parameter_list),
    optional(choice(
      seq(field('return_var', $.name_or_keyword), field('returns', $.operator), field('return_type', $.type_reference)),
      seq(field('returns', $.operator), field('return_type', $.type_reference)),
    )),
    optional($.var_section),
    $.kw_begin,
    optional($.statement_list),
    $.procedure_declaration,
  )),


  trigger_declaration: $ => prec.right(2, seq(
    repeat($.attribute),
    repeat($.member_modifier),
    $.kw_trigger,
    field('name', choice($.name_or_keyword, $.scoped_name)),
    field('parameters', $.parameter_list),
    optional(choice(
      seq(
        field('return_var', $.return_var_name),
        field('returns', $.operator),
        field('return_type', $.type_reference),
      ),
      seq(
        field('returns', $.operator),
        field('return_type', $.type_reference),
      ),
    )),
    optional($.semicolon),
    choice(
      seq($.var_section, $.begin_end_block),
      seq($.empty_var_section, $.begin_end_block),
      $.begin_end_block,
    ),
    optional($.semicolon),
  )),

  scoped_name: $ => seq(
    $.name_or_keyword,
    repeat1(seq('::', $.name_or_keyword)),
  ),

  parameter_list: $ => seq(
    '(',
    optional(seq(
      $.parameter,
      repeat(seq($.semicolon, $.parameter)),
    )),
    ')',
  ),

  parameter: $ => seq(
    optional($.kw_var),
    field('name', $.name_or_keyword),
    field('sep', $.operator),
    field('type', $.type_reference),
    optional(seq(field('assign', $.operator), field('default', $.expression))),
  ),

  statement_list: $ => prec.right(seq(
    choice(
      $.statement,
      seq($.semicolon, optional($.statement)),
    ),
    repeat(seq($.semicolon, optional($.statement))),
  )),

  begin_end_block: $ => prec.right(7, seq(
    $.kw_begin,
    optional($.statement_list),
    $.kw_end,
  )),

  statement: $ => choice(
    $.begin_end_block,
    $.if_statement,
    $.empty_if_statement,
    $.case_statement,
    $.for_statement,
    $.foreach_statement,
    $.while_statement,
    $.repeat_statement,
    $.with_statement,
    $.asserterror_statement,
    $.exit_statement,
    $.break_statement,
    $.continue_statement,
    $.expression_statement,
  ),

  if_statement: $ => prec.right(2, seq(
    $.kw_if,
    field('condition', $.expression),
    $.kw_then,
    field('consequence', $.statement),
    // Legacy AL permits an explicitly empty ELSE arm (`else;`); the
    // semicolon is consumed by the surrounding statement list.
    optional(seq($.kw_else, field('alternative', optional($.statement)))),
  )),

  empty_if_statement: $ => prec.right(-1, seq(
    $.kw_if,
    field('condition', $.expression),
    $.kw_then,
  )),

  case_statement: $ => seq(
    $.kw_case,
    field('value', $.expression),
    $.kw_of,
    repeat($.case_branch),
    optional(seq(
      $.kw_else,
      optional(field('else_body', choice($.statement, $.statement_list))),
      optional($.semicolon),
    )),
    $.kw_end,
  ),

  case_branch: $ => choice(
    seq(
      field('labels', $.case_label_list),
      field('sep', ':'),
      // An arm contains one statement; multiple statements require BEGIN/END.
      // A statement_list greedily consumes the labels of following arms.
      field('body', $.statement),
      optional($.semicolon),
    ),
    seq(
      field('labels', $.case_label_list),
      field('sep', ':'),
      $.semicolon,
    ),
  ),

  case_label_list: $ => seq(
    $.case_label_expression,
    repeat(seq($.comma, $.case_label_expression)),
  ),

  case_label_expression: $ => prec.left(0, choice(
    seq($.signed_case_label, repeat(seq($.binary_operator, $.unary_expression))),
    seq(optional($.op_not), $.postfix_expression, repeat(seq($.binary_operator, $.unary_expression))),
  )),

  for_statement: $ => prec.right(seq(
    $.kw_for,
    field('iterator', $.name_or_keyword),
    field('assign', $.operator),
    field('from', $.expression),
    field('direction', choice($.kw_to, $.kw_downto)),
    field('to', $.expression),
    $.kw_do,
    field('body', optional($.statement)),
  )),

  foreach_statement: $ => prec.right(seq(
    $.kw_foreach,
    field('iterator', $.name_or_keyword),
    $.kw_in,
    field('collection', $.expression),
    $.kw_do,
    field('body', optional($.statement)),
  )),

  while_statement: $ => prec.right(seq(
    $.kw_while,
    field('condition', $.expression),
    $.kw_do,
    field('body', optional($.statement)),
  )),

  repeat_statement: $ => prec.right(seq(
    $.kw_repeat,
    optional($.statement_list),
    $.kw_until,
    field('condition', $.expression),
  )),

  with_statement: $ => prec.right(seq(
    $.kw_with,
    field('value', $.expression),
    $.kw_do,
    field('body', optional($.statement)),
  )),

  exit_statement: $ => prec.right(seq(
    $.kw_exit,
    optional($.argument_list),
  )),

  break_statement: $ => prec.dynamic(1, $.kw_break),

  continue_statement: $ => prec.dynamic(1, $.kw_continue),

  asserterror_statement: $ => prec.right(seq(
    $.kw_asserterror,
    field('body', optional($.statement)),
  )),

  expression_statement: $ => $.expression,

  expression_list: $ => seq(
    field('argument', $.expression),
    repeat(seq($.comma, field('argument', $.expression))),
  ),

  argument_list: $ => prec(4, seq(
    '(',
    optional($.expression_list),
    ')',
  )),

  expression: $ => prec.left(0, seq(
    $.unary_expression,
    repeat(seq($.binary_operator, $.unary_expression)),
  )),

  unary_expression: $ => prec.right(2, choice(
    seq($.unary_operator, $.unary_expression),
    $.postfix_expression,
  )),

  unary_operator: $ => prec.right(choice(
    $.op_not,
    token(/[+\-!]/),
  )),

  binary_operator: $ => choice(
    $.operator_word,
    $.kw_in,
    $.operator,
  ),

  postfix_expression: $ => prec.right(4, seq(
    $.primary_expression,
    repeat(choice(
      $.member_call_suffix,
      $.scope_call_suffix,
      prec(6, $.call_suffix),
      $.member_suffix,
      $.scope_suffix,
      $.index_suffix,
    )),
  )),

  call_suffix: $ => prec(5, field('call', $.argument_list)),

  member_call_suffix: $ => prec(7, seq(
    '.',
    field('member', $.name),
    field('call', $.argument_list),
  )),

  member_suffix: $ => seq(
    '.',
    field('member', $.name),
  ),

  scope_call_suffix: $ => prec(7, seq(
    '::',
    field('member', $.name),
    field('call', $.argument_list),
  )),

  scope_suffix: $ => seq(
    '::',
    field('member', $.name),
  ),

  index_suffix: $ => field('index', $.bracketed_block),

  primary_expression: $ => choice(
    $.name,
    // Legacy AL exposes system objects such as PAGE as keyword-classified
    // expression receivers (`PAGE.Run(...)`).
    $.object_keyword,
    $.type_keyword,
    $.string,
    $.verbatim_string,
    $.date_literal,
    $.time_literal,
    $.datetime_literal,
    $.decimal,
    $.integer,
    $.bracketed_block,
    prec(-1, $.parenthesized_expression),
  ),

  parenthesized_expression: $ => prec(0, seq('(', $.expression, ')')),

  // A method attribute can be named by a keyword (`TestPermissions`,
  // `TransactionModel`, `None`). After the `[` that starts an object member
  // the scanner returns the keyword, because a bracketed block is valid there
  // too, so the keyword is accepted here as the attribute name.
  attribute: $ => prec(3, seq(
    '[',
    field('name', choice($.identifier, alias($.control_keyword, $.identifier))),
    optional($.attribute_argument_list),
    ']',
  )),

  attribute_argument_list: $ => seq(
    '(',
    optional($.attribute_argument),
    repeat(seq($.comma, $.attribute_argument)),
    ')',
  ),

  attribute_argument: $ => prec(1, choice(
    seq(field('name', $.identifier), $.operator, field('value', $.expression)),
    $.expression,
  )),

  braced_block: $ => prec.right(seq(
    '{',
    repeat(choice(
      $.key_declaration,
      $.braced_block,
      $.parenthesized_block,
      $.bracketed_block,
      $._atom,
    )),
    '}',
  )),

  parenthesized_block: $ => prec.right(seq(
    '(',
    repeat(choice(
      $.braced_block,
      $.parenthesized_block,
      $.bracketed_block,
      $._atom,
    )),
    ')',
  )),

  bracketed_block: $ => prec.right(seq(
    '[',
    repeat(choice(
      $.braced_block,
      $.parenthesized_block,
      $.bracketed_block,
      $._atom,
    )),
    ']',
  )),

  name: $ => choice(
    $.identifier,
    $.quoted_identifier,
    alias($.kw_break, $.identifier),
    alias($.kw_continue, $.identifier),
  ),

  name_or_keyword: $ => choice(
    $.name,
    $.object_keyword,
    $.metadata_keyword,
    $.property_keyword,
    $.kw_function,
    $.keyword,
  ),

  return_var_name: $ => $.name_or_keyword,

  _atom: $ => choice(
    $.string,
    $.verbatim_string,
    $.date_literal,
    $.time_literal,
    $.datetime_literal,
    $.quoted_identifier,
    $.decimal,
    $.integer,
    $.identifier,

    $.control_keyword,
    $.operator_word,
    $.object_keyword,
    $.type_keyword,
    $.metadata_keyword,
    $.property_keyword,
    $.keyword,

    $.operator,
    $.semicolon,
    $.comma,
  ),

  // The external scanner keeps keywords ASCII-only; AL identifiers may be Unicode.
  identifier: _ => /[A-Za-z_\u0080-\uFFFF][A-Za-z0-9_\u0080-\uFFFF]*/,
  decimal: _ => token(/[0-9]+\.[0-9]+/),
  integer: _ => /[0-9]+[Ll]?/,
  // AL date/time suffixes are case-insensitive, like the rest of the language.
  datetime_literal: _ => token(seq(/[0-9]{1,14}/, /[Dd]/, /[Tt]/)),
  date_literal: _ => token(seq(/[0-9]{1,8}/, /[Dd]/)),
  time_literal: _ => token(seq(/[0-9]{1,6}/, optional(seq('.', /[0-9]+/)), /[Tt]/)),

  // AL escapes a single quote by doubling it. Ordinary string literals are
  // single-line, so excluding raw newlines keeps an unterminated literal from
  // swallowing the rest of the file up to the next quote.
  string: _ => token(seq("'", repeat(choice(/[^'\r\n]/, "''")), "'")),
  // Verbatim strings deliberately keep newlines; AL allows them to span lines.
  verbatim_string: _ => token(seq("@'", repeat(choice(/[^']/, "''")), "'")),

  // AL escapes a quote in a quoted identifier by doubling it. Like strings,
  // quoted identifiers never span lines.
  quoted_identifier: _ => token(seq('"', repeat(choice(/[^"\r\n]/, '""')), '"')),

  // AL has no `#` line comments; `#` starts a preprocessor directive, which the
  // external scanner owns. Matching it here would swallow directive lines.
  //
  // Exactly three slashes start a documentation comment. The external scanner
  // splits the rest of the line into its XML parts (`scanner_scan_doc_comment`).
  // Two slashes, or four or more, start a plain comment.
  comment: $ => choice(
    token(choice(
      seq('//', /([^/\r\n][^\r\n]*)?/),
      seq('////', /[^\r\n]*/),
      seq(
        '/*',
        /[^*]*\*+([^/*][^*]*\*+)*/,
        '/'
      ),
    )),
    seq(
      alias('///', $.doc_comment_delimiter),
      repeat(choice($.doc_comment_text, $.doc_comment_tag)),
      $._doc_comment_end,
    ),
  ),

  doc_comment_tag: $ => seq(
    alias($._doc_comment_open, $.doc_comment_delimiter),
    optional($.doc_comment_name),
    repeat(choice(
      $.doc_comment_attribute,
      seq(
        alias($._doc_comment_equals, $.doc_comment_delimiter),
        // A value closes at the quote that opened it, so each quote style
        // has its own tokens.
        optional(choice(
          seq(
            alias($._doc_comment_quote_open_double, $.doc_comment_quote),
            optional(alias($._doc_comment_value_double, $.doc_comment_value)),
            optional(alias($._doc_comment_quote_close_double, $.doc_comment_quote)),
          ),
          seq(
            alias($._doc_comment_quote_open_single, $.doc_comment_quote),
            optional(alias($._doc_comment_value_single, $.doc_comment_value)),
            optional(alias($._doc_comment_quote_close_single, $.doc_comment_quote)),
          ),
        )),
      ),
    )),
    optional(alias($._doc_comment_close, $.doc_comment_delimiter)),
  ),

  // Keep legacy punctuation permissive, but split slash out so comment
  // openers are not swallowed into adjacent operators (`+//`, `://`).
  // A sign only starts an operator token, so a sign after another operator
  // is a unary sign: `X:=-1` is `:=` then `-1`, `A*-1` is `*` then `-1`, and
  // `-5..-2` is the range operator `..` followed by a unary minus.
  operator: _ => choice(
    token(/[!$%&*+\-:<=>?@^|~][!$%&*:<=>?@^|~]*(\.[!$%&*.:<=>?@^|~]*)?|\.[!$%&*.:<=>?@^|~]*/),
    token(choice('/=', '/')),
  ),

  semicolon: _ => ';',
  comma: _ => ',',
}
});
