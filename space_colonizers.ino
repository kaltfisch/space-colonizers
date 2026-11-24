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




// global constant for the number of Invaders in the game
const int NUM_ENEMIES = 16;




// a global variable that represents the LED screen
RGBmatrixPanel matrix(A, B, C, CLK, LAT, OE, false);




// the following functions are for printing messages
void print_level(int level);
void print_lives(int lives);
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



class Invader {
  public:
    // Constructors
    Invader() {
      x = 0;
      y = 0;
      strength = 0;
    }
    // sets values for private date members x and y
    Invader(int x_arg, int y_arg) {
      x = x_arg;
      y = y_arg;
      strength = 1;
    }
    // sets values for private data members
    Invader(int x_arg, int y_arg, int strength_arg) {
      x = x_arg;
      y = y_arg;
      strength = strength_arg;
    }
    // sets values for private data members
    void initialize(int x_arg, int y_arg, int strength_arg) {
      x = x_arg;
      y = y_arg;
      strength = strength_arg;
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



    // Moves the Invader down the screen by one row
    // Modifies: y
    void move() {
      if (strength > 0) {
        erase();
        y++;
        draw();
      }
   
    }
   
    // draws the Invader if its strength is greater than 0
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
        draw_with_rgb(WHITE, BLUE);
      }
      else {
        draw_with_rgb(BLACK, BLACK);
      }
    }
   
    // draws black where the Invader used to be
    // calls: draw_with_rgb
    void erase() {
      draw_with_rgb(BLACK, BLACK);
    }    
   
    // Invader is hit by a Cannonball.
    // Modifies: strength
    // calls: draw, erase


