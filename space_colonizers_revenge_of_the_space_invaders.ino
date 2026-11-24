#include <gamma.h>
#include <RGBmatrixPanel.h>
#include <Adafruit_GFX.h>

// define the wiring of the LED screen
const uint8_t CLK  = 8;
const uint8_t LAT = A3;
const uint8_t OE = 9;
const uint8_t A = A0;
const uint8_t B = A1;
const uint8_t C = A2;

// define the wiring of the inputs
const int POTENTIOMETER_PIN_NUMBER = 5;
const int BUTTON_PIN_NUMBER = 10;

// global constant for the number of cannons in the game
const int NUM_SPACE_FORCES = 16;

// a global variable that represents the LED screen
RGBmatrixPanel matrix(A, B, C, CLK, LAT, OE, false);

// the following functions are for printing messages
void print_start_screen();
void print_instructions();
void print_level4_instructions();
void print_level8_instructions();
void print_level(int level);
void print_strength(int strength);
void print_you_win();
void print_text(String text1, String text2);
void game_over();



class Color {
  public:
    int red;
    int green;
    int blue;
    Color() {
      red = 0;
      green = 0;
      blue = 0;
    }
    Color(int r, int g, int b) {
      red = r;
      green = g;
      blue = b;
    }
    uint16_t to_333() const {
      return matrix.Color333(red, green, blue);
    }
};

const Color BLACK(0, 0, 0);
const Color RED(4, 0, 0);
const Color ORANGE(6, 1, 0);
const Color YELLOW(4, 4, 0);
const Color GREEN(0, 4, 0);
const Color BLUE(0, 0, 4);
const Color PURPLE(1, 0, 2);
const Color WHITE(4, 4, 4);
const Color LIME(2, 4, 0);
const Color AQUA(0, 4, 4);
// new colors
const Color PINK(2, 0, 0);
const Color BLUE_GRAY(1, 1, 3);
const Color NOT_SO_EYE_HURTING_WHITE(2,2,2);
const Color NOT_SO_EYE_HURTING_GREEN(0,1,0);



class SpaceForce {
  public:
    // Constructors
    SpaceForce() {
      x = 0;
      y = 15;
    }
    // sets values for private date members x and y
    SpaceForce(int x_arg, int y_arg) {
      x = x_arg;
      y = y_arg;
    }
    // sets values for private data members
    void initialize(int x_arg, int y_arg) {
      x = x_arg;
      y = y_arg;
    }
    // getters
    int get_x() const {
      return x;
    }
    int get_y() const {
      return y;
    }

    void move() {
      erase();
      // switch direction when hitting edges
      if (x <= 1) {
          moving_right = true;
      }
      else if (x >= 30) {
          moving_right = false;
      }
      // move according to current direction
      if (moving_right) {
          x++;
      } else {
          x--;
      }
      draw();
    }
   
    // draws the Invader if its strength is greater than 0
    // calls: draw_with_rgb
    void draw() {
      draw_with_rgb(AQUA);
    }
   
    // draws black where the Invader used to be
    // calls: draw_with_rgb
    void erase() {
      draw_with_rgb(BLACK);
    }

  private:
    int x;
    int y;
    bool moving_right = true;
   
    // draws the space force
    void draw_with_rgb(Color color) {
      matrix.drawPixel(x, y, color.to_333());
      matrix.drawPixel((x - 1), y, color.to_333());
      matrix.drawPixel((x + 1), y, color.to_333());
      matrix.drawPixel(x, (y + 1), color.to_333());
    }
};



class Cannonball {
  public:
    Cannonball() {
      x = 0;
      y = 0;
      fired = false;
    }
   
    // resets private data members to initial values
    void reset() {
      x = 31;
      y = 15;
      fired = false;
    }
   
    // getters
    int get_x() const {
      return x;
    }
    int get_y() const {
      return y;
    }
    bool has_been_fired() const {
      return fired;
    }
   
    // sets private data members
    void fire(int x_arg, int y_arg) {
      x = x_arg;
      y = y_arg;
      fired = true;
    }

    // moves the Cannonball and detects if it goes off the screen
    // Modifies: y, fired
    void move() {
      erase();
      y++;
      if (y > 15) {
        erase();
        reset();
        return;
      }
      draw();
    }
   
    // resets private data members to initial values
     void hit() {
      matrix.drawPixel(x, y, BLACK.to_333());
      erase();
      reset();
    }
   
    // draws the Cannonball, if it is fired
    void draw() {
      matrix.drawPixel(x, y, WHITE.to_333());
    }
   
    // draws black where the Cannonball used to be
    void erase() {
      matrix.drawPixel(x, (y - 1), BLACK.to_333());  
    }

  private:
    int x;
    int y;
    bool fired;
};



class Colonizer {
  public:
    Colonizer() {
      x = 0;
      y = 12;
      strength = 10;
    }
   
    // getters
    int get_x() const {
      return x;
    }
    int get_y() const {
      return y;
    }
    int get_strength() const {
      return strength;
    }
   
