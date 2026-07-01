#include <LPC21xx.h>
#include "keypad.h"

#define R1 (1<<16)
#define R2 (1<<17)
#define R3 (1<<18)
#define R4 (1<<19)

#define C1 (1<<20)
#define C2 (1<<21)
#define C3 (1<<22)
#define C4 (1<<23)

char keytbl[4][4]={
{'1','2','3','A'},
{'4','5','6','B'},
{'7','8','9','C'},
{'*','0','#','D'}
};

void keypad_init()
{
    IO1DIR |= (R1|R2|R3|R4);
    IO1DIR &= ~(C1|C2|C3|C4);
}

char keypad_scan()
{
    unsigned int row,col;

    unsigned int rows[4]={R1,R2,R3,R4};
    unsigned int cols[4]={C1,C2,C3,C4};

    for(row=0;row<4;row++)
    {
        IO1SET = R1|R2|R3|R4;
        IO1CLR = rows[row];

        for(col=0;col<4;col++)
        {
            if(!(IO1PIN & cols[col]))
            {
                while(!(IO1PIN & cols[col]));
                return keytbl[row][col];
            }
        }
    }

    return 0;
}