#include "Engine.h"
#include "Framework/Scene.h"
#include "Core/File.h"
#include "Resources/ResourceManager.h"


#define GLM_ENABLE_EXPERIMENTAL 
#include <glm/gtx/euler_angles.hpp>
#include <glm/gtx/transform.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Components/CameraComponent.h"

#define RTT
//#define POST_PROCESS




using namespace nu;


struct Vertex
{
    glm::vec3 position;
    glm::vec4 color;
};




int main()
{
    SetWorkingDirectory("Assets");

    // INITIALIZATION
    Engine::Instance().Initialize();
    auto& renderer = Engine::Instance().GetRenderer();

	auto colorTexture = std::make_shared<Texture>();
    colorTexture->Create(
        renderer.GetWidth(),
        renderer.GetHeight(),
        SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM,
        SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER,
        renderer
    );

	Resources().AddResource("render_texture", colorTexture);


	auto depthTexture = std::make_shared<Texture>();
    depthTexture->Create(
        renderer.GetWidth(),
        renderer.GetHeight(),
        SDL_GPU_TEXTUREFORMAT_D32_FLOAT,
        SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET,
        renderer
    );


    Scene scene;
	scene.Load("Scenes/scene-skybox.json");


    struct Transform
    {
        glm::vec3 position{ 0.0f };
        glm::vec3 rotation{ 0.0f };
        glm::vec3 scale{ 1.0f };
        glm::mat4 matrix;
        const glm::mat4& GetMatrix()
        {
            auto mxt = glm::translate(position);
            auto mxr = glm::eulerAngleYXZ(glm::radians(rotation.y), glm::radians(rotation.x), glm::radians(rotation.z));
            auto mxs = glm::scale(scale);
            matrix = mxt * mxr * mxs;
            return matrix;
        }
    };

    float scale = 0.5f;
    glm::vec4 color = { 1, 1, 1, 1 };

    //auto& renderer = Engine::Instance().GetRenderer();

    // MAIN LOOP
    bool quit = false;
    while (!quit)
    {
        // UPDATE
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
			Engine::Instance().GetEditor().ProcessEvent(event);
            if (event.type == SDL_EVENT_QUIT)
            {
                quit = true;
            }
            if (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_ESCAPE)
            {
                quit = true;
            }
        }
       




        // ENGINE
        Engine::Instance().Update();
        float dt = Engine::Instance().GetTime().GetDeltaTime();
        float time = Engine::Instance().GetTime().GetTime();
       
        //SCENE
		scene.Update(dt);

        //EDITOR
		Engine::Instance().GetEditor().BeginFrame();
		Engine::Instance().GetEditor().Update(scene);


        //Render
#ifdef RTT
        if (renderer.BeginFrame()) {

            //render to texture
            scene.GetActorByName("CameraA")->SetActive(false);
            scene.GetActorByName("CameraB")->SetActive(true);
            scene.GetActorByName("SkateBoard")->SetActive(false);


            renderer.BeginRenderPass(*colorTexture, *depthTexture);
            scene.Draw(renderer);
            Engine::Instance().GetRenderer().EndRenderPass();


            //render to screen
            scene.GetActorByName("CameraA")->SetActive(true);
            scene.GetActorByName("CameraB")->SetActive(false);
            scene.GetActorByName("SkateBoard")->SetActive(false);

            renderer.BeginRenderPass();
            scene.Draw(renderer);
            Engine::Instance().GetRenderer().EndRenderPass();


            Engine::Instance().GetEditor().Draw(renderer);
            renderer.EndFrame();
        }

#elif defined(POST_PROCESS)

        if (renderer.BeginFrame()) {

            renderer.BeginRenderPass(*colorTexture, *depthTexture);
            scene.Draw(renderer);
            Engine::Instance().GetRenderer().EndRenderPass();

			//render to screen
            renderer.BeginRenderPass();
			scene.GetActorByName("PostProcess")->Draw(renderer);
            Engine::Instance().GetRenderer().EndRenderPass();


            Engine::Instance().GetEditor().Draw(renderer);
            renderer.EndFrame();
        }
       
#else
        if (renderer.BeginFrame()) {


            scene.Draw(renderer);
            Engine::Instance().GetRenderer().EndRenderPass();
            Engine::Instance().GetEditor().Draw(renderer);


            renderer.EndFrame();
        }



#endif

    }



    // SHUTDOWN
    Engine::Instance().Shutdown();

    return 0;
}

