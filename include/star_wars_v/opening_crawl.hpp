#include <taeto/objects/ianimated.hpp>
#include <taeto/objects/iphysical.hpp>
#include <taeto/objects/isprite.hpp>
#include <taeto/objects/sprites/rectangle.hpp>
#include <taeto/filters/fade.hpp>
#include <taeto/frames/render_pixel_frame.hpp>
#include <taeto/shaders/stars.hpp>
#include <taeto/tools.hpp>

class LongTimeAgo : public taeto::ISprite
{
public:
    LongTimeAgo()
    {
        text_frame_ = {
            R"(A long time ago in a galaxy far,)",
            R"(far away....                    )",
        };
        shape({text_frame_.at(0).size(), text_frame_.size()});
    };
    ~LongTimeAgo() { };

    taeto::RenderPixel pixel_at(const glm::uvec2& pos)
    {
        return taeto::RenderPixel(
            text_frame_.at(pos.y).at(pos.x),
            glm::vec4(0.0, 0.5, 1.0, 1.0),
            glm::vec4(0.0),
            text_frame_.at(pos.y).at(pos.x) != ' '
        );
    };
private:
    std::vector<std::string> text_frame_;
};

class Logo : public taeto::ISprite, public taeto::IPhysical
{
public:
    Logo()
    {
        std::vector<std::string> text_frame = {
            R"(      ___________________.    ___      .______      )",
            R"(     /                   |   /   \     |   _  \     )",
            R"(    |   (--------|  |----`  /  ^  \    |  |_)  |    )",
            R"(     \   \       |  |      /  /_\  \   |      /     )",
            R"(.-----)   |      |  |     /  _____  \  |  |\  \----.)",
            R"(|________/       |__|    /__/     \__\ | _| `._____|)",
            R"(                                                    )",
            R"(____    __    ____  ___      .______        _______.)",
            R"(\   \  /  \  /   / /   \     |   _  \      /       |)",
            R"( \   \/    \/   / /  ^  \    |  |_)  |    |   (----`)",
            R"(  \            / /  /_\  \   |      /      \   \    )",
            R"(   \    /\    / /  _____  \  |  |\  \-------)   |   )",
            R"(    \__/  \__/ /__/     \__\ | _| `.___________/    )"
        };

        // Compile actual pixels
        shape(glm::uvec2(glm::uvec2(text_frame.at(0).size(), text_frame.size())));
        frame_ = taeto::RenderPixelFrame(shape());
        for (int y = 0; y < shape().y; ++y)
        {
            for (int x = 0; x < shape().x; ++x)
            {
                taeto::RenderPixel& pixel = frame_.at(glm::uvec2(x, y));
                if (text_frame.at(y).at(x) != ' ')
                {
                    pixel.c = text_frame.at(y).at(x);
                    pixel.fg_color = glm::vec4(2.0, 2.0, 0.2, 1.0);
                    pixel.bg_color = glm::vec4(0.0);
                    pixel.render = true;
                }
                else
                {
                    pixel.render = false;
                }
            }
        }
    };

    ~Logo() { };

    taeto::RenderPixel pixel_at(const glm::uvec2& pos)
    {
        return frame_.at(pos);
    };

private:
    taeto::RenderPixelFrame frame_;
};

