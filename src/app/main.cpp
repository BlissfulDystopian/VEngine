#include "Application.hpp"
#include "../scene/SolarSystemScene.hpp"

int main(int argc, char const* argv[])
{
    engine::app::Application app("Solar System - VEngine", 1920, 1080);

    if (!app.Init())
    {
        return -1;
    }

    app.SetScene(new engine::scene::SolarSystemScene());
    app.Run();

    return 0;
}
