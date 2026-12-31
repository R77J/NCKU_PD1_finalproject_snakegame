#include <raylib.h>
#include <iostream>
#include <deque>
#include <raymath.h>
#include <string>

/*
FunctionName
variable_name
*/

Color green={173,204,96,255};
Color dark_green={43,51,24,255};

/*Game setting******************************************************************************************************************/
int CELL_SIZE=30,CELL_COUNT_X=25,CELL_COUNT_Y=25;/* Seperating the whole canvas into cells and each takes up 30x30 pixels.*/
const int MIN_CELLS = 5, MAX_CELLS = 40;/*Limit the max and min amount of cells*/
const int WINDOW_WIDTH=900,WINDOW_HEIGHT=900;/*Fix window size, so the game may not exceed the frame on itch.io*/
const int BASE_OFFSET=75;
int OFFSET_X=BASE_OFFSET,OFFSET_Y=BASE_OFFSET;
int BARRIER_AMOUNT=1;
/******************************************************************************************************************************/


/*Map setting******************************************************************************************************************/
const int DEFAULT_WIN_LENGTH = 10;      // Fix victory length for general map
const float SMALL_MAP_WIN_RATIO = 0.5f; // Use 50% of block as victory length when map is too small
/******************************************************************************************************************************/


/*Booster setting**************************************************************************************************************/
const int BOOSTER_CHANCE_PERCENT = 35;   // The ratio of triggering booster
const double NORMAL_INTERVAL = 0.2;      // Regular movement period
const double BOOST_INTERVAL = 0.1;       // Movement period when speeding
const double SPEED_BOOST_DURATION = 5.0; // Lasting time of speeding
const int SIZE_REDUCE_AMOUNT = 2;        
const int MIN_SNAKE_LENGTH = 3;          // Minimum size
const double INVINCIBLE_DURATION = 2.0;  // Invincible time when lives loss
/******************************************************************************************************************************/


enum GameState {MENU,PLAYING,VICTORY}; /*Differnt tab for start menu and playing game*/



/*Adjust cell size base on cell numbers and middlize
By Gemini
*/
void UpdateLayout() 
{
    int available_width = WINDOW_WIDTH - 2 * BASE_OFFSET;
    int available_height = WINDOW_HEIGHT - 2 * BASE_OFFSET;
    int cell_w = available_width / CELL_COUNT_X;
    int cell_h = available_height / CELL_COUNT_Y;
    CELL_SIZE = (cell_w < cell_h) ? cell_w : cell_h;
    if (CELL_SIZE < 1) CELL_SIZE = 1;

    int board_w = CELL_SIZE * CELL_COUNT_X;
    int board_h = CELL_SIZE * CELL_COUNT_Y;
    OFFSET_X = (WINDOW_WIDTH - board_w) / 2;
    OFFSET_Y = (WINDOW_HEIGHT - board_h) / 2;
}

/*Limit the amount of cell players want
By Gemini
*/
int LimitValue(int value,int min_val,int max_val)
{
    if (value < min_val) return min_val;
    if (value > max_val) return max_val;
    return value;
}

bool ElementInDeque(Vector2 element,std::deque <Vector2> deque)
{
    for(unsigned int i=0;i<deque.size();++i)
    {
        if(Vector2Equals(element,deque[i]))
        {
            return true;
        }
    }
    return false;
}
bool EventTrigger(double interval,double *last_update_time)
{
    double current_time=GetTime();
    if(current_time-*last_update_time>interval)
    {
        *last_update_time=current_time;
        return true;
    }
    return false;
}

/*Calculate the length needed to win
By Gemini*/
int GetWinLength()
{
    int playable_cells = CELL_COUNT_X * CELL_COUNT_Y - BARRIER_AMOUNT; /*Minus barrier*/
    int ratio_target = (int)(playable_cells * SMALL_MAP_WIN_RATIO);
    if (ratio_target < 5) ratio_target = 5;
    return (ratio_target < DEFAULT_WIN_LENGTH) ? ratio_target : DEFAULT_WIN_LENGTH;
}


