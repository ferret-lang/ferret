#include "lexer.h"
#include "utils/string.h"
#include <ctype.h>
#include <limits.h>
#include <stdlib.h>

typedef struct token_spelling_t {
  const char *text;
  token_type_t type;
} token_spelling_t;

static const token_spelling_t keywords[] = {
  { "struct", TOKEN_KW_STRUCT },
  { "proc", TOKEN_KW_PROC },
  { "if", TOKEN_KW_IF },
  { "else", TOKEN_KW_ELSE },
  { "while", TOKEN_KW_WHILE },
  { "break", TOKEN_KW_BREAK },
  { "continue", TOKEN_KW_CONTINUE },
  { "return", TOKEN_KW_RETURN },
  { "true", TOKEN_KW_TRUE },
  { "false", TOKEN_KW_FALSE },
  { "nil", TOKEN_KW_NIL },
};

/* Longer spellings must precede their prefixes. */
static const token_spelling_t punctuations[] = {
  { "::", TOKEN_COLONCOLON },
  { ":=", TOKEN_COLONEQ },
  { "->", TOKEN_ARROW },
  { ".*", TOKEN_DOTSTAR },
  { "+=", TOKEN_PLUSEQ },
  { "-=", TOKEN_MINUSEQ },
  { "==", TOKEN_EQ },
  { "!=", TOKEN_NEQ },
  { "<=", TOKEN_LE },
  { ">=", TOKEN_GE },
  { "&&", TOKEN_ANDAND },
  { "||", TOKEN_OROR },
  { ":", TOKEN_COLON },
  { ",", TOKEN_COMMA },
  { "(", TOKEN_LPAREN },
  { ")", TOKEN_RPAREN },
  { "{", TOKEN_LBRACE },
  { "}", TOKEN_RBRACE },
  { "[", TOKEN_LBRACKET },
  { "]", TOKEN_RBRACKET },
  { ".", TOKEN_DOT },
  { "+", TOKEN_PLUS },
  { "-", TOKEN_MINUS },
  { "*", TOKEN_STAR },
  { "/", TOKEN_SLASH },
  { "%", TOKEN_PERCENT },
  { "=", TOKEN_ASSIGN },
  { "<", TOKEN_LT },
  { ">", TOKEN_GT },
  { "!", TOKEN_BANG },
  { "&", TOKEN_AMP },
  { "|", TOKEN_PIPE },
};

static bool token_array_push(token_array_t *arr, token_t token) {
  if (arr->size >= arr->capacity) {
    if (arr->capacity > INT_MAX / 2) {
      return false;
    }

    int new_capacity = arr->capacity == 0 ? 8 : arr->capacity * 2;
    token_t *new_tokens = realloc(arr->tokens, (size_t)new_capacity * sizeof *new_tokens);
    if (new_tokens == NULL) {
      return false;
    }

    arr->tokens = new_tokens;
    arr->capacity = new_capacity;
  }

  arr->tokens[arr->size++] = token;
  return true;
}

typedef struct lexer_t {
  string_view_t source;
  token_array_t *out;
  size_t position;
  size_t token_start;
  int line;
  int column;
  int token_line;
  int token_column;
} lexer_t;

static bool lexer_at_end(const lexer_t *lexer) {
  return lexer->position >= lexer->source.size;
}

static unsigned char lexer_peek(const lexer_t *lexer) {
  return (unsigned char)string_view_at(lexer->source, lexer->position);
}

static unsigned char lexer_peek_next(const lexer_t *lexer) {
  if (lexer_at_end(lexer) || lexer->source.size - lexer->position == 1) {
    return '\0';
  }
  return (unsigned char)string_view_at_unchecked(lexer->source, lexer->position + 1);
}

static unsigned char lexer_advance(lexer_t *lexer) {
  unsigned char c = (unsigned char)string_view_at_unchecked(lexer->source, lexer->position++);
  if (c == '\n') {
    lexer->line++;
    lexer->column = 1;
  } else {
    lexer->column++;
  }
  return c;
}

static void lexer_begin_token(lexer_t *lexer) {
  lexer->token_start = lexer->position;
  lexer->token_line = lexer->line;
  lexer->token_column = lexer->column;
}

static string_view_t lexer_current_lexeme(const lexer_t *lexer) {
  return string_view_subview(lexer->source, lexer->token_start, lexer->position - lexer->token_start);
}

static bool lexer_emit_token(lexer_t *lexer, token_type_t type) {
  token_t token = {
    .line = lexer->token_line,
    .column = lexer->token_column,
    .type = type,
    .lexeme = lexer_current_lexeme(lexer),
  };
  return token_array_push(lexer->out, token);
}

