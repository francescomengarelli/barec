#ifndef PARSER_H
#define PARSER_H

#include "fm_arena.h"

fm_arena_off_t parse(const char *buf, fm_arena_s *ast_arena, fm_arena_s *scratch_arena);

#endif // !PARSER_H