    // setter
    void set_x(int x_arg) {
      x = x_arg;
    }
    void set_y(int y_arg) {
      y = y_arg;
    }
   
    void move_up() {
      y--;
    }

    void hit() {
     if (strength > 0) {
       strength--;
       draw();
     }
     else if(strength == 0){
       erase();
     }
   }

   void life_up() {
    if (strength < 10) {
      strength++;
      draw();
    }
   }
   
    // draws the Player
    // calls: draw_with_rgb
    void draw() {
      if(strength == 1){
        draw_with_rgb(RED, BLUE);
      }
      else if(strength == 2){
        draw_with_rgb(ORANGE, BLUE);
      }
      else if(strength == 3){
        draw_with_rgb(YELLOW, BLUE);
      }
      else if (strength == 4){
        draw_with_rgb(GREEN, BLUE);
      }
      else if(strength == 5){
        draw_with_rgb(BLUE, BLUE);
      }
      else if(strength == 6){
        draw_with_rgb(PURPLE, BLUE);
      }
      else if(strength == 7){
        draw_with_rgb(LIME, BLUE);
      }
      else if (strength == 8){
        draw_with_rgb(AQUA, BLUE);
      }
      else if (strength == 9){
        draw_with_rgb(BLUE_GRAY, BLUE);
      }
      else if (strength == 10){
        draw_with_rgb(WHITE, BLUE);
      }

    }
   
    // draws black where the Player used to be
    // calls: draw_with_rgb
    void erase() {
      draw_with_rgb(BLACK, BLACK);
    }

  private:
    int x;
    int y;
    int strength;
   
    // draws the Invader
    void draw_with_rgb(Color body_color, Color eye_color) {
      matrix.drawPixel(x + 1, y, body_color.to_333());
      matrix.drawPixel(x + 2, y, body_color.to_333());

      matrix.drawPixel(x, y + 1, body_color.to_333());
      matrix.drawPixel(x + 1, y + 1, eye_color.to_333());
      matrix.drawPixel(x + 2, y + 1, eye_color.to_333());
      matrix.drawPixel(x + 3, y + 1, body_color.to_333());

      matrix.drawPixel(x, y + 2, body_color.to_333());
      matrix.drawPixel(x + 1, y + 2, body_color.to_333());
      matrix.drawPixel(x + 2, y + 2, body_color.to_333());
      matrix.drawPixel(x + 3, y + 2, body_color.to_333());

      matrix.drawPixel(x, y + 3, body_color.to_333());
      matrix.drawPixel(x + 3, y + 3, body_color.to_333());
    }
};



class Wall {
  public:
    Wall() {
      x = 0;
      y = 0;
      length = 0;
    }
    void initialize(int x_arg, int y_arg, int length_arg) {
      x = x_arg;
      y = y_arg;
      length = length_arg;
    }
    int get_x() {
      return x;
    }
    int get_y() {
      return y;
    }
    int get_length() {
      return length;
    }
    void draw(Color color) {
      for (int i = 0; i < length; i++) {
        matrix.drawPixel(x + i, y, color.to_333());
      }
    }
  private:
    int x;
    int y;
    int length;
};



class Rocket {
  public:
    Rocket() {
      x = 0;
      y = 0;
    }
    void initialize(int x_arg, int y_arg) {
      x = x_arg;
      y = y_arg;
    }
    void reset(int x_arg, int y_arg) {
      x = x_arg;
      y = y_arg;
    }
    int get_x() {
      return x;
    }
    int get_y() {
      return y;
    }
    void move() {
      erase();
      x++;
      if (x > 31) {
        erase();
        return;
      }
      draw();
    }
    void draw() {
      draw_with_rgb(ORANGE);
    }
    void erase() {
      draw_with_rgb(BLACK);
    }
  private:
    int x;
    int y;
    draw_with_rgb(Color color) {
      for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 4; col++) {
          matrix.drawPixel(x + col, y + row, color.to_333());
        }
      }
      matrix.drawPixel(x + 4, y + 1, color.to_333());
    }
};



class ISS {
  public:
    void draw() {
      draw_with_rgb();
    }
  private:
    void draw_with_rgb() {
      // draw the body
      for (int row = 2; row < 7; row++) {
        for (int col = 5; col < 27; col++) {
          matrix.drawPixel(col, row, NOT_SO_EYE_HURTING_WHITE.to_333());
        }
      }
      // draw the docks
      for (int row = 0; row < 9; row++) {
        for (int col = 3; col < 5; col++) {
          matrix.drawPixel(col, row, NOT_SO_EYE_HURTING_WHITE.to_333());
        }
        for (int col = 27; col < 29; col++) {
          matrix.drawPixel(col, row, NOT_SO_EYE_HURTING_WHITE.to_333());
        }
      }
      // draw the door
      for (int row = 5; row < 7; row++) {
        for (int col = 14; col < 18; col++) {
          matrix.drawPixel(col, row, BLACK.to_333());
        }
      }
    }
};



