#include <memory>

#include <taeto/engine.hpp>

#include <taeto/components/render_pixel.hpp>
#include <taeto/objects/ianimated.hpp>
#include <taeto/objects/isprite.hpp>
#include <taeto/filters/blur.hpp>
#include <taeto/filters/fade.hpp>
#include <taeto/tools.hpp>

#include "star_wars_v/opening_crawl.hpp"

class TwentiethCenturyFox : public taeto::ISprite
{
public:
    TwentiethCenturyFox()
    {
        text_frame_ = {
            R"(               "8888"                         88888                             )",
            R"(               "8888"                          88888                            )",
            R"(               '8888'                           Y888b                           )",
            R"(               '8888'                            Y888b                          )",
            R"(                8888           _____   _____      `888,                         )",
            R"(                8888          / __  \ /  _  \\     `888,                        )",
            R"(                "88"          \\  / /\| / \ |\\      888                        )",
            R"(                "88"           \." /  | | | | \\      888                       )",
            R"(                '88'           /  /__,| \_/ |  ||      Y8b                      )",
            R"(                '88'          /______|\_____/TH\|       Y8b                     )",
            R"(                 88           | C E N T U R Y  |\\       `8,                    )",
            R"(                 88           |   F   O   X    |\\\       `8,                   )",
            R"(                 ||           |================| \||       ,=|                  )",
            R"(           _____====_    ,----"----------------"-"""--,    |||                  )",
            R"(          |_____||EE|\   |=====|"|============|"|=====|\   |||                  )",
            R"(          | |   ||EE| \  |     / /            / /     | |--|-|-,                )",
            R"(          | |  ,-----, \ |   ,","|          ,","|     | |  ||| |\               )",
            R"(          | |  | |"| |  \.-""""--..===================| |  ||| | \              )",
            R"(          | |  | .-"EEE|/  ||      ""--..=============| |  ||| |  \             )",
            R"(          | |  |/  |---||  ||            ""--..=======| |  ||| |   \            )",
        };
        color_frame_ = {
            R"(               LLLLLL                         LLLLL                             )",
            R"(               LLLLLL                          LLLLL                            )",
            R"(               LLLLLL                           LLLLL                           )",
            R"(               LLLLLL                            LLLLL                          )",
            R"(                LLLL           BBBBB   BBBBB      LLLLL                         )",
            R"(                LLLL          B BB  B B  B  BD     LLLLL                        )",
            R"(                LLLL          DD  B BDB B B BDD      LLL                        )",
            R"(                LLLL           DBB B  B B B B DD      LLL                       )",
            R"(                LLLL           B  BBBBB BBB B  DD      LLL                      )",
            R"(                LLLL          BBBBBBBBBBBBBBBBBDD       LLL                     )",
            R"(                 LL           B B B B B B B B  BDD       LLL                    )",
            R"(                 LL           B   B   B   B    BDDD       LLL                   )",
            R"(                 GG           BBBBBBBBBBBBBBBBBB DDD       GGG                  )",
            R"(           BBBBBBBBBB    BBBBBBBBBBBBBBBBBBBBBBBBBBBBBB    BBB                  )",
            R"(          BBBBBBBBBBBD   BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBD   BBB                  )",
            R"(          B B   BBBBB D  B     B B            B B     B DBBBBBBB                )",
            R"(          B B  BBBBBBB D B   BBBBB          BBBBB     B D  BBB BD               )",
            R"(          B B  B BBB B  DDDDDDDDDDDBBBBBBBBBBBBBBBBBBBB D  BBB B D              )",
            R"(          B B  B BBBBBBBD  DD      DDDDDDBBBBBBBBBBBBBB D  BBB B  D             )",
            R"(          B B  BB  BBBBBD  DD            DDDDDDBBBBBBBB D  BBB B   D            )",
        };
        shape({text_frame_.at(0).size(), text_frame_.size()});
    }
    ~TwentiethCenturyFox() { };

    taeto::RenderPixel pixel_at(const glm::uvec2& pos)
    {
        glm::vec4 color;
        if (color_frame_.at(pos.y).at(pos.x) == 'L')
            color = glm::vec4(1.0, 0.95, 0.6, 1.0);
        else if (color_frame_.at(pos.y).at(pos.x) == 'B')
            color = glm::vec4(0.85, 0.5, 0.2, 1.0);
        else if (color_frame_.at(pos.y).at(pos.x) == 'D')
            color = glm::vec4(0.5, 0.15, 0.01, 1.0);
        else
            color = glm::vec4(0.0, 0.0, 0.0, 0.0);


        return taeto::RenderPixel(
            text_frame_.at(pos.y).at(pos.x),
            color,
            glm::vec4(0.0),
            text_frame_.at(pos.y).at(pos.x) != ' '
        );
    };

private:
    std::vector<std::string> text_frame_;
    std::vector<std::string> color_frame_;
};

class Lucasfilm : public taeto::ISprite
{
public:
    Lucasfilm()
    {
        text_frame_ = {
            R"(        A        )",
            R"(LUCASFILM LIMITED)",
            R"(    Production   )",
        };
        shape({text_frame_.at(0).size(), text_frame_.size()});
    };
    ~Lucasfilm() { };

    taeto::RenderPixel pixel_at(const glm::uvec2& pos)
    {
        return taeto::RenderPixel(
            text_frame_.at(pos.y).at(pos.x),
            glm::vec4(0.0, 0.75, 0.0, 1.0),
            glm::vec4(0.0),
            text_frame_.at(pos.y).at(pos.x) != ' '
        );
    };
private:
    std::vector<std::string> text_frame_;
};

class OpeningCredits : public taeto::IAnimated
{
public:
    OpeningCredits() {
        // blurer_ = std::make_shared<taeto::Blur>();
        // blurer_->strength(0.9);
        fader_ = std::make_shared<taeto::Fade>();
        fader_->strength(1.0);
        tcf_ = std::make_shared<TwentiethCenturyFox>();
        tcf_->position({
            -((double)tcf_->shape().x/2),
            -((double)tcf_->shape().y/2),
            -100});
        lucasfilm_ = std::make_shared<Lucasfilm>();
        lucasfilm_->position({
            -((double)lucasfilm_->shape().x/2),
            -((double)lucasfilm_->shape().y/2),
            -100});
        lucasfilm_->render(false);
    };
    ~OpeningCredits() { };

    void animate()
    {
        if (timer_.time() < 1500)
        {
            fader_->strength(1.0 - (timer_.time() / 1500.0));
        }
        else if (timer_.time() < 5500)
        {

        }
        else if (timer_.time() < 7000)
        {
            fader_->strength((timer_.time()-5500) / 1500.0);
        }
        else if (timer_.time() < 7500)
        {
            tcf_->render(false);
            lucasfilm_->render(true);
            // taeto::unload_object(blurer_);
            fader_->strength(1.0 - ((timer_.time()-7000) / 500.0));
        }
        else if (timer_.time() < 16500)
        {

        }
        else if (timer_.time() < 17000)
        {
            fader_->strength((timer_.time()-16500) / 500.0);
        }
        else if (timer_.time() < 17200)
        {

        }
        else
        {
            taeto::replace_objects(std::make_shared<OpeningCrawl>());
        }
    };

    void load() {
        // taeto::load_object(blurer_);
        taeto::load_object(fader_);
        taeto::load_object(tcf_);
        taeto::load_object(lucasfilm_);
    }

private:
    taeto::Timer timer_;
    // std::shared_ptr<taeto::Blur> blurer_;
    std::shared_ptr<taeto::Fade> fader_;
    std::shared_ptr<TwentiethCenturyFox> tcf_;
    std::shared_ptr<Lucasfilm> lucasfilm_;
};