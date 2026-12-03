#include "Engine.h"
#include "Core/File.h"
#include "Framework/Scene.h"
#include "Resources/ResourceManager.h"

#define RTT 
//#define POST_PROCESS

using namespace nu;

int main() {
	SetWorkingDirectory("Assets");

	// INITIALIZATION
	Engine::Instance().Initialize();

	auto& renderer = Engine::Instance().GetRenderer();

	auto colorTexture = std::make_shared<Texture>();
	colorTexture->Create(renderer.GetWidth(), renderer.GetHeight(), SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER, renderer);

	Resources().AddResource("render_texture", colorTexture);

	auto depthTexture = std::make_shared<Texture>();
	depthTexture->Create(renderer.GetWidth(), renderer.GetHeight(), SDL_GPU_TEXTUREFORMAT_D32_FLOAT, SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET, renderer);

	Scene scene;
	scene.Load("scenes/scene-skybox.json");


	// MAIN LOOP
	bool quit = false;
	while (!quit) {
		// UPDATE
		SDL_Event event;
		while (SDL_PollEvent(&event)) {

			Engine::Instance().GetEditor().ProcessEvent(event);

			if (event.type == SDL_EVENT_QUIT) {
				quit = true;
			}
			if (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_ESCAPE) {
				quit = true;
			}
		}

		// ENGINE
		Engine::Instance().Update();
		float dt = Engine::Instance().GetTime().GetDeltaTime();

		// SCENE
		scene.Update(dt);

		// EDITOR
		Engine::Instance().GetEditor().BeginFrame();
		Engine::Instance().GetEditor().Update(scene);

		// RENDER
#ifdef RTT
		if (renderer.BeginFrame()) {

			//Render to texture
			scene.GetActorByName("CameraA")->SetActive(false);
			scene.GetActorByName("CameraB")->SetActive(true);
			scene.GetActorByName("Cube")->SetActive(false);

			renderer.BeginRenderPass(*colorTexture, *depthTexture);
			scene.Draw(renderer);
			renderer.EndRenderPass();

			// Render to screen
			scene.GetActorByName("CameraA")->SetActive(true);
			scene.GetActorByName("CameraB")->SetActive(false);
			scene.GetActorByName("Cube")->SetActive(true);

			renderer.BeginRenderPass();
			scene.Draw(renderer);
			renderer.EndRenderPass();

			Engine::Instance().GetEditor().Draw(renderer);
			renderer.EndFrame();
		}

#elif defined(POST_PROCESS)

		if (renderer.BeginFrame()) {

			//Render to texture
			renderer.BeginRenderPass(*colorTexture, *depthTexture);
			scene.Draw(renderer);
			renderer.EndRenderPass();

			// Render to screen
			renderer.BeginRenderPass();
			scene.GetActorByName("PostProcess")->Draw(renderer);

			//scene.Draw(renderer);
			renderer.EndRenderPass();

			Engine::Instance().GetEditor().Draw(renderer);
			renderer.EndFrame();
		}
		
#else
		if (renderer.BeginFrame()) {

			renderer.BeginRenderPass();

			scene.Draw(renderer);

			renderer.EndRenderPass();
			Engine::Instance().GetEditor().Draw(renderer);


			renderer.EndFrame();
		}
#endif
	}

	// SHUTDOWN
	Engine::Instance().Shutdown();

	return 0;
}

// Fence Model: Wooden fence by Frank Lynam [CC-BY] via Poly Pizza
// Barn Model: Big Barn by Quaternius
// Pond Model: Pond by Jarlan Perez [CC-BY] via Poly Pizza
// Tractor Model: Tractor by Poly by Google [CC-BY] via Poly Pizza