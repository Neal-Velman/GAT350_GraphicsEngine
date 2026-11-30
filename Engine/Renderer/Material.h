#pragma once
#include "Resources/Resource.h"
#include "Shader.h"
#include "Pipeline.h"
#include <glm/glm.hpp>

namespace nu
{
	class Texture;

	struct MaterialData
	{
		glm::vec4 baseColor{ 1.0f };
		glm::vec3 specularColor{ 1.0f };
		float shininess = 32.0f;
		glm::vec3 emissiveColor{ 0.0f };
		float normalStrength{ 1.0f };
		glm::vec2 tiling{ 1.0f };
		glm::vec2 offset{ 0.0f };
		glm::vec4 params{ 1.0f };
	};

	class Material : public Resource
	{
	public:
		bool Load(const std::string& filename, const class Renderer& renderer);

		const MaterialData& GetDefaults() const { return m_defaults; }

		size_t GetTextureSlotCount() const { return m_textureSlots.size(); }
		int GetTextureSlot(const std::string& name) const;

		const Pipeline& GetPipeline() const { return m_pipeline; }
		const res_t<Texture>& GetDefaultTexture(size_t slot) const { return m_defaultTextures.at(slot); }
		const std::vector<res_t<Texture>>& GetDefaultTextures() const { return m_defaultTextures; }

		void UpdateGui() override;

	private:
		res_t<Shader> m_vertexShader;
		res_t<Shader> m_fragmentShader;
		Pipeline m_pipeline;

		MaterialData m_defaults;
		std::vector<std::string> m_textureSlots;
		std::vector<res_t<Texture>> m_defaultTextures;

	};
}