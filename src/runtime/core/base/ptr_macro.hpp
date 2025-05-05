#pragma once

#include <memory>

// 指针别名
template<typename T>
using Ptr = std::shared_ptr<T>;

template<typename T>
using uPtr = std::unique_ptr<T>;