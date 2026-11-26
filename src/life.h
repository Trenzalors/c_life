#ifndef _LIFE_H_
#define _LIFE_H_

#include <stdbool.h>
#include <stddef.h>


typedef char cell;

const static cell dead = 0b0;
const static cell life = 0b1;
const static cell permanent = 0b10;


typedef struct{
    cell **grid;
    size_t width;
    size_t length;
} Tab;

// coor is short for coordinate
typedef size_t coor;

typedef struct{
    coor x;
    coor y;
} Position;


Tab initTab(size_t width, size_t length);

void freeTab(Tab *tab);

void printTab(Tab tab);

cell** nextGen(Tab *tab);

void advanceGen(Tab *tab);


void resizeGrid(Tab *tab, size_t newWidth, size_t newLength);

void resizeWidth(Tab *tab, size_t newWidth);

void resizeLength(Tab *tab, size_t newLength);


void fastToggleLife(Tab *tab, Position pos);

bool toggleLife(Tab *tab, Position pos);

void fastTogglePermanence(Tab *tab, Position pos);

bool togglePermanence(Tab *tab, Position pos);


bool isOutside(Tab tab, Position pos);

bool isSameCell(Position pos, Position comp);

bool fastIsAlive(Tab tab, Position pos);

bool isAlive(Tab tab, Position pos);

bool fastIsPermanent(Tab tab, Position pos);

bool isPermanent(Tab tab, Position pos);

#endif  // _LIFE_H_
