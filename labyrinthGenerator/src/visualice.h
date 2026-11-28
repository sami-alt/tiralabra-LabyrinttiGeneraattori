#ifndef VISUALICE_H
#define VISUALICE_H

#include "generator.h"

/*
    Käynnistää interaktiivisen SDL2-ikkunan, joka näyttää labyrintin
    generoinnin vaiheet: pisteet → triangulaatio → graafi/MST → labyrintti.
    Jokaisen vaiheen jälkeen odotetaan välilyöntiä.

    Palauttaa 1 onnistuessa, -1 virheessä (ikkunan luonti, SDL-alustus).
*/
int run_visualization(const GeneratorOptions *options);

#endif