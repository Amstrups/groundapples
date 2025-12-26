#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAP_ROWS 32
#define MAP_COLS 48

const char *COLORS[] = {"\033[38;5;34m",  "\033[38;5;40m",  "\033[38;5;46m",
                        "\033[38;5;70m",  "\033[38;5;76m",  "\033[38;5;82m",
                        "\033[38;5;106m", "\033[38;5;112m", "\033[38;5;118m",
                        "\033[38;5;142m", "\033[38;5;148m", "\033[38;5;154m",
                        "\033[38;5;178m", "\033[38;5;184m", "\033[38;5;190m"};

typedef struct tile tile_t;
typedef struct map map_t;

typedef struct tile {
  uint8_t content;
} tile_t;

typedef struct map {
  tile_t tiles[MAP_ROWS][MAP_COLS];
} map_t;

map_t new_map() {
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

void render_tile(tile_t *tile) {
  uint8_t val = tile->content & 0b1111;
  printf("%s[%c%02d]", (char *)(COLORS)[val], ((tile->content >> 4) + 65), val);
  printf("\033[m");
}
void render_map(map_t *map) {
  printf("\033[1;1H");
  printf("\033[2J");
  for (int i = 0; i < MAP_ROWS; i++) {
    for (int j = 0; j < MAP_COLS; j++) {
      render_tile(&map->tiles[i][j]);
    }
    printf("\n");
  }
  // printf("\033[u;bla\n");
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

//   for (int j = 0; j < MAP_COLS; j++) {
//     map->tiles[i][j].content += (progress & 1);
//     progress >>= 1;
//
//   }
// }

// for (int i = 0; i < MAP_ROWS; i++) {
//   long progress = random();
//   for (int j = 0; j < MAP_COLS; j++) {
//     map->tiles[i][j].content += (progress & 1);
//     progress >>= 1;
//   }
// }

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