static void lexer_skip_line_comment(lexer_t *lexer) {
  while (!lexer_at_end(lexer) && lexer_peek(lexer) != '\n') {
    lexer_advance(lexer);
  }
}

static void lexer_skip_trivia(lexer_t *lexer) {
  for (;;) {
    while (isspace(lexer_peek(lexer))) {
      lexer_advance(lexer);
    }

    if (lexer_peek(lexer) != '/' || lexer_peek_next(lexer) != '/') {
      return;
    }
    lexer_skip_line_comment(lexer);
  }
}

static bool lexer_lex_number(lexer_t *lexer) {
  while (isdigit(lexer_peek(lexer))) {
    lexer_advance(lexer);
  }
  return lexer_emit_token(lexer, TOKEN_NUMBER);
}

static bool lexer_lex_identifier(lexer_t *lexer) {
  while (isalnum(lexer_peek(lexer)) || lexer_peek(lexer) == '_') {
    lexer_advance(lexer);
  }

  string_view_t lexeme = lexer_current_lexeme(lexer);
  for (size_t i = 0; i < sizeof keywords / sizeof *keywords; i++) {
    if (string_view_equals(lexeme, string_view_from_cstr(keywords[i].text))) {
      return lexer_emit_token(lexer, keywords[i].type);
    }
  }
  return lexer_emit_token(lexer, TOKEN_IDENTIFIER);
}

static bool lexer_lex_string(lexer_t *lexer) {
  lexer_advance(lexer);
  while (!lexer_at_end(lexer)) {
    unsigned char c = lexer_advance(lexer);
    if (c == '"') {
      return lexer_emit_token(lexer, TOKEN_STRING);
    }
    if (c == '\n') {
      return false;
    }
    if (c == '\\') {
      if (lexer_at_end(lexer) || lexer_peek(lexer) == '\n') {
        return false;
      }
      lexer_advance(lexer);
    }
  }
  return false;
}

static bool lexer_lex_character(lexer_t *lexer) {
  lexer_advance(lexer);
  if (lexer_at_end(lexer) || lexer_peek(lexer) == '\n' || lexer_peek(lexer) == '\'') {
    return false;
  }

  if (lexer_peek(lexer) == '\\') {
    lexer_advance(lexer);
    if (lexer_at_end(lexer) || lexer_peek(lexer) == '\n') {
      return false;
    }
  }
  lexer_advance(lexer);

  if (lexer_at_end(lexer) || lexer_peek(lexer) != '\'') {
    return false;
  }
  lexer_advance(lexer);
  return lexer_emit_token(lexer, TOKEN_CHARACTER);
}

static bool lexer_lex_punctuation(lexer_t *lexer) {
  string_view_t remaining = string_view_subview(lexer->source, lexer->position, lexer->source.size - lexer->position);
  for (size_t i = 0; i < sizeof punctuations / sizeof *punctuations; i++) {
    string_view_t spelling = string_view_from_cstr(punctuations[i].text);
    if (!string_view_starts_with(remaining, spelling)) {
      continue;
    }

    for (size_t j = 0; j < spelling.size; j++) {
      lexer_advance(lexer);
    }
    return lexer_emit_token(lexer, punctuations[i].type);
  }
  return false;
}

static bool lexer_lex_token(lexer_t *lexer) {
  unsigned char c = lexer_peek(lexer);
  if (isdigit(c)) {
    return lexer_lex_number(lexer);
  }
  if (isalpha(c) || c == '_') {
    return lexer_lex_identifier(lexer);
  }
  if (c == '"') {
    return lexer_lex_string(lexer);
  }
  if (c == '\'') {
    return lexer_lex_character(lexer);
  }
  return lexer_lex_punctuation(lexer);
}

bool lex_source(string_view_t source, arena_t *arena, token_array_t *out) {
  (void)arena;
  *out = (token_array_t){ 0 };

  lexer_t lexer = {
    .source = source,
    .out = out,
    .line = 1,
    .column = 1,
  };

  while (!lexer_at_end(&lexer)) {
    lexer_skip_trivia(&lexer);
    if (lexer_at_end(&lexer)) {
      break;
    }

    lexer_begin_token(&lexer);
    if (!lexer_lex_token(&lexer)) {
      goto error;
    }
  }

  lexer_begin_token(&lexer);
  if (!lexer_emit_token(&lexer, TOKEN_EOF)) {
    goto error;
  }
  return true;

error:
  token_array_free(out);
  return false;
}

void token_array_free(token_array_t *arr) {
  free(arr->tokens);
  *arr = (token_array_t){ 0 };
}
