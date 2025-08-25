//                Traffic Light + 7-Segment for PIC16F877A

// West Street LEDs
#define WEST_GREEN   RB5_bit
#define WEST_YELLOW  RB6_bit
#define WEST_RED     RB7_bit

// South Street LEDs
#define SOUTH_GREEN  RC4_bit
#define SOUTH_YELLOW RC5_bit
#define SOUTH_RED    RC6_bit

// Switches
#define MODE_SWITCH   RB0_bit   // 0 = Automatic , 1 = Manual
#define STREET_SWITCH RC7_bit

char MODE = 0;
char STREET = 0;
char STREET_SWITCH_CLICKED = 0;
char Phase = 0;


void Display_West(unsigned char value){
    unsigned char tens = value / 10;
    unsigned char units = value % 10;

    PORTB = (PORTB & 0xE1) | (tens << 1); // RB1-RB4
    PORTC = (PORTC & 0xF0) | units;       // RC0-RC3
}


void Display_South(unsigned char value){
    unsigned char tens = value / 10;
    unsigned char units = value % 10;

    PORTD = (tens << 4) | units;
}


void Countdown_West(unsigned char secW){
    signed char i;
    for(i = secW; i >= 0; i--){
        Display_West(i);
        Delay_ms(1000);
    }
}



void Countdown_South(unsigned char secS){
    signed char i;
    for(i = secS; i >= 0; i--){
        Display_South(i);
        Delay_ms(1000);
    }
}


void Automatic_Mode(){
    signed char i;
    if(phase == 0){
      WEST_GREEN = 1; WEST_YELLOW = 0; WEST_RED = 0;
      SOUTH_RED = 1; SOUTH_YELLOW = 0; SOUTH_GREEN = 0;
      for(i = 20; i >= 1; i--){
          if(MODE)
              break;
          Display_West(i);
          Display_South(i + 3); // South Red = 23s
          Delay_ms(1000);
      }
      phase++;
    }

    if(phase == 1){
      WEST_GREEN = 0; WEST_YELLOW = 1; WEST_RED = 0;
      SOUTH_RED = 1; SOUTH_YELLOW = 0; SOUTH_GREEN = 0;
      for(i = 3; i >= 1; i--){
          if(MODE)
              break;
          Display_West(i);
          Display_South(i);
          Delay_ms(1000);
      }
      phase++;
    }


    if(phase == 2){
      WEST_GREEN = 0; WEST_YELLOW = 0; WEST_RED = 1;
      SOUTH_RED = 0; SOUTH_YELLOW = 0; SOUTH_GREEN = 1;
      for(i = 12; i >= 1; i--){
          if(MODE)
              break;
          Display_West(i + 3); // West Red = 15s
          Display_South(i);
          Delay_ms(1000);
      }
      phase++;
    }

    if(phase == 3){
      WEST_GREEN = 0; WEST_YELLOW = 0; WEST_RED = 1;
      SOUTH_RED = 0; SOUTH_YELLOW = 1; SOUTH_GREEN = 0;
      for(i = 3; i >= 1; i--){
          if(MODE)
              break;
          Display_West(i);
          Display_South(i);
          Delay_ms(1000);
      }
      phase=0;
    }
}



void Manual_Mode(){
     char i = 0;
    if(!STREET_SWITCH){
        if(STREET_SWITCH_CLICKED)
            STREET_SWITCH_CLICKED = 0;
    }else{
        if(STREET){
            WEST_GREEN = 0; WEST_YELLOW = 0; WEST_RED = 1;
            SOUTH_RED = 0; SOUTH_YELLOW = 1; SOUTH_GREEN = 0;
            for(i = 3; i >= 1; i--){
              Display_West(i);
              Display_South(i);
              Delay_ms(1000);
            }
            STREET = 0;
            phase = 0;
        }else{
            WEST_GREEN = 0; WEST_YELLOW = 1; WEST_RED = 0;
            SOUTH_RED = 1; SOUTH_YELLOW = 0; SOUTH_GREEN = 0;
            for(i = 3; i >= 1; i--){
              Display_West(i);
              Display_South(i);
              Delay_ms(1000);
            }
            STREET = 1;
            phase = 2;
        }
    }
    if(STREET == 0){
        WEST_GREEN = 1; WEST_YELLOW = 0; WEST_RED = 0;
        SOUTH_RED = 1; SOUTH_YELLOW = 0; SOUTH_GREEN = 0;
        Display_West(99);
        Display_South(99);
        phase = 0;
    }else{ // South active
        WEST_GREEN = 0; WEST_YELLOW = 0; WEST_RED = 1;
        SOUTH_RED = 0; SOUTH_YELLOW = 0; SOUTH_GREEN = 1;
        Display_West(99);
        Display_South(99);
        phase = 2;
    }
}



//      MAIN
void main(){
    TRISB = 1;  // RB0 = input
    TRISC = 128;  // RC7 = input
    TRISD = 0x00;        // portD= outputs
    GIE_bit = 1;
    INTE_bit = 1;
    PORTB = 0; PORTC = 0; PORTD = 0;

    while(1){
        if(MODE == 0)
            Automatic_Mode();
        else
            Manual_Mode();
    }
}


void Interrupt(){
     if(INTF_bit){
         INTF_bit = 0;
         if(MODE){
             MODE = 0;
         }else{
             MODE = 1;
         }
     }
}