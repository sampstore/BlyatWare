#include "Core/Engine.hpp"
#include "Core/Logger.hpp"

int main() {
    BlyatWare::Engine engine;

    if (!engine.Initialize()) {
        BlyatWare::Logger::Error(
            "Engine initialization failed."
        );

        return 1;
    }

    engine.Run();
    engine.Shutdown();

    return 0;
}
