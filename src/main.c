#include <stdint.h>
#include <stdio.h>

#include "node.h"
#include "parser.h"
#include "utils.h"

typedef struct args_s {
    const char *src_path;
} args_s;

#define GiB(n) ((size_t) 1024 * 1024 * 1024 * (size_t) (n))

#define ARENA_SIZE   GiB(3)
#define SCRATCH_SIZE GiB(1)

#define exit_failure()                                                                   \
    do {                                                                                 \
        exit = 1;                                                                        \
        goto exit;                                                                       \
    } while (0)

int parse_args(int argc, const char **argv, args_s *out_args);

int main(int argc, const char **argv) {
    int    exit = 0;
    args_s args;
    if (parse_args(argc, argv, &args) != 0) {
        fprintf(stderr, "Failed to parse arguments\n");
        return 1;
    }

    char *buf;

    if (readfile(args.src_path, &buf) != 0) {
        fprintf(stderr, "Error: %s: failed to read file\n", args.src_path);
        return 1;
    };

    fm_arena_s *ast_arena = NULL, *scratch_arena = NULL;
    if (fm_arena_create(ARENA_SIZE, &ast_arena) != 0 ||
        fm_arena_create(SCRATCH_SIZE, &scratch_arena)) {
        fprintf(stderr, "Error: Failed to allocate virtual memory\n");
        exit_failure();
    }

    fm_arena_off_t prog_off = parse(buf, ast_arena, scratch_arena);

    node_print(ast_arena, prog_off, 0);

    uint32_t arena_used = fm_arena_save(ast_arena);

    printf("Arena used: %.2f KiB / %.2f KiB\n", (double) arena_used / (1024.0),
           (double) ARENA_SIZE / (1024.0));

exit:
    if (ast_arena)
        fm_arena_destroy(&ast_arena);
    if (scratch_arena)
        fm_arena_destroy(&scratch_arena);
    if (buf)
        free(buf);

    return exit;
}

int parse_args(int argc, const char **argv, args_s *out_args) {
    if (argc != 2) {
        printf("Usage: %s <source_path>\nExample: %s main.br\n", argv[0], argv[0]);
        return -1;
    }

    out_args->src_path = argv[1];
    return 0;
}