class Astronaut {
  public:
    Astronaut() {
      x = 0;
      y = 0;
    }
    void initialize(int x_arg, int y_arg) {
      x = x_arg;
      y = y_arg;
    }
    int get_x() {
      return x;
    }
    int get_y() {
      return y;
    }
    void move() {
      erase();
      y++;
      if (y > 15) {
        erase();
        return;
      }
      draw();
    }
    void draw() {
      draw_with_rgb(BLUE_GRAY, RED);
    }
    void erase() {
      draw_with_rgb(BLACK, BLACK);
    }
  private:
    int x;
    int y;
    void draw_with_rgb(Color body_color, Color eye_color) {
      matrix.drawPixel(x + 1, y, body_color.to_333());
      matrix.drawPixel(x + 2, y, body_color.to_333());
      for (int row = 1; row < 3; row++) {
        for (int col = 0; col < 4; col++) {
          matrix.drawPixel(x + col, y + row, body_color.to_333());
        }
      }
      matrix.drawPixel(x + 1, y + 1, eye_color.to_333());
      matrix.drawPixel(x + 2, y + 1, eye_color.to_333());
      matrix.drawPixel(x + 1, y + 3, body_color.to_333());
      matrix.drawPixel(x + 2, y + 3, body_color.to_333());
    }
};



class WhiteHouse {
  public:
    void draw() {
      draw_with_rgb();
    }
    void open_entrance() {
      for (int row = 7; row < 9; row++) {
        for (int col = 14; col < 18; col++) {
          matrix.drawPixel(col, row, BLACK.to_333());
        }
      }
    }
  private:
    void draw_with_rgb() {
      // draw the building
      for (int row = 0; row < 5; row++) {
        for (int col = 0; col < 32; col++) {
          matrix.drawPixel(col, row, BLUE_GRAY.to_333());
        }
      } 
      for (int gap = 0; gap < 4; gap++) {
        for (int row = 0; row < 5; row++) {
          for (int col = 0; col < 5; col++) {
            matrix.drawPixel(gap * 9 + col, row, BLACK.to_333());
          }
        }
      }
      // draw the windows
      for (int window = 0; window < 3; window++) {
        for (int row = 0; row < 4; row++) {
          for (int col = 0; col < 2; col++) {
            matrix.drawPixel(window * 9 + col + 6, row, BLUE.to_333());
          }
        }
      }
      // draw the pillars
      for (int pillar = 0; pillar < 4; pillar++) {
        for (int row = 0; row < 5; row++) {
          for (int col = 0; col < 3; col++) {
            matrix.drawPixel(pillar * 9 + col + 1, row, NOT_SO_EYE_HURTING_WHITE.to_333());
          }
        }
      }
      // draw the stairs
      for (int row = 0; row < 2; row++) {
        for (int col = 0; col < 32; col++) {
          matrix.drawPixel(col, row + 5, NOT_SO_EYE_HURTING_WHITE.to_333());
        }
      }
      // draw the plants
      for (int flower = 0; flower < 3; flower++) {
        for (int col = 0; col < 4; col++) {
          matrix.drawPixel(flower * 9 + col + 5, 4, RED.to_333());
          matrix.drawPixel(flower * 9 + col + 5, 5, GREEN.to_333());
        }
      }
      for (int row = 0; row < 2; row++) {
        for (int col = 0; col < 32; col++) {
          matrix.drawPixel(col, row + 7, NOT_SO_EYE_HURTING_GREEN.to_333());
        }
      }
    }
};



class President {
  public:
    President() {
      x = 0;
      y = 0;
    }
    void initialize(int x_arg, int y_arg) {
      x = x_arg;
      y = y_arg;
    }
    int get_x() {
      return x;
    }
    int get_y() {
      return y;
    }
    void draw() {
      draw_with_rgb(ORANGE, YELLOW);
    }
    void erase() {
      draw_with_rgb(BLACK, BLACK);
    }
    void move() {
      erase();
      // follow the rectangle clockwise
      // moving right
      if (x < 27 && y == 11) {
        x++;
      }
      // moving up
      else if (x == 27 && y > 1) {
        y--;
      }
      // moving left
      else if (x > 1 && y == 1) {
        x--;
      }
      // moving down
      else if (x == 1 && y < 11) {
        y++;
      }
      draw();
    }
  private:
    int x;
    int y;
    void draw_with_rgb(Color body_color, Color hair_color) {
      matrix.drawPixel(x + 1, y, hair_color.to_333());
      matrix.drawPixel(x + 2, y, hair_color.to_333());

      for (int row = 1; row < 3; row++) {
        for (int col = 0; col < 4; col++) {
          matrix.drawPixel(x + col, y + row, body_color.to_333());
        }
      }
      matrix.drawPixel(x, y + 1, hair_color.to_333());
      matrix.drawPixel(x + 3, y + 1, hair_color.to_333());

      matrix.drawPixel(x + 1, y + 3, body_color.to_333());
      matrix.drawPixel(x + 2, y + 3, body_color.to_333());
    }
};



