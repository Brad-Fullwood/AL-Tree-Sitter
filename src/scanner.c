// AUTO-GENERATED - DO NOT EDIT

#include <tree_sitter/parser.h>

#ifdef __wasm__
// Zed's WASI SDK does not provide tree_sitter/alloc.h.
#include <stdlib.h>
#endif

static inline int al_tolower(int c) {
  if (c >= 'A' && c <= 'Z') return c + ('a' - 'A');
  return c;
}

static inline size_t al_strlen(const char *s) {
  size_t n = 0;
  while (s && s[n]) n++;
  return n;
}

static inline void *al_memcpy(void *dst, const void *src, size_t n) {
  char *d = (char *)dst;
  const char *s = (const char *)src;
  for (size_t i = 0; i < n; i++) d[i] = s[i];
  return dst;
}

#ifndef __wasm__
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#endif

typedef enum {
  KW_ACTION,
  KW_ACTIONREF,
  KW_ANALYSISVIEW,
  KW_ANALYSISVIEWS,
  KW_ARRAY,
  KW_ASSERTERROR,
  KW_AUDITCATEGORY,
  KW_AUTOMATION,
  KW_BEGIN,
  KW_BIGINTEGER,
  KW_BIGTEXT,
  KW_BLOB,
  KW_BOOLEAN,
  KW_BREAK,
  KW_BYTE,
  KW_CASE,
  KW_CHAR,
  KW_CLIENTTYPE,
  KW_CODE,
  KW_CODEUNIT,
  KW_COMPLETIONTRIGGERERRORLEVEL,
  KW_CONNECTIONTYPE,
  KW_CONTINUE,
  KW_CONTROLADDIN,
  KW_COOKIE,
  KW_CUSTOMACTION,
  KW_DATABASE,
  KW_DATACLASSIFICATION,
  KW_DATASCOPE,
  KW_DATASOURCECONTEXT,
  KW_DATATRANSFER,
  KW_DATE,
  KW_DATEFORMULA,
  KW_DATETIME,
  KW_DECIMAL,
  KW_DEFAULTLAYOUT,
  KW_DIALOG,
  KW_DICTIONARY,
  KW_DO,
  KW_DOTNET,
  KW_DOTNETASSEMBLY,
  KW_DOTNETTYPEDECLARATION,
  KW_DOWNTO,
  KW_DURATION,
  KW_ELSE,
  KW_END,
  KW_ENTITLEMENT,
  KW_ENUM,
  KW_ENUMEXTENSION,
  KW_ERRORINFO,
  KW_ERRORTYPE,
  KW_EVENT,
  KW_EXECUTIONCONTEXT,
  KW_EXECUTIONMODE,
  KW_EXIT,
  KW_FIELDCLASS,
  KW_FIELDREF,
  KW_FIELDTYPE,
  KW_FILE,
  KW_FILEUPLOAD,
  KW_FILEUPLOADACTION,
  KW_FILTERPAGEBUILDER,
  KW_FOR,
  KW_FOREACH,
  KW_FUNCTION,
  KW_GUID,
  KW_HTTPCLIENT,
  KW_HTTPCONTENT,
  KW_HTTPHEADERS,
  KW_HTTPREQUESTMESSAGE,
  KW_HTTPREQUESTTYPE,
  KW_HTTPRESPONSEMESSAGE,
  KW_IF,
  KW_IN,
  KW_INDATASET,
  KW_INSTREAM,
  KW_INTEGER,
  KW_INTERFACE,
  KW_INTERNAL,
  KW_ISOLATIONLEVEL,
  KW_JOKER,
  KW_JSONARRAY,
  KW_JSONOBJECT,
  KW_JSONTOKEN,
  KW_JSONVALUE,
  KW_KEYREF,
  KW_LIST,
  KW_LOCAL,
  KW_MEDIA,
  KW_MEDIASET,
  KW_MODULEDEPENDENCYINFO,
  KW_MODULEINFO,
  KW_NONE,
  KW_NOTIFICATION,
  KW_NOTIFICATIONSCOPE,
  KW_OBJECTTYPE,
  KW_OF,
  KW_OPTION,
  KW_OUTSTREAM,
  KW_PAGE,
  KW_PAGEBACKGROUNDTASKERRORLEVEL,
  KW_PAGECUSTOMIZATION,
  KW_PAGEEXTENSION,
  KW_PAGERESULT,
  KW_PAGESTYLE,
  KW_PERMISSIONSET,
  KW_PERMISSIONSETEXTENSION,
  KW_PROCEDURE,
  KW_PROFILE,
  KW_PROFILEEXTENSION,
  KW_PROGRAM,
  KW_PROTECTED,
  KW_QUERY,
  KW_RECORD,
  KW_RECORDID,
  KW_RECORDREF,
  KW_REPEAT,
  KW_REPORT,
  KW_REPORTEXTENSION,
  KW_REPORTFORMAT,
  KW_RUNONCLIENT,
  KW_SECRETTEXT,
  KW_SECURITYFILTER,
  KW_SECURITYFILTERING,
  KW_SECURITYOPERATIONRESULT,
  KW_SESSIONSETTINGS,
  KW_SUPPRESSDISPOSE,
  KW_SYSTEMACTION,
  KW_TABLE,
  KW_TABLECONNECTIONTYPE,
  KW_TABLEEXTENSION,
  KW_TABLEFILTER,
  KW_TEMPORARY,
  KW_TESTACTION,
  KW_TESTFIELD,
  KW_TESTFILTERFIELD,
  KW_TESTHTTPREQUESTMESSAGE,
  KW_TESTHTTPRESPONSEMESSAGE,
  KW_TESTPAGE,
  KW_TESTPERMISSIONS,
  KW_TESTREQUESTPAGE,
  KW_TEXT,
  KW_TEXTBUILDER,
  KW_TEXTCONST,
  KW_TEXTENCODING,
  KW_THEN,
  KW_TIME,
  KW_TO,
  KW_TRANSACTIONMODEL,
  KW_TRANSACTIONTYPE,
  KW_TRIGGER,
  KW_UNTIL,
  KW_VALUE,
  KW_VAR,
  KW_VARIANT,
  KW_VERBOSITY,
  KW_VERSION,
  KW_VIEW,
  KW_VIEWS,
  KW_WEBSERVICEACTIONCONTEXT,
  KW_WEBSERVICEACTIONRESULTCODE,
  KW_WHILE,
  KW_WITH,
  KW_WITHEVENTS,
  KW_XMLATTRIBUTE,
  KW_XMLATTRIBUTECOLLECTION,
  KW_XMLCDATA,
  KW_XMLCOMMENT,
  KW_XMLDECLARATION,
  KW_XMLDOCUMENT,
  KW_XMLDOCUMENTTYPE,
  KW_XMLELEMENT,
  KW_XMLNAMESPACEMANAGER,
  KW_XMLNAMETABLE,
  KW_XMLNODE,
  KW_XMLNODELIST,
  KW_XMLPORT,
  KW_XMLPROCESSINGINSTRUCTION,
  KW_XMLREADOPTIONS,
  KW_XMLTEXT,
  KW_XMLWRITEOPTIONS,
  OP_NOT,
  KEYWORD,
  CONTROL_KEYWORD,
  OPERATOR_WORD,
  OBJECT_KEYWORD,
  TYPE_KEYWORD,
  METADATA_KEYWORD,
  PROPERTY_KEYWORD,
  MOVEMENT_DIRECTIVE,
  SIGNED_CASE_LABEL,
  DIRECTIVE,
  INACTIVE_CODE,
  KW_KEY,
  KW_KEYS,
  VAR_ATTRIBUTE_MARKER,
  DOC_COMMENT_END,
  DOC_COMMENT_TEXT,
  DOC_COMMENT_OPEN,
  DOC_COMMENT_NAME,
  DOC_COMMENT_ATTRIBUTE,
  DOC_COMMENT_EQUALS,
  DOC_COMMENT_QUOTE_OPEN_DOUBLE,
  DOC_COMMENT_VALUE_DOUBLE,
  DOC_COMMENT_QUOTE_CLOSE_DOUBLE,
  DOC_COMMENT_QUOTE_OPEN_SINGLE,
  DOC_COMMENT_VALUE_SINGLE,
  DOC_COMMENT_QUOTE_CLOSE_SINGLE,
  DOC_COMMENT_CLOSE,

} TokenType;

