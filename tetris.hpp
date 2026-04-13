#ifndef tetris_hpp
#define tetris_hpp

#include <raylib.h>
#include <ctime>
#include <cstdlib>
#include <string>
#include <iostream>

// Sta³e definiuj¹ce rozmiary planszy i tetromino
const int x = 10;       //Szerokoœæ planszy
const int y = 20;       //Wysokoœæ planszy
const int lEl = 4;      //Iloœæ bloków w ka¿dym tetromino
const int lTetr = 5;    //Iloœæ typów tetromin
const int osObr = 1;    //Indeks bloku tetromina, który jest osi¹ obrotu
const int wys = 1000;   //wysokosc okna (w px)
const int szer = 500;   //szerokosc okna (w px)
const int pzpw = 10;    //punkty za pelny wiersz
const float cnr = 0.6f; //poczatkowy czas na ruch (w s)
const int da = 15;      //okres po ktorym gra przyspiesza (w s)
const float dt = 0.17f; //wartosc skrocenia czasu na ruch
const int fSize1 = 50;  //Rozmiar czcionki napisu "Game over"
const int fSize2 = 25;  //Rozmiar czcionki tekstu o ilosci zdobytych punktow

// Struktura przechowuj¹ca wspó³rzêdne x i y
typedef struct {
    int x, y;
} koordy;

// Abstrakcyjna klasa bazowa reprezentuj¹ca kszta³t tetromino
class Ksztalt {
public:
    virtual koordy* GetPoz() = 0;
};

// Klasy dziedzicz¹ce po klasie Ksztalt reprezentuj¹ce konkretne kszta³ty tetromino
class L : public Ksztalt {
    koordy poz[lEl];
public:
    L() {
        // Konstruktor ustawiaj¹cy pocz¹tkowe wspó³rzêdne dla kszta³tu L
        poz[0] = { 4, 0 };
        poz[1] = { 4, 1 };
        poz[2] = { 4, 2 };
        poz[3] = { 5, 2 };
    }
    koordy* GetPoz() override {
        return poz;
    }
};

// Analogiczne klasy dla innych kszta³tów
class I
    : public Ksztalt {
    koordy poz[4];
public:
    I() {
        poz[0] = { 4, 0 };
        poz[1] = { 4, 1 };
        poz[2] = { 4, 2 };
        poz[3] = { 4, 3 };
    }
    koordy* GetPoz() {
        return poz;
    }
};
class T
    : public Ksztalt {
    koordy poz[4];
public:
    T() {
        poz[0] = { 4, 0 };
        poz[1] = { 5, 0 };
        poz[2] = { 6, 0 };
        poz[3] = { 5, 1 };
    }
    koordy* GetPoz() {
        return poz;
    }
};
class O
    : public Ksztalt {
    koordy poz[4];
public:
    O() {
        poz[0] = { 4, 0 };
        poz[1] = { 4, 1 };
        poz[2] = { 5, 0 };
        poz[3] = { 5, 1 };
    }
    koordy* GetPoz() {
        return poz;
    }
};
class Z
    : public Ksztalt {
    koordy poz[4];
public:
    Z() {
        poz[0] = { 4, 0 };
        poz[1] = { 5, 0 };
        poz[2] = { 5, 1 };
        poz[3] = { 6, 1 };
    }
    koordy* GetPoz() {
        return poz;
    }
};

// Klasa reprezentuj¹ca punktacjê
class Punktacja {
    int punkty;
public:
    Punktacja();
    void DodajPunkty();
    int GetPunkty() { return punkty; }
};

// Klasa reprezentuj¹ca planszê gry
class Plansza {
    friend class Renderer;
    friend class Tetromino;
    bool plansza[y][x];
public:
    Plansza();
    void AktualizujPlansze(Tetromino&);
    bool Kolizja(Tetromino&);
    void PelneWiersze(Punktacja&);
    bool PrzerwijGre(Tetromino&);
};

// Klasa reprezentuj¹ca pojedyncze tetromino
class Tetromino {
private:
    koordy poz[lEl];
public:
    Tetromino();
    koordy* GetPoz() { return poz; };
    void Ruch(Plansza&, char);
    void wDol();
};

// Klasa reprezentuj¹ca zegar do pomiaru czasu
class Zegar {
    time_t stop;
public:
    Zegar();
    void Start(time_t = 0);
    bool Przerwij();
};

// Klasa reprezentuj¹ca renderowanie gry
class Renderer {
    int bok, odstep;
    koordy tx;

public:
    Renderer(int = szer, int = wys);
    void Display(Tetromino&, Plansza&, Punktacja&);
    void Zakonczenie(Punktacja&, bool);
    ~Renderer();
};

#endif