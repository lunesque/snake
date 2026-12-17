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
  Menu,
  Difficulty,
  Start,
  End
};

std::vector<std::string> smallMap 
{
  "",
  "####################"
  "#                  #"
  "#                  #"
  "#           ####   #"
  "#                  #"
  "#                  #"
  "#    ####          #"
  "#                  #"
  "#                  #"
  "####################",
  "####################"
  "#                  #"
  "#    #      ####   #"
  "#    #         #   #"
  "#              #   #"
  "#    #             #"
  "#    #             #"
  "#    ####    ###   #"
  "#                  #"
  "####################"
};

std::vector<std::string> mediumMap 
{
  "",
  "#########################"
  "#                       #"
  "#         ######        #"
  "#                       #"
  "#    #                  #"
  "#    #         #####    #"
  "#    #                  #"
  "#                       #"
  "#                  #    #"
  "#    #####         #    #"
  "#                  #    #"
  "#                       #"
  "#         ######        #"
  "#                       #"
  "#########################",
  "#########################"
  "#                       #"
  "#         ######        #"
  "#         #    #        #"
  "#  ###                  #"
  "#    #         #####    #"
  "#    #         #        #"
  "#              #        #"
  "#                  #    #"
  "#    #######       #    #"
  "#      #           #### #"
  "#      #                #"
  "#         ######        #"
  "#                       #"
  "#########################"
};

std::vector<std::string> bigMap 
{
  "",
  "##############################"
  "#                            #"
  "#    ######             #    #"
  "#    #                  #    #"
  "#    #                  #    #"
  "#    #             ######    #"
  "#                            #"
  "#                            #"
  "#          #       #         #"
  "#          #       #         #"
  "#          #       #         #"
  "#                            #"
  "#                            #"
  "#           #######          #"
  "#              #             #"
  "#              #             #"
  "#    ###       #      ###    #"
  "#                            #"
  "#                            #"
  "##############################",  
  "##############################"
  "#                            #"
  "#    ######             ######"
  "#    #                  #    #"
  "#    #                  #    #"
  "######             ######    #"
  "#                            #"
  "#          #                 #"
  "#          #       #         #"
  "#      #####       ######    #"
  "#          #       #         #"
  "#                  #         #"
  "#                            #"
  "#           ##################"
  "#              #             #"
  "#              #             #"
  "#    #####     #      ####   #"
  "#    #                       #"
  "#    #                       #"
  "##############################"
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
  GameState myGame {GameState::Menu};
  int mode {1};
  int difficulty {1};

  int width {20};
  int height {10};
  std::vector<std::string> map {""};

  Grid myGrid (width, height);
  Position myStartingPosition {width/2, height/2};
  Snake mySnake {myStartingPosition, 3};
  Position food {myGrid.spawnFood(mySnake)};

  while (running) {
    // Efface l'écran et replace le curseur en haut à gauche
    terminal_ctrl::clear_screen();
    terminal_ctrl::set_cursor_position(1, 1);
    
    // Vide toutes les touches en attente sans bloquer la boucle de jeu
    while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {
      switch (*key)
      {
        case terminal_ctrl::KeyCode::KEY_ESCAPE:
          running = false;
          break;

        case terminal_ctrl::KeyCode::KEY_SPACE:
          paused ? paused = false : paused = true;
          break;

        case terminal_ctrl::KeyCode::KEY_LEFT:
          mySnake.setDirection(Direction::Left);
          break;

        case terminal_ctrl::KeyCode::KEY_RIGHT:
          mySnake.setDirection(Direction::Right);
          break;

        case terminal_ctrl::KeyCode::KEY_UP:
          // if game is playing, up key controls snake
          if (myGame == GameState::Start)
          {
            mySnake.setDirection(Direction::Up);
          } else if (myGame == GameState::Menu) // if in starting menu, up key scrolls through options
          {
            mode > 1 ? mode-- : mode = 3;
          } else if (myGame == GameState::Difficulty)
          {
            difficulty > 1 ? difficulty-- : difficulty = 3;
          }
          break;

        case terminal_ctrl::KeyCode::KEY_DOWN:
          if (myGame == GameState::Start)
          {
            mySnake.setDirection(Direction::Down);
          } else if (myGame == GameState::Menu)
          {
            mode < 3 ? mode++ : mode = 1;
          } else if (myGame == GameState::Difficulty)
          {
            difficulty < 3 ? difficulty++ : difficulty = 1;
          }
          break;

        case terminal_ctrl::KeyCode::KEY_ENTER:
          if (myGame == GameState::Menu) 
          {
            switch (mode)
            {
              case 1:
                width = 20;
                height = 10;
                map = smallMap;
                break;
              case 2:
                width = 25;
                height = 15;
                map = mediumMap;
                break;
              case 3:
                width = 30;
                height = 20;
                map = bigMap;
                break;
            }
            myGame = GameState::Difficulty;
          } else if (myGame == GameState::Difficulty) 
          {
            myGrid = Grid(width, height, map[difficulty-1]);
            myStartingPosition = Position{width/2, height/2};
            mySnake = Snake(myStartingPosition, 3);
            food = myGrid.spawnFood(mySnake);
            myGame = GameState::Start;
          } else if (myGame == GameState::End) 
          {
            mySnake.reset();
            myGame = GameState::Menu;
          }
          break;
      }
    }

    switch (myGame)
    {
      // Starting menu - board size selection
      case GameState::Menu:
      {
        std::cout << "Welcome to SNAKE\n";
        std::cout << "Choose a board to begin :\n";
        std::cout << (mode == 1 ? ">" : "") << "1. Small (20x10)\n";
        std::cout << (mode == 2 ? ">" : "") << "2. Medium (25x15)\n";
        std::cout << (mode == 3 ? ">" : "") << "3. Large (30x20)\n";
        break;
      } 
      // Difficulty selection
      case GameState::Difficulty:
      {
        std::cout << "Choose a difficulty :\n";
        std::cout << (difficulty == 1 ? ">" : "") << "Easy (no interior walls)\n";
        std::cout << (difficulty == 2 ? ">" : "") << "Medium (with sparse interior walls)\n";
        std::cout << (difficulty == 3 ? ">" : "") << "Hard (with complex interior walls)\n";
        break;
      } 
      // Game screen
      case GameState::Start:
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
          food = myGrid.spawnFood(mySnake);
        }
        // if next step is a wall or is a part of the snake's body (crashing into itself)
        else if (myGrid.isWall(nextStep) || std::find(mySnake.getBody().begin(), mySnake.getBody().end(), nextStep) != mySnake.getBody().end())
        {
          myGame = GameState::End;
        }

        if (!paused) mySnake.moveOneStep();
        break;
      }
      // End screen
      case GameState::End:
      {
        std::cout << "You lost\n";
        std::cout << "Your score : " << mySnake.score << "\n";
        std::cout << "Press ENTER to restart, ESC to quit\n";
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