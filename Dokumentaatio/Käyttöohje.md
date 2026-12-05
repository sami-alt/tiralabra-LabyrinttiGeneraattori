# Käyttöohje

## Ohjelman tarkoitus

LabyrinttiGeneraattori luo huonepisteistä ja niitä yhdistävistä käytävistä
labyrintin. Ohjelmaa voi käyttää komentoriviltä ASCII-tulosteen tuottamiseen
tai avata SDL2-visualisoinnin, joka näyttää muodostuksen vaiheet.

## Vaatimukset ja kääntäminen

Ohjelman kääntämiseen tarvitaan C11-yhteensopiva kääntäjä, GNU Make sekä SDL2:n
kehityskirjasto ja `sdl2-config`-komento. Komennot suoritetaan projektin
juurihakemistosta.

Käännä komentoriviohjelma komennolla:

```bash
make -C labyrinthGenerator labyrinth
```

Komento luo suoritettavan tiedoston `labyrinthGenerator/labyrinth`.
Visualisoinnin ja yksikkötestit voi kääntää samalla komennolla:

```bash
make -C labyrinthGenerator
```

Käännöstuotokset voi poistaa komennolla:

```bash
make -C labyrinthGenerator clean
```

## Komentorivikäyttö

Käynnistä ohjelma oletusarvoilla:

```bash
./labyrinthGenerator/labyrinth
```

Ohjelma hyväksyy seuraavat valinnaiset argumentit tässä järjestyksessä:

```text
labyrinth [huoneiden_maara] [leveys] [korkeus] [huoneiden_valimatka] [siemen]
```

| Argumentti | Kuvaus | Oletusarvo |
| --- | --- | --- |
| `huoneiden_maara` | Labyrinttiin sijoitettavien huonepisteiden määrä | 20 |
| `leveys` | Tulostettavan ruudukon leveys | 60 |
| `korkeus` | Tulostettavan ruudukon korkeus | 30 |
| `huoneiden_valimatka` | Huonepisteiden vähimmäisetäisyys | 5 |
| `siemen` | Satunnaislukugeneraattorin siemen | 42 |

Esimerkiksi seuraava komento luo 30 huoneen labyrintin 80 × 40 ruudukkoon,
vähintään 4 yksikön huonevälillä ja siemenellä 123:

```bash
./labyrinthGenerator/labyrinth 30 80 40 4 123
```

Argumentit ovat järjestyksessä annettavia: siemenen asettaminen edellyttää,
että myös sitä edeltävät argumentit annetaan. Samoilla argumenteilla ja
siemenellä ohjelma tuottaa saman labyrintin samalla ajoympäristöllä.

Numeroargumenttien on oltava kokonaislukuja. Huoneiden määrän, leveyden,
korkeuden ja vähimmäisetäisyyden tulee olla positiivisia. Toteutus hyväksyy
näille arvoille enintään 100000, mutta käytettävissä oleva muisti ja
huonepisteiden sijoittelun mahdollisuus rajoittavat käytännössä sopivia arvoja.
Labyrintin muodostamiseen tarvitaan vähintään kolme huonetta. Liian tiheä
sijoittelu tai liian suuri vähimmäisetäisyys voi estää generoinnin.

Komennolla saa tulosteen, jossa `#` tarkoittaa seinää, välilyönti käytävää ja
`O` huonetta. Tulosteessa on yksi rivi ruudukon jokaista riviä kohden.

Ohjelman argumenttiohjeen saa komennolla:

```bash
./labyrinthGenerator/labyrinth --help
```

Virheellinen argumentti tulostaa käyttöohjeen ja ohjelma päättyy virhekoodilla.
Jos argumentit kelpaavat mutta labyrintin muodostaminen epäonnistuu, ohjelma
tulostaa virheilmoituksen. Kokeile tällöin vähentää huoneiden määrää tai
vähimmäisetäisyyttä tai kasvattaa ruudukon kokoa.

## Vaiheittainen visualisointi

Käynnistä visualisointi komentoriviohjelman kautta:

```bash
./labyrinthGenerator/labyrinth --visualize
```

Visualisoinnille voi antaa samat argumentit:

```bash
./labyrinthGenerator/labyrinth --visualize 30 80 40 4 123
```

Ikkunassa näytetään peräkkäin huonepisteet, Delaunay-triangulaatio,
triangulaation graafi ja virittävä minimipuu sekä valmis labyrintti. Paina
välilyöntiä siirtyäksesi seuraavaan vaiheeseen. Ikkunan sulkemispainikkeella
voi lopettaa visualisoinnin.

Visualisoinnin voi käynnistää myös suoraan:

```bash
./labyrinthGenerator/visualice
```

Erillinen `visualice`-ohjelma hyväksyy samat numeeriset argumentit ilman
`--visualize`-valitsinta. Visualisointi tarvitsee toimivan graafisen
käyttöympäristön.
