//Einfacher Zähler für 1 Ziffer 7-Segment-Anzeige
//Ziffer über PORTA, Auswahl Ziffer über PORTD
//PORTD = 0xFE => A1 = LOW (aktiv), A2/A3 = HIGH (aus)
//PORTA Signale aus Verschaltung Segmente ablesen. Array vermutlich dp-g-f-e-d-c-b-a
//Tabelle Signale -> HEX-Wert für Zahlen
//
//Ziffer | dp g f e | d c b a | 0x   
//----------------------------------
//   0   | 1  1 0 0 | 0 0 0 0 | 0xC0
//   1   | 1  1 1 1 | 1 0 0 1 | 0xF9
//   2   | 1  0 1 0 | 0 1 0 0 | 0xA4
//   3   | 1  0 1 1 | 0 0 0 0 | 0xB0
//   4   | 1  0 0 1 | 1 0 0 1 | 0x99
//   5   | 1  0 0 1 | 0 1 0 0 | 0x92
//   6   | 1  0 0 0 | 0 1 0 0 | 0x82
//   7   | 1  1 1 1 | 1 0 0 0 | 0xF8
//   8   | 1  0 0 0 | 0 0 0 0 | 0x80
//   9   | 1  0 0 1 | 0 0 0 0 | 0x90


#include <avr/io.h>
#include <util/delay.h>

const unsigned char seg[10] = {
    0xC0, 0xF9, 0xA4, 0xB0, 0x99, 0x92, 0x82, 0xF8, 0x80, 0x90
    // 0,    1,    2,    3,    4,    5,    6,    7,    8,    9
};

int main(void)
{
    unsigned char ziffer = 0;

    DDRA = 0xFF;      // Segmente: Ausgang
    DDRD = 0xFF;      // Anoden:   Ausgang
    PORTD = 0xFE;     // A1 = LOW (aktiv), A2 und A3 = HIGH (aus)

    while (1)
    {
        PORTA = seg[ziffer];    // Signal für Ziffer auf PORTA ausgeben
        ziffer++;               //Ziffer um 1 erhöhen
        if (ziffer > 9) ziffer = 0;     //Ziffer auf 9 begrenzen -> zurück auf 0, wenn > 9
        _delay_ms(1000);    //1 Sekunde warten
    }
}