// tree-sitter compiles scanner.c but not the generated lookup separately.
#include "keywords.c"

#define MAX_IF_DEPTH 64
#define MAX_DEFINES 128

// In-source #define/#undef overrides. Bounded so the serialized scanner state
// always fits TREE_SITTER_SERIALIZATION_BUFFER_SIZE:
//   1 + MAX_IF_DEPTH + 4 + 1 + MAX_SOURCE_DEFINES * (2 + MAX_SOURCE_DEFINE_LEN)
#define MAX_SOURCE_DEFINES 24
#define MAX_SOURCE_DEFINE_LEN 31

typedef struct {
  bool parent_active;
  bool branch_taken;
  bool this_active;
} IfFrame;

typedef struct {
  char name[MAX_SOURCE_DEFINE_LEN + 1];
  uint8_t len;
  bool defined;
} SourceDefine;

// Fails to compile if the bounds above could ever overflow the serialization
// buffer. tree-sitter aborts the parse when serialize() writes past it.
typedef char al_serialized_state_fits[
    (1 + MAX_IF_DEPTH + 4 + 1 + MAX_SOURCE_DEFINES * (2 + MAX_SOURCE_DEFINE_LEN))
            <= TREE_SITTER_SERIALIZATION_BUFFER_SIZE
        ? 1
        : -1];

typedef struct {
  uint8_t if_depth;
  IfFrame if_stack[MAX_IF_DEPTH];
  // #if levels nested past MAX_IF_DEPTH. They are counted, not tracked: their
  // bodies keep the active state of the deepest tracked level, and their
  // #elif, #else and #endif do not touch the tracked frames. A source holds
  // fewer than 2^32 bytes, so 32 bits count every level it can open.
  uint32_t if_overflow;

  bool default_unknown_true;

  char *defines_buf;
  const char *defines[MAX_DEFINES];
  uint16_t defines_len;

  // #define/#undef seen in the file. These shadow the project symbols so
  // `#undef` can switch off a symbol the project defines as well.
  SourceDefine source_defines[MAX_SOURCE_DEFINES];
  uint8_t source_defines_len;
} Scanner;

static char *ts_strdup(const char *s) {
  if (!s) return NULL;
  size_t n = al_strlen(s);
  char *out = (char *)malloc(n + 1);
  if (!out) return NULL;
  for (size_t i = 0; i <= n; i++) out[i] = s[i];
  return out;
}

static bool parse_bool_env(const char *s, bool default_value) {
  if (!s || !*s) return default_value;
  char normalized[6] = {0};
  size_t len = al_strlen(s);
  if (len >= sizeof(normalized)) return default_value;
  for (size_t i = 0; i < len; i++) normalized[i] = (char)al_tolower((unsigned char)s[i]);
  if (strcmp(normalized, "1") == 0 || strcmp(normalized, "true") == 0 ||
      strcmp(normalized, "yes") == 0 || strcmp(normalized, "on") == 0) return true;
  if (strcmp(normalized, "0") == 0 || strcmp(normalized, "false") == 0 ||
      strcmp(normalized, "no") == 0 || strcmp(normalized, "off") == 0) return false;
  return default_value;
}

// Preprocessor symbols of the project that owns the file being parsed, set by
// the host on the parsing thread through tree_sitter_al_set_preprocessor_symbols.
// tree-sitter creates the scanner at the start of every parse, and create()
// copies this list, so each parse sees the symbols set when it started.
#ifndef __wasm__
#if defined(_MSC_VER)
#define AL_THREAD_LOCAL __declspec(thread)
#else
#define AL_THREAD_LOCAL _Thread_local
#endif
static AL_THREAD_LOCAL char *al_thread_symbols = NULL;

// `symbols` is a list separated by whitespace, commas or semicolons. NULL or an
// empty string clears it. Returns false when the copy could not be allocated,
// in which case the list is empty.
bool tree_sitter_al_set_preprocessor_symbols(const char *symbols) {
  if (al_thread_symbols) {
    free(al_thread_symbols);
    al_thread_symbols = NULL;
  }
  if (!symbols || !*symbols) return true;
  al_thread_symbols = ts_strdup(symbols);
  return al_thread_symbols != NULL;
}
#endif

static void scanner_load_defines(Scanner *scanner) {
#ifdef __wasm__
  return;
#else
  if (!al_thread_symbols || !*al_thread_symbols) return;

  scanner->defines_buf = ts_strdup(al_thread_symbols);
  if (!scanner->defines_buf) return;

  char *p = scanner->defines_buf;
  while (*p && scanner->defines_len < MAX_DEFINES) {
    while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r' || *p == ',' || *p == ';') {
      *p = '\0';
      p++;
    }
    if (!*p) break;
    scanner->defines[scanner->defines_len++] = p;
    while (*p && *p != ' ' && *p != '\t' && *p != '\n' && *p != '\r' && *p != ',' && *p != ';') {
      *p = (char)al_tolower((unsigned char)*p);
      p++;
    }
    // Ends the symbol here. When the list is full the loop exits before the
    // next pass clears this separator, so the last symbol would run on into the rest.
    if (*p) {
      *p = '\0';
      p++;
    }
  }
#endif
}

static bool scanner_is_active(const Scanner *scanner) {
  if (!scanner) return true;
  if (scanner->if_depth == 0) return true;
  return scanner->if_stack[scanner->if_depth - 1].this_active;
}

static const SourceDefine *scanner_find_source_define(const Scanner *scanner, const char *ident,
                                                      int len) {
  if (!scanner || !ident || len <= 0) return NULL;
  for (uint8_t i = 0; i < scanner->source_defines_len; i++) {
    const SourceDefine *entry = &scanner->source_defines[i];
    if (entry->len == (uint8_t)len && strncmp(entry->name, ident, (size_t)len) == 0) return entry;
  }
  return NULL;
}

// `ident` is already lowercased by the directive scanner.
static void scanner_set_source_define(Scanner *scanner, const char *ident, int len, bool defined) {
  if (!scanner || !ident || len <= 0 || len > MAX_SOURCE_DEFINE_LEN) return;

  for (uint8_t i = 0; i < scanner->source_defines_len; i++) {
    SourceDefine *entry = &scanner->source_defines[i];
    if (entry->len == (uint8_t)len && strncmp(entry->name, ident, (size_t)len) == 0) {
      entry->defined = defined;
      return;
    }
  }

  if (scanner->source_defines_len >= MAX_SOURCE_DEFINES) return;
  SourceDefine *entry = &scanner->source_defines[scanner->source_defines_len++];
  al_memcpy(entry->name, ident, (size_t)len);
  entry->name[len] = '\0';
  entry->len = (uint8_t)len;
  entry->defined = defined;
}

typedef enum {
  SYMBOL_ABSENT,
  SYMBOL_DEFINED,
  SYMBOL_UNDEFINED,
} SymbolState;

