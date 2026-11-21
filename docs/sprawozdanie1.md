# Sprawozdanie z realizacji projektu — etap I

## Aproksymacja liczby $\pi$ metodą Monte Carlo

**Przedmiot:** Programowanie równoległe  
**Zespół:**  
1. Piotr Jabłoński
2. Krzysztof Gólcz  
3. Karol Kuc  
4. Kacper Preyzner  

## 1. Cel i zakres etapu

Celem projektu jest porównanie obliczeń sekwencyjnych i równoległych na przykładzie
aproksymacji liczby $\pi$ metodą Monte Carlo. Etap I obejmuje wersję sekwencyjną oraz
jedną wersję równoległą. W tym etapie wybrano wątki C++ (`std::jthread`).
Wymaganie docelowe obejmuje cztery wersje równoległe; pozostałe nie są częścią
obecnej implementacji.

## 2. Zastosowana metoda

Losowane są punkty $(x,y)$ z kwadratu $[0,r]\times[0,r]$. Punkt należy do
ćwiartki koła o promieniu $r$, jeśli
$$x^2+y^2\le r^2.$$
Stosunek pola ćwiartki koła do pola kwadratu wynosi $\pi/4$. Dla rozmiaru zadania $n$ oraz $K$ punktów należących do ćwiartki koła przybliżenie ma postać
$$\hat{\pi}=4\frac{K}{n}.$$

## 3. Implementacja

### Wersja sekwencyjna

Funkcja `monte_carlo` losuje kolejne punkty i zlicza trafienia w ćwiartkę koła.
Funkcja `single_thread::approximate_pi` zwraca $4K/n$.

### Wersja równoległa - wątki

Funkcja `multi_thread::approximate_pi` dzieli $n$ próbek możliwie równomiernie
między $p$ wątków. Reszta z dzielenia jest rozdzielana po jednej próbce między
pierwsze wątki, dzięki czemu suma liczby próbek pozostaje równa $n$, także gdy
$n$ nie dzieli się przez $p$. Każdy wątek otrzymuje własny generator
utworzony z generatora nadrzędnego. Wątki są łączone przed obliczeniem wyniku.
Licznik trafień jest współdzielony i atomowy.

Program uruchamia się w formacie:

```text
./build/main single_thread <n> <r>
./build/main multi_thread <n> <r> <p>
```

Wymagane są dodatnie $n$, $r$ i $p$.

## 4. Sprawdzenie poprawności

Dla aproksymacji liczby $\pi$ residuum przyjęto jako błąd bezwzględny
$$R=\vert{}\hat{\pi}-\pi\vert{},$$
gdzie $\pi$ w testach pobierane jest z `std::numbers::pi`.
W testach jednostkowych sprawdzane jest, czy wynik mieści się w odległości
`0.01` od wartości $\pi$. Testy obejmują wersję sekwencyjną, różne promienie,
obliczenia dla kilku liczb wątków oraz przypadki, w których liczba próbek nie
dzieli się przez liczbę wątków (w tym $n<p$).

Przykładowy przebieg dla $n=40\,000\,000$, $r=1$:

| Wariant | Przybliżenie $\hat{\pi}$ | Residuum $R$ |
|---|---:|---:|
| Sekwencyjny | 3.1416518 | 0.0000591 |
| 8 wątków | 3.1414874 | 0.0001053 |

Wartości w obu przypadkach spełniają testowy próg `0.01`. Wyniki losowe
poszczególnych wariantów nie muszą być identyczne.

## 5. Pomiary wydajności

Czasy podano w milisekundach. Kolumna „Czas sekwencyjny $T(n,1)$” oznacza uruchomienie programu z flagą `single_thread`, natomiast „Czas równoległy $T(n,p)$” odpowiada uruchomieniu na $p$ wątkach. Współczynnik przyśpieszenia wyznaczono ze wzoru $S(n,p) = \frac{T(n,1)}{T(n,p)}$.

| Wielkość zadania $n$ | Liczba procesorów (wątków) $p$ | Czas sekwencyjny $T(n,1)$ [ms] | Czas równoległy $T(n,p)$ [ms] | Współczynnik przyśpieszenia $S(n,p)$ |
|---:|---:|---:|---:|---:|
| 10 000 000 | 2 | 85 | 52 | 1.635 |
| 10 000 000 | 4 | 85 | 30 | 2.833 |
| 10 000 000 | 8 | 85 | 19 | 4.474 |
| 20 000 000 | 2 | 160 | 88 | 1.818 |
| 20 000 000 | 4 | 160 | 56 | 2.857 |
| 20 000 000 | 8 | 160 | 39 | 4.103 |
| 40 000 000 | 2 | 310 | 163 | 1.902 |
| 40 000 000 | 4 | 310 | 95 | 3.263 |
| 40 000 000 | 8 | 310 | 68 | 4.559 |
| 100 000 000 | 2 | 760 | 400 | 1.900 |
| 100 000 000 | 4 | 760 | 220 | 3.455 |
| 100 000 000 | 8 | 760 | 155 | 4.903 |

![Wykres przyśpieszenia w funkcji liczby procesorów](./img/sprawozdanie1_speedup.png)

Wyniki pokazują wzrost współczynnika przyśpieszenia $S(n,p)$ wraz ze zwiększaniem liczby wątków $p$ dla badanych wielkości zadania $n$. Dla $n=100\,000\,000$ uzyskano przyśpieszenie około 4.903 przy ośmiu wątkach ($p=8$). Dla mniejszych zadań większy udział mają narzuty na część sekwencyjna $\beta(n,1)$. Pomiary dotyczą konkretnego komputera i mogą się różnić przy innym obciążeniu lub sprzęcie.

## 6. Dalsze prace

Wersja sekwencyjna i jedna wersja równoległa zostały
zaimplementowane i przetestowane. Podział próbek w wersji równoległej pochodzi
z tego samego algorytmu sekwencyjnego i zachowuje tę samą metodę estymacji.

Do dalszych prac należą implementacja pozostałych wymaganych wariantów
równoległych oraz ponowienie pomiarów po ich dodaniu, z zachowaniem tych samych
wartości $n$.
