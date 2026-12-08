//Einfaches Programm zum Testen des Boards (LED-Array an Port A)
#include <avr/io.h>
#include <util/delay.h>

//#define F_CPU 1000000UL //nicht benoetigt, da schon definiert

int main(void){

    int x=0;     //Zähler für Segmente
    DDRA = 0xff; // Ausgang Segmente


    while(1){
        PORTA = x;  //Signal für Segmente auf PortA ausgeben
        x++;    //Zähler um 1 erhöhen
        _delay_ms(1000);    //1 Sekunde warten
    }
}