class TitleCrawl : public taeto::ISprite, public taeto::IPhysical, public taeto::IAnimated
{
public:
    TitleCrawl()
    {
        std::vector<std::string> text_frame = {
            R"(                 E p i s o d e  V                  )",
            R"(                                                   )",
            R"(                                                   )",
            R"(   T H E   E M P I R E   S T R I K E S   B A C K   )",
            R"(                                                   )",
            R"(                                                   )",
            R"(I t     i s     a     d a r k     t i m e     f o r)",
            R"(                                                   )",
            R"(t h e     R e b e l l i o n .       A l t h o u g h)",
            R"(                                                   )",
            R"(t h e    D e a t h     S t a r     h a s    b e e n)",
            R"(                                                   )",
            R"(d e s t r o y e d ,   I m p e r i a l   t r o o p s)",
            R"(                                                   )",
            R"(h a v e      d r i v e n       t h e      R e b e l)",
            R"(                                                   )",
            R"(f o r c e s     f r o m    t h e i r    h i d d e n)",
            R"(                                                   )",
            R"(b a s e       a n d      p u r s u e d      t h e m)",
            R"(                                                   )",
            R"(a c r o s s    t h e    g a l a x y .              )",
            R"(                                                   )",
            R"(                                                   )",
            R"(E v a d i n g          t h e          d r e a d e d)",
            R"(                                                   )",
            R"(I m p e r i a l  S t a r f l e e t ,  a   g r o u p)",
            R"(                                                   )",
            R"(o f   f r e e d o m   f i g h t e r s   l e d   b y)",
            R"(                                                   )",
            R"(L u k e          S k y w a l k e r            h a s)",
            R"(                                                   )",
            R"(e s t a b l i s h e d    a    n e w     s e c r e t)",
            R"(                                                   )",
            R"(b a s e  o n  t h e  r e m o t e   i c e  w o r l d)",
            R"(                                                   )",
            R"(o f   H o t h .                                    )",
            R"(                                                   )",
            R"(                                                   )",
            R"(T h e   e v i l   l o r d   D a r t h   V a d e r ,)",
            R"(                                                   )",
            R"(o b s e s s e d   w i t h  f i n d i n g  y o u n g)",
            R"(                                                   )",
            R"(S k y w a l k e r ,    h a s    d i s p a t c h e d)",
            R"(                                                   )",
            R"(t h o u s a n d s   o f   r e m o t e   p r o b e s)", 
            R"(                                                   )",
            R"(i n t o     t h e     f a r    r e a c h e s    o f)",
            R"(                                                   )",
            R"(s p a c e . . . .                                  )"
        };

        // Compile actual pixels
        shape(glm::uvec2(glm::uvec2(text_frame.at(0).size(), text_frame.size())));
        frame_ = taeto::RenderPixelFrame(shape());
        for (int y = 0; y < shape().y; ++y)
        {
            for (int x = 0; x < shape().x; ++x)
            {
                taeto::RenderPixel& pixel = frame_.at(glm::uvec2(x, y));
                if (text_frame.at(y).at(x) != ' ')
                {
                    pixel.c = text_frame.at(y).at(x);
                    pixel.fg_color = glm::vec4(2.0, 2.0, 0.2, 1.0);
                    pixel.bg_color = glm::vec4(0.0);
                    pixel.render = true;
                }
                else
                {
                    pixel.render = false;
                }
            }
        }
    };

    ~TitleCrawl() { };

    taeto::RenderPixel pixel_at(const glm::uvec2& pos)
    {
        return frame_.at(pos);
    };

    void animate()
    {
        // speed({0.0, -1.0, 0.0});
        // position({position().x, position().y, -10.0});
    };

private:
    taeto::RenderPixelFrame frame_;
};

class Jhas : public taeto::ISprite
{
public:
    Jhas()
    {
        std::vector<std::string> text_frame = {
            R"(                        @)",
            R"(                         )",
            R"(                         )",
            R"( ,ada,                   )",
            R"(d^:*.'b                  )",
            R"(qy8O8xp                  )",
            R"( '"8"'                   )",
        };

        // Compile actual pixels
        shape(glm::uvec2(glm::uvec2(text_frame.at(0).size(), text_frame.size())));
        frame_ = taeto::RenderPixelFrame(shape());
        for (int y = 0; y < shape().y; ++y)
        {
            for (int x = 0; x < shape().x; ++x)
            {
                taeto::RenderPixel& pixel = frame_.at(glm::uvec2(x, y));
                if (text_frame.at(y).at(x) != ' ')
                {
                    pixel.c = text_frame.at(y).at(x);
                    pixel.fg_color = glm::vec4(0.42, 0.25, 0.0, 1.0);
                    pixel.bg_color = glm::vec4(0.0);
                    pixel.render = true;
                }
                else
                {
                    pixel.render = false;
                }
            }
        }
    };

    ~Jhas() { };

    taeto::RenderPixel pixel_at(const glm::uvec2& pos)
    {
        return frame_.at(pos);
    };

private:
    taeto::RenderPixelFrame frame_;
};

class StarDestroyer : public taeto::ISprite, public taeto::IPhysical
{
public:
    StarDestroyer()
    {
        std::vector<std::string> text_frame = {
            R"(    __O__                                      )",
            R"(   /===,_]                                     )",
            R"(  /===='----------________                     )",
            R"( /=[EEE]EEEEE]============"""""-----_________  )",
            R"())=============================================)",
            R"( \________________------------------"""""""""  )",
        };