class Bullet {
  public:
    Bullet() {
      x = 0;
      y = 0;
      fired = false;
    }
   
    // resets private data members to initial values
    void reset() {
      x = -1;
      y = -1;
      fired = false;
    }
   
    // getters
    int get_x() const {
      return x;
    }
    int get_y() const {
      return y;
    }
    bool has_been_fired() const {
      return fired;
    }
   
    // sets private data members
    void fire(int x_arg, int y_arg) {
      // erase old bullet if its pixel is still there
      if (fired) {
        matrix.drawPixel(x, y, BLACK.to_333());
      }
      x = x_arg;
      y = y_arg;
      fired = true;
    }

    void shoot_down() {
      erase();
      y++;
      if (y > 15) {
        reset();
        return;
      }
      draw(); 
    }

    void shoot_up() {
      erase();
      y--;
      if (y < 0) {
        reset();
        return;
      }
      draw();
    }

    void shoot_right() {
      erase();
      x++;
      if (x > 31) {
        reset();
        return;
      }
      draw();
    }

    void shoot_left() {
      erase();
      x--;
      if (x < 0) {
        reset();
        return;
      }
      draw();
    }
   
    // resets private data members to initial values
     void hit() {
      matrix.drawPixel(x, y, BLACK.to_333());
      reset();
    }
   
    void draw() {
      matrix.drawPixel(x, y, WHITE.to_333());
    }
   
    void erase() {
      matrix.drawPixel(x, y, BLACK.to_333());
    }

  private:
    int x;
    int y;
    bool fired;
};



class NukeButton {
  public:
    NukeButton() {
      x = 0;
      y = 0;
    }
    void initialize(int x_arg, int y_arg) {
      x = x_arg;
      y = y_arg;
    }
    int get_x() {
      return x;
    }
    int get_y() {
      return y;
    }
    void draw() {
      draw_with_rgb(RED);
    }
  private:
    int x;
    int y;
    draw_with_rgb(Color color) {
      for (int row = 0; row < 2; row++) {
        for (int col = 0; col < 2; col++) {
          matrix.drawPixel(x + col, y + row, color.to_333());
        }
      }
    }
};



class Nuke {
  public:
    Nuke() {
      x = 0;
      y = 0;
      fired = false;
    }
    void initialize(int x_arg, int y_arg) {
      x = x_arg;
      y = y_arg;
    }
    int get_x() {
      return x;
    }
    int get_y() {
      return y;
    }
    void fire() {
      fired = true;
    }
    bool has_been_fired() {
      return fired;
    }
    void move() {
      erase();
      y++;
      draw();
    }
    void draw() {
      draw_with_rgb(RED);
    }
    void erase() {
      draw_with_rgb(BLACK);
    }
  private:
    int x;
    int y;
    bool fired;
    draw_with_rgb(Color color) {
      for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 3; col++) {
          matrix.drawPixel(x + col, y + row, color.to_333());
        }
      }
      matrix.drawPixel(x + 1, y + 4, color.to_333());
    }
};



class Game {
  public:
    Game() {
      level = 8;
      time = 0;
      player_time = 0;
      load_time = 0;
      road_time = 0;
      toad_time = 0;
      rocket_time = 0;
      ball_time[NUM_SPACE_FORCES] = 0;
    }
   
    // sets up a new game of Space Invaders
    // Modifies: global variable matrix
    void setupGame() {
      //print_start_screen();
      //print_instructions();
      reset_level();
      randomSeed(analogRead(4));
    }
   
