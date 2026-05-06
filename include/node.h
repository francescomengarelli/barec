#ifndef NODE_H
#define NODE_H

#include "fm_arena.h"
#include "string_view.h"
#include <stdint.h>

#define NODE_TYPES(X)                                                                    \
    X(EXPR, "Expression")                                                                \
    X(FUNC_DECL, "Function Declaration statement")                                       \
    X(RET, "Return statement")                                                           \
    X(SCOPE, "Scope")

#define AS_ENUM(code, desc) NODE_##code,
typedef enum node_type_e { NODE_TYPES(AS_ENUM) } node_type_e;
#undef AS_ENUM

typedef struct expr_s {
    fm_arena_off_t lit_int;
} expr_s;

fm_arena_off_t expr_init(fm_arena_s *a, const string_view_s *lit_int);

typedef struct scope_s {
    fm_arena_off_t offs_off;
    uint32_t       off_count;
} scope_s;

fm_arena_off_t scope_init(fm_arena_s *a, const fm_arena_s *s, fm_arena_off_t checkpoint,
                          uint32_t count);

typedef struct func_decl_s {
    fm_arena_off_t identifier;
    fm_arena_off_t type;
    fm_arena_off_t scope_off;
} func_decl_s;

fm_arena_off_t func_decl_init(fm_arena_s *a, const string_view_s *identifier,
                              const string_view_s *type, fm_arena_off_t scope_off);

typedef struct ret_s {
    fm_arena_off_t expr_off;
} ret_s;

fm_arena_off_t ret_init(fm_arena_s *a, fm_arena_off_t expr_off);

typedef struct node_s {
    node_type_e type;
    union {
        func_decl_s func_decl;
        ret_s       ret;
        scope_s     scope;
        expr_s      expr;
    } as;
} node_s;

fm_arena_off_t node_init(fm_arena_s *a, node_type_e type);
void           node_print(fm_arena_s *a, fm_arena_off_t off, uint16_t m);

node_s *node_deref(fm_arena_s *a, fm_arena_off_t off);

#endif // !NODE_H
