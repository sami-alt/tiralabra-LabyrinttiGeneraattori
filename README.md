# LabyrinttiGeneraattori

Ohjelma generoi labyrintin graafialgoritmien avulla. Se sijoittaa huonepisteet
satunnaisesti, muodostaa pisteistä Bowyer–Watson-algoritmilla Delaunay-
triangulaation, valitsee yhteydet Kruskalin algoritmilla ja piirtää labyrintin
ASCII-merkkeinä. Sama siemen tuottaa saman huonepistejoukon.

## Vaatimukset

- C11-yhteensopiva C-kääntäjä (oletuksena GCC)
- GNU Make
- SDL2:n kehityskirjasto ja `sdl2-config` ohjelmien kääntämiseen
- Unity-testikirjasto projektin `Unity/`-hakemistossa testejä varten

## Kääntäminen

Aja komennot projektin juurihakemistosta:

```bash
make -C labyrinthGenerator
```

Tämä kääntää `labyrinth`-ohjelman, erillisen `visualice`-visualisoinnin ja
testiohjelman. Osat voi kääntää myös erikseen:

```bash
make -C labyrinthGenerator labyrinth  # komentoriviohjelma
make -C labyrinthGenerator visualize # SDL2-visualisointi
make -C labyrinthGenerator test      # kääntää ja ajaa testit
```

## Käyttö

Yksityiskohtainen suomenkielinen käyttöohje löytyy
[dokumentaatiosta](./Dokumentaatio/Käyttöohje.md).

Komentoriviohjelma tulostaa labyrintin terminaaliin:

```bash
./labyrinthGenerator/labyrinth
```

Valinnaiset argumentit annetaan tässä järjestyksessä:

```text
labyrinth [huoneiden_maara] [leveys] [korkeus] [huoneiden_valimatka] [siemen]
```

Oletusarvot ovat 20 huonetta, 60 × 30 ruudukkoa, vähimmäisetäisyys 5 ja
siemen 42. Esimerkiksi seuraava komento generoi 30 huoneen labyrintin
80 × 40 ruudukkoon:

```bash
./labyrinthGenerator/labyrinth 30 80 40 4 123
```

Argumentit ovat valinnaisia vain järjestyksessä: jos haluat antaa siemenen,
anna myös sitä edeltävät arvot. Sama siemen tuottaa samoilla muilla arvoilla
saman tuloksen. Ohjelman ohjeen saa komennolla:

```bash
./labyrinthGenerator/labyrinth --help
```

### Vaiheittainen visualisointi

Visualisoinnin voi käynnistää komentoriviohjelmasta:

```bash
./labyrinthGenerator/labyrinth --visualize
```

Sille voi antaa samat argumentit:

```bash
./labyrinthGenerator/labyrinth --visualize 30 80 40 4 123
```

Visualisointi näyttää huonepisteet, Delaunay-triangulaation, graafin ja
virittävän minimipuun sekä lopuksi valmiin labyrintin. Paina välilyöntiä
siirtyäksesi vaiheesta seuraavaan. Ikkunan voi sulkea sen omasta
sulkemispainikkeesta. Erillisen visualisointiohjelman voi käynnistää myös
suoraan:

```bash
./labyrinthGenerator/visualice
```

## Testit, kattavuus ja analyysit

```bash
make -C labyrinthGenerator test
make -C labyrinthGenerator e2e
make -C labyrinthGenerator coverage
make -C labyrinthGenerator static-analysis
```

Yksikkötestit ja end-to-end-testit käyttävät Unityä. End-to-end-testit
käynnistävät varsinaisen komentoriviohjelman ja tarkistavat generoidun
ruudukon koon, sisällön, toistettavuuden sekä virheellisen syötteen
hylkäämisen. E2E-testit edellyttävät SDL2:n kehityskirjastoa. Kattavuusraportti
käyttää GCC:n gcovia ja staattinen analyysi Cppcheckiä sekä Clang-Tidyä.
Staattista analyysiä varten molempien analyysityökalujen pitää olla
asennettuina.

Käännöstuotokset ja kattavuustiedostot voi poistaa komennolla:

```bash
make -C labyrinthGenerator clean
```