// `#undef X` gives SYMBOL_UNDEFINED, which is false whatever the setting for
// unknown symbols. Only SYMBOL_ABSENT takes that setting.
static SymbolState scanner_symbol_state(const Scanner *scanner, const char *ident, int len) {
  if (!scanner || !ident || len <= 0) return SYMBOL_ABSENT;

  // An in-source #define/#undef wins over the project symbols.
  const SourceDefine *entry = scanner_find_source_define(scanner, ident, len);
  if (entry) return entry->defined ? SYMBOL_DEFINED : SYMBOL_UNDEFINED;

  for (uint16_t i = 0; i < scanner->defines_len; i++) {
    const char *d = scanner->defines[i];
    if (!d) continue;
    if ((int)al_strlen(d) == len && strncmp(d, ident, (size_t)len) == 0) return SYMBOL_DEFINED;
  }
  return SYMBOL_ABSENT;
}

static bool scanner_is_defined(const Scanner *scanner, const char *ident, int len) {
  return scanner_symbol_state(scanner, ident, len) == SYMBOL_DEFINED;
}

static void expr_skip_ws(const char **p) {
  while (**p == ' ' || **p == '\t') (*p)++;
}

static bool expr_match_word(const char **p, const char *word) {
  const char *s = *p;
  size_t n = al_strlen(word);
  if (strncmp(s, word, n) != 0) return false;
  char next = s[n];
  if ((next >= 'a' && next <= 'z') || (next >= '0' && next <= '9') || next == '_') return false;
  *p = s + n;
  return true;
}

static bool expr_parse_identifier(const char **p, const char **out_start, int *out_len) {
  const char *s = *p;
  char c = *s;
  if (!((c >= 'a' && c <= 'z') || c == '_')) return false;
  const char *start = s;
  s++;
  while ((*s >= 'a' && *s <= 'z') || (*s >= '0' && *s <= '9') || *s == '_') s++;
  *out_start = start;
  *out_len = (int)(s - start);
  *p = s;
  return true;
}

static bool expr_parse_number(const char **p, bool *out_value) {
  const char *s = *p;
  if (!(*s >= '0' && *s <= '9')) return false;
  unsigned long v = 0;
  while (*s >= '0' && *s <= '9') {
    v = v * 10 + (unsigned long)(*s - '0');
    s++;
  }
  *out_value = (v != 0);
  *p = s;
  return true;
}

static bool expr_parse_or(Scanner *scanner, const char **p, bool *out_value);

static bool expr_parse_primary(Scanner *scanner, const char **p, bool *out_value) {
  expr_skip_ws(p);
  if (**p == '(') {
    (*p)++;
    bool inner = false;
    if (!expr_parse_or(scanner, p, &inner)) return false;
    expr_skip_ws(p);
    if (**p == ')') (*p)++;
    *out_value = inner;
    return true;
  }

  if (expr_match_word(p, "defined")) {
    expr_skip_ws(p);
    if (**p == '(') {
      (*p)++;
      expr_skip_ws(p);
      const char *id = NULL;
      int id_len = 0;
      if (expr_parse_identifier(p, &id, &id_len)) {
        expr_skip_ws(p);
        if (**p == ')') (*p)++;
        *out_value = scanner_is_defined(scanner, id, id_len);
        return true;
      }
      return false;
    } else {
      const char *id = NULL;
      int id_len = 0;
      if (expr_parse_identifier(p, &id, &id_len)) {
        *out_value = scanner_is_defined(scanner, id, id_len);
        return true;
      }
      return false;
    }
  }

  bool num_val = false;
  if (expr_parse_number(p, &num_val)) {
    *out_value = num_val;
    return true;
  }

  const char *id = NULL;
  int id_len = 0;
  if (expr_parse_identifier(p, &id, &id_len)) {
    if (id_len == 4 && strncmp(id, "true", 4) == 0) {
      *out_value = true;
      return true;
    }
    if (id_len == 5 && strncmp(id, "false", 5) == 0) {
      *out_value = false;
      return true;
    }
    SymbolState state = scanner_symbol_state(scanner, id, id_len);
    if (state == SYMBOL_ABSENT) {
      *out_value = scanner ? scanner->default_unknown_true : true;
    } else {
      *out_value = state == SYMBOL_DEFINED;
    }
    return true;
  }

  return false;
}

static bool expr_parse_unary(Scanner *scanner, const char **p, bool *out_value) {
  expr_skip_ws(p);
  if (**p == '!') {
    (*p)++;
    bool v = false;
    if (!expr_parse_unary(scanner, p, &v)) return false;
    *out_value = !v;
    return true;
  }
  if (expr_match_word(p, "not")) {
    bool v = false;
    if (!expr_parse_unary(scanner, p, &v)) return false;
    *out_value = !v;
    return true;
  }
  return expr_parse_primary(scanner, p, out_value);
}

static bool expr_parse_and(Scanner *scanner, const char **p, bool *out_value) {
  bool left = false;
  if (!expr_parse_unary(scanner, p, &left)) return false;
  for (;;) {
    expr_skip_ws(p);
    if ((**p == '&' && (*p)[1] == '&')) {
      *p += 2;
    } else if (expr_match_word(p, "and")) {
    } else {
      break;
    }
    bool right = false;
    if (!expr_parse_unary(scanner, p, &right)) return false;
    left = left && right;
  }
  *out_value = left;
  return true;
}

static bool expr_parse_or(Scanner *scanner, const char **p, bool *out_value) {
  bool left = false;
  if (!expr_parse_and(scanner, p, &left)) return false;
  for (;;) {
    expr_skip_ws(p);
    if ((**p == '|' && (*p)[1] == '|')) {
      *p += 2;
    } else if (expr_match_word(p, "or")) {
    } else {
      break;
    }
    bool right = false;
    if (!expr_parse_and(scanner, p, &right)) return false;
    left = left || right;
  }
  *out_value = left;
  return true;
}

static bool eval_pp_expr(Scanner *scanner, const char *expr) {
  if (!expr) return true;
  const char *p = expr;
  expr_skip_ws(&p);
  if (!*p) return true;
  bool v = false;
  if (!expr_parse_or(scanner, &p, &v)) {
    // Keep malformed branches visible for parser diagnostics.
    return true;
  }
  return v;
}

// A line ends at LF, at CR (alone or before LF) and at the end of the input.
// Line tokens stop before the line end, so their text never holds it.
static bool al_at_line_end(TSLexer *lexer) {
  return lexer->lookahead == '\n' || lexer->lookahead == '\r' || lexer->eof(lexer);
}

