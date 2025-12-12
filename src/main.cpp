#include <taeto/engine.hpp>
#include <taeto/objects/sprites/rectangle.hpp>

#include "star_wars_v/opening_credits.hpp"

int main()
{
    auto opening_credits = std::make_shared<OpeningCredits>();
    taeto::load_object(opening_credits);
    taeto::settings().render_settings.dynamic_lighting = false;
    taeto::debug_mode(true);
    taeto::camera().focal_length(100.0);
    taeto::run();
    

    taeto::camera().focal_length(100.0);

    // Turn off dynamic lighting
    taeto::settings().render_settings.dynamic_lighting = false;
    taeto::debug_mode(true);

    // Start rendering
    taeto::run();
}