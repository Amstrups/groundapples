#include "../include/map.h"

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
