#ifndef FLC_LEXER_H
#define FLC_LEXER_H

#include "utils/arena.h"
#include "utils/string.h"
#include <stddef.h>

typedef enum token_type_t {
  TOKEN_EOF = 0,
  TOKEN_IDENTIFIER,
  TOKEN_NUMBER,
  TOKEN_CHARACTER,
  TOKEN_STRING,

  TOKEN_KW_STRUCT,
  TOKEN_KW_PROC,
  TOKEN_KW_IF,
  TOKEN_KW_ELSE,
  TOKEN_KW_WHILE,
  TOKEN_KW_BREAK,
  TOKEN_KW_CONTINUE,
  TOKEN_KW_RETURN,
  TOKEN_KW_TRUE,
  TOKEN_KW_FALSE,
  TOKEN_KW_NIL,

  TOKEN_COLONCOLON, /* :: */
  TOKEN_COLONEQ,    /* := */
  TOKEN_COLON,      /* :  */
  TOKEN_COMMA,      /* ,  */
  TOKEN_LPAREN,     /* (  */
  TOKEN_RPAREN,     /* )  */
  TOKEN_LBRACE,     /* {  */
  TOKEN_RBRACE,     /* }  */
  TOKEN_LBRACKET,   /* [  */
  TOKEN_RBRACKET,   /* ]  */
  TOKEN_ARROW,      /* -> */
  TOKEN_DOT,        /* .  */
  TOKEN_DOTSTAR,    /* .* */

  TOKEN_PLUS,    /* +  */
  TOKEN_MINUS,   /* -  */
  TOKEN_STAR,    /* *  */
  TOKEN_SLASH,   /* /  */
  TOKEN_PERCENT, /* %  */
  TOKEN_ASSIGN,  /* =  */
  TOKEN_PLUSEQ,  /* += */
  TOKEN_MINUSEQ, /* -= */
  TOKEN_EQ,      /* == */
  TOKEN_NEQ,     /* != */
  TOKEN_LT,      /* <  */
  TOKEN_LE,      /* <= */
  TOKEN_GT,      /* >  */
  TOKEN_GE,      /* >= */
  TOKEN_BANG,    /* !  */
  TOKEN_AMP,     /* &  */
  TOKEN_ANDAND,  /* && */
  TOKEN_PIPE,    /* |  */
  TOKEN_OROR     /* || */
} token_type_t;

typedef struct token_t {
  int line;
  int column;
  token_type_t type;
  string_view_t lexeme;
} token_t;

typedef struct token_array_t {
  token_t *tokens;
  int size;
  int capacity;
} token_array_t;

// Lexes the given source code into an array of tokens.
// Returns true on success, false on failure.
bool lex_source(string_view_t source, arena_t *arena, token_array_t *out);

// Frees the memory used by the token array.
void token_array_free(token_array_t *arr);

#endif
