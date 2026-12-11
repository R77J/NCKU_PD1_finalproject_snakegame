#include <raylib.h>
#include <iostream>
#include <deque>
#include <raymath.h>

/*
FunctionName
variable_name
*/

Color green={173,204,96,255};
Color dark_green={43,51,24,255};

int CELL_SIZE=30,CELL_COUNT=25;/* Seperating the whole canvas into 25x25 cell and each takes up 30x30 pixels.*/
int OFFSET=75;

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

class Snake
{
    public:
        std::deque <Vector2> body={Vector2{6,9},Vector2{5,9},Vector2{4,9}};
        Vector2 direction={1,0};
        std::deque <Vector2> direction_queue;
        bool add_segment=false;
        
        /*Draw the snake on the canvas*/
        void Draw()
        {
            for(unsigned int i=0;i<body.size();i++)
            {
                float x=body[i].x;
                float y=body[i].y;
                Rectangle segment={OFFSET+x*CELL_SIZE,OFFSET+y*CELL_SIZE,(float)CELL_SIZE,(float)CELL_SIZE};
                /*So only the frame we see is offset. In other word, the position value of snake have offset with what we see*/
                DrawRectangleRounded(segment,0.5,6,dark_green);
            }
        }

        /*Use queue to store the direction instead of changing the value on players' input
        Other word, we collect players' input every 16.67ms but deal with it every 0.2s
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
            body={Vector2{6,9},Vector2{5,9},Vector2{4,9}};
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
        DrawTexture(texture,OFFSET+position.x*CELL_SIZE,OFFSET+position.y*CELL_SIZE,WHITE);
    }

    Vector2 GenerateRamPosCell()
    {
        float x=GetRandomValue(0,CELL_COUNT-1);
        float y=GetRandomValue(0,CELL_COUNT-1);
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
    Barrier(std::deque <Vector2> snake_body)
    {
        
        Image image=LoadImage("./Graphics/barrier.png");/*REMINDER for me : the program would run at ":\...\snakegame"
        where .exe lives, be care for the file route.*/
        texture=LoadTextureFromImage(image);
        UnloadImage(image);
        position=GenerateRamPos(snake_body);//GenerateRamPos(snake_body);
    }
    ~Barrier()
    {
        UnloadTexture(texture);
    }
    void Draw()
    {
        DrawTexture(texture,OFFSET+position.x*CELL_SIZE,OFFSET+position.y*CELL_SIZE,WHITE);
    }
    Vector2 GenerateRamPosCell()
    {
        float x=GetRandomValue(0,CELL_COUNT-1);
        float y=GetRandomValue(0,CELL_COUNT-1);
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
    /*Constructor*/
    Game()
    {
        InitAudioDevice();
        eat_sound=LoadSound("./Sounds/eat.mp3");
        wall_sound=LoadSound("./Sounds/wall.mp3");
    }
    ~Game()
    {
        UnloadSound(eat_sound);
        UnloadSound(wall_sound);
        CloseAudioDevice();
    }
    /*Draw elements. Called every 16.67ms*/
    void Draw()
    {
        food.Draw();
        snake.Draw();
        barrier.Draw();
    }

    /*Update elements. Called every 0.2s*/
    void Update()
    {
        if(running)
        {
            snake.Update();
            CheckCollisionWithFood();
            CheckCollisionWithEdge();
            CheckCollisionWithTail();
            CheckCollisionWithBarrier();
        }
    }

    /*Detect players' control*/
    void PlayerControl()
    {
        if(IsKeyPressed(KEY_W)&&snake.direction.y!=1)
        {
            snake.QueueDirection({0,-1});
            running=true;
        }
        else if(IsKeyPressed(KEY_S)&&snake.direction.y!=-1)
        {
            snake.QueueDirection({0,1});
            running=true;
        }
        else if(IsKeyPressed(KEY_A)&&snake.direction.x!=1)
        {
            snake.QueueDirection({-1,0});
            running=true;
        }
        else if(IsKeyPressed(KEY_D)&&snake.direction.x!=-1)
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
            food.position=food.GenerateRamPos(snake.body,barrier.position);
            snake.add_segment=true;
            ++score;
            PlaySound(eat_sound);
        }

    }
    /*Check if snake hit the wall. Called by Update*/
    void CheckCollisionWithEdge()
    {
        if(snake.body[0].x==CELL_COUNT || snake.body[0].x==-1)
        {
            GameOver();
        }
        if(snake.body[0].y==CELL_COUNT || snake.body[0].y==-1)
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
            GameOver();
        }
    }

    /*Check if the head hit the barrier. Called by Update*/
    void CheckCollisionWithBarrier()
    {
        if(Vector2Equals(snake.body[0],barrier.position))
        {
            GameOver();
        }
    }

    void GameOver()
    {
        snake.Reset();
        barrier.position=barrier.GenerateRamPos(snake.body);
        /*Draw barrier first, so food can check if it collide with barrier*/
        food.position=food.GenerateRamPos(snake.body,barrier.position);/*The objects spawned later check for collision with spawned objects*/
        running=false;
        score=0;
        PlaySound(wall_sound);

    }
};
int main() 
{
    /*System messages*/
    std::cout<<"Starting game..."<<std::endl;

    InitWindow(2*OFFSET+CELL_SIZE*CELL_COUNT, 2*OFFSET+CELL_SIZE*CELL_COUNT, "Snake game");
    
    /*Definition*/
    SetTargetFPS(60);
    Game game=Game();
    double last_update_time=0;
    
    /*Game loop*/
    while(WindowShouldClose()==false)
    {
        /*Event handling*/
        game.PlayerControl();
        
        /*Updating*/
        if(EventTrigger(0.2,&last_update_time))
        {
            game.Update();
        }

        /*Drawing*/
        BeginDrawing();
        
        ClearBackground(green);
        DrawRectangleLinesEx(Rectangle{(float)OFFSET-5,(float)OFFSET-5,(float)CELL_SIZE*CELL_COUNT+10,(float)CELL_SIZE*CELL_COUNT+10},5,dark_green);
        DrawText("Snake Game", OFFSET,20,40,WHITE);
        DrawText(TextFormat("%i",game.score),OFFSET,CELL_SIZE*CELL_COUNT+OFFSET+5,40,WHITE);
        game.Draw();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}