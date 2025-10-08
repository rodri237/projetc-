#include "Demos/DemoEcosystem.h"
#include "Demos/DemoPerlinWalk.h"
#include "Demos/DemoRandomWalk.h"

using namespace nkentseu;

int main(int argc, char** argv) {
    ApplicationProperties props;
    props.title = "Simulation Ecosystem";
    props.width = 800;
    props.height = 600;

    // Choisir la démo à lancer :
    DemoEcosystem app(props);
    // DemoPerlinWalk app(props);
    // DemoRandomWalk app(props);

    app.Run();
    return 0;
}
