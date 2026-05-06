#include "string_view.h"
#include <string.h>

string_view_s sv_init(const char *data, uint32_t len) {
    return (string_view_s){.data = data, .len = len};
}

bool sv_cmp(const string_view_s *a, const string_view_s *b) {
    return a->len == b->len && memcmp(a->data, b->data, a->len) == 0;
}

bool sv_cmpstr(const string_view_s *a, const char *b) {
    return a->len == strlen(b) && memcmp(a->data, b, a->len) == 0;
}