        // Compile actual pixels
        shape(glm::uvec2(glm::uvec2(text_frame.at(0).size(), text_frame.size())));
        frame_ = taeto::RenderPixelFrame(shape());
        for (int y = 0; y < shape().y; ++y)
        {
            for (int x = 0; x < shape().x; ++x)
            {
                taeto::RenderPixel& pixel = frame_.at(glm::uvec2(x, y));
                if (text_frame.at(y).at(x) != ' ')
                {
                    pixel.c = text_frame.at(y).at(x);
                    pixel.fg_color = glm::vec4(0.8, 0.8, 0.8, 1.0);
                    pixel.bg_color = glm::vec4(0.0);
                    pixel.render = true;
                }
                else
                {
                    pixel.render = false;
                }
            }
        }
    };
    ~StarDestroyer() { };
    taeto::RenderPixel pixel_at(const glm::uvec2& pos) {return frame_.at(pos);};

private:
    taeto::RenderPixelFrame frame_;
};

class OpeningCrawl : public taeto::IAnimated
{
public:
    OpeningCrawl() {
        fader_ = std::make_shared<taeto::Fade>();
        fader_->strength(1.0);
        lta_ = std::make_shared<LongTimeAgo>();
        lta_->position({
            -((double)lta_->shape().x/2),
            -((double)lta_->shape().y/2),
            -100});
        unsigned int max = std::numeric_limits<unsigned int>::max();
        stars_rect_ = std::make_shared<taeto::Rectangle>(
            glm::uvec2(max, max),
            taeto::RenderPixel(' ', glm::vec4(0.0),
                            glm::vec4(0.0, 0.0, 0.0, 1.0), true));
        stars_rect_->position(glm::dvec3(
            -((double)stars_rect_->shape().x/2),
            -((double)stars_rect_->shape().y/2),
            -1000.0));
        stars_shader_ = std::make_shared<taeto::shaders::Stars>();
        stars_rect_->load_shader(stars_shader_);
        logo_ = std::make_shared<Logo>();
        logo_->position({
            -((double)logo_->shape().x/2),
            -((double)logo_->shape().y/2)-1,
            -100});
        title_crawl_ = std::make_shared<TitleCrawl>();
        title_crawl_->position({
            -((double)title_crawl_->shape().x/2),
            15,
            -100});
        jhas_ = std::make_shared<Jhas>();
        jhas_->position({-25, 20, -100});
        stardestroyer_ = std::make_shared<StarDestroyer>();
        stardestroyer_->position({-90, 35, -100});
    };
    ~OpeningCrawl() { };

    void animate()
    {
        // Offset stars shader
        glm::dvec2 cam_pos = taeto::camera().position();
        stars_shader_->offset({cam_pos.x, cam_pos.y});

        if (timer_.time() < 500)
        {
            fader_->strength(1.0 - (timer_.time() / 500.0));
        }
        else if (timer_.time() < 4500)
        {

        }
        else if (timer_.time() < 5000)
        {
            fader_->strength((timer_.time()-4500) / 500.0);
        }
        else if (timer_.time() < 7000)
        {
            lta_->render(false);
            fader_->strength(0.0);
        }
        else if (timer_.time() < 10000)
        {
            stars_rect_->render(true);
            logo_->render(true);
        }
        else if (timer_.time() < 83000)
        {
            logo_->force({0.0, 0.0, -100.0});
            title_crawl_->speed({0.0, -1.0, 0.0});
        }
        else
        {
            // Start moving star destroyer into position
            stardestroyer_->speed({5.0, 0.0, 0.0});

            unsigned int cam_time = timer_.time() - 83000;
            double cam_y_pos = taeto::smoothstep(cam_time, 0, 5500) * 40;
            taeto::camera().position({0, cam_y_pos, 0});
        }
    };

    void load() {
        taeto::load_object(fader_);
        taeto::load_object(lta_);
        taeto::load_object(stars_rect_);
        stars_rect_->render(false);
        taeto::load_object(logo_);
        logo_->render(false);
        taeto::load_object(title_crawl_);
        taeto::load_object(jhas_);
        taeto::load_object(stardestroyer_);
    }

private:
    taeto::Timer timer_;
    std::shared_ptr<taeto::Fade> fader_;
    std::shared_ptr<LongTimeAgo> lta_;
    std::shared_ptr<taeto::Rectangle> stars_rect_;
    std::shared_ptr<taeto::shaders::Stars> stars_shader_;
    std::shared_ptr<Logo> logo_;
    std::shared_ptr<TitleCrawl> title_crawl_;
    std::shared_ptr<Jhas> jhas_;
    std::shared_ptr<StarDestroyer> stardestroyer_;
};