class Snake
{
public:
    std::deque <Vector2> body={Vector2{6,9},Vector2{5,9},Vector2{4,9}};
    Vector2 direction={1,0};
    std::deque <Vector2> direction_queue;
    bool add_segment=false;

    /*Constructor*/
    Snake()
    {
        Reset();
    }
        
    /*Draw the snake on the canvas*/
    void Draw(bool is_invincible=false)
    {
        /*Let the color of snake be dynamic*/
        Color snake_color=dark_green;
        if(is_invincible&&((int)(GetTime()*10)%2==0))
        {
            snake_color=Color{43,51,24,120};
        }

        for(unsigned int i=0;i<body.size();i++)
        {
            float x=body[i].x;
            float y=body[i].y;
            Rectangle segment={
                OFFSET_X+x*CELL_SIZE,
                OFFSET_Y+y*CELL_SIZE,
                (float)CELL_SIZE,(float)CELL_SIZE};
            /*So only the frame we see is offset. In other word, the position value of snake have offset with what we see*/
            DrawRectangleRounded(segment,0.5,6,snake_color);
        }
    }

    /*Shrink snake length by 'count' segments, keeping at least MIN_SNAKE_LENGTH
    By Gemini
    */
    void Shrink(int count)
    {
        add_segment = false; // Deduct the increment by eating apple
        for (int i = 0; i < count && (int)body.size() > MIN_SNAKE_LENGTH; ++i)
        {
            body.pop_back();
        }
    }

    /*Use queue to store the direction instead of changing the value on players' input
    Other word, we collect players' input every 16.67ms but deal with it every 0.2s
    By Gemini
    */
    void QueueDirection(Vector2 new_dir)
    {
        if(direction_queue.size()>=2)
        {
            return;
        }
        Vector2 current_dir=direction_queue.empty()?direction:direction_queue.back();
        /*Ignore opposite direction (180-degree turn) or duplicate direction*/
        if((new_dir.x+current_dir.x==0 && new_dir.y+current_dir.y==0) || Vector2Equals(new_dir,current_dir))
        {
            return;
        }
        direction_queue.push_back(new_dir);
    }


    /*Move the snake*/
    /*OMG, This is so genius to use deleting and adding block to simulate the movement of snake*/
    void Update()
    {
        if(!direction_queue.empty())
        {
            direction=direction_queue.front();
            direction_queue.pop_front();
        }

        body.push_front(Vector2Add(body[0],direction));
        /*Moving and growing at same frame will looks weird
        so it is better to seperate them.
        */
        if(add_segment==true)
        {
            add_segment=false;
        }
        else 
        {
            body.pop_back();
        }
    }

    /*Reset snake to original position and length*/
    void Reset()
    {
        int mid_x=CELL_COUNT_X/2,mid_y=CELL_COUNT_Y/2;
        /*Set the position of snake body at the middle of screen*/
        body={
            Vector2{(float)mid_x,(float)mid_y},
            Vector2{(float)(mid_x-1),(float)mid_y},
            Vector2{(float)(mid_x-2),(float)mid_y}
        };
        direction={1,0}; 
        direction_queue.clear();/*Clear movement buffer*/
    }
};

class Food
{
public:
    Vector2 position;
    Texture2D texture;
    /*constructor : called when object is created*/
    Food(std::deque <Vector2> snake_body,Vector2 barrier)
    {
        
        Image image=LoadImage("./Graphics/apple_from_pngtree.png");/*REMINDER for me : the program would run at ":\...snakegame"
        where .exe lives, be care for the file route.*/
        texture=LoadTextureFromImage(image);
        UnloadImage(image);
        position=GenerateRamPos(snake_body,barrier);
    }

    /*destructor : called when object is detroyed.
    it will release all the resources the object acquired.
    */
    ~Food()
    {
        UnloadTexture(texture);
    }
    
