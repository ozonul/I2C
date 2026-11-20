#define scl B00000001     //chose the clock pin with 1
#define sda B00000010     //h
#define v_meas B00000000  //same for v
#define f_meas B00000000  //same for f
#define sdacl (scl | sda)
#define time 1
int ackk = 0;

void timer_start(){
  TCCR1A =0;
  TCCR1B =0;
  TCNT1=0;
  TCCR1B |= B00000010;  //0.5us -> one tick
}

void timer_wait(int us){
  int start = TCNT1;
  int ticks =  us * 2;         

  while((TCNT1 - start)<ticks){   
  }

}

void sda_release() {  //high
  DDRB &= ~sda;
}

void sda_low() {
  DDRB |= sda;
}

void scl_release() {  //high
  DDRB &= ~scl;
}

void scl_low() {
  DDRB |= scl;
}

void ack() {
  sda_release();
  timer_wait(time);
  scl_release();
  timer_wait(time);
  if ((PINB & sda) != 0) {
    ackk = 0;  //if pinB 1 ->> 1 --> 1 dif 0 -->ack 0  ack 0 ->no ackk
  } else {
    ackk = 1;
  }

  scl_low();
  timer_wait(time);
}

void start_02c() {
  sda_release();
  scl_release();
  timer_wait(time);
  sda_low();
  timer_wait(time);
  scl_low();  // scl low  00000000
  timer_wait(time);
  o2c(0x78);
}
void stop_02c() {
  sda_low();
  timer_wait(time);
  scl_release();
  timer_wait(time);
  sda_release();
  timer_wait(time);
}

void o2c(byte data) {
  for (int i = 7; i >= 0; i--) {  //01000001 -> 0000000
    byte bitValue = (data >> i) & 1;
    if (bitValue == 1) {
      sda_release();
    } else {
      sda_low();
    }
    timer_wait(time);
    scl_release();
    timer_wait(time);
    scl_low();
    timer_wait(time);
  }
  ack();
  timer_wait(time);
  if (ack == 1) {
  
  } if (ack == 0) {
    stop_02c();
    
  }
}


void setup() {
  timer_start();

  PORTB &= ~sdacl;  //by defaul sda and scl is low
  DDRB &= ~sdacl;   // set as input
 

  start_02c();
  
  o2c(B00000000);  // Control byte: commands
  o2c(B11010101);// Clock Divider
  o2c(B10000000);
  o2c(B10101000);// Multiplex Ratio
  o2c(B00111111);
  o2c(B11011010); // COM Pins Hardware Configuration
  o2c(B00010010);
  o2c(B10001101);  // Charge pump
  o2c(B00010100);  // Charge pump ON
  o2c(B10101111);  // Display ON
  stop_02c();

  start_02c();
  
  o2c(B00000000);  // Control byte: commands
  o2c(B00100000);  // Set memory addressing mode
  o2c(B00000000);  // Horizontal addressing mode
  o2c(B00100001);  // Set column address
  o2c(B00000000);  // Start column = 0
  o2c(B01111111);  // End column = 127
  o2c(B00100010);  // Set page address
  o2c(B00000000);  // Start page = 0
  o2c(B00000111);  // End page = 7
  stop_02c();

  start_02c();
 
  o2c(B01000000);  // display data
  for (int i = 0; i < 1024; i++) {
    o2c(B00000000);  // Turn pixels Off
  }
  stop_02c();
  
}

void loop() {

  start_02c();
 
  o2c(B00000000);  // Control byte: commands
  o2c(B00100001);  // Set column address
  o2c(B00111101);  // Start column = 61
  o2c(B01000001);  // End column = 65
  o2c(B00100010);  // Set page address
  o2c(B00000001);  // Start page
  o2c(B00000110);  // End page
  stop_02c();

  start_02c();
 
  o2c(B01000000);  //data controll

  for (int l = 0; l < 30; l++) {
    o2c(B11111111);
  }
  stop_02c();

  start_02c();
 
  o2c(B00000000);  // Control byte: commands
  o2c(B00100001);  // Set column address
  o2c(B01110001);  // Start column = 61
  o2c(B01110101);  // End column = 65
  o2c(B00100010);  // Set page address
  o2c(B00000001);  // Start page
  o2c(B00000110);  // End page
  stop_02c();

  start_02c();
 
  o2c(B01000000);  //data controll

  for (int l = 0; l < 30; l++) {
    o2c(B11111111);
  }
  stop_02c();
  
}
