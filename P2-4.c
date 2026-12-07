//Erweiterung von P2-3.c: Zähler auf 3 Ziffern erweitern - Dreistellige Zahlen


#include <avr/io.h>
#include <util/delay.h>

#define F_CPU 1000000UL

#define delay 100
#define SchleifenProSekunde 1000 / delay

const unsigned char seg[10] = {
    0xC0, 0xF9, 0xA4, 0xB0, 0x99, 0x92, 0x82, 0xF8, 0x80, 0x90
};

unsigned char Ziffern[3] = {0, 0, 0};
uint16_t Zaehler = 0;
uint16_t SchleifenZaehler = 0;

//Taster
#define SW 0u //Switch = unsigned int 0 ("u")
#define MeinTaster ((~PINB & (1 << SW)) >> SW) 

void splitZaehlerToZiffern(void){

    //Zähler in 3 Ziffern aufteilen
    Ziffern[0] = Zaehler / 100; //Hunderterstelle
    Ziffern[1] = (Zaehler / 10) % 10; //Zehnerstelle
    Ziffern[2] = Zaehler % 10; //Einerstelle

    //E.g. 832:
    //Ziffern[0] = 832 / 100 = 8 (abgerundet, weil char)
    //Ziffern[1] = (832 / 10) % 10 = 83 % 10 = 3 (83 / 10 , davon der Rest)
    //Ziffern[2] = 832 % 10 = 2 (Rest von 832/10 = 2)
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
	unsigned char zustand = 0; //0 = ready, 1 = Laeuft, 3 = gestoppt

    DDRA = 0xFF;
    DDRD = 0xFF;
    PORTD = 0xFE;         // nur A1 aktiv
    DDRB = 0x00;          // Port B Eingang
    PORTB = 0xFF;         // interne Pull-ups an

    while (1)
    {
        tasterStatus = MeinTaster;

        if ((tasterSatus != letzterTasterStatus) && (tasterStatus == 1)) {
            zustand++;
            if(zustand > 2) zustand = 0;
        }
        letzterTasterStatus = tasterStatus; //Tasterstatus speichern

        if((zustand == 0) && (Zaehler != 0)){   //Wenn Bereit-Modus und Zähler noch nicht zurückgesezt
            Zaehler = 0;
        }

        else if(zustand == 1){  //Timer läuft
            SchleifenZaehler++;     //Schleifenzähler, damit Display Multiplexed werden kann
            if(Schleifenzaehler >= SchleifenProSekunde){ //Wenn 1 Sekunde vergangen
                Zaehler++;  //Zähler ++
                SchleifenZaehler = 0;   //Schleifenzähler zurücksetzen
            }  
        }
        
        //Max Zahl = 999
        if(Zaehler > 999) Zaehler = 0;

        //Ziffern aktualisieren
        splitZaehlerToZiffern();
        updateAnzeige();


        
        _delay_ms(100);
    }
}