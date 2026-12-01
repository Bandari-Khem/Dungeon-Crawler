#include "engine.h"

int main() {
    GameEngine engine;
    engine_init(&engine);
    engine_run(&engine);
    return 0;
}