// Snow Bros — entry point. Constructs GameApp, hands it the initial state,
// and runs the loop.

#include "core/GameApp.h"
#include "states/MenuState.h"

int main() {
    GameApp app;
    app.requestState(new MenuState());
    return app.run();
}
