#pragma once

#include <stdint.h>
#include <stdio.h>

#define MAP_ROWS 76
#define MAP_COLS 60

typedef struct tile tile_t;
typedef struct chunk chunk_t; // chunk is collection of tiles
typedef struct map map_t;     // map is collection of chunks

typedef struct tile {
  uint8_t content;
} tile_t;

typedef struct chunk {
  tile_t *grid[8][8];
} chunk_t;

typedef struct map {
  tile_t tiles[MAP_ROWS][MAP_COLS];
} map_t;

map_t new_map(void);
void progress_map(map_t *map);