    /*Draw the food on the canvas*/
    void Draw()
    {
        /*Adjust the size of image, so it can fill the whole cell.
        By Gemini
        */
        Rectangle src = {0, 0, (float)texture.width, (float)texture.height};
        Rectangle dest = {(float)OFFSET_X + position.x * CELL_SIZE,
                          (float)OFFSET_Y + position.y * CELL_SIZE,
                          (float)CELL_SIZE, (float)CELL_SIZE};
        DrawTexturePro(texture, src, dest, Vector2{0, 0}, 0.0f, WHITE);
    }

    Vector2 GenerateRamPosCell()
    {
        float x=GetRandomValue(0,CELL_COUNT_X-1);
        float y=GetRandomValue(0,CELL_COUNT_Y-1);
        return Vector2{x,y};
    }
    /*Generate random position for food*/
    Vector2 GenerateRamPos(std::deque <Vector2> snake_body,Vector2 barrier)
    {
        
        Vector2 position=GenerateRamPosCell();
        while(ElementInDeque(position,snake_body)||Vector2Equals(position,barrier))/*Check if food will spawn on the snake*/
        {
            position=GenerateRamPosCell();
        }
        return position;
    }

};

class Barrier
{
public:
    Vector2 position;
    Texture2D texture;
    /*Constructor*/
    Barrier(std::deque <Vector2> snake_body)
    {
        
        Image image=LoadImage("./Graphics/barrier.png");/*REMINDER for me : the program would run at ":\...\snakegame"
        where .exe lives, be care for the file route.*/
        texture=LoadTextureFromImage(image);
        UnloadImage(image);
        position=GenerateRamPos(snake_body);//GenerateRamPos(snake_body);
    }
    /*Destroyer*/
    ~Barrier()
    {
        UnloadTexture(texture);
    }
    /*Adjust the size of image, so it can fill the whole cell.
    By Gemini
    */
    void Draw()
    {
        Rectangle src = {0, 0, (float)texture.width, (float)texture.height};
        Rectangle dest = {(float)OFFSET_X + position.x * CELL_SIZE,
                          (float)OFFSET_Y + position.y * CELL_SIZE,
                          (float)CELL_SIZE, (float)CELL_SIZE};
        DrawTexturePro(texture, src, dest, Vector2{0, 0}, 0.0f, WHITE);
    }
    Vector2 GenerateRamPosCell()
    {
        float x=GetRandomValue(0,CELL_COUNT_X-1);
        float y=GetRandomValue(0,CELL_COUNT_Y-1);
        return Vector2{x,y};
    }
    /*Generate random position for barrier*/
    Vector2 GenerateRamPos(std::deque <Vector2> snake_body)
    {
        
        Vector2 position=GenerateRamPosCell();
        while(ElementInDeque(position,snake_body))/*Check if barrier will spawn on the snake*/
        {
            position=GenerateRamPosCell();
        }
        return position;
    }

};

/*
Use another class as a container to hold every element, logic.
This will make code easier to understand, maintain, read, and expand.
Better structure
*/
class Game
{
public:
    Snake snake=Snake();
    Barrier barrier=Barrier(snake.body);
    Food food=Food(snake.body,barrier.position);
    bool running=true;
    int score=0;
    Sound eat_sound;
    Sound wall_sound;
    bool won=false;
    int win_length=GetWinLength();
    int extra_lives = 0;
    double speed_boost_until = 0.0;
    double invincible_until = 0.0;
    std::string booster_msg = "";
    double booster_msg_until = 0.0;

    
    /*Constructor*/
    Game()
    {
        InitAudioDevice();
        eat_sound=LoadSound("./Sounds/eat.mp3");
        wall_sound=LoadSound("./Sounds/wall.mp3");
    }
    /*Destructor*/
    ~Game()
    {
        UnloadSound(eat_sound);
        UnloadSound(wall_sound);
        CloseAudioDevice();
    }

    /*By Gemini*/
    bool IsSpeedBoosted() 
    { 
        return GetTime() < speed_boost_until; 
    }

    /*By Gemini*/
    bool IsInvincible()
    { 
        return GetTime() < invincible_until; 
    }

