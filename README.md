# Jeux d'arcade : Pong, Space Invaders, Frogger

Le même projet en deux versions :

| Dossier | Contenu | Jouable sur |
|---|---|---|
| `java/` | version Java (Swing) : MVC, Observer, Factory Method, un thread par objet actif | n'importe quel PC avec un JDK |
| `stm32/` | portage C++ pour la carte **STM32H747I-DISCO** (écran tactile 800x480, joystick), en 3 configurations | la carte uniquement |


## Version Java

Prérequis : JDK 11 ou plus.

```
cd java
javac *.java
java Main
```

Les images (`*.png`) doivent rester dans le même dossier que les fichiers `.java`.
Commandes : choisir le jeu dans la liste puis **Play** ; flèches pour se déplacer, **espace** pour tirer (Space Invaders), flèches haut/bas pour Frogger.

## Version STM32 (carte STM32H747I-DISCO)

La version C++ ne se joue **que sur la carte** 

### Prérequis

- Carte **STM32H747I-DISCO** et câble USB sur le connecteur ST-LINK
- **STM32CubeIDE** (compilé avec la version 2.0.0, GNU Arm 13.3.rel1)
- Le package **STM32CubeH7 version 1.13.0** (installé par STM32CubeMX : *Help > Manage embedded software packages*), normalement dans
  `C:\Users\<vous>\STM32Cube\Repository\STM32Cube_FW_H7_V1.13.0`

> Les fichiers de ce dépôt sont écrits pour cette version du package. Avec une autre version, les chemins ou l'API du BSP peuvent différer.

### Installation

Le dossier `stm32/Projects/...` reproduit l'arborescence du package ST : il se **superpose** au package.

1. **Sauvegardez** le dossier `...\STM32Cube_FW_H7_V1.13.0\Projects\STM32H747I-DISCO\Examples\BSP` (la copie remplace 4 fichiers de ST).
2. Copiez le dépôt sur le package, depuis la racine du dépôt, dans une **invite de commandes (cmd)** (en PowerShell, remplacez `%USERPROFILE%` par `$env:USERPROFILE`) :
   ```
   robocopy stm32\Projects "%USERPROFILE%\STM32Cube\Repository\STM32Cube_FW_H7_V1.13.0\Projects" /E
   ```
3. Dans STM32CubeIDE : *File > Import > General > Existing Projects into Workspace*, dossier racine
   `...\Projects\STM32H747I-DISCO\Examples\BSP\STM32CubeIDE\CM7`, **décochez** *Copy projects into workspace*.
4. Choisissez la version (voir ci-dessous), puis *Build* et *Run > Debug*.

### Choisir la configuration

Deux endroits doivent être **cohérents** :

| Configuration | `Example/User/CM7/platform.h` | `BSP/CM7/Src/main.c` (dans `main()`) |
|---|---|---|
| A : boucle unique, scrutation | `// #define ARCADE_RTOS` | `arcade_run();` |
| B : FreeRTOS, scrutation | `#define ARCADE_RTOS` et `ARCADE_BUTTON_IRQ 0` | `arcade_rtos_run();` |
| C : FreeRTOS, interruptions | `#define ARCADE_RTOS` et `ARCADE_BUTTON_IRQ 1` | `arcade_rtos_run();` |

### Utilisation

Choisir le jeu (Pong, Space Invaders, Frogger) avec les boutons de droite, puis **Play**. Le joystick de la carte et les boutons tactiles (flèches, FIRE) commandent le jeu. Une ligne sous le bouton Play affiche `CPU xx% J L D I` : charge du processeur, puis maxima en microsecondes (gigue, logique, dessin, latence d'interruption).

## Organisation du code

- `Example/User/CM7/` : le jeu (`game`, `pong`, `space_invaders`, `frogger`, `view`, `controller`, `app`, `platform*`, `perf`), la configuration FreeRTOS et les fichiers FreeRTOS
- `BSP/CM7/Src/` : les 4 fichiers de l'exemple ST modifiés (`main.c`, `stm32h7xx_it.c`, `joystick.c`, `touchscreen.c`)
- `STM32CubeIDE/CM7/.project`, `.cproject` : réglages du projet (compilation C++)

## Licences

- Fichiers de ST (HAL, BSP, exemple) : licence de STMicroelectronics (voir les en-têtes des fichiers)
- FreeRTOS : licence MIT