static bool scanner_scan_directive(Scanner *scanner, TSLexer *lexer, const bool *valid_symbols) {
  if (!valid_symbols[DIRECTIVE]) return false;

  while (lexer->lookahead == ' ' || lexer->lookahead == '\t' || lexer->lookahead == '\r' || lexer->lookahead == '\n') {
    lexer->advance(lexer, true);
  }

  if (lexer->lookahead != '#') return false;

  lexer->advance(lexer, false);

  // Everything from `#` onwards belongs to the token. Skipping the interior
  // whitespace would move the token start past `#region`/`#pragma`, leaving
  // highlighting and region folding with a node that omits the directive name.
  while (lexer->lookahead == ' ' || lexer->lookahead == '\t') {
    lexer->advance(lexer, false);
  }

  char kw[32];
  int kw_len = 0;
  while (kw_len < (int)sizeof(kw) - 1) {
    int32_t c = lexer->lookahead;
    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '_') {
      kw[kw_len++] = (char)al_tolower((unsigned char)c);
      lexer->advance(lexer, false);
      continue;
    }
    break;
  }
  kw[kw_len] = '\0';

  while (lexer->lookahead == ' ' || lexer->lookahead == '\t') {
    lexer->advance(lexer, false);
  }

  char expr[512];
  int expr_len = 0;
  while (!al_at_line_end(lexer)) {
    if (expr_len < (int)sizeof(expr) - 1) {
      // A character outside ASCII becomes a byte that no identifier holds, so
      // it cannot alias an ASCII letter by truncation.
      int32_t c = lexer->lookahead;
      expr[expr_len++] = c < 0x80 ? (char)al_tolower(c) : (char)0x01;
    }
    lexer->advance(lexer, false);
  }
  expr[expr_len] = '\0';

  bool active_outer = scanner_is_active(scanner);

  if (strcmp(kw, "if") == 0) {
    if (scanner && scanner->if_depth < MAX_IF_DEPTH) {
      bool cond = eval_pp_expr(scanner, expr);
      IfFrame frame;
      frame.parent_active = active_outer;
      frame.this_active = active_outer && cond;
      frame.branch_taken = frame.this_active;
      scanner->if_stack[scanner->if_depth++] = frame;
    } else if (scanner && scanner->if_overflow < UINT32_MAX) {
      scanner->if_overflow++;
    }
  } else if (strcmp(kw, "elif") == 0) {
    if (scanner && scanner->if_overflow == 0 && scanner->if_depth > 0) {
      IfFrame *frame = &scanner->if_stack[scanner->if_depth - 1];
      if (!frame->parent_active || frame->branch_taken) {
        frame->this_active = false;
      } else {
        bool cond = eval_pp_expr(scanner, expr);
        frame->this_active = frame->parent_active && cond;
        if (frame->this_active) frame->branch_taken = true;
      }
    }
  } else if (strcmp(kw, "else") == 0) {
    if (scanner && scanner->if_overflow == 0 && scanner->if_depth > 0) {
      IfFrame *frame = &scanner->if_stack[scanner->if_depth - 1];
      if (!frame->parent_active || frame->branch_taken) {
        frame->this_active = false;
      } else {
        frame->this_active = true;
        frame->branch_taken = true;
      }
    }
  } else if (strcmp(kw, "endif") == 0) {
    if (scanner && scanner->if_overflow > 0) {
      scanner->if_overflow--;
    } else if (scanner && scanner->if_depth > 0) {
      scanner->if_depth--;
    }
  } else if (strcmp(kw, "define") == 0 || strcmp(kw, "undef") == 0) {
    // A #define inside a branch that is switched off must not take effect.
    if (scanner && active_outer) {
      const char *p = expr;
      const char *id = NULL;
      int id_len = 0;
      expr_skip_ws(&p);
      if (expr_parse_identifier(&p, &id, &id_len)) {
        scanner_set_source_define(scanner, id, id_len, strcmp(kw, "define") == 0);
      }
    }
  }

  lexer->mark_end(lexer);
  lexer->result_symbol = DIRECTIVE;
  return true;
}

static bool scanner_scan_inactive_code(Scanner *scanner, TSLexer *lexer, const bool *valid_symbols) {
  if (!valid_symbols[INACTIVE_CODE]) return false;
  if (scanner_is_active(scanner)) return false;

  // Stop before the next directive line.
  bool consumed = false;
  while (!al_at_line_end(lexer)) {
    lexer->advance(lexer, false);
    consumed = true;
  }
  if (!consumed) return false;

  lexer->mark_end(lexer);
  lexer->result_symbol = INACTIVE_CODE;
  return true;
}

void *tree_sitter_al_external_scanner_create() {
  Scanner *scanner = (Scanner *)calloc(1, sizeof(Scanner));
  if (!scanner) return NULL;
#ifdef __wasm__
  // Unknown symbols are false so `#if not CLEANxx` branches remain visible.
  scanner->default_unknown_true = false;
#else
  scanner->default_unknown_true = parse_bool_env(getenv("AL_TS_UNKNOWN_TRUE"), false);
#endif
  scanner_load_defines(scanner);
  return scanner;
}

void tree_sitter_al_external_scanner_destroy(void *payload) {
  Scanner *scanner = (Scanner *)payload;
  if (!scanner) return;
  if (scanner->defines_buf) free(scanner->defines_buf);
  free(scanner);
}

unsigned tree_sitter_al_external_scanner_serialize(void *payload, char *buffer) {
  Scanner *scanner = (Scanner *)payload;
  if (!scanner) return 0;

  unsigned size = 0;
  buffer[size++] = (char)scanner->if_depth;
  for (uint8_t i = 0; i < scanner->if_depth && size < TREE_SITTER_SERIALIZATION_BUFFER_SIZE; i++) {
    uint8_t bits = 0;
    if (scanner->if_stack[i].parent_active) bits |= 0x01;
    if (scanner->if_stack[i].branch_taken)  bits |= 0x02;
    if (scanner->if_stack[i].this_active)   bits |= 0x04;
    buffer[size++] = (char)bits;
  }
  for (unsigned shift = 0; shift < 32; shift += 8) {
    buffer[size++] = (char)((scanner->if_overflow >> shift) & 0xFF);
  }

  // In-source defines must survive GLR forks and incremental re-lexing, so they
  // are part of the serialized state rather than payload-only scratch.
  unsigned count_at = size;
  buffer[size++] = 0;
  uint8_t written = 0;
  for (uint8_t i = 0; i < scanner->source_defines_len; i++) {
    const SourceDefine *entry = &scanner->source_defines[i];
    unsigned needed = 2u + entry->len;
    if (size + needed > TREE_SITTER_SERIALIZATION_BUFFER_SIZE) break;
    buffer[size++] = (char)entry->len;
    buffer[size++] = (char)(entry->defined ? 1 : 0);
    al_memcpy(buffer + size, entry->name, entry->len);
    size += entry->len;
    written++;
  }
  buffer[count_at] = (char)written;

  return size;
}

void tree_sitter_al_external_scanner_deserialize(void *payload, const char *buffer, unsigned length) {
  Scanner *scanner = (Scanner *)payload;
  if (!scanner) return;

  scanner->if_depth = 0;
  scanner->if_overflow = 0;
  scanner->source_defines_len = 0;
  if (!buffer || length == 0) return;

  uint8_t depth = (uint8_t)buffer[0];
  if (depth > MAX_IF_DEPTH) depth = MAX_IF_DEPTH;
  if ((unsigned)(1 + depth) > length) depth = (uint8_t)(length > 1 ? (length - 1) : 0);

  scanner->if_depth = depth;
  for (uint8_t i = 0; i < depth; i++) {
    uint8_t bits = (uint8_t)buffer[1 + i];
    scanner->if_stack[i].parent_active = (bits & 0x01) != 0;
    scanner->if_stack[i].branch_taken  = (bits & 0x02) != 0;
    scanner->if_stack[i].this_active   = (bits & 0x04) != 0;
  }

  unsigned offset = 1u + depth;
  if (offset + 4u > length) return;
  uint32_t overflow = 0;
  for (unsigned shift = 0; shift < 32; shift += 8) {
    overflow |= (uint32_t)(uint8_t)buffer[offset++] << shift;
  }
  scanner->if_overflow = overflow;
  if (offset >= length) return;
  uint8_t count = (uint8_t)buffer[offset++];
  for (uint8_t i = 0; i < count && i < MAX_SOURCE_DEFINES; i++) {
    if (offset + 2u > length) break;
    uint8_t len = (uint8_t)buffer[offset];
    bool defined = buffer[offset + 1] != 0;
    offset += 2u;
    if (len > MAX_SOURCE_DEFINE_LEN || offset + len > length) break;
    SourceDefine *entry = &scanner->source_defines[scanner->source_defines_len++];
    al_memcpy(entry->name, buffer + offset, len);
    entry->name[len] = '\0';
    entry->len = len;
    entry->defined = defined;
    offset += len;
  }
}

