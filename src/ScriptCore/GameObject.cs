using System;
using System.Runtime.CompilerServices;

namespace RMEngine
{
    public class GameObject
    {
        protected GameObject()
        {
            ID = 0;
        }

        internal GameObject(ulong id)
        {
            ID = id;
        }
        
        public readonly ulong ID;
        
        public Vector3 Position
        {
            get
            {
                InternalCalls.TransformComponent_GetPosition(ID, out float x, out float y, out float z);
                Vector3 result = new Vector3(x, y, z);
                Console.WriteLine("Get Position: {0}", result);
                return result;
            }
            set
            {
                InternalCalls.TransformComponent_SetPosition(ID, value.X, value.Y, value.Z); 
            }
        }
        
        public bool HasComponent<T>() where T : Component, new()
        {
            Type componentType = typeof(T);
            return InternalCalls.GameObject_HasComponent(componentType, ID);
        }
        
        // 获取组件脚本侧是直接注册，数据在c++那里，从脚本方法进行获取即可
        public T GetComponent<T>() where T : Component, new()
        {
            if (!HasComponent<T>())
                return null;

            T component = new T() { gameObject = this };
            return component;
        }
        
        // public GameObject FindGameObjectByName(string name)
        // {
        //     ulong entityID = InternalCalls.GameObject_FindGameObjectByName(name);
        //     if (entityID == 0)
        //         return null;
        //
        //     return new GameObject(entityID);
        // }
        
        public T As<T>() where T : GameObject, new()
        {
            object instance = InternalCalls.GetScriptInstance(ID);
            return instance as T;
        }
    }
}