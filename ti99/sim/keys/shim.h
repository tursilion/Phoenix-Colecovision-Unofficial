// The PC build of the keyboard adapter's kb.c, as the reference
#include <cstdint>
#include <cstring>
#include <cstdio>
#define PROGMEM
#define pgm_read_byte_near(p) (*(p))
#define ISR(x) void isr_##x()
static unsigned char PORTA, PORTB, PORTD, DDRB, DDRD, PIND, MCUCR;
#define DATA_HIGH
#define DATA_LOW
#define CLOCK_LOW
#define CLOCK_NORMAL
#define KEY_LEDS 0xED, 1
#define KEY_RESET 0xFF, 1
#define LED_SCROLL 1
#define LED_NUM 2
#define LED_CAPS 4
#define cli()
#define putserialchar(c)
#define CheckTIPolling()
#define flipled(x)
extern volatile unsigned char ack_valid;
static void delay(int) { ack_valid = 0; }
void decode(unsigned char sc);
int send_cmd(unsigned char cmd, unsigned char par);
void UpdateKbLEDs();
unsigned char remapnumlock(unsigned char in);
unsigned char remapscrolllock(unsigned char in);
void StartCmd();