// Advances over whitespace and comments without extending the current token.
// Callers must have already marked the token end.
static void al_skip_trivia(TSLexer *lexer) {
  for (;;) {
    while (lexer->lookahead == ' ' || lexer->lookahead == '\t' || lexer->lookahead == '\r' ||
           lexer->lookahead == '\n' || lexer->lookahead == 0xFEFF) {
      lexer->advance(lexer, false);
    }
    if (lexer->lookahead != '/') return;

    lexer->advance(lexer, false);
    if (lexer->lookahead == '/') {
      while (lexer->lookahead != 0 && lexer->lookahead != '\n' && lexer->lookahead != '\r') {
        lexer->advance(lexer, false);
      }
      continue;
    }
    if (lexer->lookahead == '*') {
      lexer->advance(lexer, false);
      int32_t previous = 0;
      while (lexer->lookahead != 0 && !(previous == '*' && lexer->lookahead == '/')) {
        previous = lexer->lookahead;
        lexer->advance(lexer, false);
      }
      if (lexer->lookahead == '/') lexer->advance(lexer, false);
      continue;
    }
    // A bare slash is neither whitespace nor a comment opener.
    return;
  }
}

// Next non-trivia character after the current token. `scan_word` has already
// marked the token end, so reading ahead here does not extend it.
static int32_t al_peek_significant(TSLexer *lexer) {
  al_skip_trivia(lexer);
  return lexer->lookahead;
}

// The same characters as the `identifier` rule of grammar.js:
// [A-Za-z_\u0080-\uFFFF] to start, digits as well after that.
static bool al_is_word_start(int32_t c) {
  return c == '_' || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= 0x80 && c <= 0xFFFF);
}

static bool al_is_word_char(int32_t c) {
  return al_is_word_start(c) || (c >= '0' && c <= '9');
}

// Consumes one AL name: a bare identifier or a "quoted identifier".
static bool al_skip_name(TSLexer *lexer) {
  if (lexer->lookahead == '"') {
    lexer->advance(lexer, false);
    for (;;) {
      if (lexer->lookahead == 0 || lexer->lookahead == '\n' || lexer->lookahead == '\r') return false;
      if (lexer->lookahead == '"') {
        lexer->advance(lexer, false);
        // A doubled quote is an escape, so the name continues.
        if (lexer->lookahead != '"') return true;
      }
      lexer->advance(lexer, false);
    }
  }

  if (!al_is_word_start(lexer->lookahead)) return false;
  while (al_is_word_char(lexer->lookahead)) lexer->advance(lexer, false);
  return true;
}

// Decides whether a `[` opens an attribute on a global variable or an attribute
// on the member that follows the var section. LR(1) cannot tell the two apart at
// the bracket, so the scanner reads ahead over the balanced `[...]` groups and
// looks at what comes next: a name list terminated by `:` is a variable
// declaration and the section continues; anything else (`procedure`, `local`,
// `trigger`, ...) means the attribute belongs to the next member.
//
// The token is zero width: it only steers the parser, and the `[` is still
// consumed by the ordinary `attribute` rule.
static bool scanner_scan_var_attribute_marker(TSLexer *lexer, const bool *valid_symbols,
                                              bool *consumed) {
  if (!valid_symbols[VAR_ATTRIBUTE_MARKER]) return false;

  while (lexer->lookahead == ' ' || lexer->lookahead == '\t' || lexer->lookahead == '\r' ||
         lexer->lookahead == '\n' || lexer->lookahead == 0xFEFF) {
    lexer->advance(lexer, true);
  }
  if (lexer->lookahead != '[') return false;
  // From here the lexer reads ahead, so a false result must end the whole scan.
  *consumed = true;

  // Everything past this point is lookahead only.
  lexer->mark_end(lexer);

  while (lexer->lookahead == '[') {
    unsigned depth = 0;
    do {
      if (lexer->lookahead == 0) return false;
      // A bracket or quote inside a comment or a string argument is text, not
      // structure: `[Obsolete(/* ] */ 'gone')]` must not close the group early.
      if (lexer->lookahead == '/') {
        al_skip_trivia(lexer);
        continue;
      }
      if (lexer->lookahead == '"' || lexer->lookahead == '\'') {
        int32_t quote = lexer->lookahead;
        lexer->advance(lexer, false);
        while (lexer->lookahead != 0 && lexer->lookahead != quote) lexer->advance(lexer, false);
        if (lexer->lookahead == 0) return false;
        lexer->advance(lexer, false);
        continue;
      }
      if (lexer->lookahead == '[') depth++;
      if (lexer->lookahead == ']') depth--;
      lexer->advance(lexer, false);
    } while (depth > 0);
    al_skip_trivia(lexer);
  }

  // `Name`, `Name, Other`, or `"Quoted Name"` followed by the `:` separator.
  for (;;) {
    if (!al_skip_name(lexer)) return false;
    al_skip_trivia(lexer);
    if (lexer->lookahead != ',') break;
    lexer->advance(lexer, false);
    al_skip_trivia(lexer);
  }

  if (lexer->lookahead != ':') return false;
  lexer->advance(lexer, false);
  // `:=` is an assignment, not a declaration separator.
  if (lexer->lookahead == '=') return false;

  lexer->result_symbol = VAR_ATTRIBUTE_MARKER;
  return true;
}

static bool al_is_doc_name_start(int32_t c) {
  return c == '_' || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c > 127;
}

static bool al_is_doc_name_part(int32_t c) {
  return al_is_doc_name_start(c) || (c >= '0' && c <= '9') || c == ':' || c == '.' || c == '-';
}

