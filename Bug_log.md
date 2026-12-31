# The log of bugs fix

## Commit : d4b1043
bug : The length display on the result page is different from the snake in game and the score gained

fix : Use snake.prev_tail to record the tail that was pop_back. Push it back when winning. (By Gemini)

## Commit : f2dcfe4
bug : When players hit the wall and teleported to the other side, players cannot eat the apple right next to the wall

cause : Because at Game::update() original sequence is Food -> Edge. Which means Game::CheckCollisionWithFood() would check the out-range head for collision with the food first, then the head hit the wall.

fix : swap the sequence of function within Game::Update(). (By Gemini)

## Commit : 29b52d375c
bug : object barrier may try to obtain the position of object food when it has not created yet.

fix : only subsequently created object would check for collision with existed object. (By Gemini)

## Commit : 10031f6755

bug : assume snake is moving right. If player press W then quickly press A (within 0.2s), the snake will hit itself.

cause : The players' input is read every 16ms, but the snake change its position every 0.2s

fix : Still collecting players' input every 16ms, but dealing with it every 0.2s (By Gemini)