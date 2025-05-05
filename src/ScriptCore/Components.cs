using System;

namespace RMEngine
{
    public abstract class Component
    {
        public GameObject gameObject { get; internal set; }
    }
    
    public class TransformComponent : Component
    {
        public Vector3 Position
        {
            get
            {
                InternalCalls.TransformComponent_GetPosition(gameObject.ID, out float x, out float y, out float z);
                Vector3 position = new Vector3(x, y, z);
                Console.WriteLine("Get Position: {0}", position);
                return position;
            }
            set
            {
                InternalCalls.TransformComponent_SetPosition(gameObject.ID, value.X, value.Y, value.Z);
            }
        }
        
        // TODO: 定义其它组件
    }
}