// The parts of a `///` documentation comment after the slashes, split the way
// Microsoft's server colors them: text, the brackets `<`, `</`, `>` and `/>`,
// a tag name, attribute names, `=`, quotes and a quoted value. The comment
// ends with a zero-width token at the line break or the end of the file.
//
// The end token is valid in every state inside a documentation comment, so it
// marks being inside one, and `*inside` tells the caller to stop scanning.
// Error recovery marks every symbol valid, `KW_BEGIN` among them, and must not
// produce these tokens.
static bool scanner_scan_doc_comment(TSLexer *lexer, const bool *valid_symbols, bool *inside) {
  if (!valid_symbols[DOC_COMMENT_END] || valid_symbols[KW_BEGIN]) return false;
  *inside = true;

  // A value runs to the quote that opened it, which the parser state names,
  // or to the line end. The other quote is part of the value.
  if (valid_symbols[DOC_COMMENT_VALUE_DOUBLE] || valid_symbols[DOC_COMMENT_VALUE_SINGLE]) {
    bool is_double = valid_symbols[DOC_COMMENT_VALUE_DOUBLE];
    int32_t quote = is_double ? '"' : '\'';
    if (lexer->lookahead != quote && !al_at_line_end(lexer)) {
      while (lexer->lookahead != quote && !al_at_line_end(lexer)) {
        lexer->advance(lexer, false);
      }
      lexer->mark_end(lexer);
      lexer->result_symbol = is_double ? DOC_COMMENT_VALUE_DOUBLE : DOC_COMMENT_VALUE_SINGLE;
      return true;
    }
  }

  // Outside a tag, spaces belong to the text that follows them, as in
  // Microsoft's tokens, and spaces before a tag are text of their own.
  if (!valid_symbols[DOC_COMMENT_CLOSE] && valid_symbols[DOC_COMMENT_TEXT] &&
      (lexer->lookahead == ' ' || lexer->lookahead == '\t')) {
    while (lexer->lookahead != '<' && lexer->lookahead != '\n' && lexer->lookahead != '\r' &&
           !lexer->eof(lexer)) {
      lexer->advance(lexer, false);
    }
    lexer->mark_end(lexer);
    lexer->result_symbol = DOC_COMMENT_TEXT;
    return true;
  }

  while (lexer->lookahead == ' ' || lexer->lookahead == '\t') {
    lexer->advance(lexer, true);
  }
  int32_t c = lexer->lookahead;

  if (c == '\n' || c == '\r' || lexer->eof(lexer)) {
    lexer->mark_end(lexer);
    lexer->result_symbol = DOC_COMMENT_END;
    return true;
  }
  if (c == '"' &&
      (valid_symbols[DOC_COMMENT_QUOTE_CLOSE_DOUBLE] || valid_symbols[DOC_COMMENT_QUOTE_OPEN_DOUBLE])) {
    lexer->advance(lexer, false);
    lexer->mark_end(lexer);
    lexer->result_symbol = valid_symbols[DOC_COMMENT_QUOTE_CLOSE_DOUBLE]
                               ? DOC_COMMENT_QUOTE_CLOSE_DOUBLE
                               : DOC_COMMENT_QUOTE_OPEN_DOUBLE;
    return true;
  }
  if (c == '\'' &&
      (valid_symbols[DOC_COMMENT_QUOTE_CLOSE_SINGLE] || valid_symbols[DOC_COMMENT_QUOTE_OPEN_SINGLE])) {
    lexer->advance(lexer, false);
    lexer->mark_end(lexer);
    lexer->result_symbol = valid_symbols[DOC_COMMENT_QUOTE_CLOSE_SINGLE]
                               ? DOC_COMMENT_QUOTE_CLOSE_SINGLE
                               : DOC_COMMENT_QUOTE_OPEN_SINGLE;
    return true;
  }
  if (c == '=' && valid_symbols[DOC_COMMENT_EQUALS]) {
    lexer->advance(lexer, false);
    lexer->mark_end(lexer);
    lexer->result_symbol = DOC_COMMENT_EQUALS;
    return true;
  }
  if (c == '>' && valid_symbols[DOC_COMMENT_CLOSE]) {
    lexer->advance(lexer, false);
    lexer->mark_end(lexer);
    lexer->result_symbol = DOC_COMMENT_CLOSE;
    return true;
  }
  if (c == '/' && valid_symbols[DOC_COMMENT_CLOSE]) {
    lexer->advance(lexer, false);
    if (lexer->lookahead == '>') {
      lexer->advance(lexer, false);
      lexer->mark_end(lexer);
      lexer->result_symbol = DOC_COMMENT_CLOSE;
      return true;
    }
    // A slash that does not close the tag starts text.
    if (!valid_symbols[DOC_COMMENT_TEXT]) return false;
    while (lexer->lookahead != '<' && lexer->lookahead != '\n' && lexer->lookahead != '\r' &&
           !lexer->eof(lexer)) {
      lexer->advance(lexer, false);
    }
    lexer->mark_end(lexer);
    lexer->result_symbol = DOC_COMMENT_TEXT;
    return true;
  }
  if (al_is_doc_name_start(c) &&
      (valid_symbols[DOC_COMMENT_NAME] || valid_symbols[DOC_COMMENT_ATTRIBUTE])) {
    while (al_is_doc_name_part(lexer->lookahead)) {
      lexer->advance(lexer, false);
    }
    lexer->mark_end(lexer);
    lexer->result_symbol =
        valid_symbols[DOC_COMMENT_NAME] ? DOC_COMMENT_NAME : DOC_COMMENT_ATTRIBUTE;
    return true;
  }
  if (c == '<' && valid_symbols[DOC_COMMENT_OPEN]) {
    lexer->advance(lexer, false);
    if (lexer->lookahead == '/') lexer->advance(lexer, false);
    lexer->mark_end(lexer);
    lexer->result_symbol = DOC_COMMENT_OPEN;
    return true;
  }
  // Text runs to the next tag or the line break. Inside a tag, any character
  // the tag rules do not take ends the tag and starts text.
  if (c != '<' && valid_symbols[DOC_COMMENT_TEXT]) {
    while (lexer->lookahead != '<' && lexer->lookahead != '\n' && lexer->lookahead != '\r' &&
           !lexer->eof(lexer)) {
      lexer->advance(lexer, false);
    }
    lexer->mark_end(lexer);
    lexer->result_symbol = DOC_COMMENT_TEXT;
    return true;
  }
  return false;
}

static bool scan_word(TSLexer *lexer, char *out, int out_cap) {
  // Treat a UTF-8 BOM as leading whitespace. Some legacy sources contain
  // more than one BOM, and the keyword scanner must skip each one.
  while (lexer->lookahead == ' ' || lexer->lookahead == '\t' || lexer->lookahead == '\r' || lexer->lookahead == '\n' || lexer->lookahead == 0xFEFF) {
    lexer->advance(lexer, true);
  }

  int32_t c = lexer->lookahead;
  if (!(c == '_' || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))) {
    return false;
  }

  int len = 0;
  while (len < out_cap - 1) {
    int32_t ch = lexer->lookahead;
    if (ch == '_' ||
        (ch >= 'A' && ch <= 'Z') ||
        (ch >= 'a' && ch <= 'z') ||
        (ch >= '0' && ch <= '9')) {
      out[len++] = (char)al_tolower((unsigned char)ch);
      lexer->advance(lexer, false);
      continue;
    }
    break;
  }
  out[len] = '\0';
  // `Textänderung` or a name longer than `out` is one identifier, which the
  // grammar's own lexer reads. A keyword ends only where the identifier does.
  if (al_is_word_char(lexer->lookahead)) return false;
  lexer->mark_end(lexer);
  return true;
}

