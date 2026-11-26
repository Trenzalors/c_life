#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

#include "life.h"


cell** newGrid(size_t width, size_t length){
    cell **grid = malloc(width * sizeof(cell*));
    if(grid == NULL){
        printf("malloc failed at **grid\n");
        exit(1);
    }

    for(size_t i = 0; i < width; i++){
        grid[i] = malloc(length * sizeof(cell));
        if(grid[i] == NULL){
            printf("malloc failed at grid[%ld]\n", i);
            exit(1);
        }

        for(size_t j = 0; j < length; j++){
            grid[i][j] = false;
        }
    }

    return grid;
}

Tab initTab(size_t width, size_t length){
    Tab tab;

    tab.width = width;
    tab.length = length;
    tab.grid = newGrid(width, length);

    return tab;
}

void freeTab(Tab *tab){
    for(size_t i = 0; i < tab->width; i++){
        free(tab->grid[i]);
    }
    free(tab->grid);
}

void printTab(Tab tab){
    for(size_t i = 0; i < tab.length; i++){
        for(size_t j = 0; j < tab.width; j++){
            Position pos = {j, i};
            if(isAlive(tab, pos)){
                if(fastIsPermanent(tab, pos)){
                    printf("I ");
                }else{
                    printf("O ");
                }
            }else{
                if(fastIsPermanent(tab, pos)){
                    printf("W ");
                }else{
                    printf("X ");
                }
            }
        }
        printf("\n");
    }
}

cell rulesChecker(Tab tab, Position pos, uint8_t liveNeighbors){
    if(fastIsAlive(tab, pos)){
        switch(liveNeighbors){
            case 2:
            case 3:
            return life;
        }
    }else{
        switch(liveNeighbors){
            case 3:
            return life;
        }
    }

    return dead;
}

cell checkNeighbors(Tab tab, Position pos){
    uint8_t liveNeighbors = 0;

    for(coor i = pos.x-1; i <= pos.x+1; i++){
        for(coor j = pos.y-1; j <= pos.y+1; j++){
            Position comp = {i, j};
            if(isAlive(tab, comp) && !isSameCell(pos, comp)){
                liveNeighbors++;
            }
        }
    }

    return rulesChecker(tab, pos, liveNeighbors);    
}

cell** nextGen(Tab *tab){
    cell **nextGrid = newGrid(tab->width, tab->length);

    for(size_t i = 0; i < tab->width; i++){
        for(size_t j = 0; j < tab->length; j++){
            Position pos = {i, j};
            if(fastIsPermanent(*tab, pos)){
                nextGrid[i][j] = tab->grid[i][j];
            }else{
                nextGrid[i][j] = checkNeighbors(*tab, pos);
            }
        }
    }

    return nextGrid;
}

void advanceGen(Tab *tab){
    cell **nextGrid = nextGen(tab);
    freeTab(tab);
    tab->grid = nextGrid;
}


void resizeGrid(Tab *tab, size_t newWidth, size_t newLength){
    resizeLength(tab, newLength);
    resizeWidth(tab, newWidth);
}

void resizeWidth(Tab *tab, size_t newWidth){
    tab->grid = realloc(tab->grid, newWidth * sizeof(cell*));
    if(tab->grid == NULL){
        printf("realloc failed at newWidth"); 
    }

    for(size_t i = tab->width; i < newWidth; i++){
        tab->grid[i] = malloc(tab->length * sizeof(cell));
        if(tab->grid[i] == NULL){
            printf("malloc failed at grid[%ld]\n", i);
            exit(1);
        }

        for(size_t j = 0; j < tab->length; j++){
            tab->grid[i][j] = false;
        }
    }

    tab->width = newWidth;
}

void resizeLength(Tab *tab, size_t newLength){
    for(size_t i = 0; i < tab->width; i++){
        tab->grid[i] = realloc(tab->grid[i], newLength * sizeof(cell));
        if(tab->grid[i] == NULL){
            printf("realloc failed at newLenght %ld", i);
            exit(1);
        }
    }

    tab->length = newLength;
}


void fastToggleLife(Tab *tab, Position pos){
    tab->grid[pos.x][pos.y] ^= life;
}

bool toggleLife(Tab *tab, Position pos){
    if(isOutside(*tab, pos)){
        return false;
    }

    fastToggleLife(tab, pos);
    return true;
}

void fastTogglePermanence(Tab *tab, Position pos){
    tab->grid[pos.x][pos.y] ^= permanent;
}

bool togglePermanence(Tab *tab, Position pos){
    if(isOutside(*tab, pos)){
        return false;
    }

    fastTogglePermanence(tab, pos);
    return true;
}


bool isOutside(Tab tab, Position pos){
    return pos.x < 0 || pos.x >= tab.width || pos.y < 0 || pos.y >= tab.length;
}

bool isSameCell(Position pos, Position comp){
    return pos.x == comp.x && pos.y == comp.y;
}

bool fastIsAlive(Tab tab, Position pos){
    return tab.grid[pos.x][pos.y] & life;
}

bool isAlive(Tab tab, Position pos){
    if(isOutside(tab, pos)){
        return false;
    }

    return fastIsAlive(tab, pos);
}

bool fastIsPermanent(Tab tab, Position pos){
    return tab.grid[pos.x][pos.y] & permanent;
}

bool isPermanent(Tab tab, Position pos){
    if(isOutside(tab, pos)){
        return false;
    }

    return fastIsPermanent(tab, pos);
}
