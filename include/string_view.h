#ifndef STRING_VIEW_H
#define STRING_VIEW_H

#include <stdbool.h>
#include <stdint.h>

typedef struct string_view_s {
    const char *data;
    uint32_t    len; // probably shouldn't be uint32_t but rather uint64_t

} string_view_s;

string_view_s sv_init(const char *data, uint32_t len);

bool sv_cmp(const string_view_s *a, const string_view_s *b);
bool sv_cmpstr(const string_view_s *a, const char *b);

#define SV_FMT      "%.*s"
#define SV_ARGS(sv) ((sv).len), ((sv).data)

#endif // !STRING_VIEW_H