    // advances the game simulation one step and renders the graphics
    // see spec for details of game
    // Modifies: global variable matrix
    void update(int potentiometer_value, bool button_pressed) {

      time = millis();

      if (player.get_strength() == 0){
        game_over();
      }

      player.erase();
      // player side-to-side movement
      player_new_x = map(potentiometer_value, 0, 1023, 0, 28);
      player.set_x(player_new_x);
      // player vertical movement
      bool blocked = false;
      if (button_pressed && (time - player_time >= 150)) {

        for (int i = 0; i < num_walls; i++) {
          for (int length = 0; length < wall[i].get_length(); length++) {
            if (wall[i].get_x() + length - 1>= player.get_x() &&
           wall[i].get_x() + length <= player.get_x() + 2 &&
           wall[i].get_y() == player.get_y() - 1) {
              blocked = true;
            }
          }
        }
        for (int i = 0; i < num_space_forces; i++) {
          for (int length = -1; length < 2; length++) {
            if (space_force[i].get_x() + length - 1>= player.get_x() &&
            space_force[i].get_x() + length <= player.get_x() + 2 &&
            space_force[i].get_y() == player.get_y() - 1) {
              blocked = true;
            }
          }
        }
        if (!blocked) {
            player.move_up();
            player_time = time;
        }
      }
      player.draw();

      // keep redrawing cannons so when player moves across they aren't erased
      for (int i = 0; i < num_space_forces; i++) {
        space_force[i].draw();
      }

      if (time - road_time >= 1000) {
        for (int i = 0; i < num_space_forces; i += 2) {
          ball[i].fire(space_force[i].get_x(), space_force[i].get_y());
        }
        road_time = time;
      }
      if (time - toad_time >= 1100) {
        for (int i = 1; i < num_space_forces; i += 2) {
          ball[i].fire(space_force[i].get_x(), space_force[i].get_y());
        }
        toad_time = time - 200;
      }

      for (int i = 0; i < num_space_forces; i++) {
        if (ball[i].has_been_fired()){  
          time = millis();
          if (time - ball_time[i] >= 50){
            ball[i].move();
            // detect if player is in contact with ball
            if((ball[i].get_x() >= player.get_x() && ball[i].get_x() <= player.get_x() + 3) &&
            (ball[i].get_y() >= player.get_y() && ball[i].get_y() <= player.get_y() + 3)){
              ball[i].hit();
              player.hit();
            }
            ball_time[i] = time;
          }
        }

        if (level_cleared()) {
          delay(100);
          level++;
          reset_level();
        }
      }


      // keep redrawing walls so they don't get erased by cannons moving
      if (level != 1) {
        for (int i = 0; i < num_walls; i++) {
          wall[i].draw(PINK);
        }
      }


      // level 3 game logic
      if (level == 3) {
        if (time - load_time >= 200) {
          for (int i = 0; i < num_space_forces; i++) {
            space_force[i].move();
          }
          load_time = time;
        }
      }


      // level 4 game logic
      if (level == 4) {
        astronaut.draw();
        if (time - load_time >= 1000) {
          time = millis();
          if (time - astronaut_time >= 200) {
            astronaut.move();
            if (astronaut.get_y() > 15) {
              astronaut.initialize(14, 5);
              astronaut_count++;
            }
            if (player_astronaut_overlaps()) {
              player.life_up();
              astronaut_count++;
            }
            if (astronaut_count == 5) {
              delay(100);
              level++;
              reset_level();
            }
            load_time = time;
          }
        }

        if (time - rocket_time >= 3000) {
          ball[6].fire(space_force[6].get_x(), space_force[6].get_y());
          rocket_time = time;
        }
        if (ball[6].has_been_fired()) {
          time = millis();
          if (time - ball_time[6] >= 50) {
            ball[6].move();
            if((ball[6].get_x() >= player.get_x() && ball[6].get_x() <= player.get_x() + 3) &&
            (ball[6].get_y() >= player.get_y() && ball[6].get_y() <= player.get_y() + 3)){
              ball[6].hit();
              player.hit();
            }
            ball_time[6] = time;
          }
            
        }
      }


      // level 6 game logic
      if (level == 6) {
        // keep redrawing rockets so they don't get erased by bullets
        rocket[0].draw();
        rocket[1].draw();

        if (time - rocket_time >= 200) {
          for (int rocket_num = 0; rocket_num < 2; rocket_num++) {
            rocket[rocket_num].move();
            if (rocket[rocket_num].get_x() > 31) {
              rocket[rocket_num].reset(0, rocket_num * 5 + 4);
            }
            if (player_rocket_overlaps()) {
              player.hit();
            }
          }
          rocket_time = time;
        }
      }


      // level 7 game logic
      if (level == 7) {
        if (player_astronaut_overlaps()) {
          player.life_up();
          player.life_up();
          player.life_up();
          delay(100);
          level++;
          reset_level();
        }
      }


      // level 8 game logic
      if (level == 8) {
        nuke_button.draw();
        if (time - toad_time >= 300 && !player_button_overlaps()) {
          president.move();
          toad_time = time;
        }
        if (time - road_time >= 400 && !player_button_overlaps()) {
          bullet[0].fire(president.get_x(), president.get_y());
          bullet[1].fire(president.get_x(), president.get_y());
          road_time = time;
        }
        for (int i = 0; i < 2; i++) {
          if (bullet[i].has_been_fired()) {
            if (time - ball_time[i] >= 20) {
              // moving right, shoot left & up
              if (president.get_x() < 27 && president.get_y() == 11) {
                if (i == 0) {
                  bullet[i].shoot_left();
                }
                else {
                  bullet[i].shoot_up();
                }
              }
              // moving up, shoot left & down
              else if (president.get_x() == 27 && president.get_y() > 1) {
                if (i == 0) {
                  bullet[i].shoot_left();
                }
                else {
                  bullet[i].shoot_down();
                }
              }
              // moving left, shoot right & down
              else if (president.get_x() > 1 && president.get_y() == 1) {
                if (i == 0) {
                  bullet[i].shoot_right();
                }
                else {
                  bullet[i].shoot_down();
                }
              }
              // moving down, shoot right & up
              else if (president.get_x() == 1 && president.get_y() < 11) {
                if (i == 0) {
                  bullet[i].shoot_right();
                }
                else {
                  bullet[i].shoot_up();
                }
              }
              if((bullet[i].get_x() >= player.get_x() && bullet[i].get_x() <= player.get_x() + 3) &&
              (bullet[i].get_y() >= player.get_y() && bullet[i].get_y() <= player.get_y() + 3)){
                bullet[i].hit();
                player.hit();
              }
              ball_time[i] = time;
            }
          }
        }
        if (player_president_overlaps()) {
          player.set_x(player.get_x() + 8);
          player.hit();
        }
        if (player_button_overlaps() && !has_nuked) {
          nuke.initialize(president.get_x(), 0);
          nuke.fire();
          has_nuked = true;
        }
        if (nuke.has_been_fired()) {
          if (time - rocket_time >= 200) {
            nuke.move();
            if (nuke.get_y() == president.get_y()) {
              delay(100);
              president.erase();
              nuke.erase();
              player_wins = true;
            }
            rocket_time = time;
          }
        }
        while (player_wins) {
          print_you_win();
        }
      }
    }