void hit() {
     if (strength > 0) {
       strength--;
       draw();
     }
     else if(strength == 0){
       erase();
     }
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




class Cannonball {
  public:
    Cannonball() {
      x = 0;
      y = 0;
      fired = false;
    }
   
    // resets private data members to initial values
    void reset() {
      fired = false;
      x = 31;
      y = 15;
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
      y = y_arg - 1;
      fired = true;
    }


   
    // moves the Cannonball and detects if it goes off the screen
    // Modifies: y, fired
    void move() {
      if(y > 1) {
        draw();
        erase();
        y--;
        draw();
      }
      else if (y == 1){
        draw();
        erase();
        matrix.drawPixel(x, 0, ORANGE.to_333());
        delay(50);
        y--;
      }
      if(y == 0){
        erase();
        matrix.drawPixel(x, y, BLACK.to_333());
        reset();
      }
    }
   
    // resets private data members to initial values
     void hit() {
     
      matrix.drawPixel(x, y, BLACK.to_333());
      erase();
      reset();
    }
   
    // draws the Cannonball, if it is fired
    void draw() {
       matrix.drawPixel(x, y, ORANGE.to_333());
    }
   
    // draws black where the Cannonball used to be
    void erase() {
      matrix.drawPixel(x, (y + 1), BLACK.to_333());  
    }




  private:
    int x;
    int y;
    bool fired;
};




class Player {
  public:
    Player() {
      x = 0;
      y = 15; 
      lives = 3;
    }
   
    // getters
    int get_x() const {
      return x;
    }
    int get_y() const {
      return y;
    }
    int get_lives() const {
      return lives;
    }
   
    // setter
    void set_x(int x_arg) {
      x = x_arg;
    }
   
    // Modifies: lives
    void die() {
      lives--;
    }
   
    // draws the Player
    // calls: draw_with_rgb
    void draw() {
      draw_with_rgb(AQUA);
    }
   
    // draws black where the Player used to be
    // calls: draw_with_rgb
    void erase() {
      draw_with_rgb(BLACK);
    }




  private:
    int x;
    int y;
    int lives;


    // sets private data members x and y to initial values
    void initialize(int x_arg, int y_arg) {
      x = x_arg;
      y = y_arg;
    }
   
    // draws the player
    void draw_with_rgb(Color color) {
      matrix.drawPixel(x , y, color.to_333());
      matrix.drawPixel((x - 1), y, color.to_333());
      matrix.drawPixel((x + 1), y, color.to_333());
      matrix.drawPixel(x, (y - 1), color.to_333());
    }
};




class Game {
  public:
    Game() {
      level = 1;
      time = 0;
      enemy_time = 0;
      ball_time = 0;
    }
   
    // sets up a new game of Space Invaders
    // Modifies: global variable matrix
    void setupGame() {

      time = millis(); 
      enemy_time = millis();
      ball_time = millis();
      level = 1;
      reset_level();
      randomSeed(analogRead(4));

    }
   
    // advances the game simulation one step and renders the graphics
    // see spec for details of game
    // Modifies: global variable matrix
    void update(int potentiometer_value, bool button_pressed) {
           

     if (player.get_lives() == 0){
        matrix.fillScreen(BLACK.to_333());
        game_over();
        while(true){          
        }
     }

      player.erase();
      int player_new_x = map(potentiometer_value, 0, 1023, 0, 31);
      player.set_x(player_new_x);
      player.draw();


      bool frontrow_has_died = true;
      for (int i = 8; i < NUM_ENEMIES; i++) {
        if (enemies[i].get_strength() != 0) {
          frontrow_has_died = false;
        }
      }


      if (millis() - enemy_time >= 1500) {
        if (frontrow_has_died) {
          for(int i = 0; i < 8; i++){
            if(enemies[i].get_strength() > 0){
              enemies[i].move();
            }
          }
        }

        //Moves the bottom row first
        else {
          for(int i = 8; i < NUM_ENEMIES; i++){
            if(enemies[i].get_strength() > 0){
              enemies[i].move();
            }
          }
        }
        enemy_time = millis();
      }


     if (button_pressed) {
        ball.fire(player.get_x(), 13);
      }    
      
      while (ball.has_been_fired()){  
        new_time = millis();

        if (new_time - ball_time >= 50){
          ball.move();
          ball_time = new_time;
        }
       
     
     
      //Hits and kills the enemy with the cannon ball
      for(int i = 0; i < num_invaders; i++){
        if(enemies[i].get_strength() > 0){
          if (ball.get_x() >= enemies[i].get_x() && ball.get_x() <= enemies[i].get_x() + 3 &&
              ball.get_y() >= enemies[i].get_y() && ball.get_y() <= enemies[i].get_y() + 3){
            enemies[i].hit();
            ball.hit();
          }
        }
        }
      }
     
      //Detect if player touches an enemy
      for(int i = 0; i < num_invaders; i++){
        if(enemies[i].get_strength() > 0){
          if((player.get_x() >= enemies[i].get_x() && player.get_x() <= enemies[i].get_x() + 3) &&
            (player.get_y() >= enemies[i].get_y() && player.get_y() <= enemies[i].get_y() + 3)){
            player.die();
            reset_level();
          }
          if(enemies[i].get_y() + 3 >= 15){
            player.die();
            reset_level();
          }
        }
      }
      if (level_cleared()) {
        level++;
        reset_level();
      }
    }


  private:
    int level;
    unsigned long time;
    unsigned long new_time;
    unsigned long ball_time;
    unsigned long enemy_time;
    int num_invaders;
    Player player;
    Cannonball ball;
    Invader enemies[NUM_ENEMIES];




    //Checks if player defeated all Invaders in current level
    bool level_cleared() {
       for(int index = 0; index < num_invaders; index++){
        if(enemies[index].get_strength() > 0){
          return false;
        }
      }
      return true;
    }




    // set up a level
    void reset_level() {
      enemy_time = millis();
 
      matrix.fillScreen(BLACK.to_333());
      print_level(level);
      delay(1000);
      matrix.fillScreen(BLACK.to_333());
      print_lives(player.get_lives());
      delay(1000);
      matrix.fillScreen(BLACK.to_333());


      num_invaders = 0;
      if (level == 1){
        num_invaders = NUM_ENEMIES / 2;
      }
      else {
        num_invaders = NUM_ENEMIES;
      }
      int oopsie_counter1 = 0;
      int oopsie_counter2 = 1;
      if(level == 1){
        for(int index = 0; index < num_invaders; index++){
          enemies[index].initialize((index * 4), 0, 1);
          enemies[index].draw();
        }
      }
       
      else if(level == 2){
        //Top row of enemies
        for(int index = 0; index < 8; index += 2){
          enemies[index].initialize((index * 4), 0, 1);
          enemies[index].draw();
        }
        for(int index = 1; index < 8; index += 2){
          enemies[index].initialize((index * 4), 0, 2);
          enemies[index].draw();
        }
        //Bottom row of enemies
        for(int index = 8; index < NUM_ENEMIES; index += 2){
          enemies[index].initialize((oopsie_counter1 * 4), 4, 2);
          enemies[index].draw();
          oopsie_counter1 += 2;
        }
        for(int index = 9; index < NUM_ENEMIES; index += 2){
          enemies[index].initialize((oopsie_counter2 * 4), 4, 1);
          enemies[index].draw();
          oopsie_counter2 += 2;
        }
      }

      else if(level == 3){
        int x, y, strength;
        y = 0;
        for(int index = 0; index < 8; index++){
          x = index * 4;
          if (index == 0){
            strength = 1;
          }
          else if(index == 1){
            strength = 2;
          }
          else if(index == 2){
            strength = 3;
          }
          else if(index == 3){
            strength = 4;
          }
          else if(index == 4){
            strength = 5;
          }
          else if(index == 5){
            strength = 1;
          }
          else if(index == 6){
            strength = 2;
          }
          else{
            strength = 3;
          }
          enemies[index].initialize(x, y, strength);
          enemies[index].draw();
        }

        y = 4;
        for(int index = 0; index < 8; index ++){
        x = index * 4;
          if (index == 0){
            strength = 4;
          }
          else if(index == 1){
            strength = 5;
          }
          else if(index == 2){
            strength = 1;
          }
          else if(index == 3){
            strength = 2;
          }
          else if(index == 4){
            strength = 3;
          }
          else if(index == 5){
            strength = 4;
          }
          else if(index == 6){
            strength = 5;
          }
          else{
            strength = 1;
          }
          enemies[index + 8].initialize(x, y, strength);
          enemies[index + 8].draw();
        }
      }

      else if(level == 4){
        for(int index = 0; index < 8; index += 2){
          enemies[index].initialize((index * 4), 0, 5);
          enemies[index].draw();
        }
        for(int index = 1; index < 8; index += 2){
          enemies[index].initialize((index * 4), 0, 4);
          enemies[index].draw();
        }
       
        for(int index = 8; index < NUM_ENEMIES; index += 2){
          enemies[index].initialize((oopsie_counter1 * 4), 4, 2);
          enemies[index].draw();
          oopsie_counter1 += 2;
        }
        for(int index = 9; index < NUM_ENEMIES; index += 2){
          enemies[index].initialize((oopsie_counter2 * 4), 4, 3);
          enemies[index].draw();
          oopsie_counter2 += 2;
        }
      }

      else if (level >= 5) {
        for(int index = 0; index < num_invaders; index++){
          if (index < 8) {
            enemies[index].initialize((index * 4), 0, random(1, 8));
            enemies[index].draw();
          }
          else {
            enemies[index].initialize(((index - 8) * 4), 4, random(1, 8));
            enemies[index].draw();
          }
        }
      }
    }
};




// a global variable that represents the game Space Invaders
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



// displays Level
void print_level(int level) {
  matrix.setCursor(1, 0);
  matrix.print("Level ");
  matrix.print(level);
}



// displays number of lives
void print_lives(int lives) {
  matrix.setCursor(1,0);
  matrix.print("Lives ");
  matrix.print(lives);
}


// displays "game over"
void game_over() {
  matrix.setCursor(0, 0);
  matrix.print("Game Over");
}