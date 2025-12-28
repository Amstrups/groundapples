#include "../include/map.h"
#include <stdlib.h>
#include <time.h>

map_t new_map(void) {
  map_t map;

  for (int i = 0; i < MAP_ROWS; i++) {
    for (int j = 0; j < MAP_COLS; j++) {
      tile_t t = {.content = 0x00};
      map.tiles[i][j] = t;
      // map.tiles[i][j]->content = 0x10;
    }
  }
  return map;
}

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