  private:
    int level;
    unsigned long time;
    unsigned long player_time;
    unsigned long ball_time[NUM_SPACE_FORCES];
    unsigned long load_time;
    unsigned long road_time;
    unsigned long toad_time;
    int num_space_forces;
    int num_walls = 32;
    int player_new_x;
    Colonizer player;
    Cannonball ball[NUM_SPACE_FORCES];
    SpaceForce space_force[NUM_SPACE_FORCES];
    Wall wall[NUM_SPACE_FORCES];
    // level 5 assets
    Rocket rocket[2];
    unsigned long rocket_time = 0;
    // level 6 assets
    ISS iss;
    Astronaut astronaut;
    unsigned long astronaut_time = 0;
    int astronaut_count = 0;
    // level 7 assets
    WhiteHouse white_house;
    // level 8 assets
    President president;
    Bullet bullet[2];
    NukeButton nuke_button;
    Nuke nuke;
    bool player_wins = false;
    bool has_nuked = false;

    //Checks if player has reached the top
    bool level_cleared() {
       if (player.get_y() == 0) {
        return true;
       }
       return false;
    }

    bool player_rocket_overlaps() {
      int rocket_length = 5;
      int rocket_width = 3;
      int player_length = 4;
      for (int rocket_num = 0; rocket_num < 2; rocket_num++) {
        for (int rocket_x = rocket[rocket_num].get_x(); rocket_x < rocket[rocket_num].get_x() + rocket_length; rocket_x++) {
          for (int rocket_y = rocket[rocket_num].get_y(); rocket_y < rocket[rocket_num].get_y() + rocket_width; rocket_y++) {

            for (int player_x = player.get_x(); player_x < player.get_x() + player_length; player_x++) {
              for (int player_y = player.get_y(); player_y < player.get_y() + player_length; player_y++) {

                if (rocket_x == player_x && rocket_y == player_y) {
                  rocket[rocket_num].erase();
                  rocket[rocket_num].initialize(0, rocket_num * 5 + 4);
                  return true;
                }
              }
            }
          }
        }
      }
      return false;
    }

    bool player_astronaut_overlaps() {
      int astronaut_length = 5;
      int player_length = 4;
        for (int astronaut_x = astronaut.get_x(); astronaut_x < astronaut.get_x() + astronaut_length; astronaut_x++) {
          for (int astronaut_y = astronaut.get_y(); astronaut_y < astronaut.get_y() + astronaut_length; astronaut_y++) {

            for (int player_x = player.get_x(); player_x < player.get_x() + player_length; player_x++) {
              for (int player_y = player.get_y(); player_y < player.get_y() + player_length; player_y++) {

                if (astronaut_x == player_x && astronaut_y == player_y + 1) {
                  astronaut.erase();
                  astronaut.initialize(14, 5);
                  return true;
                }
              }
            }
          }
        }
      return false;
    }

    bool player_button_overlaps() {
      int nuke_button_length = 2;
      int player_length = 4;
        for (int nuke_button_x = nuke_button.get_x(); nuke_button_x < nuke_button.get_x() + nuke_button_length; nuke_button_x++) {
          for (int nuke_button_y = nuke_button.get_y(); nuke_button_y < nuke_button.get_y() + nuke_button_length; nuke_button_y++) {

            for (int player_x = player.get_x(); player_x < player.get_x() + player_length; player_x++) {
              for (int player_y = player.get_y(); player_y < player.get_y() + player_length; player_y++) {

                if (nuke_button_x == player_x && nuke_button_y == player_y + 1) {
                  return true;
                }
              }
            }
          }
        }
      return false;
    }

