#include "renamer.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main(int argc, char *argv[]) {
  srand(time(NULL));
  const char *data_dir = getenv("XDG_DATA_HOME");
  assert(data_dir != NULL);
  const char *slug_dict = "/slug_renamer/dict.txt";

  const size_t total_size = strlen(data_dir) + strlen(slug_dict) + 1;
  char *slug_path = calloc(total_size, sizeof(char));
  sprintf(slug_path, "%s/%s", data_dir, slug_dict);
  load_slugs(slug_path);
  for (int i = 1; i < argc; i++) {
    rename_file(argv[i]);
  }
  free(slug_path);
  return 0;
}
