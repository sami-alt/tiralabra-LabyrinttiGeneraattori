# Testausdokumentti

## Testausympäristö ja testien suorittaminen

Projektin C-yksikkötestit käyttävät Unity-testikirjastoa. Kääntäjänä käytetään
Makefilen oletuksena GCC:tä, C11-standardia sekä varoituksia virheinä
(`-Wall -Wextra -Werror`). Testit voi kääntää ja ajaa projektin juurihakemistosta:

```bash
make -C labyrinthGenerator test
make -C labyrinthGenerator e2e
```

End-to-end-testi kääntää ja käynnistää komentoriviohjelman oikeilla
komentoriviargumenteilla. Se tarkistaa, että ohjelma onnistuu, tulostaa
pyydetyn levyisen ja korkuisen ruudukon, sijoittaa siihen pyydetyn määrän
huoneita, tuottaa samalla siemenellä saman tuloksen ja hylkää virheellisen
syötteen. Testi on toteutettu C:llä ja Unityllä, ja se tarvitsee SDL2:n
kehityskirjaston komentoriviohjelman kääntämiseen.

Testikattavuuden mittaus tehdään GCC:n gcov-työkalulla:

```bash
make -C labyrinthGenerator coverage
```

Kohde suorittaa ensin `clean`-kohteen, kääntää testit kattavuusasetuksilla,
ajaa ne ja tuottaa gcov-raportit `labyrinthGenerator/coverage_tests/`-
hakemistoon. Raportti kuvaa testien suorittamia koodirivejä ja haaroja;
kattavuusluku ei yksin osoita testien riittävyyttä.

Staattiset analyysit voi suorittaa komennoilla:

```bash
make -C labyrinthGenerator static-analysis
make -C labyrinthGenerator cppcheck
make -C labyrinthGenerator clang-tidy
```

Yhdistelmäkohde ajaa Cppcheckin ja Clang-Tidyn. Molempien työkalujen tulee olla
asennettuina. Analyysi kohdistuu Makefilen `SRC`- ja `TEST_SRC`-listojen
tiedostoihin, ei Unity-kirjastoon.

## Testien kattavuus

Testit on jaettu moduulien yksikkötesteihin ja koko generaatioputkea testaaviin
pipeline-integraatiotesteihin. Nykyinen testiajo sisältää 112 testiä: 103
moduulien testiä ja 9 pipeline-testiä.

Yksikkötesteissä tarkastellaan pisteiden, särmien, särmälistan ja kolmioiden
toimintaa, Bowyer–Watson-triangulaatiota, graafin muodostamista, Union-Find-
tietorakennetta, Kruskalin algoritmia, huonepisteiden sijoittelua sekä
ASCII-renderöintiä. Testeissä on mukana myös virheellisiä argumentteja,
rajatapauksia ja muistinhallintaan liittyviä vapautuksia.

Pipeline-testit varmistavat, että generaattori tuottaa pyydetyn kokoisen
ruudukon, huoneet ovat saavutettavissa, sama siemen tuottaa saman tuloksen ja
virheelliset tai mahdottomat syötteet hylätään.

Komentorivikäyttöliittymälle on end-to-end-testi, mutta SDL2-ikkunan vaiheita
ei automatisoida. Muistinvarauksen epäonnistumista ei simuloida
järjestelmällisesti.

## Tulkinta ja jatkokehitys

Testien suoritusmäärä ja kattavuus voivat muuttua, kun toteutusta tai
testitapauksia lisätään. gcov-raportti kannattaa tarkistaa erityisesti silloin,
kun algoritmeihin tai virhetilanteiden käsittelyyn tehdään muutoksia.
Mahdollisia jatkotestejä ovat allokaatiovirheiden injektointi, geometristen
rajatapausten laajentaminen ja komentorivikäyttöliittymän automatisoitu
testaus.
