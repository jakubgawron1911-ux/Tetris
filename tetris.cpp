#include "tetris.hpp"
// Konstruktor klasy Punktacja, ustawiajacy atrybut punkty na 0.
Punktacja::Punktacja() {
    punkty = 0;
}
// Metoda dodajaca okreslona ilosc punktow do atrybutu: punkty.
void Punktacja::DodajPunkty() {
    punkty += pzpw;
}
// Konstruktor klasy Plansza.
Plansza::Plansza() {
    // Pêtla iteruj¹ca po wspó³rzêdnych y (wierszach) planszy.
    for (int i = 0, j; i < y; i++) {
        // Pêtla iteruj¹ca po wspó³rzêdnych x (kolumnach) planszy.
        for (j = 0; j < x; j++) {
            // Inicjalizacja ka¿dego pola planszy wartoœci¹ false (domyœlnie puste).
            plansza[i][j] = false;
        }
    }
}
// Funkcja aktualizujaca plansze na podstawie pozycji tetromino.
void Plansza::AktualizujPlansze(Tetromino& t1) {
    // Pobranie aktualnych wspolrzednych tetromino.
    koordy* poz = t1.GetPoz();
    // Petla iterujaca po wszystkich elementach tetromino.
    for (int i = 0, x, y; i < lEl; i++) {
        // Pobranie wspolrzednych x i y dla aktualnego elementu tetromino.
        x = poz[i].x;
        y = poz[i].y;
        // Aktualizacja planszy ustawiajac true dla danego pola tetromino.
        plansza[y][x] = true;
    }
}
// Funkcja sprawdzajaca kolizje tetromino z dolna krawedzia planszy lub zajetymi polami.
bool Plansza::Kolizja(Tetromino& t1)  {
    // Pobranie aktualnych wspó³rzêdnych tetromino.
    koordy* poz = t1.GetPoz();
    // Petla iteruj¹ca po wszystkich elementach tetromino.
    for (int i = 0, x1, y1; i < lEl; i++) {
        // Pobranie wspolrzednych x i y dla aktualnego elementu tetromino.
        x1 = poz[i].x;
        y1 = poz[i].y;
        // Sprawdzenie kolizji z dolna krawêdzia planszy lub zajetymi polami.
        if (plansza[y1 + 1][x1] || y1 == y - 1) {
            // Zwrocenie true, jeœli wystapi³a kolizja.
            return true;
        }
    }
    // Zwrocenie false, jesli brak kolizji.
    return false;
}
// Funkcja usuwajaca pelne wiersze z planszy, przesuwajac wiersze powyzej w dol.
void Plansza::PelneWiersze(Punktacja &p1) {
    // Petla iterujaca od najnizszego do najwyzszego wiersza planszy.
    for (int i = y - 1, j, licz; i > 0; i--) {
        // Petla iterujaca po kolumnach w danym wierszu.
        for (j = 0, licz = 0; j < x; j++) {
            // Liczenie iloœci zajêtych pól w danym wierszu.
            if (plansza[i][j]) {
                licz++;
            }
            else {
                // Przerwanie petli, gdy napotkane jest pierwsze wolne pole w wierszu.
                break;
            }
        }
        // Sprawdzenie, czy caly wiersz jest pelny.
        if (licz == x) {
            // Dodanie punktow
            p1.DodajPunkty();
            // Przesuniecie wierszy powyzej w dol.
            for (int k = i, j; k > 0; k--) {
                for (j = 0; j < x; j++) {
                    plansza[k][j] = plansza[k - 1][j];
                }
            }
            // Ponowne sprawdzenie obecnej pozycji po przesunieciu w dol.
            i++;
        }
    }
}
// Funkcja zwracajaca prawde w momencie gdy kontynuacja gry jest nie mozliwa
bool Plansza::PrzerwijGre(Tetromino& t1) {
    // Pobranie aktualnych wspó³rzêdnych tetromino.
    koordy* poz = t1.GetPoz();
    // Petla iteruj¹ca po wszystkich elementach tetromino.
    for (int i = 0, x, y; i < lEl; i++) {
        // Pobranie wspolrzednych x i y dla aktualnego elementu tetromino.
        x = poz[i].x;
        y = poz[i].y;
        if (plansza[y][x]) {
            // Zwrocenie true jesli stan planszy nie pozwala na dodanie nowego tetromino i  kontynuacja gry jest nie mozliwa
            return true;
        }
    }
    // W aprzeciwnym wypadku zwrocenie false
    return false;
}
// Konstruktor klasy Tetromino, inicjalizuj¹cy obiekt tetromino losowym kszta³tem.
Tetromino::Tetromino() {
    // Inicjalizacja obiektów reprezentuj¹cych ró¿ne kszta³ty tetromino: L, I, T, O, Z.
    L L; I I; T T; O O; Z Z;
    // WskaŸnik na obiekt klasy Ksztalt, który bêdzie reprezentowa³ wybrany kszta³t tetromino.
    Ksztalt* ptr;
    // Wygenerowanie losowej liczby do wyboru kszta³tu tetromino.
    int los = rand() % lTetr;
    // Wybór odpowiedniego wskaŸnika na podstawie wylosowanej liczby.
    switch (los) {
    case 0: {//L
        ptr = &L;
    } break;
    case 1: {//I
        ptr = &I;
    } break;
    case 2: {//T
        ptr = &T;
    } break;
    case 3: {//O
        ptr = &O;
    } break;
    default: {//Z
        ptr = &Z;
    } break;
    }
    // Inicjalizacja wspó³rzêdnych tetromino na podstawie wybranego kszta³tu.
    for (int i = 0; i < lEl; i++) {
        poz[i] = *(ptr->GetPoz() + i);
    }
}
// Funkcja realizuj¹ca ruch tetromino na planszy w odpowiedzi na podane klawisze.
void Tetromino::Ruch(Plansza& p1, char key) {
    int i, x1, y1;
    switch (key) {
    case 'a': {
        // Petla iterujaca po wszystkich elementach tetromino.
        for (i = 0; i < lEl; i++) {
            // Pobranie wspolrzednych x i y dla aktualnego elementu tetromino.
            x1 = poz[i].x;
            y1 = poz[i].y;
            // Sprawdzenie, czy ktorykolwiek z elementow tetromino dotyka lewej krawêdzi planszy lub koliduje z zajêtym polem.
            if (x1 == 0 || p1.plansza[y1][x1 - 1]) {
                return; // Blokowanie ruchu, jeœli warunek jest spe³niony.
            }
        }
        // Wykonanie ruchu w lewo dla ka¿dego elementu tetromino.
        for (i = 0; i < lEl; i++) {
            poz[i].x--;
        }
    } break;
    case 'd': {
        // Sprawdzenie, czy mo¿liwy jest ruch w prawo dla ka¿dego elementu tetromino.
        for (i = 0; i < lEl; i++) {
            x1 = poz[i].x;
            y1 = poz[i].y;
            // Sprawdzenie, czy tetromino dotyka prawej krawêdzi planszy lub koliduje z zajêtym polem.
            if (x1 == x - 1 || p1.plansza[y1][x1 + 1]) {
                return; // Blokowanie ruchu, jeœli warunek jest spe³niony.
            }
        }
        // Wykonanie ruchu w prawo dla ka¿dego elementu tetromino.
        for (i = 0; i < lEl; i++) {
            poz[i].x++;
        }
    } break;
    case 'r': {
        koordy temp[lEl] = { 0 }, old = { 0 }, nevv = { 0 }, przes = poz[osObr];
        int i;
        bool wPlanszy;
        // Przesuniêcie wspó³rzêdnych tetromino zgodnie z ruchem obrotu.
        for (i = 0; i < lEl; i++) {
            // Obliczenie potencjalnych pozycji tetromino po obrocie w prawo na zasadzie:
            // 1. przesuniecie tetromino do pozycji (0, 0) (odjecie od koordow kazdego elementu koordow osi obrotu (pozycji 2 elementu tablicy poz)
            old.x = poz[i].x - przes.x;
            old.y = poz[i].y - przes.y;
            // 2. zamiana osi: x = y, y = -x i przesuniecie tetromino z powrotem do pozycji poczatkowej
            nevv.x = old.y + przes.x;
            nevv.y = -old.x + przes.y;
            // Sprawdzenie, czy nowa pozycja jest w granicach planszy i czy pole jest wolne.
            wPlanszy = nevv.x >= 0 && nevv.x < x && nevv.y >= 0 && nevv.y < y;
            if (wPlanszy && !p1.plansza[nevv.y][nevv.x]) {
                temp[i] = nevv;
            } else { 
                return; // Blokowanie obrotu, jeœli warunek jest spe³niony
            }
        }
        // Aktualizacja wspó³rzêdnych tetromino po udanym obrocie.
        for (i = 0; i < lEl; i++) {
            poz[i] = temp[i];
        }
    } break;
    case 's': {
        // Wykonanie ruchu w dó³ do momentu zablokowania przez doln¹ krawêdŸ planszy lub zajête pole.
        while (1) {
            // Sprawdzenie, czy mo¿liwy jest ruch w dó³ dla ka¿dego elementu tetromino.
            for (i = 0; i < lEl; i++) {
                x1 = poz[i].x;
                y1 = poz[i].y;
                // Sprawdzenie, czy tetromino dotyka dolnej krawêdzi planszy lub koliduje z zajêtym polem.
                if (y1 == y - 1 || p1.plansza[y1 + 1][x1]) {
                    return; // Zakoñczenie funkcji, gdy warunek jest spe³niony.
                }
            }
            // Wykonanie ruchu w dó³ dla ka¿dego elementu tetromino.
            for (i = 0; i < lEl; i++) {
                poz[i].y++;
            }
        }
    } break;
    }
}
// Funkcja przemieszczaj¹ca tetromino w dó³ o jedn¹ pozycjê.
void Tetromino::wDol() {
    // Inkrementacja wspó³rzêdnej y dla ka¿dego elementu tetromino.
    for (int i = 0; i < lEl; i++) {
        poz[i].y++;
    }
}
// Konstruktor klasy Zegar, inicjalizuj¹cy generator liczb losowych na podstawie aktualnego czasu.
Zegar::Zegar() {
    // Inicjalizacja generatora liczb losowych na podstawie aktualnego czasu.
    srand((unsigned int)time(NULL));
    // Ustawienie wartoœci stop na 0.
    stop = 0;
}
// Funkcja rozpoczynaj¹ca pomiar czasu, ustawiaj¹ca wartoœæ stop na aktualny czas z dodanym okreœlonym czasem.
void Zegar::Start(time_t s) {
    // Ustawienie wartoœci stop na aktualny czas z dodanym czasem w sekundach, przeskalowanym przez CLOCKS_PER_SEC.
    if (s) { // Jesli wartosc czasu jest inna od 0, po prostu odliczamy czas
        stop = s * CLOCKS_PER_SEC;
    } else { // W innym wypadku zmniejszamy czas na ruch po okreslonym czasie (domyslnie 15 s) o okreslona ilosc sekund (domyslnie 0.2 s)
        if (clock() < da * CLOCKS_PER_SEC) {
            stop = (time_t)(cnr * CLOCKS_PER_SEC);
        } else if (clock() < 2 * da * CLOCKS_PER_SEC) {
            stop = (time_t)((cnr - dt) * CLOCKS_PER_SEC);
        } else {
            stop = (time_t)((cnr - 2 * dt) * CLOCKS_PER_SEC);
        }
    }
    stop += clock();
}
// Funkcja sprawdzaj¹ca, czy up³yn¹³ okreœlony czas od momentu rozpoczêcia pomiaru.
bool Zegar::Przerwij() {
    // Sprawdzenie, czy aktualny czas jest mniejszy ni¿ ustawiony czas stop.
    if (clock() < stop) {
        return false; // Zwraca false, jeœli czas nie up³yn¹³.
    }
    return true; // Zwraca true, jeœli czas up³yn¹³.
}
// Konstruktor klasy Renderer, inicjalizuj¹cy parametry renderera i okna gry.
Renderer::Renderer(int x1, int y1) {
    // Ustawienie rozmiaru bloku tetromino w pikselach na podstawie szerokoœci okna gry i rozmiaru planszy.
    bok = x1 / x;
    // Ustawienie odstêpu miêdzy komórkami w rendererze na 1/10 szerokoœci jednego bloku tetromino.
    odstep = bok / 10;
    // Ustawienie poczatkowych koordow tekstu
    tx = { 0, 0 };
    // Inicjalizacja okna gry o podanych wymiarach.
    InitWindow(x1, y1, "Tetris"); 
    // Ustawienie czestotliwosci odswierzania obrazu na 60 kl/s 
    SetTargetFPS(60);
}
// Funkcja wyœwietlaj¹ca planszê i aktualne tetromino na ekranie.
void Renderer::Display(Tetromino& t1, Plansza& p1, Punktacja& pk1) {
    // Wyczyszczenie t³a okna gry na kolor czarny.
    ClearBackground(BLACK);
    // Rozpoczêcie rysowania na ekranie.
    BeginDrawing();
    // Rysowanie zajêtych komórek planszy.
    for (int i = 0, j; i < y; i++) {
        for (j = 0; j < x; j++) {
            if (p1.plansza[i][j]) {
                DrawRectangle(j * bok + odstep, i * bok + odstep, bok - 2 * odstep, bok - 2 * odstep, GREEN);
            }
        }
    }
    // Rysowanie komórek aktualnego tetromino.
    koordy* poz = t1.GetPoz();
    for (int i = 0, x, y; i < lEl; i++) {
        x = poz[i].x;
        y = poz[i].y;
        DrawRectangle(x * bok + odstep, y * bok + odstep, bok - 2 * odstep, bok - 2 * odstep, GREEN);
    }
    // Wypisanie punktow w wolnym rogu planszy
    int pkt = pk1.GetPunkty(), sx = 3;
    bool znal = false;
    for (int i = 0; i < sx; i++) {
        if (p1.plansza[tx.y][tx.x + i]) {
            znal = true;
        }
        for (int j = 0; j < lEl; j++) {
            if (poz[j].x == tx.x + i && poz[j].y == tx.y) {
                znal = true;
                break;
            }
        }
        if (znal) {
            if (tx.x == 0) {
                tx.x = x - sx;
            } else {
                tx.x = 0;
            }
            break;
        }
    }
    std::string text;
    text = "Points: " + std::to_string(pkt);
    DrawText(text.c_str(), tx.x * bok + 10, tx.y * bok + 10, 25, GREEN);
    // Zakoñczenie rysowania na ekranie.
    EndDrawing();
}
// Funkcja wyswietlajaca ekran po zakonczeniu gry
void Renderer::Zakonczenie(Punktacja& pk1, bool all_err) {
    ClearBackground(BLACK);
    if (!all_err) { // wyswietlenie ekranu koncowego jesli gra sie zakonczyla z powodu stanu planszy
        int pkt = pk1.GetPunkty();
        std::string text1 = "Game over", text2 = "Earned points: " + std::to_string(pkt);
        int size1 = MeasureText(text1.c_str(), fSize1), size2 = MeasureText(text2.c_str(), fSize2);
        BeginDrawing();
        DrawText(text1.c_str(), (szer - size1) / 2, wys / 2 - fSize1, fSize1, GREEN);
        DrawText(text2.c_str(), (szer - size2) / 2, wys / 2 + fSize2, fSize2, GREEN);
        EndDrawing();
    } else { // wyswietlenie ekranu koncowego jesli gra sie zakonczyla z powodu bledow dynamicznej alokacji
        std::string text = "Memory Error";
        int size = MeasureText(text.c_str(), fSize2);
        BeginDrawing();
        DrawText(text.c_str(), (szer - size) / 2, wys / 2 - fSize2, fSize2, GREEN);
        EndDrawing();
    }
}
// Destruktor klasy Renderer, zamykaj¹cy okno gry.
Renderer::~Renderer() {
    CloseWindow();
}