    /*Get the present move interval
    By Gemini
    */
    double GetMoveInterval()
    {
        return IsSpeedBoosted() ? BOOST_INTERVAL : NORMAL_INTERVAL;
    }

    int GetCurrentLength()
    {
        return ((int)snake.body.size()+(snake.add_segment?1:0));
    }

    /*Draw elements. Called every 16.67ms*/
    void Draw()
    {
        food.Draw();
        snake.Draw(IsInvincible());
        barrier.Draw();
    }

    /*Update elements. Called every 0.2s*/
    void Update()
    {
        if(running)
        {
            snake.Update();
            CheckCollisionWithEdge();
            if(!running)return;
            CheckCollisionWithFood();
            CheckCollisionWithTail();
            CheckCollisionWithBarrier();
        }
    }

    /*Check whether booster can be triggered and which type
    By Gemini
    */
    void TryTriggerBooster()
    {
        if (GetRandomValue(0, 99) >= BOOSTER_CHANCE_PERCENT) return;

        int type = GetRandomValue(0, 2);
        double now = GetTime();
        if (type == 0)
        {
            speed_boost_until = now + SPEED_BOOST_DURATION;
            booster_msg = "Speed Boost for 5s !";
        }
        else if (type == 1)
        {
            snake.Shrink(SIZE_REDUCE_AMOUNT);
            booster_msg = "Size Reduced by 2";
        }
        else
        {
            ++extra_lives;
            booster_msg = "Extra Life!";
        }
        booster_msg_until = now + 2.5;
    }

    /*Detect players' control*/
    void PlayerControl()
    {
        if(IsKeyPressed(KEY_W))
        {
            snake.QueueDirection({0,-1});
            running=true;
        }
        else if(IsKeyPressed(KEY_S))
        {
            snake.QueueDirection({0,1});
            running=true;
        }
        else if(IsKeyPressed(KEY_A))
        {
            snake.QueueDirection({-1,0});
            running=true;
        }
        else if(IsKeyPressed(KEY_D))
        {
            snake.QueueDirection({1,0});
            running=true;
        }
    }

    /*Eat food. Called by Update*/
    void CheckCollisionWithFood()
    {
        if(Vector2Equals(snake.body[0],food.position))
        {
            snake.add_segment=true;
            ++score;
            PlaySound(eat_sound);

            /*Check whether reach the voctory length immediately*/
            if(score>=win_length)
            {
                won=true;
                running=false;
                return ;
            }
            
            /*Check if victory first, if so there is no need to generate new apple and trigger booster*/
            TryTriggerBooster();
            food.position=food.GenerateRamPos(snake.body,barrier.position);
        }

    }

    /*Consume 1 extra life and grant temporary invincibility if possible
    By Gemini
    */
    bool HandleFatalCollision()
    {
        /*True mean player can be alive
        False mean die
        */
        if (IsInvincible()) return true;

        if (extra_lives > 0)
        {
            --extra_lives;
            invincible_until = GetTime() + INVINCIBLE_DURATION;
            booster_msg = "Life Used! Invincible!";
            booster_msg_until = GetTime() + 2.0;
            PlaySound(wall_sound);
            return true;
        }
        return false;

    }

    /*Check if snake hit the wall. Called by Update
    Heavily modified by Gemini
    */
    void CheckCollisionWithEdge()
    {
        /*Compact the detection of collision with wall into one boolean*/
        bool is_hit_edge=(snake.body[0].x>=CELL_COUNT_X || snake.body[0].x<0||
            snake.body[0].y>=CELL_COUNT_Y || snake.body[0].y<0);

        if(!is_hit_edge)
        {
            return;
        }
        
        if(HandleFatalCollision())
        {
            /*Teleport snake to the other side of map when collide*/
            if (snake.body[0].x >= CELL_COUNT_X) snake.body[0].x = 0;
            else if (snake.body[0].x < 0) snake.body[0].x = (float)(CELL_COUNT_X - 1);

            if (snake.body[0].y >= CELL_COUNT_Y) snake.body[0].y = 0;
            else if (snake.body[0].y < 0) snake.body[0].y = (float)(CELL_COUNT_Y - 1);
        }
        else
        {
            GameOver();
        }
    }

