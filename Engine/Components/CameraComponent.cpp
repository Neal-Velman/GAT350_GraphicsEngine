#include "pch.h"
#include "CameraComponent.h"
#include "Core/Factory.h"
#include "Framework/Actor.h"
#include "Engine.h"

namespace nu {
	FACTORY_REGISTER(CameraComponent)

		void CameraComponent::Start()
	{
		if (m_aspectRatio == 0.0f) {
			m_aspectRatio = Engine::Instance().GetRenderer().GetWidth() / (float)Engine::Instance().GetRenderer().GetHeight();
		}
	}

	void CameraComponent::Update(float dt) {
		glm::vec3 forward = m_owner->GetTransform().Forward();
		m_view = glm::lookAtRH(m_owner->GetTransform().position, m_owner->GetTransform().position + forward, glm::vec3{ 0, 1, 0 });
		m_projection = glm::perspective(glm::radians(m_fov), m_aspectRatio, m_nearPlane, m_farPlane);
	}

	void CameraComponent::Draw(const Renderer& renderer) {

	}

	void CameraComponent::Read(const json::value_t& value) {
		RendererComponent::Read(value);

		JSON_READ_NAME(value, "fov", m_fov);
		JSON_READ_NAME(value, "near_plane", m_nearPlane);
		JSON_READ_NAME(value, "far_plane", m_farPlane);
		JSON_READ_NAME(value, "aspect_ratio", m_aspectRatio);
	}

	void CameraComponent::UpdateGui() {
		ImGui::DragFloat("FOV", &m_fov, 0.1f);
		ImGui::DragFloat("Apsect Ratio", &m_aspectRatio, 0.1f);
		ImGui::DragFloat("Near Plane", &m_nearPlane, 0.1f);
		ImGui::DragFloat("Far Plane", &m_farPlane, 0.1f);
	}
}