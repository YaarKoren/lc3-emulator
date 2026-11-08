.ORIG x3000    

    LEA R0, HI    
    LD R2, TEN; 
    LD R4, ZERO;

LOOP_START        
    PUTS
    ADD R4, R4, #1
    STR R4, R0, #0;
    ADD R2, R2, #-1; 
    
    BRnp LOOP_START; 
    
    HALT; 


ZERO     .FILL #48;
TEN      .FILL #10;
HI         .STRINGZ "0: I Love C++!!\n"; 
.END