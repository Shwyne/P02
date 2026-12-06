//Erweiterung von P2-3.c: Zähler auf 3 Ziffern erweitern - Dreistellige Zahlen


#include <avr/io.h>
#include <util/delay.h>

#define F_CPU 1000000UL

const unsigned char seg[10] = {
    0xC0, 0xF9, 0xA4, 0xB0, 0x99, 0x92, 0x82, 0xF8, 0x80, 0x90
};

unsigned char Ziffern[3] = {0, 0, 0};
uint16_t Zaehler = 0;

# define TASTER_PIN PINB0
# define DEBOUNCE_COUNT 5

void splitZaehlerToZiffern(void){

    //Zähler in 3 Ziffern aufteilen
    Ziffern[0] = Zaehler / 100; //Hunderterstelle
    Ziffern[1] = (Zaehler / 10) % 10; //Zehnerstelle
    Ziffern[2] = Zaehler % 10; //Einerstelle

    return;
}

void updateAnzeige(void){

    static unsigned char indexAnzeige = 0; //Aktuelle Ziffer, die angezeigt wird

    PORTD = 0xFF; //Alle Ziffern deaktivieren
    PORTA = seg[Ziffern[indexAnzeige]]; //Signal für Ziffer auf PORTA ausgeben
    PORTD = ~(1 << indexAnzeige); //Aktuelle Ziffer aktivieren (Active LOW)
    indexAnzeige++;

    if(indexAnzeige > 2) indexAnzeige = 0; //Index auf 2 begrenzen

    return;
}
    


int main(void)
{
    unsigned char tasterStatus = 0, letzterTasterStatus = 0;
	unsigned char zeitZaehler = 0;
	unsigned char zustand = 0; //0 = ready, 1 = Laeuft, 3 = gestoppt
    unsigned char debounceZaehler = 0;

    DDRA = 0xFF;
    DDRD = 0xFF;
    PORTD = 0xFE;         // nur A1 aktiv
    DDRB = 0x00;          // Port B Eingang
    PORTB = 0xFF;         // interne Pull-ups an

    while (1)
    {
        //Taster gedrückt (Erkennt erst ab DEBOUNCE_COUNT aufeinanderfolgenden Abfragen, um Prellen zu vermeiden)
	    if(!(PINB & (1 << TASTER_PIN))){
            if(debounceZaehler < DEBOUNCE_COUNT){
                debounceZaehler++;
            }
            else{
                debounceZaehler = 0;
            }
        }
        //Tastendruck sicher erkannt, Zustand wechseln
        if((debounceZaehler == DEBOUNCE_COUNT) && (letzterTasterStatus == 1)){
            zustand++;
            if(zustand > 2) zustand = 0;
            letzterTasterStatus = 0;
            debounceZaehler = 0;
        }
        //Taster losgelassen, Tasterstatus merken nachdem Prellen abgeklungen ist
        if((PINB & (1 << TASTER_PIN)) && (letzterTasterStatus == 0)){
            if(debounceZaehler < DEBOUNCE_COUNT){
                debounceZaehler++;
            }
            else{
                debounceZaehler = 0;
                letzterTasterStatus = 1;
            }
        }

        if(zustand == 0) && ((Ziffer != zeitZaehler) || (Ziffer != 0)){
            Ziffer = 0;
            zeitZaehler = 0;
        }
        else if(zustand == 1){
            zeitZaehler++;
            if(zeitZaehler >= 100){
                zeitZaehler = 0;
                Zaehler++;
            }
        }
        //Ziffer begrenzen
        if(Ziffer > 999) Ziffer = 0;
        //Ziffern aktualisieren
        splitZaehlerToZiffern();
        updateAnzeige();

        _delay_ms(10);
    }
}