# LabyrinttiGeneraattori

Satunnaisesti generoitava labyrintti, joka muodostetaan graafialgoritmeilla:
Delaunay-triangulaatio (Bowyer–Watson) → virittävä minimipuu (Kruskal) →
ASCII-renderöinti.

## Vaatimukset

- C-kääntäjä (gcc tai clang), C11-standardin tuki
- `make`
- SDL2-kehityskirjastot ja `sdl2-config` (visualisoinnin kääntämiseen)
- Unity-testikirjasto hakemistossa `../Unity` (testejä varten)

## Kääntäminen

```bash
cd labyrinthGenerator
make            # kääntää ohjelman, visualisoinnin ja testit
make labyrinth  # kääntää vain ohjelman
make visualize  # kääntää erillisen visualisointiohjelman
make test       # kääntää ja ajaa testit
make clean      # poistaa käännöstuotokset

```
## Ohjelman ajaminen

```bash
./labyrinth [huoneita] [leveys] [korkeus] [vähimmäisetäisyys] [siemen]
./labyrinth
./labyrinth --visualize
./[huoneita] [leveys] [korkeus] [vähimmäisetäisyys] [siemen]
```