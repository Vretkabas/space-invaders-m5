# Structuur

Struct voor ==> Speler, Vijand, Kogels  (Kogels krijgt apparte struct omdat er geen damage moet zijn volgens de opdracht. Dus is hetzelfde voor Speler en Vijand.. we moeten ook weten wie ze schiet)

Dingen die we niet bijhouden zijn bv de allowed_movements, spawn_locaties, allowed_places, ... die worden allemaal bepaald door type. vandaar krijgt Vijand een array type.

## SPELER:
-   score, levens, snelheid, design (struct), positie (x en y)

## Vijand:
-   score (opgeleverd na dood), snelheid, levens, type(array 4), design (struct), positie (x en y)

## Kogels:
- snelheid, tempo, 

## setup.h:
- spawn_locations, allowed_placed, allowed_movements, 



## Movement docu
Als je naar links kantelt ==> x pos, naar rechts ==> x neg
Als je naar boven richt ==> y pos, naar beneden ==> y neg
z gaan we niet gebruiken voor nu..