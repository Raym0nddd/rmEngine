using System;
using System.Runtime.CompilerServices;

namespace RMEngine
{
    public class InternalCalls
    {
        #region Go相关

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static bool GameObject_HasComponent(Type componentType, ulong id);

        // [MethodImplAttribute(MethodImplOptions.InternalCall)]
        // internal extern static ulong GameObject_FindGameObjectByName(string name);
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static object GetScriptInstance(ulong id);

        #endregion

        #region TransformComponent相关

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void TransformComponent_GetPosition(ulong id, out float x, out float y, out float z);
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void TransformComponent_SetPosition(ulong id, float x, float y, float z);
        #endregion

        #region Input相关
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static bool Input_IsKeyDown(KeyCode keycode);
        

        #endregion
    }
}