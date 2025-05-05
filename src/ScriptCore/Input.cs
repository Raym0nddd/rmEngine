using System;

namespace RMEngine
{
    public class Input
    {
        public static bool IsKeyDown(KeyCode keyCode)
        {
            // Console.WriteLine("Try Internal call IsKeyDown!");
            return InternalCalls.Input_IsKeyDown(keyCode);
        }
    }
}