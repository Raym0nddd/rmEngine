#pragma once

#pragma once

#include <string>
#include <vector>

#include <cereal/archives/json.hpp>
#include <cereal/types/polymorphic.hpp>
#include <cereal/types/vector.hpp>
#include <cereal/types/string.hpp>

#include <rttr/type>
#include <rttr/registration>

// 基类
class Base
{
public:
    Base() = default;
    Base(int id) : id(id) {}
    virtual ~Base() = default;

    int getId() const { return id; }
    void setId(int id) { this->id = id; }

    // 序列化函数
    template <class Archive>
    void serialize(Archive &archive)
    {
        archive(cereal::make_nvp("id", id));
    }

    virtual void print() const
    {
        std::cout << "Base ID: " << id << std::endl;
    }

    int id;

    RTTR_ENABLE();
};

// 派生类
class Derived : public Base
{
public:
    Derived() = default;
    Derived(int id, const std::string &name) : Base(id), name(name) {}

    const std::string &getName() const { return name; }
    void setName(const std::string &name) { this->name = name; }
    void addVectorBase(const Base &base) { vector_base.push_back(base); }
    void addVectorFloat(float f) { vector_float.push_back(f); }

    // 序列化函数
    template <class Archive>
    void serialize(Archive &archive)
    {
        // archive(cereal::base_class<Base>(this),
        //         cereal::make_nvp("name", name),
        //         cereal::make_nvp("vector", vector));

        Base::serialize(archive); // 直接调用 Base 类的序列化函数
        archive(cereal::make_nvp("name", name),
                cereal::make_nvp("vector_base", vector_base),
                cereal::make_nvp("vector_float", vector_float));
    }

    void print() const override
    {
        std::cout << "Derived ID: " << getId() << ", Name: " << name << std::endl;
        std::cout << "VectorBase: " << std::endl;
        for (const auto &base : vector_base)
        {
            base.print();
        }
        std::cout << "VectorFloat: " << std::endl;
        for (const auto &f : vector_float)
        {
            std::cout << f << std::endl;
        }
    }

    std::string name;
    std::vector<Base> vector_base;
    std::vector<float> vector_float;

    RTTR_ENABLE(Base);
};

// 注册派生类
CEREAL_REGISTER_TYPE(Derived);

// 注册反射
RTTR_REGISTRATION
{
    rttr::registration::class_<Base>("Base")
        .property("id", &Base::getId, &Base::setId);

    rttr::registration::class_<Derived>("Derived")
        .property("name", &Derived::getName, &Derived::setName)
        .property("vector", &Derived::vector_base)
        .property("vector_float", &Derived::vector_float);
}

// 递归反射函数
void recursive_reflect(const rttr::instance &obj)
{
    rttr::type obj_type = obj.get_derived_type();

    std::cout << "Type: " << obj_type.get_name().to_string() << std::endl;
    // 基础类型则直接打印值
    if (obj_type.is_arithmetic() || obj_type == rttr::type::get<std::string>())
    {
        rttr::variant obj_value = obj.try_convert<rttr::variant>();
        if (obj_value == nullptr)
        {
            std::cout << "  Value: nullptr" << std::endl;
            return;
        }
        else
        {
            std::cout << "  Value: " << obj_value.to_string() << std::endl;
            return;
        }
    }

    // 遍历所有属性
    for (const auto &prop : obj_type.get_properties())
    {
        rttr::variant prop_value = prop.get_value(obj);
        if (!prop_value.is_valid())
        {
            continue;
        }

        // 打印属性名和值
        std::cout << "  Property: " << prop.get_name().to_string() << " = ";

        // 如果属性是基本类型直接打印值，如果是标准库数组也直接打印值
        if (prop.get_type().is_arithmetic() || prop.get_type() == rttr::type::get<std::string>())
        {
            std::cout << prop_value.to_string() << std::endl;
        }
        else if (prop.get_type().is_sequential_container())
        {
            rttr::variant_sequential_view view = prop_value.create_sequential_view();
            std::cout << "[Sequential Container] with type: " << prop.get_type().get_name().to_string() << " with wrap type: " << prop.get_type().get_wrapped_type().get_name().to_string() << std::endl;
            for (const auto &item : view)
            {
                std::cout << "item type: " << item.get_type().get_name().to_string() << " item wrap type: " << item.get_type().get_wrapped_type().get_name().to_string() << std::endl;

                if (item.get_type().get_wrapped_type().is_arithmetic() || item.get_type() == rttr::type::get<std::string>())
                {
                    std::cout << "    " << item.to_string() << std::endl;
                }
                else
                {
                    recursive_reflect(item.extract_wrapped_value());
                }
            }
        }
        // 如果属性是自定义类，递归反射
        else if (prop.get_type().is_class() && prop.get_type().is_valid())
        {
            std::cout << "[Custom Class]" << std::endl;
            recursive_reflect(prop_value);
        }
    }
}