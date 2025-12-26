#pragma once

#include <stdint.h>
#include <stdio.h>

#define MAP_ROWS 32
#define MAP_COLS 48

typedef struct tile tile_t;
typedef struct map map_t;

typedef struct tile {
  uint8_t content;
} tile_t;

typedef struct map {
  tile_t tiles[MAP_ROWS][MAP_COLS];
} map_t;

map_t new_map(void);
