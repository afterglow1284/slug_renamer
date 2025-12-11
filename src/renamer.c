#include "renamer.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

slug_list_t slugs = {.slugs = NULL, .size = 0, .length = 0};

void load_slugs(const char *fpath) {
  char BUF[BUFFER_SIZE];
  FILE *file = fopen(fpath, "r");
  assert(file != NULL);
  slugs.size = 32;
  slugs.slugs = calloc(slugs.size, sizeof(char *));
  assert(slugs.slugs != NULL);

  for (fgets(BUF, sizeof BUF, file); !feof(file);
       fgets(BUF, sizeof BUF, file)) {
    // Remove trailing newline
    char *end = strchr(BUF, '\n');
    assert(end != NULL);
    *end = '\0';
    // Add slug to list
    add_slug(BUF, sizeof(BUF));
  }
  fclose(file);
}

void add_slug(const char *slug, size_t max_size) {
  slugs.length++;
  if (slugs.size == slugs.length) {
    slugs.size *= 2;
    slugs.slugs = reallocarray(slugs.slugs, slugs.size, sizeof(char *));
    assert(slugs.slugs != NULL);
  }
  slugs.slugs[slugs.length - 1] = strndup(slug, max_size);
}

void rename_file(const char *fname) {
  printf("Rename %s?  [y/N] ", fname);
  char c = getchar();
  switch (c) {
  case 'y':
  case 'Y':
    break;
  default:
    return;
  }
  while ((c = getchar()) != '\n' && c != EOF) {
  }
  assert(slugs.size != 0);
  int w1 = rand() % slugs.length;
  int w2 = rand() % slugs.length;

  char *ext = strrchr(fname, '.');
  if (ext == fname) {
    ext = NULL;
  }

  size_t size =
      sizeof(char *) * (strlen(slugs.slugs[w1]) + strlen(slugs.slugs[w2]) +
                        strlen(SEPARATOR) + 1);
  if (ext != NULL) {
    size += strlen(ext);
  }

  char *BUF = malloc(size);
  sprintf(BUF, "%s%s%s", slugs.slugs[w1], SEPARATOR, slugs.slugs[w2]);
  if (ext != NULL) {
    BUF = strncat(BUF, ext, size);
  }
  rename(fname, BUF);
  printf("%s -> %s\n", fname, BUF);
  free(BUF);
}
