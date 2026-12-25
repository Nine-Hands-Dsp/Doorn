# Doorn - historique des modifications

## 4.10.1 (25 déc. 2026)
- Une taille de fenêtre changée à la main (menu Plugin Size ou coin tiré à la souris) vaut tant que la session est ouverte, même si la fenêtre est fermée puis rouverte. Elle n'est plus enregistrée : à la réouverture du projet, la fenêtre est à la taille par défaut.

## 4.10.0 (25 déc. 2026)
- La fenêtre s'ouvre tout de suite à la bonne taille : la taille par défaut choisie, jamais une autre avant.
- Une taille changée dans une fenêtre (menu Plugin Size ou coin tiré à la souris) est gardée, à la taille exacte, et enregistrée avec le projet.
- Default Size : une taille par défaut pour ce plugin (This Plugin) ou pour tous les plugins NINE HANDS | DSP (All My Plugins). Le dernier choix gagne : il s'applique à toutes les fenêtres, dans tous les projets.
- Un preset rappelé ou une annulation ne change jamais la taille d'une fenêtre.

## 4.9.0 (25 déc. 2026)
- Presets dans un dossier : Load User Preset, Save User Preset et Preset Folder (clic sur la barre de presets ou clic droit) enregistrent et chargent autant de presets que voulu dans le dossier choisi, sous-dossiers compris. Un dossier par pédale, ou un seul pour toutes les pédales.
- Les anciens presets User 1 à 9 sont repris automatiquement dans ce dossier.
- Barre de presets : les flèches ◀ ▶ restent toujours affichées, même pendant un réglage, et parcourent les presets d'usine puis ceux du dossier.
- Le menu des presets s'ouvre centré sur la barre.
- L'écran des presets n'est plus jamais vide : le nom du preset reste affiché, suivi de « * » dès qu'un réglage a changé.
- Taille par défaut de la fenêtre : elle est gardée dans tous les cas (projet rouvert, chaîne ou preset rappelé), et les fenêtres déjà ouvertes la suivent.
- Sept presets d'usine portent un nouveau nom : Wall Of Doorn, EQ Bypass, Dry Crunch, Reference, Reference Boost, Dark Mids, Dark Mids Boost.
- Potards toujours nets en rotation (plus de flou).
- Menus communs avec une majuscule à chaque mot.