bool tree_sitter_al_external_scanner_scan(void *payload, TSLexer *lexer, const bool *valid_symbols) {
  Scanner *scanner = (Scanner *)payload;

  if (!valid_symbols[KW_ACTION] &&
      !valid_symbols[KW_ACTIONREF] &&
      !valid_symbols[KW_ANALYSISVIEW] &&
      !valid_symbols[KW_ANALYSISVIEWS] &&
      !valid_symbols[KW_ARRAY] &&
      !valid_symbols[KW_ASSERTERROR] &&
      !valid_symbols[KW_AUDITCATEGORY] &&
      !valid_symbols[KW_AUTOMATION] &&
      !valid_symbols[KW_BEGIN] &&
      !valid_symbols[KW_BIGINTEGER] &&
      !valid_symbols[KW_BIGTEXT] &&
      !valid_symbols[KW_BLOB] &&
      !valid_symbols[KW_BOOLEAN] &&
      !valid_symbols[KW_BREAK] &&
      !valid_symbols[KW_BYTE] &&
      !valid_symbols[KW_CASE] &&
      !valid_symbols[KW_CHAR] &&
      !valid_symbols[KW_CLIENTTYPE] &&
      !valid_symbols[KW_CODE] &&
      !valid_symbols[KW_CODEUNIT] &&
      !valid_symbols[KW_COMPLETIONTRIGGERERRORLEVEL] &&
      !valid_symbols[KW_CONNECTIONTYPE] &&
      !valid_symbols[KW_CONTINUE] &&
      !valid_symbols[KW_CONTROLADDIN] &&
      !valid_symbols[KW_COOKIE] &&
      !valid_symbols[KW_CUSTOMACTION] &&
      !valid_symbols[KW_DATABASE] &&
      !valid_symbols[KW_DATACLASSIFICATION] &&
      !valid_symbols[KW_DATASCOPE] &&
      !valid_symbols[KW_DATASOURCECONTEXT] &&
      !valid_symbols[KW_DATATRANSFER] &&
      !valid_symbols[KW_DATE] &&
      !valid_symbols[KW_DATEFORMULA] &&
      !valid_symbols[KW_DATETIME] &&
      !valid_symbols[KW_DECIMAL] &&
      !valid_symbols[KW_DEFAULTLAYOUT] &&
      !valid_symbols[KW_DIALOG] &&
      !valid_symbols[KW_DICTIONARY] &&
      !valid_symbols[KW_DO] &&
      !valid_symbols[KW_DOTNET] &&
      !valid_symbols[KW_DOTNETASSEMBLY] &&
      !valid_symbols[KW_DOTNETTYPEDECLARATION] &&
      !valid_symbols[KW_DOWNTO] &&
      !valid_symbols[KW_DURATION] &&
      !valid_symbols[KW_ELSE] &&
      !valid_symbols[KW_END] &&
      !valid_symbols[KW_ENTITLEMENT] &&
      !valid_symbols[KW_ENUM] &&
      !valid_symbols[KW_ENUMEXTENSION] &&
      !valid_symbols[KW_ERRORINFO] &&
      !valid_symbols[KW_ERRORTYPE] &&
      !valid_symbols[KW_EVENT] &&
      !valid_symbols[KW_EXECUTIONCONTEXT] &&
      !valid_symbols[KW_EXECUTIONMODE] &&
      !valid_symbols[KW_EXIT] &&
      !valid_symbols[KW_FIELDCLASS] &&
      !valid_symbols[KW_FIELDREF] &&
      !valid_symbols[KW_FIELDTYPE] &&
      !valid_symbols[KW_FILE] &&
      !valid_symbols[KW_FILEUPLOAD] &&
      !valid_symbols[KW_FILEUPLOADACTION] &&
      !valid_symbols[KW_FILTERPAGEBUILDER] &&
      !valid_symbols[KW_FOR] &&
      !valid_symbols[KW_FOREACH] &&
      !valid_symbols[KW_FUNCTION] &&
      !valid_symbols[KW_GUID] &&
      !valid_symbols[KW_HTTPCLIENT] &&
      !valid_symbols[KW_HTTPCONTENT] &&
      !valid_symbols[KW_HTTPHEADERS] &&
      !valid_symbols[KW_HTTPREQUESTMESSAGE] &&
      !valid_symbols[KW_HTTPREQUESTTYPE] &&
      !valid_symbols[KW_HTTPRESPONSEMESSAGE] &&
      !valid_symbols[KW_IF] &&
      !valid_symbols[KW_IN] &&
      !valid_symbols[KW_INDATASET] &&
      !valid_symbols[KW_INSTREAM] &&
      !valid_symbols[KW_INTEGER] &&
      !valid_symbols[KW_INTERFACE] &&
      !valid_symbols[KW_INTERNAL] &&
      !valid_symbols[KW_ISOLATIONLEVEL] &&
      !valid_symbols[KW_JOKER] &&
      !valid_symbols[KW_JSONARRAY] &&
      !valid_symbols[KW_JSONOBJECT] &&
      !valid_symbols[KW_JSONTOKEN] &&
      !valid_symbols[KW_JSONVALUE] &&
      !valid_symbols[KW_KEYREF] &&
      !valid_symbols[KW_LIST] &&
      !valid_symbols[KW_LOCAL] &&
      !valid_symbols[KW_MEDIA] &&
      !valid_symbols[KW_MEDIASET] &&
      !valid_symbols[KW_MODULEDEPENDENCYINFO] &&
      !valid_symbols[KW_MODULEINFO] &&
      !valid_symbols[KW_NONE] &&
      !valid_symbols[KW_NOTIFICATION] &&
      !valid_symbols[KW_NOTIFICATIONSCOPE] &&
      !valid_symbols[KW_OBJECTTYPE] &&
      !valid_symbols[KW_OF] &&
      !valid_symbols[KW_OPTION] &&
      !valid_symbols[KW_OUTSTREAM] &&
      !valid_symbols[KW_PAGE] &&
      !valid_symbols[KW_PAGEBACKGROUNDTASKERRORLEVEL] &&
      !valid_symbols[KW_PAGECUSTOMIZATION] &&
      !valid_symbols[KW_PAGEEXTENSION] &&
      !valid_symbols[KW_PAGERESULT] &&
      !valid_symbols[KW_PAGESTYLE] &&
      !valid_symbols[KW_PERMISSIONSET] &&
      !valid_symbols[KW_PERMISSIONSETEXTENSION] &&
      !valid_symbols[KW_PROCEDURE] &&
      !valid_symbols[KW_PROFILE] &&
      !valid_symbols[KW_PROFILEEXTENSION] &&
      !valid_symbols[KW_PROGRAM] &&
      !valid_symbols[KW_PROTECTED] &&
      !valid_symbols[KW_QUERY] &&
      !valid_symbols[KW_RECORD] &&
      !valid_symbols[KW_RECORDID] &&
      !valid_symbols[KW_RECORDREF] &&
      !valid_symbols[KW_REPEAT] &&
      !valid_symbols[KW_REPORT] &&
      !valid_symbols[KW_REPORTEXTENSION] &&
      !valid_symbols[KW_REPORTFORMAT] &&
      !valid_symbols[KW_RUNONCLIENT] &&
      !valid_symbols[KW_SECRETTEXT] &&
      !valid_symbols[KW_SECURITYFILTER] &&
      !valid_symbols[KW_SECURITYFILTERING] &&
      !valid_symbols[KW_SECURITYOPERATIONRESULT] &&
      !valid_symbols[KW_SESSIONSETTINGS] &&
      !valid_symbols[KW_SUPPRESSDISPOSE] &&
      !valid_symbols[KW_SYSTEMACTION] &&
      !valid_symbols[KW_TABLE] &&
      !valid_symbols[KW_TABLECONNECTIONTYPE] &&
      !valid_symbols[KW_TABLEEXTENSION] &&
      !valid_symbols[KW_TABLEFILTER] &&
      !valid_symbols[KW_TEMPORARY] &&
      !valid_symbols[KW_TESTACTION] &&
      !valid_symbols[KW_TESTFIELD] &&
      !valid_symbols[KW_TESTFILTERFIELD] &&
      !valid_symbols[KW_TESTHTTPREQUESTMESSAGE] &&
      !valid_symbols[KW_TESTHTTPRESPONSEMESSAGE] &&
      !valid_symbols[KW_TESTPAGE] &&
      !valid_symbols[KW_TESTPERMISSIONS] &&
      !valid_symbols[KW_TESTREQUESTPAGE] &&
      !valid_symbols[KW_TEXT] &&
      !valid_symbols[KW_TEXTBUILDER] &&
      !valid_symbols[KW_TEXTCONST] &&
      !valid_symbols[KW_TEXTENCODING] &&
      !valid_symbols[KW_THEN] &&
      !valid_symbols[KW_TIME] &&
      !valid_symbols[KW_TO] &&
      !valid_symbols[KW_TRANSACTIONMODEL] &&
      !valid_symbols[KW_TRANSACTIONTYPE] &&
      !valid_symbols[KW_TRIGGER] &&
      !valid_symbols[KW_UNTIL] &&
      !valid_symbols[KW_VALUE] &&
      !valid_symbols[KW_VAR] &&
      !valid_symbols[KW_VARIANT] &&
      !valid_symbols[KW_VERBOSITY] &&
      !valid_symbols[KW_VERSION] &&
      !valid_symbols[KW_VIEW] &&
      !valid_symbols[KW_VIEWS] &&
      !valid_symbols[KW_WEBSERVICEACTIONCONTEXT] &&
      !valid_symbols[KW_WEBSERVICEACTIONRESULTCODE] &&
      !valid_symbols[KW_WHILE] &&
      !valid_symbols[KW_WITH] &&
      !valid_symbols[KW_WITHEVENTS] &&
      !valid_symbols[KW_XMLATTRIBUTE] &&
      !valid_symbols[KW_XMLATTRIBUTECOLLECTION] &&
      !valid_symbols[KW_XMLCDATA] &&
      !valid_symbols[KW_XMLCOMMENT] &&
      !valid_symbols[KW_XMLDECLARATION] &&
      !valid_symbols[KW_XMLDOCUMENT] &&
      !valid_symbols[KW_XMLDOCUMENTTYPE] &&
      !valid_symbols[KW_XMLELEMENT] &&
      !valid_symbols[KW_XMLNAMESPACEMANAGER] &&
      !valid_symbols[KW_XMLNAMETABLE] &&
      !valid_symbols[KW_XMLNODE] &&
      !valid_symbols[KW_XMLNODELIST] &&
      !valid_symbols[KW_XMLPORT] &&
      !valid_symbols[KW_XMLPROCESSINGINSTRUCTION] &&
      !valid_symbols[KW_XMLREADOPTIONS] &&
      !valid_symbols[KW_XMLTEXT] &&
      !valid_symbols[KW_XMLWRITEOPTIONS] &&
      !valid_symbols[OP_NOT] &&
      !valid_symbols[KEYWORD] &&
      !valid_symbols[CONTROL_KEYWORD] &&
      !valid_symbols[OPERATOR_WORD] &&
      !valid_symbols[OBJECT_KEYWORD] &&
      !valid_symbols[TYPE_KEYWORD] &&
      !valid_symbols[METADATA_KEYWORD] &&
      !valid_symbols[PROPERTY_KEYWORD] &&
      !valid_symbols[MOVEMENT_DIRECTIVE] &&
      !valid_symbols[SIGNED_CASE_LABEL] &&
      !valid_symbols[DIRECTIVE] &&
      !valid_symbols[INACTIVE_CODE] &&
      !valid_symbols[KW_KEY] &&
      !valid_symbols[KW_KEYS] &&
      !valid_symbols[VAR_ATTRIBUTE_MARKER] &&
      !valid_symbols[DOC_COMMENT_END] &&
      !valid_symbols[DOC_COMMENT_TEXT] &&
      !valid_symbols[DOC_COMMENT_OPEN] &&
      !valid_symbols[DOC_COMMENT_NAME] &&
      !valid_symbols[DOC_COMMENT_ATTRIBUTE] &&
      !valid_symbols[DOC_COMMENT_EQUALS] &&
      !valid_symbols[DOC_COMMENT_QUOTE_OPEN_DOUBLE] &&
      !valid_symbols[DOC_COMMENT_VALUE_DOUBLE] &&
      !valid_symbols[DOC_COMMENT_QUOTE_CLOSE_DOUBLE] &&
      !valid_symbols[DOC_COMMENT_QUOTE_OPEN_SINGLE] &&
      !valid_symbols[DOC_COMMENT_VALUE_SINGLE] &&
      !valid_symbols[DOC_COMMENT_QUOTE_CLOSE_SINGLE] &&
      !valid_symbols[DOC_COMMENT_CLOSE]) {
    return false;
  }


  bool in_doc_comment = false;
  if (scanner_scan_doc_comment(lexer, valid_symbols, &in_doc_comment)) {
    return true;
  }
  if (in_doc_comment) {
    return false;
  }

  if (scanner_scan_directive(scanner, lexer, valid_symbols)) {
    return true;
  }
  if (scanner_scan_inactive_code(scanner, lexer, valid_symbols)) {
    return true;
  }


  bool marker_consumed = false;
  if (scanner_scan_var_attribute_marker(lexer, valid_symbols, &marker_consumed)) {
    return true;
  }
  // The marker lookahead read past `[...]` and the word after it. Scanning on
  // from there would lex `[Attr] local procedure` as one keyword token.
  if (marker_consumed) {
    return false;
  }

  // A case label with a leading minus is one token: `-1`, `- 2`, `-Limit`,
  // `-Level::Gold.AsInteger()`, or the `-5` of a range `-5..-2`. When a
  // binary operator is also valid here, the case arm before this point has
  // no semicolon and the minus is a subtraction (`Y := A -1;`). The AL
  // compiler reads it the same way.
  if (valid_symbols[SIGNED_CASE_LABEL] && !valid_symbols[OPERATOR_WORD] && lexer->lookahead == '-') {
    lexer->advance(lexer, false);
    while (lexer->lookahead == ' ' || lexer->lookahead == '\t' || lexer->lookahead == '\r' ||
           lexer->lookahead == '\n') {
      lexer->advance(lexer, false);
    }
    bool consumed = false;
    int32_t quote = 0;
    int depth = 0;
    for (;;) {
      int32_t c = lexer->lookahead;
      if (c == 0) break;
      if (quote != 0) {
        // A quoted name or a string ends on its line.
        if (c == '\n' || c == '\r') break;
        if (c == quote) quote = 0;
      } else if (c == '"' || c == '\'') {
        quote = c;
      } else if (c == '(' || c == '[') {
        depth++;
      } else if (c == ')' || c == ']') {
        if (depth == 0) break;
        depth--;
      } else if (c == ';') {
        break;
      } else if (depth == 0) {
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == ',' || c == '<' ||
            c == '>' || c == '=' || c == '+' || c == '-' || c == '*' || c == '/') {
          break;
        }
        // `::` belongs to the label. A single `:` ends it, and so does the
        // `..` of a range. The token end stays before the character read here.
        if (c == ':' || c == '.') {
          lexer->advance(lexer, false);
          if (c == ':' && lexer->lookahead != ':') break;
          if (c == '.' && lexer->lookahead == '.') break;
          if (c == ':') lexer->advance(lexer, false);
          lexer->mark_end(lexer);
          consumed = true;
          continue;
        }
      }
      lexer->advance(lexer, false);
      lexer->mark_end(lexer);
      consumed = true;
    }
    // Only the minus was read, so there is no label here.
    if (!consumed) return false;
    lexer->result_symbol = SIGNED_CASE_LABEL;
    return true;
  }

  char word[256];
  if (!scan_word(lexer, word, (int)sizeof(word))) {
    return false;
  }

  // Some words occur in multiple categories, so only return a valid category.
  TokenType specific;
  if (al_lookup_control_kw_token(word, &specific) && valid_symbols[specific]) {
    lexer->result_symbol = specific;
    return true;
  }

  if (al_lookup_operator_word_token(word, &specific) && valid_symbols[specific]) {
    lexer->result_symbol = specific;
    return true;
  }

  if (valid_symbols[CONTROL_KEYWORD] && is_al_control_keyword(word)) {
    lexer->result_symbol = CONTROL_KEYWORD;
    return true;
  }
  if (valid_symbols[OPERATOR_WORD] && is_al_operator_word_keyword(word)) {
    lexer->result_symbol = OPERATOR_WORD;
    return true;
  }
  if (valid_symbols[OBJECT_KEYWORD] && is_al_object_keyword(word)) {
    lexer->result_symbol = OBJECT_KEYWORD;
    return true;
  }
  if (valid_symbols[TYPE_KEYWORD] && is_al_type_keyword(word)) {
    lexer->result_symbol = TYPE_KEYWORD;
    return true;
  }
  if (valid_symbols[MOVEMENT_DIRECTIVE]
      && (!strcmp(word, "moveafter") || !strcmp(word, "movebefore")
          || !strcmp(word, "movefirst") || !strcmp(word, "movelast"))) {
    lexer->result_symbol = MOVEMENT_DIRECTIVE;
    return true;
  }
  // `key`/`keys` stay ordinary metadata keywords unless the punctuation that
  // opens a keys block or a key declaration follows, so `Keys := ...` and a
  // `Key = ...` property keep their existing classification.
  if (valid_symbols[KW_KEYS] && !strcmp(word, "keys") && al_peek_significant(lexer) == '{') {
    lexer->result_symbol = KW_KEYS;
    return true;
  }
  if (valid_symbols[KW_KEY] && !strcmp(word, "key") && al_peek_significant(lexer) == '(') {
    lexer->result_symbol = KW_KEY;
    return true;
  }
  if (valid_symbols[METADATA_KEYWORD] && is_al_metadata_keyword(word)) {
    lexer->result_symbol = METADATA_KEYWORD;
    return true;
  }
  if (valid_symbols[PROPERTY_KEYWORD] && is_al_property_keyword(word)) {
    lexer->result_symbol = PROPERTY_KEYWORD;
    return true;
  }
  if (valid_symbols[KEYWORD] && is_al_keyword(word)) {
    lexer->result_symbol = KEYWORD;
    return true;
  }


  return false;
}
