#include "node.h"
#include "string_view.h"

#include <stdalign.h>
#include <stdint.h>
#include <string.h>

fm_arena_off_t sv_tostr_toarena(fm_arena_s *a, const string_view_s *sv);

fm_arena_off_t expr_init(fm_arena_s *a, const string_view_s *lit_int) {
    fm_arena_off_t off  = node_init(a, NODE_EXPR);
    expr_s        *expr = &(node_deref(a, off)->as.expr);

    expr->lit_int = sv_tostr_toarena(a, lit_int);

    return off;
}

fm_arena_off_t scope_init(fm_arena_s *a, const fm_arena_s *s, fm_arena_off_t checkpoint,
                          uint32_t count) {
    uint32_t size = sizeof(fm_arena_off_t) * count;

    fm_arena_off_t *offs_src  = fm_arena_deref(s, checkpoint, size);
    fm_arena_off_t  dest_off  = fm_arena_alloc(a, size, alignof(fm_arena_off_t));
    fm_arena_off_t *offs_dest = fm_arena_deref(a, dest_off, size);
    memcpy(offs_dest, offs_src, size);

    fm_arena_off_t off   = node_init(a, NODE_SCOPE);
    scope_s       *scope = &node_deref(a, off)->as.scope;

    scope->off_count = count;
    scope->offs_off  = dest_off;

    return off;
}

fm_arena_off_t func_decl_init(fm_arena_s *a, const string_view_s *iden,
                              const string_view_s *type, fm_arena_off_t scope_off) {
    fm_arena_off_t off  = node_init(a, NODE_FUNC_DECL);
    func_decl_s   *decl = &(node_deref(a, off)->as.func_decl);

    decl->identifier = sv_tostr_toarena(a, iden);
    decl->type       = sv_tostr_toarena(a, type);
    decl->scope_off  = scope_off;

    return off;
}

fm_arena_off_t ret_init(fm_arena_s *a, fm_arena_off_t expr_off) {
    fm_arena_off_t off = node_init(a, NODE_RET);
    ret_s         *ret = &(node_deref(a, off)->as.ret);

    ret->expr_off = expr_off;

    return off;
}

fm_arena_off_t node_init(fm_arena_s *a, node_type_e type) {
    fm_arena_off_t off  = fm_arena_alloc(a, sizeof(node_s), alignof(node_s));
    node_s        *node = ((node_s *) fm_arena_deref(a, off, sizeof(node_s)));

    node->type = type;

    return off;
}

fm_arena_off_t sv_tostr_toarena(fm_arena_s *a, const string_view_s *sv) {
    fm_arena_off_t off       = fm_arena_alloc(a, sv->len + 1, alignof(sv->len + 1));
    char          *iden_dest = fm_arena_deref(a, off, sv->len + 1);

    strncpy(iden_dest, sv->data, sv->len);
    iden_dest[sv->len] = '\0';

    return off;
}

node_s *node_deref(fm_arena_s *a, fm_arena_off_t off) {
    return fm_arena_deref(a, off, sizeof(node_s));
}