    /*Check if the head hit the tail. Called by update*/
    void CheckCollisionWithTail()
    {
        std::deque <Vector2> headless_body=snake.body;
        headless_body.pop_front();
        if(ElementInDeque(snake.body[0],headless_body))
        {
            if (!HandleFatalCollision())
            {
                GameOver();
            }
        }
    }

    /*Check if the head hit the barrier. Called by Update*/
    void CheckCollisionWithBarrier()
    {
        if(Vector2Equals(snake.body[0],barrier.position))
        {
            if (!HandleFatalCollision())
            {
                GameOver();
            }
        }
    }

    /*Reset the booster state
    By Gemini
    */
    void ClearBoosterState()
    {
        extra_lives = 0;
        speed_boost_until = 0.0;
        invincible_until = 0.0;
        booster_msg = "";
        booster_msg_until = 0.0;
    }

    void GameOver()
    {
        snake.Reset();
        barrier.position=barrier.GenerateRamPos(snake.body);
        /*Draw barrier first, so food can check if it collide with barrier*/
        food.position=food.GenerateRamPos(snake.body,barrier.position);/*The objects spawned later check for collision with spawned objects*/
        ClearBoosterState();
        running=false;
        score=0;
        PlaySound(wall_sound);

    }

    /*Reset the state of game when switching to new map size
    By Gemini
    */
    void ResetForNewMap()
    {
        snake.Reset();
        barrier.position = barrier.GenerateRamPos(snake.body);
        food.position = food.GenerateRamPos(snake.body, barrier.position);
        win_length=GetWinLength();
        ClearBoosterState();
        running = true;
        won=false;
        score = 0;
    }
};


/*Object for start menu to keep the main function concise
By Gemini
*/
class StartMenu
{
public:
    
    /*Definition*/
    enum ActiveField{Width,Height};
    ActiveField active_field=Width;

    /*Default width & height*/
    std::string width_input="25";
    std::string height_input = "25";

    /*Size of input boxes and button*/
    Rectangle width_box = {390, 345, 160, 45};
    Rectangle height_box = {390, 415, 160, 45};
    Rectangle start_btn = {360, 510, 180, 55};
    
    /*Draw the start menu*/
    void Draw()
    {
        ClearBackground(green);
        DrawText("Snake Game", 305, 210, 50, dark_green);
        DrawText("Map Size (Min 5, Max 40)", 295, 285, 24, dark_green);

        /*Width input box*/
        DrawText("Width:", 285, 355, 28, dark_green);
        DrawRectangleRec(width_box, WHITE);
        DrawRectangleLinesEx(width_box, 3, active_field == Width ? RED : dark_green);
        DrawText(width_input.c_str(), (int)width_box.x + 15, (int)width_box.y + 8, 30, dark_green);

        /*Height input box*/
        DrawText("Height:", 285, 425, 28, dark_green);
        DrawRectangleRec(height_box, WHITE);
        DrawRectangleLinesEx(height_box, 3, active_field == Height ? RED : dark_green);
        DrawText(height_input.c_str(), (int)height_box.x + 15, (int)height_box.y + 8, 30, dark_green);

        /*Start button*/
        DrawRectangleRounded(start_btn, 0.25f, 6, dark_green);
        DrawText("START", (int)start_btn.x + 38, (int)start_btn.y + 13, 30, WHITE);

        /*Caption*/
        DrawText("TAB: Switch   ENTER: Start", 305, 600, 20, dark_green);
    }

    /*When return true, game start.
    False, game doesn't start.
    */
    bool Update()
    {
        Vector2 mouse = GetMousePosition();
        /*Check where players click*/
        if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            if(CheckCollisionPointRec(mouse, width_box))active_field=Width;
            else if(CheckCollisionPointRec(mouse, height_box))active_field=Height;
        }

