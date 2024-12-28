#pragma once

namespace RMEngine
{
    template <typename T>
    class Singleton
    {
    protected:
        Singleton() = default;

    public:
        static T& getInstance()
        {
            static T instance;
            return instance;
        }
        virtual ~Singleton() = default;

        // 禁止拷贝构造和赋值
        Singleton(const Singleton&) = delete;
        Singleton& operator=(const Singleton&) = delete;
    };
} // namespace RMEngine
