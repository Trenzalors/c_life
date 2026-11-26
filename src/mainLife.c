#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#include "life.h"

enum Actions{
    CONTINUE = 1,
    INVERSE,
    PERMANENT,
    RESIZE,
    STOP
};

enum ResizeOptions{
    INVALID = 0,
    WIDTH = 1,
    LENGTH,
    BOTH,
    CANCEL
};


void printPrompt();

void inverser(Tab *tab);
void togglePermanent(Tab *tab);

void resizer(Tab *tab);
void widthResizer(Tab *tab);
void lengthResizer(Tab *tab);
void gridResizer(Tab *tab);


int main(int argc, char **argv){
    const unsigned int base_size = 10;
    unsigned long long width = base_size, length = base_size;
    if(argv[1]){
        width = atol(argv[1]);
        if(argv[2]){
            length = atol(argv[2]);
        }else{
            length = atol(argv[1]);
        }
    }

    Tab tab = initTab(width, length);

    //makes a square
    tab.grid[1][1] = life;
    tab.grid[1][2] = life;
    tab.grid[2][1] = life;

    // dies on first gen
    tab.grid[1][5] = life;

    // immortal
    tab.grid[1][8] = life | permanent;

    // wall
    tab.grid[3][8] = dead | permanent;
    // wall's checker
    tab.grid[4][7] = life;
    tab.grid[4][8] = life;
    tab.grid[4][9] = life;

    //flicker
    tab.grid[7][6] = life;
    tab.grid[7][7] = life;
    tab.grid[7][8] = life;

    //floater
    tab.grid[7][1] = life;
    tab.grid[7][2] = life;
    tab.grid[7][3] = life;
    tab.grid[8][3] = life;
    tab.grid[9][2] = life;

    char *buff = NULL;
    size_t sz;
    int input;
    do{
        printTab(tab);
        printf("\n");

        printPrompt();

        getline(&buff, &sz, stdin);
        input = atoi(buff);
        printf("\n");

        switch(input){
            case CONTINUE:
            advanceGen(&tab);
            break;

            case INVERSE:
            inverser(&tab);
            printf("\n");
            break;

            case PERMANENT:
            togglePermanent(&tab);
            printf("\n");
            break;

            case RESIZE:
            resizer(&tab);
            printf("\n");
            break;

            case STOP:
            break;

            default:
            printf("invalid action\n\n");
            break;
        }
    }while(input != STOP);

    free(buff);
    freeTab(&tab);
}

void printPrompt(){
    printf("%d) keep going\n", CONTINUE);
    printf("%d) inverse a cell\n", INVERSE);
    printf("%d) fix or unfix a cell\n", PERMANENT);
    printf("%d) resize the grid\n", RESIZE);
    printf("%d) stop\n", STOP);
    
    printf("\n");

    printf("next action : ");
}

Position positionGetter(){
    Position pos;
    char *buff = NULL;
    size_t sz;

    printf("position x : ");
    getline(&buff, &sz, stdin);
    pos.x = atol(buff)-1;

    printf("position y : ");
    getline(&buff, &sz, stdin);
    pos.y = atol(buff)-1;

    free(buff);

    return pos;
}

void inverser(Tab *tab){
    Position pos = positionGetter();

    bool result = toggleLife(tab, pos);
    if(!result){
        printf("position given outside of grid\n");
    }
}

void togglePermanent(Tab *tab){
    Position pos = positionGetter();

    bool result = togglePermanence(tab, pos);
    if(!result){
        printf("position given outside of grid\n");
    }
}


void printResizePrompt(){
    printf("%d) resize width\n", WIDTH);
    printf("%d) resize length\n", LENGTH);
    printf("%d) resize both\n", BOTH);
    printf("%d) cancel\n", CANCEL);
        
    printf("\n");

    printf("option : ");
}

void resizer(Tab *tab){
    char *buff = NULL;
    size_t sz;
    int option;

    do{
        printResizePrompt();
        
        getline(&buff, &sz, stdin);
        option = atoi(buff);
        printf("\n");

        switch(option){
            case WIDTH:
            widthResizer(tab);
            break;

            case LENGTH:
            lengthResizer(tab);
            break;

            case BOTH:
            gridResizer(tab);
            break;

            case CANCEL:
            free(buff);
            return;

            default:
            option = INVALID;
            printf("invalid option\n\n");
            break;
        }
    }while(option == INVALID);

    free(buff);
}

size_t sizeGetter(){
    char *buff = NULL;
    size_t sz;
    size_t size;
    
    getline(&buff, &sz, stdin);
    size = atol(buff);

    free(buff);
    return size;
}

size_t widthGetter(){
    printf("enter new width : ");
    size_t newWidth = sizeGetter();
    return newWidth;
}

size_t lengthGetter(){
    printf("enter new length : ");
    size_t newLength = sizeGetter();
    return newLength;
}

void widthResizer(Tab *tab){
    size_t newWidth = widthGetter();
    resizeWidth(tab, newWidth);
}

void lengthResizer(Tab *tab){
    size_t newLength = lengthGetter();
    resizeLength(tab, newLength);
}

void gridResizer(Tab *tab){
    size_t newWidth = widthGetter();
    size_t newLength = lengthGetter();
    resizeGrid(tab, newWidth, newLength);
}
