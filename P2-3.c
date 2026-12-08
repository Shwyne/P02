//Erweiterung von P2-3.c: Zähler auf 3 ziffern erweitert (Alle ziffern zeigen die gleiche Zahl an)
//PORTD für Auswahl der ziffern (A1, A2, A3) - Active LOW


#include <avr/io.h>
#include <util/delay.h>

// #define F_CPU 1000000UL //nicht benoetigt, da schon definiert

#define delay 10
#define SchleifenProSekunde 1000 / delay

const unsigned char seg[10] = {
    0xC0, 0xF9, 0xA4, 0xB0, 0x99, 0x92, 0x82, 0xF8, 0x80, 0x90
};

unsigned char ziffer = 0;


//Taster
#define SW 0u //Switch = unsigned int 0 ("u")
#define MeinTaster ((~PINB & (1 << SW)) >> SW) 

void updateAnzeige(void){
    
    static unsigned char index = 0; //Aktuelle ziffer, die angezeigt wird
    
    PORTD = 0xFF; //Alle ziffern deaktivieren
    PORTA = seg[ziffer]; //Signal für ziffer auf PORTA ausgeben
    PORTD = ~(1 << index); //Aktuelle ziffer aktivieren (Active LOW)
    // b1111 1110 index = 0, b1111 1101 index = 1, b1111 1011 index = 2 -> A1, A2, A3 = Low = active
    
    index++;
    if(index > 2) index = 0; //Index auf 2 begrenzen
    return;
}
    


int main(void)
{
    //unsigned char tasterStatus = 0, letzterTasterStatus = 0;
    unsigned char zaehler = 0; 

    DDRA = 0xFF;
    DDRD = 0xFF;
    PORTD = 0xFE;         // nur A1 aktiv
    DDRB = 0x00;          // Port B Eingang
    PORTB = 0xFF;         // interne Pull-ups an

    while (1)
    {
        if(zaehler >= SchleifenProSekunde) {
            ziffer++;
            if(ziffer > 9) ziffer = 0;
            zaehler = 0; 
        }
        zaehler++;

        //Taster abfragen
        /*tasterStatus = MeinTaster;
        // Taster gedrückt nach losgelassen
        if((tasterStatus != letzterTasterStatus) && (TasterStatus == 1)) {
        }
        letzterTasterStatus = tasterStatus; //Tasterstatus speichern*/

        updateAnzeige();
        _delay_ms(delay);
    }
}