# Toteutusdokumentti

## Ohjelman toiminta

Labyrintin muodostus etenee seuraavissa vaiheissa:

1. `rooms` sijoittaa annetun siemenluvun perusteella huonepisteet ruudukkoon.
   Pisteiden välinen vähimmäisetäisyys tarkistetaan sijoittelun aikana.
2. `triangulation` muodostaa huonepisteistä Delaunay-triangulaation
   inkrementaalisella Bowyer–Watson-algoritmilla. Algoritmi aloittaa
   superkolmiosta, lisää pisteet yksi kerrallaan ja päivittää pisteen ympäriltä
   muuttuvan kolmioalueen.
3. `graph` muodostaa triangulaation särmistä painotetun graafin. Särmän paino
   on sen päätepisteiden välinen euklidinen etäisyys.
4. `kruskal` valitsee graafista virittävän minimipuun. `union_find` auttaa
   havaitsemaan, yhdistäisikö valittu särmä jo toisiinsa yhteydessä olevat
   komponentit.
5. `render` piirtää minimipuun särmät ruudukkoon L-muotoisina käytävinä ja
   merkitsee huonepisteet. Komentoriviohjelma tulostaa ruudukon ASCII-merkkeinä.

`generator` yhdistää nämä vaiheet ja huolehtii välitulosten vapauttamisesta.
Jos jokin muodostusvaihe epäonnistuu, generaattori palauttaa virheen sen sijaan,
että palauttaisi keskeneräisen ruudukon.

## Moduulit ja tiedostorakenne

Lähdekoodi on hakemistossa `labyrinthGenerator/src/`. Julkiset tietorakenteet
ja funktioiden rajapinnat on määritelty vastaavissa otsikkotiedostoissa.

| Moduuli | Vastuu |
| --- | --- |
| `point` | Kaksiulotteisen pisteen luonti ja vertailu |
| `edge`, `edge_list` | Graafin särmät sekä särmälistan käsittely |
| `triangle` | Kolmioiden geometriset laskut ja testit |
| `triangulation` | Kolmioverkko ja Bowyer–Watson-algoritmi |
| `graph` | Painotetun graafin muodostus triangulaatiosta |
| `union_find` | Joukkojen yhdistäminen ja yhteyksien tarkistus |
| `kruskal` | Virittävän minimipuun muodostaminen |
| `rooms` | Siemenohjattu huonepisteiden sijoittelu |
| `render` | ASCII-ruudukon luonti ja vapautus |
| `generator` | Koko labyrintin muodostusputken orkestrointi |
| `main` | Komentoriviparametrit, virheviestit ja ASCII-tulostus |
| `visualice` | SDL2-visualisointi muodostuksen vaiheista |
| `visualice_main` | Erillisen visualisointiohjelman komentorivikäynnistys |

Yksikkö- ja pipeline-testit ovat hakemistossa `labyrinthGenerator/tests/`.
Unity-testikirjasto sijaitsee projektin juuressa `Unity/`.

## Syötteet ja toistettavuus

Komentoriviohjelma hyväksyy huoneiden määrän, ruudukon leveyden ja korkeuden,
huonepisteiden vähimmäisetäisyyden sekä satunnaislukusiemenen tässä
järjestyksessä. Oletusarvot ovat 20 huonetta, leveys 60, korkeus 30,
vähimmäisetäisyys 5 ja siemen 42. Sama siemen ja samat muut parametrit tuottavat
saman huonepistejoukon.

Huoneet mallinnetaan pisteinä, eivät erillisinä monisoluisina huonealueina.
Käytävät piirretään ruudukkoon vaakasuorasta ja pystysuorasta osuudesta
muodostuvina L-muotoina.

## Algoritmien tilavaativuus

Tilavaativuus kuvaa sitä, miten algoritmin tarvitsema muisti kasvaa syötteen
koon kasvaessa. Seuraavat rajat koskevat onnistunutta suoritusta tasomaisilla
syötteillä. Nämä ovat asymptoottisia arvioita.

