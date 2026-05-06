#include "lexer.h"
#include "string_view.h"
#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

struct lexer_s {
    const char *buf;
    const char *cur;
};

// lifetime
int lexer_create(lexer_s **out_lexer) {
    lexer_s *l = NULL;

    l = calloc(1, sizeof(*l));

    if (!l)
        return -1;

    *out_lexer = l;
    return 0;
}

void lexer_destroy(lexer_s **lexer) {
    if (!lexer)
        return;

    if (*lexer)
        free(*lexer);

    *lexer = NULL;
}

// lexing
void lexer_start(lexer_s *lexer, const char *buf) {
    lexer->buf = buf;
    lexer->cur = buf;
}

token_s token_init(token_type_e type, string_view_s sv);

#define currc() ((unsigned char) lexer->cur[0])
token_s lexer_next(lexer_s *lexer) {
    while (isspace(currc()) && currc() != '\n' && currc() != '\0') {
        lexer->cur++;
    }

    if (currc() == '\0')
        return token_init(TOKEN_EOF, sv_init(NULL, 0));

    const char *start = lexer->cur;
    uint32_t    len   = 0;

    if (isalnum(currc()) || currc() == '_') {
        bool is_digit = isdigit(currc());
        bool invalid  = false;

        while (isalnum(currc()) || currc() == '_') {
            if (is_digit && isalpha(currc()))
                invalid = true;
            len++;
            lexer->cur++;
        }

        token_type_e  type = TOKEN_INVALID;
        string_view_s sv   = sv_init(start, len);

        if (invalid) {
            type = TOKEN_INVALID;
        } else if (is_digit)
            type = TOKEN_LIT_INT;
        else if (sv_cmpstr(&sv, "fn"))
            type = TOKEN_KW_FN;
        else if (sv_cmpstr(&sv, "ret"))
            type = TOKEN_KW_RET;
        else if (sv_cmpstr(&sv, "int"))
            type = TOKEN_TYPE_INT;
        else
            type = TOKEN_IDEN;

        return token_init(type, sv);
    }

    token_type_e type = TOKEN_INVALID;

    if (currc() == '-' && lexer->cur[1] == '>') {
        len  = 2;
        type = TOKEN_ARROW;
    } else {
        len = 1;

        switch (currc()) {
        case '(':
        case ')':
        case '{':
        case '}':
        case '\n':
            type = (token_type_e) currc();
            break;
        default:
            type = TOKEN_INVALID;
            break;
        }
    }

    lexer->cur += len;
    return token_init(type, sv_init(start, len));
}

token_s token_init(token_type_e type, string_view_s sv) {
    return (token_s){.type = type, .sv = sv};
}

// debugging
#define AS_CASE(code, value, desc)                                                       \
    case TOKEN_##code:                                                                   \
        return desc;
const char *token_typetostr(token_type_e type) {
    switch (type) { TOKEN_TYPES(AS_CASE) default : return "Unknown type"; }
}
#undef AS_CASE
