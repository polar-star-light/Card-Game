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
```
