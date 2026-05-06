#ifndef LEXER_H
#define LEXER_H

#include "string_view.h"

typedef struct lexer_s lexer_s;

#define TOKEN_TYPES(X)                                                                   \
    X(PAREN_OPEN, = '(', "Open Parenthesis")                                             \
    X(PAREN_CLOSE, = ')', "Close Parenthesis")                                           \
    X(BRACKET_OPEN, = '{', "Open Bracket")                                               \
    X(BRACKET_CLOSE, = '}', "Close Bracket")                                             \
    X(NEWL, = '\n', "New line")                                                          \
    X(ARROW, = 256, "Arrow")                                                             \
    X(EOF, , "End of file")                                                              \
    X(KW_RET, , "return keyword")                                                        \
    X(KW_FN, , "fn keyword")                                                             \
    X(TYPE_INT, , "int type")                                                            \
    X(IDEN, , "Identifier")                                                              \
    X(LIT_INT, , "Integer literal")                                                      \
    X(INVALID, , "Invalid")

#define AS_ENUM(code, value, desc) TOKEN_##code value,
typedef enum token_type_e { TOKEN_TYPES(AS_ENUM) } token_type_e;
#undef AS_ENUM

typedef struct token_s {
    token_type_e  type;
    string_view_s sv;

} token_s;

// lifetime
int  lexer_create(lexer_s **out_lexer);
void lexer_destroy(lexer_s **lexer);

// lexing
void    lexer_start(lexer_s *lexer, const char *buf);
token_s lexer_next(lexer_s *lexer);

// debug
const char *token_typetostr(token_type_e type);
#define TOKEN_FMT     "%s: " SV_FMT
#define TOKEN_ARGS(t) (token_typetostr((t).type)), SV_ARGS((t).sv)

#endif // !LEXER_H
