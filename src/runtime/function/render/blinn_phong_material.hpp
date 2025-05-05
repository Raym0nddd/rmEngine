#include "render_material.hpp"

#include <cereal/cereal.hpp>
#include <cereal/types/polymorphic.hpp>

namespace RMEngine
{
    // Blinn-Phong材质
    class BlinnPhongMaterial : public Material
    {
    public:
        BlinnPhongMaterial()
        {
            m_name = "BlinnPhongMaterial";
            m_vertPath = "blinn_phong.vs";
            m_fragPath = "blinn_phong.fs";
            // m_fragPath = "test.fs";
        }
        ~BlinnPhongMaterial() = default;

        BlinnPhongMaterial &setDiffuseTexture(const std::string &texturePath)
        {
            MatProperty diffuseTexture;
            diffuseTexture.name = "texture_diffuse";
            diffuseTexture.type = MatProperty::Type::Texture2D;
            diffuseTexture.value = texturePath;

            setProperty("texture_diffuse" + std::to_string(m_diffuseTextureCount), diffuseTexture);
            m_diffuseTextureCount++;

            return *this;
        }

        BlinnPhongMaterial &setNormalTexture(const std::string &texturePath)
        {
            MatProperty normalTexture;
            normalTexture.name = "texture_normal";
            normalTexture.type = MatProperty::Type::Texture2D;
            normalTexture.value = texturePath;

            setProperty("texture_normal" + std::to_string(m_normalTextureCount), normalTexture);
            m_normalTextureCount++;

            return *this;
        }

        BlinnPhongMaterial &setSpecularTexture(const std::string &texturePath)
        {
            MatProperty specularTexture;
            specularTexture.name = "texture_specular";
            specularTexture.type = MatProperty::Type::Texture2D;
            specularTexture.value = texturePath;

            setProperty("texture_specular" + std::to_string(m_specularTextureCount), specularTexture);
            m_specularTextureCount++;

            return *this;
        }

        BlinnPhongMaterial &setHeightTexture(const std::string &texturePath)
        {
            MatProperty heightTexture;
            heightTexture.name = "texture_height";
            heightTexture.type = MatProperty::Type::Texture2D;
            heightTexture.value = texturePath;

            setProperty("texture_height" + std::to_string(m_heightTextureCount), heightTexture);
            m_heightTextureCount++;

            return *this;
        }

        void useMaterial(BasePass &pass) const override
        {
            Material::useMaterial(pass);

            // 设置纹理标志
            if (m_diffuseTextureCount > 0)
                pass.setBool(m_useDiffuseFlag, true);
            else
                pass.setBool(m_useDiffuseFlag, false);

            if (m_normalTextureCount > 0)
                pass.setBool(m_useNormalFlag, true);
            else
                pass.setBool(m_useNormalFlag, false);

            if (m_specularTextureCount > 0)
                pass.setBool(m_useSpecularFlag, true);
            else
                pass.setBool(m_useSpecularFlag, false);

            if (m_heightTextureCount > 0)
                pass.setBool(m_useHeightFlag, true);
            else
                pass.setBool(m_useHeightFlag, false);
        }

        template <typename Archive>
        void serialize(Archive &archive)
        {
            archive(cereal::base_class<Material>(this),
                    cereal::make_nvp("diffuseTextureCount", m_diffuseTextureCount),
                    cereal::make_nvp("specularTextureCount", m_specularTextureCount),
                    cereal::make_nvp("normalTextureCount", m_normalTextureCount),
                    cereal::make_nvp("heightTextureCount", m_heightTextureCount));
        }

    private:
        int m_diffuseTextureCount = 0;
        int m_specularTextureCount = 0;
        int m_normalTextureCount = 0;
        int m_heightTextureCount = 0;

        // 着色器中的uniform变量
        inline static std::string m_useDiffuseFlag = "use_diffuse";
        inline static std::string m_useNormalFlag = "use_normal";
        inline static std::string m_useSpecularFlag = "use_specular";
        inline static std::string m_useHeightFlag = "use_height";
    };
} // namespace RMEngine

CEREAL_REGISTER_TYPE(RMEngine::BlinnPhongMaterial);