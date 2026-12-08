//Erweiterung von P2-3.c: Zähler auf 3 Ziffern erweitern - Dreistellige Zahlen


#include <avr/io.h>
#include <util/delay.h>

// #define F_CPU 1000000UL //nicht benoetigt, da schon definiert

#define delay 10
#define SchleifenProSekunde 1000 / delay

const unsigned char seg[10] = {
    0xC0, 0xF9, 0xA4, 0xB0, 0x99, 0x92, 0x82, 0xF8, 0x80, 0x90
};

unsigned char Ziffern[3] = {0, 0, 0};
uint16_t zaehler = 0;
uint16_t schleifenZaehler = 0;

//Taster
#define SW 0u //Switch = unsigned int 0 ("u")
#define MeinTaster ((~PINB & (1 << SW)) >> SW) 

void splitZaehlerToZiffern(void){

    //Zähler in 3 Ziffern aufteilen
    Ziffern[0] = zaehler / 100; //Hunderterstelle
    Ziffern[1] = (zaehler / 10) % 10; //Zehnerstelle
    Ziffern[2] = zaehler % 10; //Einerstelle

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
	unsigned char zustand = 0; //0 = reset+ready, 1 = Laeuft, 3 = gestoppt

    DDRA = 0xFF;
    DDRD = 0xFF;
    PORTD = 0xFE;         // nur A1 aktiv
    DDRB = 0x00;          // Port B Eingang
    PORTB = 0xFF;         // interne Pull-ups an

    while (1)
    {
        //Taster abfragen, speichern, Zustand verarbeiten, speichern
        tasterStatus = MeinTaster;
        if ((tasterStatus != letzterTasterStatus) && (tasterStatus == 1)) {
            zustand++;
            if(zustand > 2) zustand = 0;
        }
        letzterTasterStatus = tasterStatus; //Tasterstatus speichern

        //Modus Reset+Ready, Zaehler reset, wenn nicht 0
        if((zustand == 0) && (zaehler != 0)){   //Wenn Bereit-Modus und Zähler noch nicht zurückgesezt
            zaehler = 0;
        }

        //Modus Timer laeuft. Schleifenzaehler ermoeglicht Multiplexing
        else if(zustand == 1){  //Timer läuft
            schleifenZaehler++;     //Schleifenzähler, damit Display Multiplexed werden kann
            if(schleifenZaehler >= SchleifenProSekunde){ //Wenn 1 Sekunde vergangen
                zaehler++;  //Zähler ++
                schleifenZaehler = 0;   //Schleifenzähler zurücksetzen
            }  
        }
        
        //Max Zahl = 999 auf Display, also reset bei 1000
        if(zaehler > 999) zaehler = 0;

        //Ziffern aktualisieren
        splitZaehlerToZiffern();
        updateAnzeige();


        //Delay bestimmt massgeblich die Frequenz des Multiplexings. 
        //bspw. Delay = 10ms -> 100Hz Multiplexing
        _delay_ms(delay);
    }
}