# Proiect-Electronica-Digitala-Atmega32-Ceas de Sah
Specificații Tehnice:
Microcontroller: ATmega32 (Arhitectură AVR)
Platformă: EasyAVR v7 Development Board
IDE: Microchip Studio (Atmel Studio 7.0)
Limbaj: Embedded C

Funcționalități:
Acest proiect transformă placa de dezvoltare EasyAVR v7 (ATmega32) într-un ceas de șah digital complet funcțional. 
Mai jos sunt detaliate funcționalitățile principale și modul lor de implementare:
1. Cronometrare Independentă (Dual Countdown Timer)Ce face: Ține evidența timpului rămas pentru fiecare jucător în mod independent. Când un jucător face mutarea și apasă butonul, timpul său se oprește, iar cronometrul adversarului pornește instantaneu. Când timpul unui jucător ajunge la 00:00, jocul se blochează automat (Game Over).Cum funcționează intern: Logica este gestionată de un "State Machine" (mașină cu stări) condus de variabila jucator_activ (0 = Pauză, 1 = Tura Jucătorului 1, 2 = Tura Jucătorului 2).
2. Moduri de Timp Selectabile (Time Control Modes)Ce face: Înainte de a începe partida, utilizatorul poate alege durata jocului dintr-o singură apăsare de buton.Cum funcționează intern: Butonul PB2 comută variabila globală timp_start între 5 minute (mod Standard) și 2 minute (mod Blitz). Modificarea este permisă doar cât timp jocul se află în starea de Pauză/Setup.
3. Funcție de Pauză și Reset (Pause & Reset)Ce face: Permite întreruperea de urgență a partidei sau resetarea jocului pentru o nouă rundă.Cum funcționează intern: Apăsarea butonului PB2 în timpul desfășurării partidei trece variabila jucator_activ în 0 (oprind astfel ambele cronometre) și resetează secundele și minutele la valoarea setată anterior (2 sau 5 minute).
4. Afișaj Dinamic pe 7-Segmente (Multiplexing)Ce face: Afișează timpul jucătorului curent în format MM:SS folosind cei 4 digiți ai plăcii.Cum funcționează intern: Deoarece pinii de date ai celor 4 digiți sunt legați în paralel, se folosește tehnica de multiplexare. În rutina de întrerupere, un singur digit este activat pentru scurt timp (aprox. 1 ms), afișând cifra corespunzătoare. Schimbarea rapidă a digiților creează iluzia optică că toți cei 4 digiți sunt aprinși simultan.
5. Precizie Hardware (Hardware Timer & CTC Mode)Ce face: Asigură scurgerea perfectă și precisă a timpului, fără a bloca microcontrolerul cu funcții software de tip delay().Cum funcționează intern: Este utilizat Timer-ul 0 hardware al microcontrollerului ATmega32 configurat în modul CTC (Clear Timer on Compare Match). Cu un prescaler setat la 64 și o valoare de comparare de 125, timer-ul generează o întrerupere (ISR) exact la fiecare milisecundă. După numărarea a 1000 de astfel de întreruperi, programul scade o secundă din timpul jucătorului activ.
Controale

La pornire: Pe ecran va apărea 05:00 (Modul 5 minute).

1. Buton PB2 (Mod): Apasă o dată pentru a schimba timpul de start la 02:00. Mai apasă o dată pentru a reveni la 05:00.

2. Buton PB0 (Jucător 1): Când Jucătorul 1 mută, apasă acest buton. Timpul lui se va opri, iar timpul Jucătorului 2 va începe să scadă.

3. Buton PB1 (Jucător 2): Când Jucătorul 2 mută, apasă acest buton. Timpul lui se va opri, iar timpul Jucătorului 1 va începe să scadă.

4. Buton PB2 (Reset): Dacă este apăsat în timpul partidei, jocul se oprește instantaneu și timpii sunt resetați la starea inițială.
