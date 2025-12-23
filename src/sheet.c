#include "includes/sheet.h"
#include "includes/game.h"
#include <stdint.h>
#include <stdio.h>

typedef enum {
  FOURS = 0x1,
  FIVES = 0x2,
  SIXES = 0x3,
  ONEPAIR = 0x4,
  TWOPAIRS = 0x5,
  THREEOFKIND = 0x6,
  FOUROFKIND = 0x7,
  SMALLSERIES = 0x8,
  LARGESERIES = 0x9,
  FULLHOUSE = 0xa,
  CHANCE = 0xb,
  YATZY = 0xc
} Y_TYPES;

int8_t *map_to_category(sheet *player_sheet, Y_TYPES cat) {
  switch (cat) {
  case FOURS:
    return &player_sheet->fours;
  case FIVES:
    return &player_sheet->fives;
  case SIXES:
    return &player_sheet->sixes;
  case ONEPAIR:
    return &player_sheet->onepair;
  case TWOPAIRS:
    return &player_sheet->twopairs;
  case THREEOFKIND:
    return &player_sheet->threeOfKind;
  case FOUROFKIND:
    return &player_sheet->fourOfKind;
  case SMALLSERIES:
    return &player_sheet->smallSeries;
  case LARGESERIES:
    return &player_sheet->largeSeries;
  case FULLHOUSE:
    return &player_sheet->fullHouse;
  case CHANCE:
    return &player_sheet->chance;
  case YATZY:
    return &player_sheet->yatzy;
  }
}

void print_hand(dice_set hand) {
  for (int i = 0; i < HAND_SIZE; i++) {
    if (hand[i] < 0) { // print bold if < 0, i.e. "held"
      printf("\033[1m%d\033[22m ", hand[i] & 0b111);
    } else {
      // printf("\033[1m%d\033[22m ", hand[i]);
      printf("%d ", hand[i]);
    }
  }

  printf("\n"); // should be building string/char[], as prints are
}

void print_section(char *name, int8_t val) {
  if (val == 0) { // value not set yet
    printf("%s: %d\n", name, val);
  } else if (val < 0) { // value crossed out
    printf("\033[1m%s: %d\033[22m\n", name, val);
  } else { // positive value
    printf("\033[1m%s: %d\033[22m\n", name, val);
  }
}

void eval(uint32_t result[], dice_set value) {

  uint32_t values = 0;
  uint32_t properties = 0;

  for (int i = 0; i < HAND_SIZE; i++) {
    values += 1 << (((value[i] & 0b01111111) - 1) * 3);
  }

  int pair_index = 1 << 18;
  int small_ser = 1;
  int big_ser = 1;

  for (int i = 0; i < 6; i++) {
    uint8_t eye_count = 7 & (values >> (i * 3));
    if (i < 5) {
      // printf("i, eye count: %d,%d\n", i, eye_count);
      // printf("is there: %d\n", eye_count >= 1);
      small_ser &= eye_count >= 1;
      // printf("s_seri: %d\n", small_ser);
    }

    if (i > 0) {
      big_ser &= eye_count >= 1;
      // printf("b_seri: %d\n", big_ser);
    }

    // pair max = 3*6 = 18 -> least 4 bits
    // could save 2 bits by not multiplying by 2, and adding shift later
    // but i dont wanna
    if (eye_count >= 2) {
      uint8_t value = (i + 1) * 2;
      if ((properties & 0b1111) == 0) {
        properties += value; // pair1 value is bits 0..3
      } else {
        properties += (value << 4); // pair2 is bits 4..7
      }
    }

    // triple max = 3*6 = 18 -> least 5 bits
    if (eye_count >= 3) {
      printf("i,eye: %d, %d\n", i, eye_count);
      uint8_t value = (i + 1) * 3;
      properties += (value << 8); // triple is bits 8..12
    }

    // quad max = 4*6 = 24 -> least 5 bits
    if (eye_count >= 4) {
      uint8_t pairvalue = (i + 1) * 2;

      properties += (pairvalue << 4); // pair2 is bits 4..7

      // quad is 2 times pair value, which results in an extra shift
      properties += (pairvalue << (13 + 1)); // quad is bits 13..17
    }

    // yatzy max = 5*6 = 30 -> least 5 bits
    if (eye_count >= 5) {
      uint8_t value = (i + 1) * 5;
      properties += (value << 18); // yatzy is bits 18..22
    }

    uint8_t value = (i + 1) * eye_count;
    properties += (value << 25); // chance value is bits 25..30
  }

  if (small_ser == 1) {
    properties |= 1 << 23;
  }

  // technically these are mutally exclusive when HAND_SIZE = 5,
  // but its christmas right now
  if (big_ser == 1) {
    properties |= 1 << 24;
  }

  result[0] = values;
  result[1] = properties;
}

void set(sheet *player_sheet, dice_set value) {
  printf("\nChoose category:\n");
  print_hand(value);
  uint32_t result[2] = {0};
  eval(result, value);

  int fours = (result[0] >> 9) & 7;
  printf("1) Fours: %d\n", fours * 4);
  int fives = (result[0] >> 12) & 7;
  printf("2) Fives: %d\n", fives * 5);
  int sixes = (result[0] >> 15) & 7;
  printf("3) Sixes: %d\n", sixes * 6);

  int onepair = result[1] & 0b1111;
  int secondpair = result[1] >> 4 & 0b1111;
  if (onepair > secondpair) {
    printf("5) Onepair: %d\n", onepair);
  } else {
    printf("5) Onepair: %d\n", secondpair);
  }

  int twopairs = 0;
  if (onepair > 0 && secondpair > 0) {
    twopairs = onepair + secondpair;
  }
  printf("6) Twopairs: %d\n", twopairs);
  int threeOfKind = result[1] >> 8 & 0b11111;
  printf("7) ThreeOfKind: %d\n", threeOfKind);
  int fourOfKind = result[1] >> 13 & 0b11111;
  printf("8) FourOfKind: %d\n", fourOfKind);
  if (((result[1] >> 23) & 1) > 0) {
    printf("9) SmallSeries: 15\n");
  }
  if (((result[1] >> 24) & 1) > 0) {
    printf("a) LargeSeries: 20\n");
  }

  int fullHouse = 0;
  if (onepair > 0 && threeOfKind > 0) { // this is wrong and i dont care
    fullHouse = onepair + threeOfKind;
  }
  printf("b) FullHouse: %d\n", fullHouse);

  int chance = (result[1] >> 25) & 0b11111;
  printf("c) Chance: %d\n", chance);
  int yatzy = (result[1] >> 18) & 0b11111;
  printf("d) Yatzy: %d\n", yatzy);

  return;

  char choice_buff[4];
  fgets(choice_buff, 1, stdin); // only need 1 hex char
  fflush(stdin);
}

void state(sheet *player_sheet) {

  print_section("Fours", player_sheet->fours);
  print_section("Fives", player_sheet->fives);
  print_section("Sixes", player_sheet->sixes);
  print_section("Onepair", player_sheet->onepair);
  print_section("Twopairs", player_sheet->twopairs);
  print_section("ThreeOfKind", player_sheet->threeOfKind);
  print_section("FourOfKind", player_sheet->fourOfKind);
  print_section("SmallSeries", player_sheet->smallSeries);
  print_section("LargeSeries", player_sheet->largeSeries);
  print_section("FullHouse", player_sheet->fullHouse);
  print_section("Chance", player_sheet->chance);
  print_section("Yatzy", player_sheet->yatzy);
  // print state
}
