# The log of bugs fix
## Commit : 29b52d375c
bug : object barrier may try to obtain the position of object food when it has not created yet.

fix : only subsequently created object would check for collision with existed object. (By Google Gemini)

## Commit : 10031f6755

bug : assume snake is moving right. If player press W then quickly press A (within 0.2s), the snake will hit itself.

cause : The players' input is read every 16ms, but the snake change its position every 0.2s

fix : Still collecting players' input every 16ms, but dealing with it every 0.2s (By Google Gemini)