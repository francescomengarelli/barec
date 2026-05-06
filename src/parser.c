#include "parser.h"
#include "lexer.h"
#include "node.h"
#include <stdalign.h>
#include <stdint.h>
#include <stdio.h>

typedef struct parser_s {
    fm_arena_s *arena;
    fm_arena_s *scratch;

    lexer_s *lexer;

    token_s cur;
    token_s nxt;

} parser_s;

void advance(parser_s *parser);

int parser_create(const char *buf, fm_arena_s *arena, fm_arena_s *scratch,
                  parser_s *out_parser) {

    lexer_s *lexer = NULL;
    if (lexer_create(&lexer) != 0)
        return -1;

    *out_parser = (parser_s){.arena = arena, .scratch = scratch, .lexer = lexer};

    lexer_start(out_parser->lexer, buf);
    advance(out_parser);
    advance(out_parser);

    return 0;
}

void sync(parser_s *parser);
bool match(token_s *t, token_type_e e);
bool expect(parser_s *parser, token_type_e e, token_s *out);

fm_arena_off_t parse_func_decl(parser_s *parser);
fm_arena_off_t parse_ret(parser_s *parser);
fm_arena_off_t parse_scope(parser_s *parser, token_type_e delim);
fm_arena_off_t parse_expr(parser_s *parser);

fm_arena_off_t parse(const char *buf, fm_arena_s *arena, fm_arena_s *scratch) {
    parser_s p;
    if (parser_create(buf, arena, scratch, &p) != 0)
        return -1;

    fm_arena_off_t prog_off = parse_scope(&p, TOKEN_EOF);

    return prog_off;
}

fm_arena_off_t parse_scope(parser_s *parser, token_type_e delim) {

    fm_arena_off_t checkpoint = fm_arena_save(parser->scratch);
    uint32_t       count      = 0;
    fm_arena_off_t scope_off  = FM_ARENA_OFF_NULL;

    while (1) {
        fm_arena_off_t stmt_off = FM_ARENA_OFF_NULL;

        if (parser->cur.type == delim) {
            advance(parser);
            goto done;
        }

        switch (parser->cur.type) {
        case TOKEN_KW_FN:
            stmt_off = parse_func_decl(parser);
            break;
        case TOKEN_KW_RET:
            stmt_off = parse_ret(parser);
            break;
        case TOKEN_NEWL:
            advance(parser);
            continue;
        default:
            fprintf(stderr, "Error: invalid statement: can't start with: " TOKEN_FMT "\n",
                    TOKEN_ARGS(parser->cur));
            sync(parser);
            continue;
        }

        if (stmt_off == FM_ARENA_OFF_NULL) {
            sync(parser);
            continue;
        }

        fm_arena_off_t scratch_off = fm_arena_alloc(
            parser->scratch, sizeof(fm_arena_off_t), alignof(fm_arena_off_t));
        fm_arena_off_t *scratch_dest =
            fm_arena_deref(parser->scratch, scratch_off, sizeof(fm_arena_off_t));
        *scratch_dest = stmt_off;
        count++;
    }
done:
    scope_off = scope_init(parser->arena, parser->scratch, checkpoint, count);
    fm_arena_restore(parser->scratch, checkpoint);

    return scope_off;
}

fm_arena_off_t parse_func_decl(parser_s *parser) {
    if (!expect(parser, TOKEN_KW_FN, NULL))
        return FM_ARENA_OFF_NULL;

    token_s iden;
    if (!expect(parser, TOKEN_IDEN, &iden))
        return FM_ARENA_OFF_NULL;

    if (!expect(parser, TOKEN_PAREN_OPEN, NULL))
        return FM_ARENA_OFF_NULL;

    if (!expect(parser, TOKEN_PAREN_CLOSE, NULL))
        return FM_ARENA_OFF_NULL;

    if (!expect(parser, TOKEN_ARROW, NULL))
        return FM_ARENA_OFF_NULL;

    token_s type;
    if (!expect(parser, TOKEN_TYPE_INT, &type))
        return FM_ARENA_OFF_NULL;

    if (!expect(parser, TOKEN_BRACKET_OPEN, NULL))
        return FM_ARENA_OFF_NULL;

    fm_arena_off_t scope_off = parse_scope(parser, TOKEN_BRACKET_CLOSE);

    if (scope_off == FM_ARENA_OFF_NULL)
        return FM_ARENA_OFF_NULL;

    return func_decl_init(parser->arena, &iden.sv, &type.sv, scope_off);
}

fm_arena_off_t parse_ret(parser_s *parser) {
    if (!expect(parser, TOKEN_KW_RET, NULL))
        return FM_ARENA_OFF_NULL;

    fm_arena_off_t expr_off = parse_expr(parser);

    if (!expect(parser, TOKEN_NEWL, NULL))
        return FM_ARENA_OFF_NULL;

    return ret_init(parser->arena, expr_off);
}

fm_arena_off_t parse_expr(parser_s *parser) {
    token_s lit_int;
    if (!expect(parser, TOKEN_LIT_INT, &lit_int))
        return FM_ARENA_OFF_NULL;

    return expr_init(parser->arena, &lit_int.sv);
}

void sync(parser_s *parser) {
    while (1) {
        switch (parser->cur.type) {
        case TOKEN_KW_FN:
        case TOKEN_KW_RET:
        // case TOKEN_BRACKET_OPEN:
        case TOKEN_NEWL:
        case TOKEN_EOF:
            goto synced;
        default:
            break;
        }
        advance(parser);
    }
synced:
    return;
}

bool match(token_s *t, token_type_e e) {
    return t->type == e;
}

bool expect(parser_s *parser, token_type_e e, token_s *out) {
    if (parser->cur.type == e) {
        if (out)
            *out = parser->cur;
        advance(parser);
        return true;
    } else {
        return false;
    }
}

void advance(parser_s *parser) {
    parser->cur = parser->nxt;
    parser->nxt = lexer_next(parser->lexer);
}