### Bowyer–Watson

Jos `n`  on syötteen pisteiden määrä. Toteutus tallentaa pisteet
`Triangulation`-rakenteeseen ja muodostuneet kolmiot samaan rakenteeseen.
Tasossa Delaunay-triangulaation kolmioiden määrä kasvaa lineaarisesti
pisteiden määrän mukana, joten pisteiden ja kolmioiden tallentamiseen tarvitaan
O(n) muistia. Pisteiden lisäyksen aikana käytettävä reunalista voi myös olla
O(n), mutta se vapautetaan jokaisen pisteen käsittelyn jälkeen. Superkolmion
kolme lisäpistettä eivät muuta kasvuluokkaa. Siten toteutuksen huippumuistin
asymptoottinen tilavaativuus on O(n).

### Kruskal

`V` on graafin solmujen ja `E` särmien määrä. Kruskal kopioi särmät
järjestämistä varten, mikä vie O(E) muistia. Union-Find tallentaa jokaiselle
solmulle vanhemman ja rankin eli käyttää O(V) muistia. Lisäksi tuloksena
syntyvä virittävä puu sisältää enintään V−1 särmää ja tarvitsee O(V) muistia.
Kun myös syötegraafi lasketaan mukaan, kokonaismuistin tilavaativuus on
O(V + E). Algoritmin ylimääräinen muisti syötegraafin lisäksi on samoin
O(V + E).

Tässä projektissa Kruskalin syötegraafi muodostetaan tasomaisesta
Delaunay-triangulaatiosta, jossa E kasvaa lineaarisesti V:n mukana. Tällöin
Kruskalin tilavaativuus on O(V). Nämä rajat eivät sisällä tarkkoja
allokaattorin tai kirjastojen muistiylimenoja.

## Kääntäminen ja testaus

Makefile sijaitsee hakemistossa `labyrinthGenerator/`. `make` kääntää
komentoriviohjelman, erillisen visualisointiohjelman ja testit. CLI- ja
visualisointiohjelmat linkitetään SDL2:een, joten niiden kääntäminen vaatii
SDL2-kehityskirjaston ja `sdl2-config`-komennon. Testien suorittaminen ei
itsessään tarvitse SDL2:ta.

Testit voi ajaa komennolla `make -C labyrinthGenerator test`. Kattavuuden
mittaus ja staattinen analyysi on kuvattu [testausdokumentissa](./Testausdokumentti.md).
Suorituskyvystä tai muistinkäytöstä ei ole tehty erillistä empiiristä
mittausta. Bowyer–Watson-toteutus käy kolmioverkkoa läpi pisteitä lisättäessä,
ja Kruskalin suoritusaikaan vaikuttaa graafin särmien järjestäminen.

## Rajaukset ja jatkokehitys

Liukulukulaskenta vaikuttaa geometristen rajatapausten, kuten lähes
kollineaaristen pisteiden ja ympärysympyrän rajalla olevien pisteiden,
käsittelyyn. Näiden tapausten laajempi testaus ja allokaatiovirheiden
järjestelmällinen testaaminen ovat jatkokehityskohteita. Myöskään CLI:n ja
SDL2-visualisoinnin automaattisia end-to-end-testejä ei ole toteutettu.
Viimeisellä viikolla toteutan mahdollisesti jonkinlaisia benchmark testejä.

## LLM-työkalujen käyttö

LLM-työkaluja on käytetty projektin eri vaiheissa opiskelun, suunnittelun ja
testauksen tukena. ChatGPT:tä hyödynnettiin Delaunay-triangulaation ja
Bowyer–Watson-algoritmin opiskelussa sekä projektirakenteen suunnittelussa.
GitHub Copilotia käytettiin testaustapausten ideointiin ja SDL2-visualisoinnin
toteutuksen tukena. Ehdotuksia arvioitiin ennen niiden soveltamista
projektiin.

## Lähde

- [Xorshift32-satunnaislukugeneraattori](https://stackoverflow.com/questions/53886131/how-does-xorshift32-works)
