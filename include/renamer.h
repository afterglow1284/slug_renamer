#ifndef _SLUGIFY_H_
#define _SLUGIFY_H_
#include <stddef.h>

#define BUFFER_SIZE 64
#define SEPARATOR "-"

void load_slugs(const char *fpath);
void add_slug(const char *slug, size_t max_size);
void rename_file(const char *fname);

typedef struct {
  char **slugs;
  size_t size;
  size_t length;
} slug_list_t;

#endif // !_SLUGIFY_H_