## 4.8.3 (20 déc. 2026)
- Nom de fabricant « Nine Hands DSP » au lieu de « NINE HANDS | DSP » : REAPER range désormais le plugin dans le dossier « Nine Hands DSP » (il coupait l'ancien nom au « | » et affichait « NINE HANDS »). Les projets existants retrouvent le plugin normalement.

## 4.8.2 (18 déc. 2026)
- Fusion des versions GitHub et NAS.
- Potard GAIN : même courbe qu'avant au-dessus de 10 % de la course (presets et réglages habituels inchangés) ; sous 10 %, le gain monte en douceur (8 dB à 0, 31 dB à 5 %, 46 dB à 10 %) au lieu de passer de 8 à 40 dB dans les 5 premiers %.
- Voie fuzz parallèle (mélangée à 0 depuis la 4.8) : plus calculée, moins de calcul pour le même son.

## 4.8.1 (1er dec. 2026)
- Inverseurs (EQ 2 positions, mode 3 positions) : ombre portee fixe, celle de la position centrale, identique dans toutes les positions ; elle ne suit plus le levier (ce qui depasse n'a plus sa propre ombre). Sprites gui/switch_*.png refaits (originaux gardes dans les sources du pack v030).

## 4.8.0 (1er dec. 2026)
- Son plus naturel, sans effet « chorus » :
  - plus de couche fuzz en parallele : deux saturations aux phases differentes etaient additionnees (filtrage en peigne qui bouge avec le jeu = effet chorus / phaser) ; le « corps » fuzz vient maintenant de l'asymetrie du 1er etage, dans le meme chemin ;
  - plus de modulation artificielle du volume et du grave d'apres l'enveloppe du jeu (DYN_OUT / DYN_BASS a 0) : comportement d'une vraie pedale ;
  - noise gate : hysteresis 10 dB au lieu de 6 (il ne papillonne plus sur une note qui s'eteint).
- Volumes des 3 positions verifies (ecart <= 0,4 dB, 0,9 dB gain au minimum).

## 4.7.0 (30 nov. 2026)
- Sustain : la sortie ne suit presque plus la retombee de la note (anti-compression 1,0 -> 0,3) et le grave reste dans le sustain (0,5 -> 0,2) : une note tenue retombe de 15 dB au lieu de 22 a mi-gain, de 9 au lieu de 16 a 7,5.
- Palm mute qui ne se coupe plus : noise gate plus doux (seuils 6 dB plus bas, maintien 150 ms, fermeture 250 ms, detection des cordes graves a partir de 70 Hz).
- Fuzz reduite de moitie (0,10 -> 0,05) ; +6 dB dans l'etage de distorsion (diodes) : la distorsion porte le son.

## 4.6.0 (30 nov. 2026)
- Beaucoup plus de gain : a 50 % presque le gain du maximum de la 4.5 (~67 dB), ~80 dB au maximum ; le crunch reste tout en bas de la course.
- Son moins baveux : coupe-bas avant ecretage plus haut (x2,1), liaison entre etages a 260 Hz, fuzz reduite (0,10), grave dynamique et grave de sortie moins gonfles. Articulation des notes courtes (palm mute) +10 dB par rapport a la 4.5 au maximum de gain.
- Volumes des 3 positions recales pour la nouvelle course (ecart < 0,5 dB).

## 4.5.0 (30 nov. 2026)
- Course de GAIN facon gros ampli a lampes : de 8 dB (crunch au bord de la saturation) a 72 dB (saturation poussee, note tenue) ; agressif des le milieu de la course (~50 dB a 5, +5 dB par rapport a la 4.4), ~62 dB a 7,5 (+9 dB), maximum +12 dB.
- Fuzz reduite (0,22 -> 0,15).
- Meme volume dans les 3 positions SDT-2 / Laerm / SDT-1 a tous les gains (Laerm etait jusqu'a 10 dB plus bas en crunch, 2,5 dB a 7,5 ; SDT-1 jusqu'a 4,7 dB) : ecart restant < 0,3 dB.
- La fuzz n'arrive qu'avec le gain (absente en crunch, pleine a partir de ~45 dB de gain) : pas de bourdonnement sur les sons legers.
- Plus de mordant : 3,4 kHz +4 dB avant l'ecretage, 2,3 kHz +4 dB (bande 1,5-5 kHz +1,3 dB a 7,5).
- Au bas de la course, le niveau baisse moins (compensation partielle).

## 4.4.0 (30 nov. 2026)
- Son retravaille (« pas propre, manque de definition et de puissance, compresse ») :
  - gain moins pousse (maxi ~60 dB au lieu de 72, 13 dB de moins a 7,5) : la note respire, l'attaque ressort (decroissance d'une note tenue 30 dB au lieu de 18,5) ;
  - intermodulation des accords reduite (-12 dB au lieu de -10) : son plus propre ;
  - distorsion (diodes) devant, fuzz reduite a une pointe de corps (0,22 au lieu de 0,33) ;
  - mediums beaucoup moins creuses (700 Hz -2 dB au lieu de -5,5 ; 1,25 kHz -1 au lieu de -3,4 ; creux 400 Hz allege) : plus de puissance ;
  - definition : aigus rouverts avant l'ecretage (6,5 / 9 kHz) et en sortie (10,5 kHz), mordant 3,4 kHz +2 dB, 2,3 kHz +3 dB (bande 1,5-5 kHz +1,4 dB) ;
  - sortie +3 dB.

## 4.3.2 (30 nov. 2026)
- Menu des presets (clic sur la barre) : plus d'icone deduite du nom (« Living Gate Saturation » affichait l'icone du gate, « Laerm Open » celle de chargement) : un simple point pour chaque preset, comme dans le clic droit.
- Pedale d'expression (MIDI) : le son ne revient plus brievement a l'ancienne valeur a la fin de chaque petite rampe (la valeur en attente est utilisee jusqu'a ce que le parametre soit mis a jour).
- Son verifie : stable de 44,1 a 192 kHz, aucune valeur invalide, memes niveaux a toutes les frequences, pas de repliement mesurable, 13 presets controles.

## 4.3.1 (30 nov. 2026)
- Taille de la fenetre : a chaque ouverture d'un projet, d'une chaine ou d'un preset, la fenetre s'ouvre a la taille par defaut choisie (clic droit > Plugin size > Default size). Une taille choisie pour une seule fenetre reste valable jusqu'a la fermeture de REAPER.

