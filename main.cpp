#include "tetris.hpp"

int main() {
    // zmienna na wypadek bledow alokacji
    bool all_err = false;
    // Inicjalizacja planszy, renderera, tetromino oraz zegara
    Plansza p1;
    Renderer r1;
    Tetromino* t1;
    Zegar z1;
    Punktacja pk1;
    char key;
    // Alokuje pierwsze tetromino
    t1 = new Tetromino;
    // Pêtla gry - dzia³a dopóki nie zamkniêto okna
    while (1) {
        // Pêtla gry - dzia³a do momentu up³ywu czasu okreœlonego przez zegar
        for (z1.Start(); !z1.Przerwij(); ) {
            // Wyœwietlenie planszy i aktualnego tetromino
            r1.Display(*t1, p1, pk1);
            // Odczytanie naciœniêtego klawisza
            key = GetCharPressed();
            // Aktualizacja po³o¿enia tetromino w planszy na podstawie klawisza
            t1->Ruch(p1, key);
        }
        // Sprawdzenie kolizji tetromino z plansz¹
        if (p1.Kolizja(*t1)) {
            // Aktualizacja planszy po zakoñczeniu ruchu tetromino
            p1.AktualizujPlansze(*t1);
            // Sprawdzenie czy s¹ pe³ne wiersze i ich usuniêcie
            p1.PelneWiersze(pk1);
            // Zniszczenie obecnego tetromino i stworzenie nowego
            delete t1;
            t1 = new Tetromino;
            // logika konczenia gry z powodu stanu gry lub bledow alokacji
            if (t1 == nullptr) {
                all_err = true;
                break;
            } else if (p1.PrzerwijGre(*t1)) {
                break;
            }
        } else {
            // Przesuniêcie tetromino w dó³, jeœli nie wyst¹pi³a kolizja
            t1->wDol();
        }
    }
    // Zwolnienie pamiêci po zakoñczeniu gry
    delete t1;
    for (z1.Start(3); !z1.Przerwij(); ) {
        r1.Zakonczenie(pk1, all_err);
    }
    return 0;
}