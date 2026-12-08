#include "pch.h"
#include "Scene.h"
#include "Actor.h"
#include "Core/Factory.h"
#include "Renderer/Renderer.h"
#include "Components/CameraComponent.h"
#include "Components/LightComponent.h"
#include "Renderer/Light.h"
#include "Engine.h"

namespace nu
{
	void Scene::Update(float dt)
	{
		// update actors
		for (auto& actor : m_actors)
		{
			actor->Update(dt);
		}

		// remove destroyed actors
		for (auto& actor : m_actors)
		{
			if (actor->m_destroyed) actor->OnDestroy();
		}
		std::erase_if(m_actors, [](auto& actor) { return actor->m_destroyed; });

		// add pending actors
		for (auto& actor : m_pendingActors)
		{
			actor->Start();
			m_actors.push_back(std::move(actor));
		}
		m_pendingActors.clear();
	}

	void Scene::Draw(const Renderer& renderer)
	{
		FrameUniform frameUniform{};

		frameUniform.time = Engine::Instance().GetTime().GetTime();

		auto cameras = GetActorsByTag("Camera");
		for (auto camera : cameras ) {

			if (!camera->IsActive()) continue;

			auto cameraComponent = camera->GetComponent<CameraComponent>();
			if (cameraComponent) {
				frameUniform.cameraPosition = camera->GetTransform().position;
				frameUniform.view = cameraComponent->GetView();
				frameUniform.projection = cameraComponent->GetProjection();
				frameUniform.viewProjection = frameUniform.projection * frameUniform.view;

				renderer.SetVertexUniform(UniformSlot::Frame, &frameUniform, sizeof(frameUniform));
				renderer.SetFragmentUniform(UniformSlot::Frame, &frameUniform, sizeof(frameUniform));

				break;
			}
		}

		LightUniform lightUniform{};
		lightUniform.ambient = m_ambientLight;

		auto lights = GetActorsByTag("Light");
		for (auto light : lights) {

			if (!light->IsActive()) continue;

			auto lightComponent = light->GetComponent<LightComponent>();
			if (lightComponent && lightComponent->IsActive()) {
				lightUniform.lights[lightUniform.count++] = lightComponent->GetLightData();
			}
		}

		renderer.SetVertexUniform(UniformSlot::Light, &lightUniform, sizeof(lightUniform));
		renderer.SetFragmentUniform(UniformSlot::Light, &lightUniform, sizeof(lightUniform));


		for (const auto& actor : m_actors)
		{
			if (actor && actor->IsActive())
				actor->Draw(renderer);
		}
	}

	void Scene::AddActor(std::unique_ptr<Actor> actor)
	{
		actor->m_scene = this;
		m_pendingActors.push_back(std::move(actor));
	}

	void Scene::RemoveAllActors(bool force)
	{
		std::erase_if(m_actors, [force](auto& actor) { return !actor->GetPersistent() || force; });
	}

	bool Scene::Load(const std::string& sceneName)
	{
		json::document_t document;
		if (json::Load(sceneName, document))
		{
			if (JSON_HAS_NAME(document, "actors"))
			{
				for (auto& actorValue : JSON_GET_NAME(document, "actors").GetArray())
				{
					// get actor type
					std::string typeName;
					JSON_READ_NAME(actorValue, "type", typeName);

					std::cout << "Loading actor type: " << typeName << std::endl;

					// create actor of type
					auto actor = Factory::Instance().Create<Actor>(typeName);

					// could not create actor (actor is null)
					if (!actor)
					{
						std::cout << "Could not create actor type: " << typeName << std::endl;
						continue;
					}

					// read actor json 
					actor->Read(actorValue);

					// check if prototype
					bool prototype = false;
					JSON_READ(actorValue, prototype);

					if (prototype)
					{
						// if prototype, add prototype to factory registry
						std::string name;
						JSON_READ(actorValue, name);
						Factory::Instance().RegisterPrototype<Actor>(name, std::move(actor));
					}
					else
					{
						// not prototype, add actor to scene
						AddActor(std::move(actor));
					}
				}

			}
		}
		else
		{
			return false;
		}

		return true;
	}

	void Scene::UpdateGui() {
		glm::vec3 clearColor =  Engine::Instance().GetRenderer().GetClearColor();
		ImGui::ColorEdit3("Clear Color", glm::value_ptr(clearColor));
		Engine::Instance().GetRenderer().SetClearColor(clearColor);

		ImGui::ColorEdit3("Ambient Light", glm::value_ptr(m_ambientLight));
		
	}
}