#include "../include/map.h"
#include "../include/render.h"
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

void progress_map(map_t *map) {
  srand(time(NULL)); // seed random with 'random' time
  long progress = random();
  tile_t *tile_ptr = (tile_t *)map->tiles;
  for (int i = 0; i < MAP_ROWS * MAP_COLS; i++) {
    tile_ptr[i].content += progress & 1;
    progress >>= 1;
    if (progress == 0) {
      progress = random();
    }
  }
}

int main() {
  map_t map = new_map();
  int c = 0;
  render_map(&map);
  while (c < 15) {
    sleep(1);
    progress_map(&map);
    render_map(&map);
    c++;
  }
  return 0;
}
