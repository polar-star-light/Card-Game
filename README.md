# Strategy-Card-Game
Card Game Group Project

A turn-based, two-player strategy card game written in C++, featuring object-oriented architecture, lane-based combat, creature abilities, spell mechanics and an interactive command-line interface.


Inspired by popular trading card games, the project features a rule-based combat system in which two players strategically deploy creatures, cast spells and manage resources to defeat their opponent.


## Key Features

- Two-player, turn-based gameplay

- Lane-based combat system with 28 board slots

- Creature and spell cards with unique abilities

- Interactive command-line interface with ASCII visualization

- Command validation and error handling
  

## Learned Technologies and Concepts

- C++

- Object-oriented programming

- Inheritance and encapsulation

- File I/O and string parsing


## Project Background

Developed collaboratively in a team of three as a university software development project in 2025. 

My primary contributions focused on player management, game board logic and combat mechanics. 
These components were developed in collaboration with my teammates.


## System Requirements

The game is designed to run in a Linux (Ubuntu) environment and requires the following:

- Clang C++ compiler (`clang++`) with C++20 support
- GNU Make
- Git (for cloning the repository)

Running on Windows is possible with Windows Subsystem for Linux (WSL).


### Installing Dependencies

On Ubuntu and other Debian-based systems, the required dependencies can be installed using:

```bash
sudo apt update
sudo apt install clang make git
```


## Installation and Running

### 1. Clone the repository

```bash
git clone https://github.com/YOUR_USERNAME/Strategy-Card-Game.git
cd Strategy-Card-Game
```

### 2. Build and Run the Game

```bash
make run
```

The provided Makefile automatically creates the required configuration
files, compiles the source code, and launches the game.


## Rules of the Game

The goal of the game is to defeat the opponent by reducing their health points to zero. 
Each player has their own deck, hand cards, mana pool and graveyard. The game board consists of seven lanes, with a Field Zone and a Battle Zone for each player. 

### Cards and Mana

- Creature cards: Have attack points, health points and optional special abilities.
- Spell cards: Provide immediate effects, such as damaging or healing creatures.
- Mana: Required to play cards. The mana pool increases and refills at the beginning of every odd-numbered round.

### Round Phases

Each round consists of two phases:

1. Setup Phase: The attacker and defender take turns playing cards, casting spells and moving creatures from the Field Zone into the Battle Zone. Newly placed creatures normally cannot enter battle until the next round.

2. Battle Phase: Combat takes place automatically. Creatures fight against opposing creatures in the same lane. If a lane is undefended, the attacker deals damage directly to the opponent.

Defeated creatures are moved to the graveyard, while surviving creatures return to the Field Zone. The next round begins.

### Winning

A player wins if:

- The opponent's health reaches zero or below.
- The opponent cannot draw another card.
- They have more health remaining when the maximum number of rounds is exceeded.

The game can also end in a tie.

### Game Commands

Enter `help` during the game to display all available commands and their usage.

## Example Gameplay Preview

```text
=========================================================================================
Welcome to Magical OOPerations. Are you ready to OOPtimize your strategy?
=========================================================================================

=========================================================================================
                                         ROUND 1
=========================================================================================
================================== DEFENDER: PLAYER 2 ===================================
F                                                                                       F
F                                                                                       F
F                                                                                       F
F                                                                                       F
===[---------]=[---------]=[---------]=[---------]=[---------]=[---------]=[---------]===
B                                                                                       B
B                                                                                       B
B                                                                                       B
B                                                                                       B
~~~[~~~ 1 ~~~]~[~~~ 2 ~~~]~[~~~ 3 ~~~]~[~~~ 4 ~~~]~[~~~ 5 ~~~]~[~~~ 6 ~~~]~[~~~ 7 ~~~]~~~
B                                                                                       B
B                                                                                       B
B                                                                                       B
B                                                                                       B
===[---------]=[---------]=[---------]=[---------]=[---------]=[---------]=[---------]===
F                                                                                       F
F                                                                                       F
F                                                                                       F
F                                                                                       F
================================== ATTACKER: PLAYER 1 ===================================

P1> hand
=== Hand Cards ==========================================================================
     _____M01    _____M03    _____M01    _____M05    _____M05    _____M01    _____M01
    | SQIRL |   | GLDTR |   | SHOCK |   | FIRBL |   | FIRBL |   | SHOCK |   | SQIRL |
    | F     |   | C     |   |       |   |       |   |       |   |       |   | F     |
    A01___H01   A05___H03    _______     _______     _______     _______    A01___H01
=========================================================================================

P1> status
=== Status ==============================================================================
Player 1
Role: Attacker
Health: 5
Mana: 7 / 7
Remaining Deck: 2 card(s)
Graveyard Size: 0 card(s)
-----------------------------------------------------------------------------------------
Player 2
Role: Defender
Health: 5
Mana: 7 / 7
Remaining Deck: 2 card(s)
Graveyard Size: 0 card(s)
=========================================================================================

P1> help
=== Commands ============================================================================
- help
    Prints this help text.

- quit
    Terminates the game.

- battle <FIELD_SLOT> <BATTLE_SLOT>
    Moves a creature from a Field Zone slot into a Battle Zone slot.
    <FIELD_SLOT>: Current slot of the creature (F1, ..., F7)
    <BATTLE_SLOT>: Battle slot for the creature (B1, ..., B7)

- board
    Toggles the board printing.

- creature <HAND_CARD_ID> <FIELD_SLOT>
    Places a creature from your hand into a Field Zone slot.
    <HAND_CARD_ID>: The ID of the creature card in your hand
    <FIELD_SLOT>: The Field Zone slot to place the creature in

- done
    Ends your turn for this round.

- graveyard
    Prints all the cards in your graveyard.

- hand
    Prints your hand cards.

- info <CARD_ID>
    Prints card information.
    <CARD_ID>: The ID of the card to be inspected

- redraw
    Discards all hand cards and draws the same amount minus one from your deck.

- spell <HAND_CARD_ID> [<TARGET_SLOT>|<GRAVEYARD_CARD_ID>]
    Casts a spell from your hand.
    <HAND_CARD_ID>: The ID of the spell in your hand
    <TARGET_SLOT>: The slot to target with a target spell
    <GRAVEYARD_CARD_ID>: The ID of a card in the graveyard to cast a graveyard spell on

- status
    Prints general information about both players.

=========================================================================================
```


[![Architecture diagram of polar-star-light/card-game](https://gitdiagram.com/polar-star-light/card-game/diagram.png)](https://gitdiagram.com/polar-star-light/card-game?utm_source=readme&utm_medium=picture)
