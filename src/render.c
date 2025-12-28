#include "../include/render.h"
#include <stdint.h>
#include <stdio.h>

const char *COLORS[] = {"\033[38;5;34m",  "\033[38;5;40m",  "\033[38;5;46m",
                        "\033[38;5;70m",  "\033[38;5;76m",  "\033[38;5;82m",
                        "\033[38;5;106m", "\033[38;5;112m", "\033[38;5;118m",
                        "\033[38;5;142m", "\033[38;5;148m", "\033[38;5;154m",
                        "\033[38;5;178m", "\033[38;5;184m", "\033[38;5;190m"};

void render_tile(tile_t *tile) {
  uint8_t val = tile->content & 0b1111;
  fprintf(stdout, "%s[%c%02d]\033[m", (char *)(COLORS)[val],
          ((tile->content >> 4) + 65), val);
}

void render_map(map_t *map) {
  fprintf(stdout, "\033[1;1H\033[2J");
  for (int i = 0; i < MAP_ROWS; i++) {
    for (int j = 0; j < MAP_COLS; j++) {
      render_tile(&map->tiles[i][j]);
    }
    fprintf(stdout, "\n");
  }
  fflush(stdout);
}
