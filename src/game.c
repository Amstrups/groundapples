#include "includes/player.h"
#include "includes/sheet.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <unistdio.h>

// its ugly and functional
// fight me
uint8_t sort(dice_set hand) {
  uint8_t held = 0;
  int head = 0;
  die t; // both max and min, for reasons

  if (hand[0] < 0) {
    held++;
  }

  for (int i = 1; i < HAND_SIZE; i++) {
    if (hand[i] < 0) {
      held++;
    }

    for (int j = i; j > 0; j--) {
      if (hand[j - 1] > hand[j]) {
        t = hand[j - 1];
        hand[j - 1] = hand[j];
        hand[j] = t;
      }
    }
  }

  return held;
}

void roll(uint8_t n, dice_set held) {
  // printf("n: %d\n", n);

  int i = 0;
  int x = rand();
  // printf("Rand: %d\n", x);

  while (i + n < HAND_SIZE) {
    if (x < 1) {
      x = rand();
    }

    held[i + n] = (die)(7 & x); // makes yatzy go brr
    if (held[i + n] < 7 & held[i + n] > 0) {
      i++;
    }

    x = x >> 2; // i thought this was clever
                // comment "brr" and i'll dm you why its clever
  }
}

void purge_stdin() {
  int c;
  while ((c = getchar()) != '\n' && c != EOF)
    ;
}

uint8_t select_hand(dice_set hand) {
  printf("\nChoose something bitch boi:\n");

  char choice_buff[32] = {};
  print_hand(hand);

  read(STDIN_FILENO, choice_buff, 5);
  purge_stdin();

  if (choice_buff[0] == 'X') {
    return 0;
  }
  for (int i = 0; i < HAND_SIZE; i++) {
    switch (choice_buff[i]) {
    case '0':
      hand[i] &= 0b00000111;
      break;
    case 'x':
      hand[i] |= 0b10000000;
      break;
    default:
      printf("unknown input '%u' at pos %d", choice_buff[i], i);
      return 0;
    }
  }

  return sort(hand);
}

void play(char name1[32], char name2[32]) {
  srand(time(NULL)); // seed random

  Player p1;
  strcpy(p1.name, name1);
  Player p2;
  strcpy(p2.name, name2);

  printf("Starting new game:\n");
  printf("Players: %s vs. %s\n\n", p1.name, p2.name);

  Player *current = &p1;

  // i just had to do it
  uint64_t player_pointers = (uint64_t)&p1 ^ (uint64_t)&p2;

  uint8_t locked = 0;
  dice_set hand;

  // 0 should be a null pointer?
  while (current != 0) {
    printf("%s's turn!\n", current->name);

    roll(locked, hand);
    locked = select_hand(hand);

    roll(locked, hand);
    locked = select_hand(hand);

    roll(locked, hand);

    set(&current->sheet, hand);
    for (int i = 0; i < HAND_SIZE; i++) {
      hand[i] = 0;
    }
    locked = 0;

    // so pretty, so clean, so unreadable
    current = (Player *)(player_pointers ^ (uint64_t)current);

    if (0) {
      current = 0;
    }
  }
}
