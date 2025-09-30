# Projekti

Tämä ohjelmoinnin sovellusprojekti toteutettiin ryhmätyönä, jossa jokaisella jäsenellä oli oma vastuualueensa. Omana vastuualueenani tässä työssä oli ledit ja niiden toiminta pelin aikan. Lisäksi osallistuin muiden ohella pelilogiikan suunnitteluun ja toteutukseen. Osallistuin myös näyttöjen ohjelmointiin.

Projektin tavoitteena oli luoda Speden Spelit -tyylinen reaktionopeuspeli käyttäen Arduino UNO -mikrokontrolleria. Komponenteiksi tarvittiin kaksi 7-segmenttinäyttöä, kaksi 74HC595-siirtorekisteriä, neljä LED-valoa, neljä painiketta, vastuksia, hyppylankoja, koekytkentäalustoja ja piezo-summeri. Arduino UNO ohjelmoitiin Arduino IDE:ssa C++-kielellä.


# Kytkennät

Oheisessa kuvassa näkyvät laitteiston kytkennät

![Kytkennät](kytkennat.png)

# Pelin kulku

## Aloitus

- Pelaaja käynnistää pelin napilla
- Näyttö nollautuu ja pisteet asetetaan arvoon 0

## LED syttyy

- Peli arpoo satunnaisesti yhden LEDin
- Vastaava LED syttyy ja pysyy päällä tietyn ajan

## Pelaajan vuoro

- Pelaajan täytyy painaa juuri sitä nappia, joka vastaa syttynyttä LEDiä
- Nappipainallus tunnistetaan interruptilla
- Napinpainallus tuottaa äänen, oikea painallus -> korkea ääni, väärä painallus -> matala ääni

## Tarkistus

- Jos pelaaja painoi oikeaa nappia → piste kasvaa +1
- Jos painoi väärää nappia tai ei reagoinut ajoissa → peli päättyy

## Vaikeustason nousu

- Jokaisen oikein painetun LEDin jälkeen viive pienenee → LEDit vaihtuvat nopeammin

## Pelin loppu

- Kun pelaaja mokaa, 7-segmenttinäyttö vilkuttaa lopullista pistemäärää