    bool player_president_overlaps() {
      int president_length = 4;
      int player_length = 4;
        for (int president_x = president.get_x(); president_x < president.get_x() + president_length; president_x++) {
          for (int president_y = president.get_y(); president_y < president.get_y() + president_length; president_y++) {

            for (int player_x = player.get_x(); player_x < player.get_x() + player_length; player_x++) {
              for (int player_y = player.get_y(); player_y < player.get_y() + player_length; player_y++) {

                if (president_x == player_x && president_y == player_y + 1) {
                  return true;
                }
              }
            }
          }
        }
      return false;
    }

    // set up a level
    void reset_level() {
      
      player.set_y(12);
      for (int i = 0; i < NUM_SPACE_FORCES; i++) {
        ball[i].reset();
      }
 
      print_strength(player.get_strength());
      print_level(level);

      // level 1: outer space
      if (level == 1) {
        num_space_forces = 6;
        print_text("OUTER\n","SPACE");
        for (int i = 0; i < num_space_forces; i++) {
          space_force[i].initialize(i * 6 + 1, 0);
          space_force[i].draw();
        }
      }
      // level 2: high earth orbit
      if (level == 2) {
        num_space_forces = 8;
        num_walls = 5;
        print_text("HIGH\n","ORBIT");
        for (int i = 0; i < num_space_forces; i++) {
          space_force[i].initialize(i * 5 + 1, 0);
          space_force[i].draw();
        }
        for (int i = 0; i < num_walls; i++) {
          wall[i].initialize(i * 5 + 3, 0, 2);
          wall[i].draw(PINK);
        }
      }
      // level 3: medium earth orbit
      // three moving cannons
      if (level == 3) {
        num_space_forces = 3;
        num_walls = 2;
        print_text("MID\n","ORBIT");
        for (int i = 0; i < num_space_forces; i++) {
          space_force[i].initialize(i * 12 + 1, 0);
          space_force[i].draw();
        }
        for (int i = 0; i < num_walls; i++) {
          wall[i].initialize(i * 18, 0, 14);
          wall[i].draw(PINK);
        }
      }

      // level 4: international space station
      // eat astronauts, life up
      if (level == 4) {
        num_space_forces = 6;
        num_walls = 2;
        print_text(" ISS","");
        print_level4_instructions();
        iss.draw();
        for (int i = 0; i < 3; i++) {
          space_force[i].initialize(i * 5 + 1, 7);
          space_force[i].draw();
        }
        for (int i = 3; i < 6; i++) {
          space_force[i].initialize(i * 5 + 5, 7);
          space_force[i].draw();
        }

        wall[0].initialize(3, 6, 26);
        wall[0].draw(NOT_SO_EYE_HURTING_WHITE);
        wall[1].initialize(14, 6, 4);
        wall[1].draw(BLACK);

        astronaut.initialize(14, 5);
        astronaut.draw();
      }

      // level 5: O3b satellite constellation
      // introduce walls in the middle of the screen
      if (level == 5) {
        num_space_forces = 8;
        num_walls = 11;
        print_text("O3b\n","Const");
        for (int i = 0; i < num_space_forces; i++) {
          space_force[i].initialize(i * 5 + 1, 0);
          space_force[i].draw();
        }
        for (int i = 0; i < num_walls / 2; i++) {
          wall[i].initialize(i * 5 + 8, 0, 2);
          wall[i].draw(PINK);
        }
        for (int i = num_walls / 2; i < num_walls; i++) {
          wall[i].initialize((i - num_walls / 2) * 6 + 3, 7, 2);
          wall[i].draw(PINK);
        }
      }

      // level 6: low earth orbit
      // introduce rocketships / hefty cannons
      if (level == 6) {
        num_space_forces = 8;
        num_walls = 5;
        print_text("LOW\n","ORBIT");
        for (int i = 0; i < num_space_forces; i++) {
          space_force[i].initialize(i * 5 + 1, 0);
          space_force[i].draw();
        }
        for (int i = 0; i < num_walls; i++) {
          wall[i].initialize(i * 5 + 3, 0, 2);
          wall[i].draw(PINK);
        }
        for (int rocket_num = 0; rocket_num < 2; rocket_num++) {
          rocket[rocket_num].initialize(0, rocket_num * 5 + 4);
          rocket[rocket_num].draw();
        }
      }

      // level 7: white house
      if (level == 7) {
        num_space_forces = 6;
        num_walls = 1;
        print_text("White\n","House");
        white_house.draw();
        wall[0].initialize(0, 8, 32);
        wall[0].draw(NOT_SO_EYE_HURTING_GREEN);
        for (int i = 0; i < num_space_forces; i++) {
          space_force[i].initialize(i * 6 + 1, 0);
          space_force[i].draw();
        }
        astronaut.initialize(3, 11);
        astronaut.draw();
      }

      // level 8: oval office
      // duel with the orange man
      // hit nuke button to nuke orange man?
      if (level == 8) {
        rocket_time = 0;
        num_walls = 0;
        print_text("Oval\n","Office");
        president.initialize(2, 11);
        president.draw();
        nuke_button.initialize(15, 4);
        nuke_button.draw();
      }
    }
};

