#include <random>

#include <taeto/components/render_pixel.hpp>
#include <taeto/objects/isprite.hpp>

class Stars : public taeto::ISprite
{
public:
    Stars(float density)
    {
        shape(glm::uvec2(std::numeric_limits<unsigned int>::max()));
    };

    ~Stars() { };

    taeto::RenderPixel pixel_at(const glm::uvec2& pos)
    {
        static taeto::RenderPixel pixel(
            ' ',
            glm::vec4(1.0, 0.66, 0.82, 1.0),
            glm::vec4(0.0, 0.0, 0.0, 1.0),
            true
        );

        srand(pos.y * shape().y * pos.x);
        if (rand() % 15 == 0)
            pixel.c = '.';
        else
            pixel.c = ' ';

        return pixel;
    };

private:
    std::mt19937 rng_;

    taeto::RenderPixelFrame frame_;
};