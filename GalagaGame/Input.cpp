#include "Input.h"
#include <glc2d.h>

bool Input::Pressed(int virtualKey)
{
    const KEYCODE* keys = g2_GetKeyboard();
    return keys != nullptr && keys[virtualKey] == EINPUT_DOWN;
}

bool Input::Held(int virtualKey)
{
    const KEYCODE* keys = g2_GetKeyboard();
    return keys != nullptr &&
        (keys[virtualKey] == EINPUT_DOWN || keys[virtualKey] == EINPUT_PRESS);
}
