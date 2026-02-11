uint32_t* GPIObase = (uint32_t*)0x42020400;  //gpiob

uint32_t* GPIOSet = GPIObase +0x18/4 ;
uint32_t* GPIOClear = GPIObase +  0x28 / 4;
uint32_t mask = 1 << 3;
void setup() {
  pinMode(D2, OUTPUT);
}
void loop() {
  *GPIOSet = mask;
  *GPIOClear = mask;
}