        /*Switching the select input box*/
        if(IsKeyPressed(KEY_TAB) || IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_DOWN))
        {
            if(active_field==Width)active_field=Height;
            else if(active_field==Height)active_field=Width;
        }

        /*& means reference in C++.
        It can give a nickname to an existing variable.
        */
        std::string &target = (active_field == Width) ? width_input : height_input;
        int key=GetCharPressed();
        while(key > 0)
        {
            /*Check the input is number and the size doesn't greater than 2 digit.*/
            if (key >= '0' && key <= '9' && target.size() < 2)
            {
                target.push_back((char)key);
            }
            key = GetCharPressed();
        }
        
        /*Delete*/
        if(IsKeyPressed(KEY_BACKSPACE) && !target.empty())
        {
            target.pop_back();
        }

        bool start_clicked = IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
                             CheckCollisionPointRec(mouse, start_btn);
        if (IsKeyPressed(KEY_ENTER) || start_clicked)
        {
            int w = width_input.empty() ? MIN_CELLS : std::stoi(width_input);
            int h = height_input.empty() ? MIN_CELLS : std::stoi(height_input);
            CELL_COUNT_X = LimitValue(w, MIN_CELLS, MAX_CELLS);
            CELL_COUNT_Y = LimitValue(h, MIN_CELLS, MAX_CELLS);

            width_input = std::to_string(CELL_COUNT_X);
            height_input = std::to_string(CELL_COUNT_Y);
            UpdateLayout();/*Change the configuration of cell size*/
            return true;
        }
        return false;
    }

};

/*Object for winning menu
By Gemini
*/

enum VictoryAction {NONE,QUIT,REPLAY,BACK_TO_MENU};

class VictoryMenu
{
public:
    Rectangle replay_btn = {330, 420, 240, 50};
    Rectangle menu_btn   = {330, 485, 240, 50};
    Rectangle quit_btn   = {330, 550, 240, 50};

    /*Check whether players click and what button players click*/
    VictoryAction Update()
    {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            Vector2 mouse = GetMousePosition();
            if (CheckCollisionPointRec(mouse, replay_btn)) return REPLAY;
            if (CheckCollisionPointRec(mouse, menu_btn))   return BACK_TO_MENU;
            if (CheckCollisionPointRec(mouse, quit_btn))   return QUIT;
        }
        return NONE;
    }

    /*Draw winning UI*/
    void Draw(int current_length, int score)
    {
        // A translucent mask, keep the last frame of the game.
        DrawRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, Color{0, 0, 0, 150});

        // Put the hint frame at mid
        Rectangle panel = {250, 240, 400, 390};
        DrawRectangleRounded(panel, 0.08f, 8, green);
        DrawRectangleRoundedLinesEx(panel, 0.08f, 8, 4, dark_green);

        DrawText("YOU WIN!", 340, 275, 48, dark_green);
        DrawText(TextFormat("Length: %i ", current_length), 390, 340, 24, dark_green);
        DrawText(TextFormat("Score: %i", score), 390, 375, 24, dark_green);

        DrawRectangleRounded(replay_btn, 0.25f, 6, dark_green);
        DrawText("PLAY AGAIN", 358, 433, 26, WHITE);

        DrawRectangleRounded(menu_btn, 0.25f, 6, dark_green);
        DrawText("MENU", 412, 498, 26, WHITE);

        DrawRectangleRounded(quit_btn, 0.25f, 6, Color{160, 50, 50, 255});
        DrawText("QUIT", 415, 563, 26, WHITE);
    }
};


