#include <stdint.h>

#define HAND_SIZE 5
typedef int8_t die;
typedef die dice_set[HAND_SIZE];

typedef struct s_sheet {
  int8_t fours;
  int8_t fives;
  int8_t sixes;

  int8_t onepair;
  int8_t twopairs;
  int8_t threeOfKind;
  int8_t fourOfKind;

  int8_t smallSeries;
  int8_t largeSeries;

  int8_t fullHouse;
  int8_t chance;
  int8_t yatzy;

} sheet;
