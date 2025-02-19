#include <iostream>
#include <fstream>
#include "reflection_and_serializer_test.hpp"

int reflection_and_serialize_test()
{
    // 创建对象
    Base base(0);
    Derived derived(1, "DerivedClass");
    derived.addVectorBase(Base(2));
    derived.addVectorBase(Base(3));
    derived.addVectorFloat(6.0f);
    derived.addVectorFloat(7.0f);

    std::cout << "----------------SERIALIZATION TEST-------------" << std::endl;
    // 测试序列化功能
    // 序列化为JSON并保存到文件
    std::ofstream os("output.json");
    {
        cereal::JSONOutputArchive archive(os);
        archive(cereal::make_nvp("derived", derived));
    }
    os.close();

    // 从文件中反序列化
    Derived deserialized;
    std::ifstream is("output.json");
    {
        cereal::JSONInputArchive archive(is);
        archive(cereal::make_nvp("derived", deserialized));
    }
    is.close();

    // 输出反序列化后的对象
    std::cout << "Deserialized Object: ";
    deserialized.print();

    std::cout << "----------------REFLECTION TEST-------------" << std::endl;
    // 测试反射
    rttr::type baseType = rttr::type::get<Base>();
    recursive_reflect(base);
    rttr::type derivedType = rttr::type::get<Derived>();
    recursive_reflect(derived);

    std::cout<<"check origin value:"<<std::endl;
    for(const auto& item : derived.vector_base)
    {
        std::cout << "Vector Base Item: "<< item.getId() << std::endl;
    }
    for(const auto& item : derived.vector_float)
    {
        std::cout << "Vector Float Item: "<< item << std::endl;
    }

    return 0;
}