int main() 
{
    /*System messages*/
    std::cout<<"Starting game..."<<std::endl;
    
    /*Setting the size of start menu*/
    const int MENU_WIDTH = 900, MENU_HEIGHT = 900;
    InitWindow(MENU_WIDTH, MENU_HEIGHT, "Snake game");
    
    /*Definition*/
    SetTargetFPS(60);
    Game game=Game();
    StartMenu startmenu=StartMenu();
    GameState state=MENU;
    VictoryMenu victory_menu=VictoryMenu();
    bool should_quit=false;
    double last_update_time=0;

    
    
    
    /*Game loop*/
    while(WindowShouldClose()==false&&!should_quit)
    {
        if(state==MENU)
        {
            if(startmenu.Update())
            {
                game.ResetForNewMap();
                last_update_time=GetTime();
                state=PLAYING;
            }

            BeginDrawing();
            startmenu.Draw();
            EndDrawing();
        }
        else if(state==PLAYING)
        {  
            /*If player press M, back to menu*/
            if(IsKeyPressed(KEY_M))
            {
                state=MENU;
                continue;
            }

            /*Event handling*/
            game.PlayerControl();
            
            /*Updating*/
            if(EventTrigger(game.GetMoveInterval(),&last_update_time))
            {
                game.Update();
                if(game.won)
                {
                    state=VICTORY;
                }
            }

            /*Drawing*/
            BeginDrawing();
            
            ClearBackground(green);
            DrawRectangleLinesEx(Rectangle{
                (float)OFFSET_X-5,(float)OFFSET_Y-5,
                (float)CELL_SIZE*CELL_COUNT_X+10,
                (float)CELL_SIZE*CELL_COUNT_Y+10},5,dark_green);


            DrawText("Snake Game", OFFSET_X,OFFSET_Y-55,40,WHITE);
            DrawText(TextFormat("%i",game.score)
            ,OFFSET_X,CELL_SIZE*CELL_COUNT_Y+OFFSET_Y+10,40,WHITE);
            DrawText("M: Menu", OFFSET_X + 80, CELL_SIZE * CELL_COUNT_Y + OFFSET_Y + 20, 20, dark_green);
            /*Display the winning condition*/
            DrawText(TextFormat("Goal: %i/%i",game.score,game.win_length),
            OFFSET_X + 180, CELL_SIZE * CELL_COUNT_Y + OFFSET_Y + 20, 20, dark_green);
            /*Display remaining lives*/
            DrawText(TextFormat("Lives: %i",game.extra_lives),
            OFFSET_X+340,CELL_SIZE * CELL_COUNT_Y + OFFSET_Y + 20,20,dark_green);

            /*Display current booster and count down of speeding
            By Gemini
            */
            if (game.IsSpeedBoosted())
            {
                DrawText(TextFormat("SPEED: %.1fs", game.speed_boost_until - GetTime()),
                         OFFSET_X + CELL_SIZE * CELL_COUNT_X - 140, OFFSET_Y - 40, 22, RED);
            }
            if (GetTime() < game.booster_msg_until && !game.booster_msg.empty())
            {
                DrawText(game.booster_msg.c_str(),
                         OFFSET_X + 260, OFFSET_Y - 40, 22, dark_green);
            }

            game.Draw();

            EndDrawing();
        }
        else if(state==VICTORY)
        {
            VictoryAction action=victory_menu.Update();
            if(action==REPLAY)
            {
                game.ResetForNewMap();
                state=PLAYING;
                last_update_time=GetTime();
            }
            else if(action==BACK_TO_MENU)
            {
                state=MENU;
            }
            else if(action==QUIT)
            {
                should_quit=true;
            }

            BeginDrawing();
            ClearBackground(green);
            DrawRectangleLinesEx(Rectangle{
                (float)OFFSET_X - 5, (float)OFFSET_Y - 5,
                (float)CELL_SIZE * CELL_COUNT_X + 10,
                (float)CELL_SIZE * CELL_COUNT_Y + 10},5,dark_green);
            DrawText("Snake Game", OFFSET_X, OFFSET_Y - 55, 40, WHITE);
            DrawText(TextFormat("%i", game.score), OFFSET_X, CELL_SIZE * CELL_COUNT_Y + OFFSET_Y + 10, 40, WHITE);
            game.Draw();
            victory_menu.Draw(game.GetCurrentLength(), game.score);
            EndDrawing();
        }

    }

    CloseWindow();
    return 0;
}