Game game;

// see https://www.arduino.cc/reference/en/language/structure/sketch/setup/
void setup() {
  Serial.begin(9600);
  pinMode(BUTTON_PIN_NUMBER, INPUT);
  matrix.begin();
  game.setupGame();
}

// see https://www.arduino.cc/reference/en/language/structure/sketch/loop/
void loop() {
  int potentiometer_value = analogRead(POTENTIOMETER_PIN_NUMBER);
  bool button_pressed = (digitalRead(BUTTON_PIN_NUMBER) == HIGH);
  game.update(potentiometer_value, button_pressed);
}

void print_start_screen() {
  char title[15] = {'S','P','A','C','E',
                   'C','O','L','O','N',
                   'I','Z','E','R','S'};
  matrix.setCursor(1, 4);
  for (int i = 0; i < 5; i++) {
    if (i % 2 == 0) {
      matrix.setTextColor(ORANGE.to_333());
    }
    else {
      matrix.setTextColor(RED.to_333());
    }
    matrix.print(title[i]);
    delay(50);
  }
  delay(1000);
  matrix.setCursor(1, 4);
  matrix.setTextColor(BLACK.to_333());
  for (int i = 0; i < 5; i++) {
    matrix.print(title[i]);
    delay(50);
  }
  delay(500);

  matrix.setCursor(1, 0);
  for (int i = 5; i < 15; i++) {
    if (i % 2 == 0) {
      matrix.setTextColor(RED.to_333());
    }
    else {
      matrix.setTextColor(ORANGE.to_333());
    }
    matrix.print(title[i]);
    delay(50);
  }
  delay(1000);
  matrix.setCursor(1, 0);
  matrix.setTextColor(BLACK.to_333());
  for (int i = 5; i < 15; i++) {
    matrix.print(title[i]);
    delay(50);
  }
  delay(500);

  for (int j = 0; j < 99; j++) {
    for (int i = 0; i < 7; i++) {
      if (digitalRead(BUTTON_PIN_NUMBER) == HIGH) {
        return; // advance to instructions (or game)
      }
      if (i == 0 || i == 6) {
        matrix.setTextColor(BLACK.to_333());
      }
      else if (i == 1 || i == 5) {
        matrix.setTextColor(RED.to_333());
      }
      else if (i == 2 || i == 4) {
        matrix.setTextColor(ORANGE.to_333());
      }
      else if (i == 3) {
        matrix.setTextColor(WHITE.to_333());
      }
      matrix.setCursor(1, 0);
      matrix.print("hold");
      matrix.setCursor(1, 8);
      matrix.print("start");
      delay(100);
      if (i == 3) {
        delay(900);
      }
    }
  }
}

// display game instructions
void print_instructions() {
  print_text("How 2","play:");
  print_text("Dial:","<- ->");
  print_text("Butt:","go up");
  print_text("Task:","pass");
  print_text("All","forts");
  print_text("Good","luck!");
}

void print_level4_instructions() {
  print_text("Eat\n","astro");
  print_text("-naut\n","to");
  print_text("life\n","up");
}

void print_level8_instructions() {
  print_text("Hit\n","red");
  print_text("butt\n","to");
  print_text("nuke\n","the");
  print_text("presi\n","dent");
}

// displays Level
void print_level(int level) {
  matrix.setCursor(1, 0);
  matrix.fillScreen(BLACK.to_333());
  matrix.setTextColor(WHITE.to_333());
  matrix.print("Level ");
  matrix.print(level);
  delay(2000);
  matrix.fillScreen(BLACK.to_333());
}

// displays number of lives
void print_strength(int strength) {
  matrix.setCursor(1, 0);
  matrix.setTextColor(WHITE.to_333());
  matrix.fillScreen(BLACK.to_333());
  matrix.print("Lives ");
  matrix.print(strength);
  delay(2000);
  matrix.fillScreen(BLACK.to_333());
}

// displays "game over"
void game_over() {
  matrix.setCursor(1, 0);
  matrix.setTextColor(RED.to_333());
  matrix.fillScreen(BLACK.to_333());
  matrix.print("Game\n Over");
  delay(700);
  matrix.fillScreen(BLACK.to_333());
  delay(700);
}

void print_you_win() {
  matrix.fillScreen(BLACK.to_333());
  matrix.setCursor(1, 0);
  matrix.setTextColor(AQUA.to_333());
  matrix.print("You\n win!");
  delay(2000);
  matrix.fillScreen(BLACK.to_333());
  delay(700);
}

void print_text(String text1, String text2) {
  matrix.fillScreen(BLACK.to_333());
  matrix.setCursor(1, 0);
  matrix.setTextColor(RED.to_333());
  matrix.print(text1);
  matrix.setCursor(1, 8);
  matrix.setTextColor(ORANGE.to_333());
  matrix.print(text2);
  delay(2000);
  matrix.fillScreen(BLACK.to_333());
}
