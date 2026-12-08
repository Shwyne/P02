//Erweiterung von P2-1.c: Zähler 1 Ziffer mit 3 Zuständen, Bereit, Läuft, gestoppt.
//Zustandwechsel über Taster an PINB0, Zähler läuft mit 10Hz, Anzeige über PORTA und PORTD wie in P2-1.c


#include <avr/io.h>
#include <util/delay.h>

// #define F_CPU 1000000UL //nicht benoetigt, da schon definiert

//Taster
#define SW 0u //Switch = unsigned int 0 ("u")
#define MeinTaster ((~PINB & (1 << SW)) >> SW) 

// Taster an PINB0 active-Low -> Inverted PINB = MeinTaster = 0, wenn Taster nicht gedrückt, 1 wenn gedrückt 
//bsp: (SW = 2u)
// PINB = 0b11111011 (Taster gedrückt)
// ~PINB = 0b00000100 (invertiert)
// 1 << SW = 0b00000100 (1 um 2 Stellen nach links -> = 3)
// ~PINB & (1 << SW) = 0b00000100 (Taster UND Maske)
// 0b00000100 >> SW = 0b00000001 (1 um 2 Stellen nach rechts -> = 1)

const unsigned char seg[10] = {
    0xC0, 0xF9, 0xA4, 0xB0, 0x99, 0x92, 0x82, 0xF8, 0x80, 0x90
};

int main(void)
{
    unsigned char Ziffer = 0;
    unsigned char tasterStatus = 0, letzterTasterStatus = 0;

    DDRA = 0xFF;        //Ausgang
    DDRB = 0x00;        //Eingang
    DDRD = 0xFF;        //Ausgang

    PORTD = 0xFE;         // nur A1 aktiv
    PORTB = 0xFF;         // interne Pull-ups

    while (1)
    {
        //Taster abfragen
        tasterStatus = MeinTaster;

        // Taster gedrückt nach losgelassen
        if((tasterStatus != letzterTasterStatus) && (tasterStatus == 1)) {
            Ziffer++;
            if(Ziffer > 9) Ziffer = 0;
            //Ziffer aktualisieren
            PORTA = seg[Ziffer];
        }
        letzterTasterStatus = tasterStatus; //Tasterstatus speichern
        _delay_ms(100); // Bestimmt auch über debounce hier
    }
}