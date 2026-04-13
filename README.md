# 🧱 Tetris – C++ Game

<p align="center">
  <img src="demo.png" width="500"/>
</p>

<p align="center">
Prosta implementacja klasycznej gry Tetris napisana w C++ z wykorzystaniem własnej logiki planszy, kolizji oraz renderowania w czasie rzeczywistym.
</p>

---

## 📌 Opis projektu

Projekt przedstawia implementację gry Tetris, w której gracz steruje spadającymi klockami (tetromino), układając je w taki sposób, aby zapełniać pełne wiersze i zdobywać punkty.

Gra została zaimplementowana z naciskiem na:
- własną logikę fizyki i kolizji,
- zarządzanie stanem planszy,
- system punktacji,
- obsługę wejścia użytkownika,
- renderowanie w czasie rzeczywistym.

---

## 🎮 Sterowanie

- `A` – ruch w lewo  
- `D` – ruch w prawo  
- `S` – szybkie opadanie  
- `R` – obrót tetromino  

---

## ⚙️ Funkcjonalności

- ✔️ Losowe generowanie tetromino  
- ✔️ Detekcja kolizji z planszą i krawędziami  
- ✔️ Usuwanie pełnych wierszy  
- ✔️ System punktacji  
- ✔️ Dynamiczne przyspieszanie gry  
- ✔️ Ekran końcowy (Game Over)  

---

## 🧠 Architektura

Projekt oparty o klasy:

- **Plansza** – zarządzanie stanem gry  
- **Tetromino** – logika klocków i ruchu  
- **Punktacja** – system punktów  
- **Zegar** – kontrola czasu gry  
- **Renderer** – wyświetlanie gry  

---

## 🛠️ Technologie

- C++  
- Raylib (renderowanie grafiki)  

---

## 👨‍💻 Autor

Jakub Gawron