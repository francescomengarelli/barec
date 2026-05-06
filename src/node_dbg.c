#include "node.h"
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>

void printm(int m, const char *fmt, ...);

void print_func_decl(fm_arena_s *a, func_decl_s *func_decl, uint16_t m);
void print_ret(fm_arena_s *a, ret_s *ret, uint16_t m);
void print_scope(fm_arena_s *a, scope_s *scope, uint16_t m);
void print_expr(fm_arena_s *a, expr_s *expr, uint16_t m);

const char *deref_str(fm_arena_s *a, fm_arena_off_t off);

void node_print(fm_arena_s *a, fm_arena_off_t off, uint16_t m) {
    node_s *n = node_deref(a, off);

    switch (n->type) {
    case NODE_FUNC_DECL:
        print_func_decl(a, &n->as.func_decl, m);
        break;
    case NODE_RET:
        print_ret(a, &n->as.ret, m);
        break;
    case NODE_SCOPE:
        print_scope(a, &n->as.scope, m);
        break;
    case NODE_EXPR:
        print_expr(a, &n->as.expr, m);
    }
}

#define deref_as(a, off, type)                                                           \
    (&((node_s *) fm_arena_deref(a, (off), sizeof(node_s)))->as.type)

void print_func_decl(fm_arena_s *a, func_decl_s *func_decl, uint16_t m) {
    const char *iden = deref_str(a, func_decl->identifier);
    const char *type = deref_str(a, func_decl->type);

    printm(m, "Function %s (T %s)\n", iden, type);
    print_scope(a, deref_as(a, func_decl->scope_off, scope), m + 2);
}

void print_ret(fm_arena_s *a, ret_s *ret, uint16_t m) {
    printm(m, "Return\n");
    print_expr(a, deref_as(a, ret->expr_off, expr), m + 2);
}

void print_scope(fm_arena_s *a, scope_s *scope, uint16_t m) {
    fm_arena_off_t *offs =
        fm_arena_deref(a, scope->offs_off, sizeof(fm_arena_off_t) * scope->off_count);

    printm(m, "Scope (C %i)\n", scope->off_count);
    for (uint32_t i = 0; i < scope->off_count; i++) {
        node_print(a, offs[i], m + 2);
    }
}

void print_expr(fm_arena_s *a, expr_s *expr, uint16_t m) {
    const char *lit = deref_str(a, expr->lit_int);

    printm(m, "Expr: %s\n", lit);
}

const char *deref_str(fm_arena_s *a, fm_arena_off_t off) {
    return fm_arena_deref(a, off, sizeof(char));
}

void printm(int m, const char *fmt, ...) {
    for (int i = 0; i < m; i++)
        putchar(' ');
    if (m > 0)
        fputs("| ", stdout);

    va_list args;
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
}
