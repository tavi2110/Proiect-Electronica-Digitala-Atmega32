/*
 * ProiectED_NoBuzzer.c
 *
 * Hardware:
 * - Display: PORTA (PA0-PA3) si PORTC
 * - Butoane: PB0 (Jucator 1), PB1 (Jucator 2), PB2 (Mod/Reset)
 */ 

#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <stdbool.h>

// Variabile globale
int digit = 0;
int ms = 0;

// Timpii jucatorilor
int m1 = 5, s1 = 0;
int m2 = 5, s2 = 0;

// Setari joc
int timp_start = 5; // 5 minute default
int jucator_activ = 0; // 0=Pauza, 1=Jucator1, 2=Jucator2
bool game_over = false;

// Variabile pentru afisare curenta
int m_afisat = 5;
int s_afisat = 0;

// Functia de afisare
void display(uint8_t p, uint8_t c)
{
	PORTA &= 0b11110000;
	PORTC &= 0b00000000;
	
	switch(c){
		case 0: PORTC |= 0b00111111; break;
		case 1: PORTC |= 0b00000110; break;
		case 2: PORTC |= 0b01011011; break;
		case 3: PORTC |= 0b01001111; break;
		case 4: PORTC |= 0b01100110; break;
		case 5: PORTC |= 0b01101101; break;
		case 6: PORTC |= 0b01111101; break;
		case 7: PORTC |= 0b00000111; break;
		case 8: PORTC |= 0b01111111; break;
		case 9: PORTC |= 0b01101111; break;
	}
	
	switch(p){
		case 1: PORTA |= 0b00000001; break;
		case 2: PORTA |= 0b00000010; break;
		case 3: PORTA |= 0b00000100; break;
		case 4: PORTA |= 0b00001000; break;
	}
}

// Initializare Timer 0 
void init_timer_0_int(){
	SREG |= 1<<7;               // Global Interrupt Enable
	TCCR0 = 0b00001011;         // CTC, Prescaler 64
	TCNT0 = 0;
	OCR0 = 125;                 // 1ms la 8MHz
	TIMSK |= 0b00000010;        
}

// Intrerupere 
ISR(TIMER0_COMP_vect)
{
	digit++;
	// Alegem ce timp afisam
	if(jucator_activ == 2) {
		m_afisat = m2;
		s_afisat = s2;
	} else {
		m_afisat = m1;
		s_afisat = s1;
	}

	switch(digit)
	{
		case 1: display(4, s_afisat % 10); break;       
		case 2: display(3, (s_afisat / 10) % 10); break; 
		case 3: display(2, m_afisat % 10); break;        
		case 4: display(1, (m_afisat / 10) % 10); digit=0; break; 
	}
	ms++;
	if (ms >= 1000){
		ms = 0;
		
		if(game_over == false) {
			// Scade timpul pentru Jucator 1
			if(jucator_activ == 1) {
				if(s1 == 0) {
					if(m1 == 0) {
						game_over = true; 
					} else {
						m1--;
						s1 = 59;
					}
				} else {
					s1--;
				}
			}
			// Scade timpul pentru Jucator 2
			else if(jucator_activ == 2) {
				if(s2 == 0) {
					if(m2 == 0) {
						game_over = true;
					} else {
						m2--;
						s2 = 59;
					}
				} else {
					s2--;
				}
			}
		}
	}
}

int main(void)
{
	// Configurare Porturi
	DDRA |= 0b00001111; 
	DDRC |= 0b11111111; 
	
	DDRB &= ~(1<<0); 
	DDRB &= ~(1<<1);
	DDRB &= ~(1<<2);

	init_timer_0_int();

	bool starePB0 = false;
	bool starePB1 = false;
	bool starePB2 = false;

	while (1) 
	{
		// Daca P1 se apasa, se activeaza P2
		if(PINB & (1<<0)) 
		{
			if(starePB0 == 0 && !game_over)
			{
				starePB0 = 1;
				jucator_activ = 2; 
			}
		}
		else starePB0 = 0;

		// Daca P2 se apasa, se activeaza P1
		if(PINB & (1<<1))
		{
			if(starePB1 == 0 && !game_over)
			{
				starePB1 = 1;
				jucator_activ = 1; // Muta randul la P1
			}
		}
		else starePB1 = 0;

		// Butonul de Reset / Modificare timp
		if(PINB & (1<<2))
		{
			if(starePB2 == 0)
			{
				starePB2 = 1;
				if(jucator_activ != 0) {
					// Daca jocul e pornit, il punem in reset/pauza
					jucator_activ = 0;
					game_over = false;
					m1 = timp_start; s1 = 0;
					m2 = timp_start; s2 = 0;
				}
				else {
					// Daca e in pauza, schimbam durata jocului (2 sau 5 min)
					if(timp_start == 5) timp_start = 2;
					else timp_start = 5;
					
					m1 = timp_start; s1 = 0;
					m2 = timp_start; s2 = 0;
				}
			}
		}
		else starePB2 = 0;
	}
}