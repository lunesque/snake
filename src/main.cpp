#include <chrono>
#include <iostream>
#include <thread>
#include <vector>

#include <terminal_ctrl.hpp>

#include "Position.hpp"
#include "Snake.hpp"
#include "Grid.hpp"

enum GameState 
{
  menu,
  start,
  end
};

int main() {
  // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
  // Ce mode raw est automatiquement désactivé à la fin du programme
  terminal_ctrl::RawModeGuard raw_mode {};
  terminal_ctrl::save_default_attributes();

  // Cache le curseur pour éviter les clignotements pendant le redessin.
  terminal_ctrl::set_cursor_visibility(false);

  bool running {true};
  bool paused {false};
  bool game {false};
  GameState myGame {GameState::menu};
  int mode {1};

  int width {};
  int height {};
  switch (mode)
  {
    case 1:
      width = 20;
      height = 10;
      break;
    case 2:
      width = 25;
      height = 15;
      break;
    case 3:
      width = 30;
      height = 20;
      break;
  }

  Grid myGrid {width, height};
  Position myStartingPosition {width/2, height/2};
  Snake mySnake {myStartingPosition, 3};

  Position food {myGrid.spawnFood()};
  // if food in body, spawn new food
  while (std::find(mySnake.getBody().begin(), mySnake.getBody().end(), food) != mySnake.getBody().end())
  {
    food = myGrid.spawnFood();
  }



  while (running) {
    // Efface l'écran et replace le curseur en haut à gauche
    terminal_ctrl::clear_screen();
    terminal_ctrl::set_cursor_position(1, 1);

    // if (game)
    if (myGame == GameState::start)
    {
      std::cout << "Press SPACE to pause/unpause, ESC to quit\n";

      std::cout << "Current score : " << mySnake.score << "\n";
      if (paused) std::cout << "Game paused ||\n";
      myGrid.draw(mySnake, food);

      Position nextStep {mySnake.getNextStep()};
      if (nextStep == food)
      {
        mySnake.score++;
        mySnake.moveOneStep(true); // optional param grow = true
        food = myGrid.spawnFood();
      }
      else if (myGrid.isWall(nextStep) || std::find(mySnake.getBody().begin(), mySnake.getBody().end(), nextStep) != mySnake.getBody().end())
      {
        myGame = GameState::end;
        mySnake.reset();
      }
      //   terminal_ctrl::clear_screen();
      //   std::cout << "You lost\n";
      //   std::cout << "Current score : " << mySnake.score << "\n";
      // } else 

      if (!paused) mySnake.moveOneStep();
    } else if (myGame == GameState::menu)
    {
      std::cout << "Welcome to SNAKE\n";
      std::cout << "Choose a board to begin :\n";
      std::cout << (mode == 1 ? ">" : "") << "1. Small (20x10)\n";
      std::cout << (mode == 2 ? ">" : "") << "2. Medium (25x15)\n";
      std::cout << (mode == 3 ? ">" : "") << "3. Large (30x20)\n";
    } else {
      std::cout << "You lost\n";
      std::cout << "Your score : " << mySnake.score << "\n";
      std::cout << "Press ENTER to restart, ESC to quit\n";
    }
    
    // Vide toutes les touches en attente sans bloquer la boucle de jeu
    while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {
      if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
        running = false;
      }

      if (*key == terminal_ctrl::KeyCode::KEY_SPACE) {
        paused ? paused = false : paused = true;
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
          // if (game)
          if (myGame == GameState::start)
          {
            mySnake.setDirection(Direction::Up);
          } else mode > 1 ? mode-- : mode = 3;
          break;
        case terminal_ctrl::KeyCode::KEY_DOWN:
          // if (game)
          if (myGame == GameState::start)
          {
            mySnake.setDirection(Direction::Down);
          } else mode < 3 ? mode++ : mode = 1;
          break;
        case terminal_ctrl::KeyCode::KEY_ENTER:
          if (myGame == GameState::menu) myGame = GameState::start;
          else if (myGame == GameState::end) myGame = GameState::menu;
          // game = true;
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