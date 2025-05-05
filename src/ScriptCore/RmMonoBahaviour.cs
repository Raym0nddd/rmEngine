using System;

namespace RMEngine
{
    public abstract class RmMonoBehaviour
    {
        public bool IsEnabled { get; set; } = true;

        public virtual void OnCreate() { }
        // public virtual void Start() { }
        public virtual void Update(float deltaTime) { }
        public virtual void OnDestroy() { }
        // public virtual void OnEnable() { }
        // public virtual void OnDisable() { }
        // public virtual void OnCollisionEnter(GameObject other) { }
        // public virtual void OnCollisionExit(GameObject other) { }
        // public virtual void OnTriggerEnter(GameObject other) { }
        // public virtual void OnTriggerExit(GameObject other) { }
    }
}