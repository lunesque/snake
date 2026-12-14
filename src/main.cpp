#include <chrono>
#include <iostream>
#include <thread>
#include <vector>

#include <terminal_ctrl.hpp>

#include "Position.hpp"
#include "Snake.hpp"
#include "Grid.hpp"

int main() {
  int width {20};
  int height {10};
  Grid myGrid {width, height};
  Position myStartingPosition {width/2, height/2};
  Snake mySnake {myStartingPosition, 4};

  Position food {myGrid.spawnFood()};
  // if food in body, spawn new food
  while (std::find(mySnake.getBody().begin(), mySnake.getBody().end(), food) != mySnake.getBody().end())
  {
    food = myGrid.spawnFood();
  }


  // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
  // Ce mode raw est automatiquement désactivé à la fin du programme
  terminal_ctrl::RawModeGuard raw_mode {};
  terminal_ctrl::save_default_attributes();

  // Cache le curseur pour éviter les clignotements pendant le redessin.
  terminal_ctrl::set_cursor_visibility(false);

  bool running {true};

  while (running) {
    // Efface l'écran et replace le curseur en haut à gauche
    terminal_ctrl::clear_screen();
    terminal_ctrl::set_cursor_position(1, 1);

    std::cout << "Snake\n";
    std::cout << "Appuyez sur Echap pour quitter\n";
    // std::cout << "Choisissez la taille du plateau pour commencer :\n";
    // std::cout << "1. Petit (15x15)\n";
    // std::cout << "2. Moyen (20x20)\n";
    // std::cout << "3. Grand (30x20)\n";

    std::cout << "Current score : " << mySnake.score << "\n";
    myGrid.draw(mySnake, food);
    if (mySnake.getNextStep() == food)
    {
      mySnake.score++;
      mySnake.moveOneStep(true);
      food = myGrid.spawnFood();
    } else mySnake.moveOneStep();

    

    // Vide toutes les touches en attente sans bloquer la boucle de jeu
    while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {
      if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
        running = false;
      }
      
      switch (*key)
      {
        case terminal_ctrl::KeyCode::KEY_LEFT:
          mySnake.setDirection(Direction::Left);
          break;
        case terminal_ctrl::KeyCode::KEY_RIGHT:
          mySnake.setDirection(Direction::Right);
          break;
        case terminal_ctrl::KeyCode::KEY_UP:
          mySnake.setDirection(Direction::Up);
          break;
        case terminal_ctrl::KeyCode::KEY_DOWN:
          mySnake.setDirection(Direction::Down);
          break;
      }
    }

    // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    // std::cout << std::flush;
  }

  terminal_ctrl::restore_default_attributes();
  // Restaure le curseur et efface l'écran avant de quitter
  terminal_ctrl::set_cursor_visibility(true);
  terminal_ctrl::clear_screen();
}